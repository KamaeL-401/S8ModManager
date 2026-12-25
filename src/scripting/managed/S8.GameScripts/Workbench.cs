using S8.Scripting;
using System.Text.Json.Nodes;

namespace S8.GameScripts;

public sealed partial class ModApplication
{
    private TraitEditorModule? workTraits;
    private int page;
    private ulong session;

    private void EditWorkbench(int action, int value)
    {
        if (action == 0) page = value;
        List<OptionRow> rows = [];
        string title = page switch { 1 => "보주", 2 => "기재", _ => "무장 기재" };
        string message = "게임을 불러온 뒤 다시 열어 주세요.";

        if (World.SessionId != 0 && World.Protagonist != null)
        {
            if (action == 0 || action == page || session != World.SessionId)
            {
                action = 0;
                session = World.SessionId;
            }

            if (page == 1)
                message = jewels.Workbench(action, value, rows);
            else
            {
                if (workTraits == null)
                {
                    workTraits = traits.CreateWorkbench();
                }

                message = workTraits.Workbench(World, page, action, value, rows);
            }
        }

        rows.Insert(0, new(page, title + " · " + message[..Math.Min(message.Length, 48)],
            message + " · 다시 읽으면 임시 변경을 취소합니다.", ["다시 읽기"]));
        for (int i = 0; i < rows.Count; ++i)
        {
            var row = rows[i];
            if (row.Label.Length > 63) row = row with { Label = row.Label[..62] + "…" };
            if (row.Description.Length > 1023) row = row with { Description = row.Description[..1022] + "…" };
            rows[i] = row;
        }

        SetOptionsTab("@s8.editors", rows, EditWorkbench);
    }
}

public sealed partial class JewelEditorModule
{
    private Draft? pending;

    private readonly Dictionary<ushort, byte> categories = [];

    internal string Workbench(int action, int value, List<OptionRow> rows)
    {
        if (action == 0)
        {
            if (categories.Count == 0)
                foreach (var item in definitions) categories.Add(item.Id, data.Category(item.Id));
            pending = new(data.Read());
        }

        if (pending is not { } edit) return "원본이 바뀌었습니다. 다시 읽어 주세요";

        if (action == 4)
        {
            var live = data.Read();
            pending = null;
            if (live.Session != edit.Initial.Session || !live.Opened.SequenceEqual(edit.Initial.Opened) ||
                !live.Forced.SequenceEqual(edit.Initial.Forced))
                return "원본 변경으로 적용 중단";

            Commit(edit);
            // 게임 스레드의 Submit이 끝나면 즉시 갱신된 개방 비트와 강제 적용 상태를 읽을 수 있다.
            pending = edit = new Draft(data.Read());
        }

        rows.Add(new(4, "변경 적용", "개방은 게임에, 강제 적용은 모드에 기록합니다.", ["적용"]));
        int opened = 0, forced = 0, total = 0;

        foreach (var item in definitions)
        {
            bool bulk = action is >= 10 and <= 13 && (value == 0 || categories[item.Id] == value);
            total++;
            ref byte bits = ref edit.Opened[item.RawId >> 3];
            int bit = 1 << (item.RawId & 7);
            ref ulong mask = ref edit.Forced[item.Id >> 6];
            ulong flag = 1UL << (item.Id & 63);
            if (action == 14) mask |= flag;

            int id = 100 + item.Id;
            if (action == id || bulk && action != 13)
                bits = (byte)((bulk ? action != 11 : (value & 1) != 0) ? bits | bit : bits & ~bit);
            if (action == id || bulk && action != 10)
                mask = (bulk ? action == 12 : (value & 2) != 0) ? mask | flag : mask & ~flag;
            bool active = (bits & bit) != 0, force = (mask & flag) != 0;
            if (active) opened++;
            if (force) forced++;

            bool changed = ((edit.Initial.Opened[item.RawId >> 3] ^ bits) & bit) != 0 ||
                           ((edit.Initial.Forced[item.Id >> 6] ^ mask) & flag) != 0;
            rows.Add(new(id, item.Name, changed ? "변경됨" : "유지",
                ["미개방", "개방", "강제만", "개방·강제"], (active ? 1 : 0) + (force ? 2 : 0)));
        }

        return $"개방 {opened}/{total} · 강제 {forced}" + (action == 4 ? " · 적용 완료" : "");
    }
}

public sealed partial class TraitEditorModule
{
    private int assignmentMode, pool, slot;
    private bool dirty;
    private bool resetRequested, picking;
    private readonly Dictionary<ushort, Draft> staged = [];
    private string[]? bundleFiles;
    private TraitDefinition?[]? bundle;
    private string bundleName = "";
    private ulong draftSession;
    private ushort officerId;
    private ushort[] before = [], preview = [];

    private sealed record Assignment(ushort Id,string Name,ushort[] Original,ushort[] Target,bool Ready);
    private List<Assignment>? titleChanges;
    private int titleRecords;

    internal TraitEditorModule CreateWorkbench()
    {
        var copy = new TraitEditorModule { context = context, Shared = Shared };
        foreach (var pair in definitions) copy.definitions.Add(pair.Key, pair.Value);
#if S8_EXPERIMENTAL
        copy.ScriptedTraits = ScriptedTraits;
#endif
        return copy;
    }

    internal string Workbench(GameWorld world, int page, int action, int value, List<OptionRow> rows)
    {
        if (action == 0)
        {
            if (draftSession != world.SessionId)
            {
                staged.Clear();
                draftSession = world.SessionId;
            }

            bundleFiles = null;
            titleChanges = null;
            bundle = null;
            PrepareCatalog();
            officerId = world.Protagonist!.GetComponent<OfficerComponent>()!.Id;
            before = [];
            resetRequested = picking = false;
        }

        string message = "";
        if (page == 2 && !Shared.Enabled && (action is 18 or 19 or 23 || action is >= 60 and < 66))
        {
            // 음수는 표시 설정, 양수는 효과 번호다.
            int key = action switch { 18 => -1, 19 => -2, 23 => -3, _ => draft!.Effects[action-60].Id };
            var path = Shared.Path + ".display";
            var next = new Dictionary<int,int>(Shared.Display) { [key] = value };

            try
            {
                File.WriteAllLines(path + ".tmp", next.Select(pair => $"{pair.Key}={pair.Value}"));
                File.Move(path + ".tmp", path, true);
                Shared.Display[key] = value;
                if (action is 18 or 23)
                {
                    if (!store.IsEmpty) message = TraitConfiguration.Publish(Shared) ?? "";
#if S8_EXPERIMENTAL
                    EffectCatalog.PublishBindings(ScriptedTraits);
#endif
                    if (draft != null && !Shared.Active(draft.Id)) draft = null;
                }
            }
            catch (Exception error) when (error is IOException or UnauthorizedAccessException)
            {
                message = "표시 설정 저장 실패 · " + error.Message;
            }
        }

        var available =
            personalities.Where(p => Shared.Active(p.Id) && !string.IsNullOrWhiteSpace(NameOf(p))).ToArray();
        if (page == 3) return Assign(world, action, value, rows, available);

        if (available.Length == 0) return "등록한 기재 없음";

        ushort selected = draft?.Id ?? available[0].Id;
        if (action == 0 || action == 6)
        {
            draft = null;
            dirty = resetRequested = false;
        }

        if (action == 20 && !dirty && staged.Count == 0) resetRequested = true;
        if (action == 22) resetRequested = false;
        if (action == 21 && resetRequested)
        {
            pendingError = null;
            Delete(personalities.Where(p => IsGameTrait(p.Id) && store.Changes(p.Id)).Select(p => p.Id).ToArray());
            resetRequested = false;
            message = pendingError ?? "원작 기재 복구 완료";

            if (pendingError == null)
            {
                PrepareCatalog();
                available = personalities.Where(p =>
                    Shared.Active(p.Id) && !string.IsNullOrWhiteSpace(NameOf(p))).ToArray();
                dirty = false;
            }
        }

        if (action is >= 1000 and < 2000 && action != 1000+selected)
        {
            if (dirty) message = "먼저 저장하거나 취소하세요";
            else
            {
                selected = (ushort)(action-1000);
                draft = null;
                resetRequested = false;
            }
        }

        if (!Shared.Enabled)
        {
            var folder = Path.Combine(context.ModDirectory, "trait-bundles");
            try
            {
                if (action == 10 && dirty)
                {
                    staged[selected] = draft!;
                    dirty = false;
                    draft = null;
                    message = "임시 저장 완료";
                }

                if (action == 11 && !dirty && staged.Remove(selected, out var resume))
                {
                    draft = resume;
                    dirty = true;
                }

                if (action == 12)
                {
                    var snapshot = store.Snapshot(staged.Values, dirty ? draft : null);
                    if (snapshot["traits"]!.AsArray().Count == 0) message = "저장할 편집값 없음";
                    else
                    {
                        Directory.CreateDirectory(folder);
                        var name = $"기재-{DateTime.Now:yyyyMMdd-HHmmss-fff}.json";
                        File.WriteAllText(Path.Combine(folder, name), snapshot.ToJsonString());
                        message = name + " 저장";
                    }
                }

                if (action == 13 && !dirty && staged.Count == 0)
                {
                    resetRequested = false;
                    bundleFiles = Directory.Exists(folder)
                        ? Directory.GetFiles(folder, "*.json").OrderDescending().ToArray() : [];
                }

                if (action == 14 && bundleFiles != null && (uint)value < bundleFiles.Length)
                {
                    var file = bundleFiles[value];
                    bundleName = Path.GetFileNameWithoutExtension(file);
                    bundle = TraitConfiguration.Read(File.ReadAllBytes(file), out var error);
                    message = error ?? "적용 전 확인";
                }

                if (action == 15 && bundle != null)
                {
                    message = store.ApplyBundle(bundle) ?? "";
                    if (message.Length == 0)
                    {
                        bundleFiles = null;
                        bundle = null;
                        PrepareCatalog();
                        available = personalities.Where(p =>
                            Shared.Active(p.Id) && !string.IsNullOrWhiteSpace(NameOf(p))).ToArray();
                        if (!available.Any(p => p.Id == selected)) selected = available.First().Id;
                        message = "묶음 적용 완료";
                    }
                }

                if (action == 16)
                {
                    bundleFiles = null;
                    bundle = null;
                }

                if (action == 17) staged.Remove(selected);
            }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException)
            {
                message = "기재 파일 처리 실패 · " + e.Message;
            }

            rows.Add(new(10, "임시 저장", "", [staged.Count.ToString(), "임시"], staged.ContainsKey(selected) ? 1 : 0));
            rows.Add(new(18, "추가 기재 활성화",
                "원작 72개 외의 풍운 기재와 스크립트 효과를 켭니다. 배정과 파일은 보존합니다.", ["끔","켬"],
                Shared.ExtrasEnabled ? 1 : 0));
            rows.Add(new(19, "목록 설명", "왼쪽 기재 목록에 설명을 함께 표시합니다.", ["끔","켬"],
                Shared.Display.GetValueOrDefault(-2)));
            rows.Add(new(23, "추가 기재 설명", "추가 기재의 효과를 설명 아래에 표시합니다.", ["끔","켬"],
                Shared.Display.GetValueOrDefault(-3,1)));

            if (bundleFiles != null)
            {
                rows.Add(new(13, bundle == null ? "기재 묶음" : bundleName, "trait-bundles", ["닫기"]));
                if (bundle == null)
                    for (int i = 0; i < bundleFiles.Length; ++i)
                        rows.Add(new(10000+i, Path.GetFileNameWithoutExtension(bundleFiles[i]), "", ["미리 보기"]));
                else
                    for (int i = 0; i < bundle.Length; ++i)
                        if (bundle[i] is { Effects: { } effects } item)
                        {
                            var original = personalities.Find(p => p.Id == i+1);
                            string name = original == null ? "" : NameOf(original);
                            rows.Add(new(500+i, $"{i+1}   {name} → {item.Name ?? name}",
                                $"등급 {(item.Grade < 0 ? "기본" : item.Grade.ToString())} · 음성 {(item.Voice < 0 ? "기본" : item.Voice.ToString())} · " +
                                string.Join(" · ", effects.Where(e => e.Type != 0).Select(e =>
                                    Describe(new PersonalityEffect(e.Type, e.Value, e.Parameter)))), ["적용"]));
                        }
            }
        }

        if (draft == null)
        {
            var source = available.First(p => p.Id == selected);
            draft = ReadDraft(source, false);
#if S8_EXPERIMENTAL
            draft.ScriptEffects = ScriptedTraits.GetSlots(source.Id);
            for (int i = 0; i < draft.ScriptEffects.Length; ++i)
                if (draft.ScriptEffects[i] != null) draft.Effects[i] = default;
#endif
        }

        var current = draft;
        if (action == 24 && !dirty)
        {
            var source = available.First(p => p.Id == selected);
            if (source.Bind(selected))
            {
                Span<byte> grade = stackalloc byte[2];
                MemoryAccess.Read(source.Memory.Offset(0x2E),grade);
                ushort gameGrade = System.Buffers.Binary.BinaryPrimitives.ReadUInt16LittleEndian(grade);
                if (gameGrade is < 1 or > 3 || source.Voice > 140)
                    return "게임 등급 또는 음성이 편집 범위를 벗어났습니다. 다시 읽어 주세요.";

                current.Grade = gameGrade;
                current.VoiceOverride = source.Voice;
                current.Name = source.Name;
                current.Description = store.BaseDescription(selected,source.Description);
                for (int i=0;i<6;++i)
                    if (current.ScriptEffects[i] == null) current.Effects[i] = source.Effects[i];
                dirty = true;
                message = "현재 게임에서 읽음 · 저장 전";
            }
            else message = "현재 게임에서 읽을 수 없는 기재입니다";
        }

        if (action == 7) current.Grade = (ushort)(value + 1);
        if (action == 8) current.VoiceOverride = Voices[value].Id;
        if (action is 7 or 8) dirty = true;

        for (int i = 0; i < 6; ++i)
        {
            if (current.ScriptEffects[i] is { } script)
            {
                rows.Add(new(100+i, "스크립트", script.Id, ["유지"]));
                continue;
            }

            ref var effect = ref current.Effects[i];
            if (action == 30+i && effect.Id != value)
            {
                effect = new((ushort)value, 0, 0);
                dirty = true;
            }

            if (action == 40+i || action == 50+i)
            {
                effect = action == 40+i ? effect with { Value = (ushort)value }
                    : effect with { Parameter = (ushort)value };
                dirty = true;
            }

            string name = effect.Id == 0 ? "효과 선택"
                : definitions.GetValueOrDefault(effect.Id)?.Template ?? $"효과 {effect.Id}";
            rows.Add(new(100+i, EffectLabel(name), Describe(effect),
                [effect.Value.ToString(),effect.Parameter.ToString(),effect.Id.ToString(),
                    Shared.Display.GetValueOrDefault(effect.Id).ToString()]));
        }

        if (action == 4 && dirty)
        {
            string? error = SaveDraft(store, current);
            dirty = error != null;
            if (!dirty) staged.Remove(selected);
            message = error ?? current.Name + " 저장 완료";
        }

        rows.Add(new(4, current.Name, current.Description, [dirty ? "저장" : "유지"]));
        rows.Add(new(7, "등급", "", ["고유","범용","제약"], Math.Clamp((int)current.Grade,1,3)-1));
        rows.Add(new(8, VoiceLabel(current.Voice), "", Voices.Select(v => v.Label).ToArray()));
        if (resetRequested) rows.Add(new(21, "원작 기재 복구", "원작 72개의 편집값을 삭제합니다.", ["확정"]));
        foreach (var p in available)
            rows.Add(new(1000+p.Id, NameOf(p) + (staged.ContainsKey(p.Id) ? " · 임시" : ""), ListDescription(p),
                [p.Id == selected ? "선택" : "편집"]));
        foreach (var (id, definition) in definitions.OrderBy(p => p.Key))
            rows.Add(new(2000+id, EffectLabel(definition.Template), "", ["교체"]));

        return message.Length != 0 ? message : dirty ? "저장 전" : $"{available.Length}개";
    }

    private static string EffectLabel(string template) =>
        template.Replace("{value}", "수치").Replace("{param}", "대상");

    private string ListDescription(PersonalityComponent p)
    {
        var text = DescriptionOf(p);
        if (IsGameTrait(p.Id) || Shared.Display.GetValueOrDefault(-3,1) == 0) return text;

        var effects = (store.SharedEffects(p.Id) ?? p.Effects).Where(e => e.Id != 0).Select(Describe);
        return string.Join("\n", effects.Prepend(store.BaseDescription(p.Id,text))).Trim();
    }

    private sealed partial class Store
    {
        public JsonObject Snapshot(IEnumerable<Draft> drafts, Draft? current)
        {
            var next = root.DeepClone().AsObject();
            foreach (var item in drafts) Put(next, item);
            if (current != null) Put(next, current);

            return next;
        }

        public string? ApplyBundle(TraitDefinition?[] items)
        {
            if ((File.Exists(path) ? File.ReadAllText(path) : null) != baseline)
                return "기재 파일이 변경되었습니다. 다시 읽어 주세요.";

            var next = TraitConfiguration.MergeBundle(root, items);
            var content = next.ToJsonString();
            if (baseline != null) File.Copy(path, path + $".{DateTime.Now:yyyyMMdd-HHmmss-fff}.bak");
            Write(path, content);
            baseline = content;
            root = next;

            return TraitConfiguration.Publish(shared);
        }
    }

    private string Assign(GameWorld world, int action, int value, List<OptionRow> rows,
        PersonalityComponent[] available)
    {
        string Name(ushort id) => id == 0 ? "없음" :
            available.FirstOrDefault(p => p.Id == id) is { } p ? NameOf(p) : $"번호 {id}";
        string status = "";
        if (action == 12)
        {
            try
            {
                var saved = TitleTraitAssignments.Read(
                    Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
                    "KoeiTecmo","SAN8R","SAVE_DATA"));
                titleRecords = saved.Count;
                titleChanges = [];
                var known = available.Select(p => p.Id).ToHashSet();

                foreach (var (id,target) in saved)
                {
                    var person = world.TryGetOfficer(id)?.GetComponent<OfficerComponent>();
                    if (person == null || string.IsNullOrWhiteSpace(person.Name))
                    {
                        titleChanges.Add(new(id,$"무장 {id}",[],target,false));
                        continue;
                    }

                    var held = person.GameObject.GetComponent<OfficerTraitsComponent>() ??
                        person.GameObject.AddComponent<OfficerTraitsComponent>();
                    ushort[] original = [held.GetSlot(0),held.GetSlot(1),held.GetSlot(2)];
                    if (!original.SequenceEqual(target))
                        titleChanges.Add(new(id,person.Name,original,target,
                            target.All(n => n == 0 || known.Contains(n))));
                }
            }
            catch (Exception error) when (error is IOException or InvalidDataException or UnauthorizedAccessException)
            {
                status = error.Message;
            }
        }

        if (action == 14) titleChanges = null;
        if (titleChanges is { } changes)
        {
            var ready = changes.Where(row => row.Ready).ToArray();
            if (action == 13 && ready.Length != 0)
            {
                var pending =
                    ready.Select(r =>
                        (Row:r, Slots:world.TryGetOfficer(r.Id)?.GetComponent<OfficerTraitsComponent>())).ToArray();
                if (pending.Any(p => p.Slots == null ||
                    !p.Row.Original.SequenceEqual(new[]{p.Slots.GetSlot(0),p.Slots.GetSlot(1),p.Slots.GetSlot(2)})))
                    status = "무장 기재가 바뀌어 중단했습니다. 다시 불러오세요.";
                else
                {
                    int applied = 0;
                    foreach (var (row,targetSlots) in pending)
                    {
                        var held = targetSlots!;
                        for (byte i=0;i<3;++i)
                            if (row.Original[i]!=row.Target[i]) held.SetSlot(i,row.Target[i]);
                        if (row.Target.SequenceEqual(new[]{held.GetSlot(0),held.GetSlot(1),held.GetSlot(2)})) ++applied;
                    }

                    status = $"타이틀 배정 {applied}/{ready.Length}명 적용 · 제외 {changes.Count-ready.Length}명";
                    before = [];
                }
                titleChanges = null;
            }
            else
            {
                rows.Add(new(14,"타이틀 배정 취소","현재 게임과 타이틀 편집 파일은 바뀌지 않습니다.",["취소"]));
                if (ready.Length!=0)
                    rows.Add(new(13,$"변경 {ready.Length}명 적용",
                        "미편집 무장과 미등록 기재가 있는 무장은 유지합니다. 적용 후 게임에서 저장해야 유지됩니다.",
                        ["적용 확정"]));

                foreach (var row in changes)
                {
                    string old = row.Original.Length==0 ? "무장 미등록" : string.Join(" / ",row.Original.Select(Name));
                    string next = string.Join(" / ",row.Target.Select(Name));
                    rows.Add(new(20000+row.Id,$"{row.Name} · {next}",$"{old} → {next}"+
                        (row.Ready ? "" : " · 무장 또는 기재 미등록으로 제외"),[row.Ready ? "변경 예정" : "제외"]));
                }

                return $"타이틀 {titleRecords}명 · 변경 {ready.Length} · 제외 {changes.Count-ready.Length} · 동일 {titleRecords-changes.Count}";
            }
        }

        if (action == 10) picking = true;
        if (action >= 20000) action = 0;
        if (action >= 10000)
        {
            officerId = (ushort)(action-10000);
            before = [];
            picking = false;
        }

        if (action == 11) picking = false;
        if (picking)
        {
            rows.Add(new(11, "무장 선택 취소", "배정 화면으로 돌아갑니다.", ["돌아가기"]));
            for (ushort id = 1; id < 0x1450; id++)
                if (world.TryGetOfficer(id)?.GetComponent<OfficerComponent>() is { } candidate &&
                    !string.IsNullOrWhiteSpace(candidate.Name))
                    rows.Add(new(10000+id, $"{id}  {candidate.Name}",
                        "선택하면 기존 임시 배정을 취소합니다.", ["선택"]));
            return "무장 선택";
        }

        var entity = world.GetOfficer(officerId);
        var officer = entity.GetComponent<OfficerComponent>()!;
        var slots = entity.GetComponent<OfficerTraitsComponent>() ?? entity.AddComponent<OfficerTraitsComponent>();
        ushort[] live = [slots.GetSlot(0), slots.GetSlot(1), slots.GetSlot(2)];

        string message = officer.Name;
        if (before.Length == 0 || !before.SequenceEqual(live))
        {
            if (before.Length != 0) message += " · 원본 변경으로 다시 읽음";
            before = live;
            preview = [.. live];
            action = 0;
        }

        if (action == 5) slot = value;
        if (action == 6) pool = value;
        if (action == 7) assignmentMode = value;
        if (action == 8) preview[slot] = 0;

        if (action is >= 30 and <= 32)
        {
            int index = action - 30;
            if (before[index] == 0 || !preview.Contains(before[index])) preview[index] = before[index];
            else message += " · 기존 기재가 다른 칸에 있습니다";
        }

        var candidates = available.Where(p => pool != 0 || IsGameTrait(p.Id)).ToArray();
        if (action >= 1000)
        {
            ushort id = (ushort)(action-1000);
            if (!preview.Contains(id)) preview[slot] = id;
            else message += " · 이미 배정한 기재";
        }

        if (action == 9)
        {
            preview = [.. before];
            for (int i = 0; i < preview.Length; ++i)
            {
                if (assignmentMode != 0 && preview[i] != 0)
                {
                    var held = available.FirstOrDefault(p => p.Id == preview[i]);
                    if (assignmentMode == 1 || held == null || ReadDraft(held, false).Grade != 3) continue;
                }

                var choices = candidates.Where(p => !preview.Contains(p.Id) &&
                    (assignmentMode != 2 || ReadDraft(p, false).Grade != 3)).ToArray();
                if (choices.Length > 0) preview[i] = choices[Random.Shared.Next(choices.Length)].Id;
            }
        }

        if (action == 4)
        {
            for (byte i = 0; i < 3; i++)
                if (before[i] != preview[i]) before[i] = slots.SetSlot(i, preview[i]);
            message += before.SequenceEqual(preview) ? " · 적용 완료" : " · 적용 결과 확인 필요";
        }

        if (before.SequenceEqual(preview))
            rows.Add(new(12,"타이틀 배정 불러오기",
                "한국어판 사실·고대 무장의 편집 기록을 비교합니다. 창조 무장과 미편집 무장은 유지합니다.",
                ["미리 보기"]));
        rows.Add(new(10, officer.Name, "다른 무장 선택", ["무장 변경"]));
        rows.Add(new(4, "변경안 적용", "이 무장의 기재 세 칸에 반영합니다.", ["적용"]));
        rows.Add(new(5, "편집할 위치", "아래에서 기재를 선택하세요.", ["1","2","3"], slot));
        rows.Add(new(8, "선택한 위치 비우기", "적용 전까지 임시 변경입니다.", ["비우기"]));
        rows.Add(new(6, "배정 범위", "직접 선택과 무작위 배정에 적용", ["원작만","추가 포함"], pool));
        rows.Add(new(7, "무작위 배정 방식", "제약 교체는 빈칸과 제약 기재에만 긍정 기재를 배정합니다.",
            ["전체 교체","빈칸만","제약 교체"], assignmentMode));
        rows.Add(new(9, "무작위 배정", "기존 세 칸을 기준으로 변경안을 새로 만듭니다.", ["미리 보기"]));
        for (int i = 0; i < 3; i++)
            rows.Add(new(30+i, $"{i+1}  {Name(before[i])} → {Name(preview[i])}", "이 위치만 원래대로 되돌립니다.",
                ["되돌리기"]));
        foreach (var p in candidates)
            rows.Add(new(1000+p.Id, $"{p.Id}  {NameOf(p)}", ListDescription(p), ["선택"]));

        return status.Length==0 ? message : status;
    }
}
