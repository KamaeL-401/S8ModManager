using S8.Scripting;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;

namespace S8.GameScripts;

// This is a mod. No editor command, page ID, draft or save request is sent to C++.
public sealed class TraitEditorModule : IDisposable
{
#if S8_EXPERIMENTAL
    // Scripted effects are unfinished and excluded from release builds (0.0.1 ships trait and jewel editing only).
    public ScriptedTraitCatalog ScriptedTraits { get; set; } = null!;
#endif

    private ModContext context = null!;
    private UiScene? scene;
    private readonly List<PersonalityComponent> personalities = [];
    private readonly Dictionary<ushort, Definition> definitions = [];
    private DialogComponent? catalog;
    private DialogComponent detail = null!;
    private readonly HashSet<ushort> deleted = [];
    private readonly Dictionary<int, TextLabelComponent> detailLabels = [];
    private Draft? draft;
    private string? pendingError;
    private Store store = null!;
    private readonly Dictionary<ushort, (string Name, string Description)> accepted = [];
    // Detail page tabs. Row actions: 0 name, 1 description, 2..7 effects, 9 voice,
    // 10 grade.
    private static readonly string[] DetailTabs = ["기본", "효과"];
    private const int BasicTab = 0, EffectTab = 1;
    private static readonly (ushort Id, string Label)[] Voices = [
        (0, "없음"),
        (3, "일신시담"),
        (7, "병귀신속"),
        (12, "노당익장"),
        (13, "복룡"),
        (14, "낭고"),
        (19, "만인적"),
        (22, "산도강습"),
        (24, "의협"),
        (60, "초세지걸"),
        (61, "금강불괴"),
        (99, "대덕"),
        (117, "금마초"),
        (118, "소패왕"),
        (139, "수화폐월"),
        (140, "괄목")
    ];

    public void Initialize(ModContext value)
    {
        context = value;
        using var data = JsonDocument.Parse(File.ReadAllBytes(Path.Combine(context.AssetDirectory, "effect_definitions.json")));

        foreach (var item in data.RootElement.EnumerateArray())
        {
            var definition = new Definition(item.GetProperty("template").GetString()!);

            if (item.TryGetProperty("valueMap", out var values))
                foreach (var pair in values.EnumerateObject())
                    definition.Values[int.Parse(pair.Name)] = pair.Value.GetString()!;

            if (item.TryGetProperty("paramMap", out var parameters))
                foreach (var pair in parameters.EnumerateObject())
                    definition.Parameters[int.Parse(pair.Name)] = pair.Value.GetString()!;

            definitions[item.GetProperty("type").GetUInt16()] = definition;
        }

        // Apply the saved custom traits before any save is loaded.
        if (TraitConfiguration.Publish(context) is { } error)
            System.Diagnostics.Trace.WriteLine("[S8 mods] " + error);
    }

    // The first save is seeded from the game's default trait table (read only).
    public static string DefaultTraitsPath(ModContext context)
    {
        string own = Path.Combine(context.ModDirectory, "S8RPK_traits_default.json");
        return File.Exists(own) ? own : Path.Combine(context.GameDirectory, "S8RPK_traits_default.json");
    }

    public void Open()
    {
        Dispose();
        scene = new UiScene();
        store = new Store(context);
#if S8_EXPERIMENTAL
        ScriptedTraits.Reload();
#endif

        for (ushort id = 1; id <= 254; ++id)
        {
            var gameObject = scene.CreateObject($"Personality:{id}");
            var personality = gameObject.AddComponent<PersonalityComponent>();

            if (!personality.Bind(id))
            {
                gameObject.Dispose();
                continue;
            }

            personalities.Add(personality);
        }

        ShowMenu();
    }

    // The game's own traits, read from the cheat's dump of the untouched table (S8RPK_traits_default.json):
    // 1..137 plus the officially restored 201 and 202. Every other ID up to 254 is mod-made and deletable.
    private static bool IsGameTrait(ushort id) => id <= 137 || id is 201 or 202;

    private string NameOf(PersonalityComponent p) =>
        accepted.TryGetValue(p.Id, out var text) ? text.Name : deleted.Contains(p.Id) ? "" : p.Name;

    private string DescriptionOf(PersonalityComponent p) =>
        accepted.TryGetValue(p.Id, out var text) ? text.Description : deleted.Contains(p.Id) ? "" : p.Description;

    // An empty slot is any ID without a name, game IDs included; creation fills the lowest one first.
    private bool IsEmpty(PersonalityComponent p) => string.IsNullOrEmpty(NameOf(p));

    private UiRow CreateRow() =>
        new(0, "기재 생성", $"빈 칸에 새 기재를 만듭니다. (빈 칸 {personalities.Count(IsEmpty)}/{personalities.Count})");

    private void ShowMenu()
    {
        var menu = scene!.Create("TraitMenu");

        menu.Selected = action =>
        {
            if (action == 0)
                CreateTrait();
            else if (action == 3)
                ShowReset();
            else
                ShowCatalog(action == 2);
        };
        menu.Resumed = () =>
        {
            menu.SetRow(CreateRow());
            ShowPendingError();
        };
        menu.Show(DialogKind.List, "기재 편집",
        [
            CreateRow(),
            new(1, "기재 편집", "만든 기재와 게임 기재를 고칩니다."),
            new(2, "기재 삭제", "만든 기재를 여러 개 골라 지웁니다."),
            new(3, "기재 초기화", "고친 게임 기재를 골라 게임의 원래 상태로 되돌립니다.")
        ], false);
    }

    private void CreateTrait()
    {
        var slot = personalities.FirstOrDefault(IsEmpty);
        if (slot == null)
        {
            pendingError = "빈 기재 칸이 없습니다. 기재를 지운 뒤 다시 만드십시오.";
            ShowPendingError();
            return;
        }
        OpenDetail(slot, creating: true);
    }

    // Game traits whose effects or texts this file changes; resetting drops those entries.
    private void ShowReset()
    {
        var shown = personalities.Where(p => IsGameTrait(p.Id) && store.Changes(p.Id)).ToList();
        if (shown.Count == 0)
        {
            pendingError = "고친 게임 기재가 없습니다.";
            ShowPendingError();
            return;
        }
        var list = scene!.Create("TraitReset");
        list.Closing = (confirmed, _) =>
        {
            if (confirmed)
                Delete(list.ReadSelection().Select(i => shown[i].Id).ToArray());
        };
        list.Show(DialogKind.MultiSelect, "기재 초기화",
            shown.Select((p, i) => new UiRow(i, NameOf(p), DescriptionOf(p))).ToArray(),
            caption: "원래 상태로 되돌릴 기재를 선택해 주십시오");
    }

    private void ShowCatalog(bool deleting)
    {
        // Any unnamed slot is hidden, game IDs included: a new trait goes to the lowest free slot anyway.
        var shown = personalities.Where(p => !string.IsNullOrWhiteSpace(NameOf(p)) &&
                                             (!deleting || !IsGameTrait(p.Id))).ToList();
        var rows = shown.Select((p, i) => new UiRow(i, NameOf(p), DescriptionOf(p))).ToArray();
        var list = scene!.Create(deleting ? "TraitDelete" : "TraitCatalog");

        if (deleting)
        {
            list.Closing = (confirmed, _) =>
            {
                if (confirmed)
                    Delete(list.ReadSelection().Select(i => shown[i].Id).ToArray());
            };
            list.Show(DialogKind.MultiSelect, "기재 삭제", rows, caption: "지울 기재를 선택해 주십시오");
            return;
        }

        catalog = list;
        list.Selected = index => OpenDetail(shown[index], creating: false);
        list.Resumed = () =>
        {
            for (int i = 0; i < shown.Count; ++i)
                if (accepted.TryGetValue(shown[i].Id, out var text))
                    list.SetRow(new(i, text.Name, text.Description));
            ShowPendingError();
        };
        list.Closing = (_, _) => catalog = null;
        list.Show(DialogKind.List, "기재 편집", rows, false);
    }

    private void Delete(ushort[] ids)
    {
        if (ids.Length == 0)
            return;

        string? error = store.Delete(ids);
        if (error == null)
        {
            error = TraitConfiguration.Publish(context);
            // With nothing left in the file the reader has no table; the game's own traits return.
            if (error != null && store.IsEmpty)
            {
                TraitCatalog.Publish(new TraitDefinition?[TraitCatalog.Count]);
                error = null;
            }
        }
        if (error != null)
        {
            pendingError = error;
            return;
        }

        foreach (ushort id in ids)
        {
            accepted.Remove(id);
            deleted.Add(id);
#if S8_EXPERIMENTAL
            ScriptedTraits.Save(id, new EffectSlot?[6]);
#endif
        }
    }

    private void OpenDetail(PersonalityComponent source, bool creating)
    {
        // Copy the engine values into mod-owned state. Cancel discards this copy.
        source.Bind(source.Id);
        // The game shows the description with rendered script effect lines appended; edit the text without them.
        draft = new Draft(
            source,
            NameOf(source),
            store.BaseDescription(source.Id, DescriptionOf(source)));
        draft.VoiceOverride = store.ReadVoice(source.Id);
#if S8_EXPERIMENTAL
        draft.ScriptEffects = ScriptedTraits.GetSlots(source.Id);

        for (int slot = 0; slot < draft.ScriptEffects.Length; ++slot)
            if (draft.ScriptEffects[slot] != null)
                draft.Effects[slot] = default;
#endif

        Span<byte> grade = stackalloc byte[2];

        MemoryAccess.Read(source.Memory.Offset(0x2E), grade);
        draft.Grade = store.ReadGrade(source.Id, System.Buffers.Binary.BinaryPrimitives.ReadUInt16LittleEndian(grade));
        // An empty slot has no grade; the file only accepts 1..3, so a new trait starts as 범용.
        if (creating && draft.Grade is < 1 or > 3)
            draft.Grade = 2;
        detail = scene!.Create("TraitDetail");
        detailLabels.Clear();

        foreach (var row in DetailRows())
        {
            var label = detail.GameObject.AddComponent<TextLabelComponent>();

            label.Bind(detail, row.Action, row.Label);
            detailLabels.Add(row.Action, label);
            var button = detail.GameObject.AddComponent<ButtonComponent>();

            button.Bind(detail, row.Action);
            button.Clicked = () =>
            {
                if (row.Action < 2)
                    EditText(row.Action == 1);
                else if (row.Action == 10)
                    SelectGrade();
                else if (row.Action == 9)
                    SelectVoice();
                else
                    SelectEffect(row.Action - 2);
            };
        }

        detail.Resumed = RefreshDetail;
        detail.Closing = (confirmed, _) =>
        {
            if (!confirmed)
                return;

            var current = draft!;
            if (string.IsNullOrEmpty(current.Name))
            {
                pendingError = "기재 이름을 입력해 주십시오.";
                return;
            }
            // The trait description is the editor's own text; a Lua effect's description
            // only labels the effect in the effect list.
#if S8_EXPERIMENTAL
            string? error = ScriptedTraits.CheckForExternalChange() ?? store.Save(current);
#else
            string? error = store.Save(current);
#endif

            error ??= TraitConfiguration.Publish(context);
            if (error != null)
            {
                pendingError = error;
                return;
            }

#if S8_EXPERIMENTAL
            ScriptedTraits.Save(current.Source.Id, current.ScriptEffects);
#endif
            // Publishing the saved configuration above applied effects and voice to the game.
            accepted[current.Source.Id] = (current.Name, current.Description);
            deleted.Remove(current.Source.Id);
        };
        detail.Show(DialogKind.Form, "기재 편집", DetailRows(), tabs: DetailTabs);
        // Only a row laid out as a badge can be restyled later; an unset grade stays text.
        gradeBadge = draft.Grade is >= 1 and <= 3;
        if (gradeBadge)
            ShowGradeBadge();
    }

    private UiRow[] DetailRows()
    {
        var current = draft!;
        var rows = new List<UiRow>
        {
            new(0, "이름", current.Name, Tab: BasicTab),
            new(1, "설명", current.Description, 104, Tab: BasicTab),
            new(9, "발동 음성", VoiceLabel(current.Voice), Tab: BasicTab),
            new(10, "기재 등급", GradeLabel(current.Grade), Tab: BasicTab)
        };

        for (int i = 0; i < 6; ++i)
#if S8_EXPERIMENTAL
            rows.Add(new(i + 2, $"효과 {i + 1}", current.ScriptEffects[i] is { } script
                ? $"{EffectCatalog.Find(script.Id)?.Name ?? script.Id}: {EffectCatalog.Render(script)}  [값 {script.Value}]"
                : Describe(current.Effects[i]), Tab: EffectTab));
#else
            rows.Add(new(i + 2, $"효과 {i + 1}", Describe(current.Effects[i]), Tab: EffectTab));
#endif
        return rows.ToArray();
    }

    private void RefreshDetail()
    {
        foreach (var row in DetailRows())
            detailLabels[row.Action].Text = row.Text;

        if (gradeBadge)
            ShowGradeBadge();
        ShowPendingError();
    }

    private void ShowPendingError()
    {
        if (pendingError == null)
            return;

        string error = pendingError;

        pendingError = null;
        scene!.Create("EditorMessage").Show(DialogKind.Message, "기재 편집", [new(0, "확인", error)]);
    }

    private void EditText(bool description)
    {
        var current = draft!;
        var dialog = scene!.Create(description ? "DescriptionInput" : "NameInput");
        var input = dialog.GameObject.AddComponent<TextInputComponent>();

        input.Bind(dialog);
        input.Completed = (result, text) =>
        {
            if (result != InputResult.Accepted)
            {
                if ((int)result < 0)
                    pendingError = "게임 입력 인코딩으로 변환할 수 없는 문자열입니다.";

                return;
            }

            bool valid = !text.Contains('\0') && (description ? text.Length <= 512 && Tokens(text).SequenceEqual(Tokens(current.OriginalDescription)) : text.Length is> 0 and <= 5);

            if (!valid)
            {
                pendingError = "이름 길이 또는 설명의 서식 토큰을 확인해 주십시오.";
                return;
            }

            if (description)
                current.Description = text;
            else
                current.Name = text;
        };
        dialog.Show(description ? DialogKind.MultilineText : DialogKind.Text, description ? "기재 설명 입력" : "기재 이름 입력", [], caption: "한글 입력은 한/영 키로 전환해 주세요.");
        input.Show(description ? current.Description : current.Name, description ? 513 : 6, description);
    }

    private static IEnumerable<string> Tokens(string text) => Regex.Matches(text, @"%(?:[-+ #0]*\d*(?:\.\d+)?[diuoxXfFeEgGcs]|%)").Select(m => m.Value);

    private void SelectVoice()
    {
        var dialog = scene!.Create("VoiceSelection");

        dialog.Selected = _ => dialog.Close();
        dialog.Closing = (confirmed, id) =>
        {
            if (confirmed)
                draft!.VoiceOverride = checked((ushort)id);
        };
        dialog.Show(
            DialogKind.List,
            "발동 음성 선택",
            Voices.Select(v => new UiRow(v.Id, VoiceLabel(v.Id), v.Id == 0 ? "캐릭터 음성을 재생하지 않습니다." : "발동 캐릭터의 음성으로 재생합니다.")).ToArray());
    }

    // The game stores the badge colour as the grade: gold, green, red.
    private static string GradeLabel(ushort grade) => grade switch
    {
        1 => "고유",
        2 => "범용",
        3 => "제약",
        _ => $"미지정 ({grade})"
    };

    private static string GradeDescription(int grade) => grade switch
    {
        1 => "특정 무장만의 기재입니다. 금색 배지로 표시됩니다.",
        2 => "여러 무장이 가질 수 있는 긍정 기재입니다. 녹색 배지로 표시됩니다.",
        _ => "능력을 제한하는 부정 기재입니다. 적색 배지로 표시됩니다."
    };

    // The game's trait badge: resource 830 + grade - 1 with that grade's text colour.
    private const int GradeAction = 10, BadgeWidth = 130, BadgeHeight = 34;

    private bool gradeBadge;

    private void ShowGradeBadge()
    {
        int grade = draft!.Grade;
        detail.SetRowBadge(GradeAction, 829 + grade, BadgeWidth, BadgeHeight, grade switch { 1 => 0x85, 2 => 0x8F, _ => 0x90 });
    }

    private void SelectGrade()
    {
        var dialog = scene!.Create("TraitGradeSelection");

        dialog.Selected = _ => dialog.Close();
        dialog.Closing = (confirmed, id) =>
        {
            if (confirmed)
                draft!.Grade = checked((ushort)id);
        };
        dialog.Show(DialogKind.List, "기재 등급", Enumerable.Range(1, 3)
            .Select(grade => new UiRow(grade, GradeLabel((ushort)grade), GradeDescription(grade))).ToArray());
    }

    private void SelectEffect(int slot)
    {
        var current = draft!;
        PersonalityEffect working = current.Effects[slot];
        EffectSlot? script = current.ScriptEffects[slot];
#if S8_EXPERIMENTAL
        var scripts = ScriptedTraits.Effects.ToArray();
#else
        // Without scripted effects the list only offers native effects (ids below 1000).
        var scripts = Array.Empty<ScriptEffectDefinition>();
#endif
        var dialog = scene!.Create("EffectSelection");
        // 값 창의 결정이 곧 효과 선택의 결정이다. 값 창이 닫히는 도중에는 목록을 닫을 수 없어서, 목록이 다시 앞에 설 때 닫는다.
        bool decided = false;
        dialog.Resumed = () =>
        {
            if (decided)
                dialog.Close();
        };

        dialog.Selected = id =>
        {
            if (id >= 1000)
            {
                var chosen = scripts[id - 1000];
                var held = script?.Id == chosen.Id ? script.Value : new EffectSlot(chosen.Id, 0);
                var valueForm = scene.Create("ScriptEffectValue");
                var valuePad = valueForm.GameObject.AddComponent<NumberInputComponent>();

                valuePad.Bind(valueForm);
                UiRow ValueRow() => new(0, "값", $"{held.Value}  ({EffectCatalog.Render(held)})");
                UiRow ParameterRow() => new(1, "P", held.Parameter?.ToString() ?? "미지정");
                // P 는 설명에 {param} 을 적은 효과만 쓴다. 등록 정보에는 P 를 쓰는지가 없어서 설명으로 가린다.
                bool usesParameter = chosen.Description.Contains("{param}");
                if (!usesParameter)
                    held = held with { Parameter = null };
                void Refresh()
                {
                    valueForm.SetRow(ValueRow());
                    if (usesParameter)
                        valueForm.SetRow(ParameterRow());
                }

                valueForm.Clicked = field =>
                {
                    if (field == 2)
                    {
                        held = held with { Parameter = null };
                        Refresh();
                        return;
                    }
                    valuePad.Completed = (confirmed, value) =>
                    {
                        if (!confirmed)
                            return;
                        held = field == 0 ? held with { Value = value } : held with { Parameter = value };
                        Refresh();
                    };
                    valuePad.Show(field == 0 ? held.Value : held.Parameter ?? 0);
                };
                valueForm.Closing = (confirmed, _) =>
                {
                    if (!confirmed)
                        return;
                    script = held;
                    working = default;
                    decided = true;
                };
                valueForm.Show(DialogKind.CompactForm, chosen.Name, usesParameter
                    ? [ValueRow(), ParameterRow(), new(2, "P 초기화", "미지정으로 되돌립니다.")]
                    : [ValueRow()]);
                return;
            }

            if (id == 0)
            {
                script = null;
                working = default;
                return;
            }

            var before = working;
            EffectSlot? beforeScript = script;

            script = null;

            // 다른 효과로 바꾸면 값·P 는 0 부터 시작한다. 앞 효과의 값이 새 효과에 맞을 까닭이 없다.
            working = working.Id == id ? working : new PersonalityEffect(checked((ushort)id), 0, 0);
            var parameters = scene.Create("EffectParameters");
            var keypad = parameters.GameObject.AddComponent<NumberInputComponent>();
            definitions.TryGetValue(working.Id, out var definition);

            keypad.Bind(parameters);
            static string Named(Dictionary<int, string>? names, ushort number) =>
                names?.GetValueOrDefault(number) is { } name ? $"{number} ({name})" : number.ToString();
            UiRow[] Rows() => [new(0, "값", Named(definition?.Values, working.Value)),
                new(1, "P", Named(definition?.Parameters, working.Parameter))];
            parameters.Clicked = field =>
            {
                keypad.Completed = (confirmed, value) =>
                {
                    if (!confirmed)
                        return;

                    working = field == 0 ? working with
                    {
                        Value = checked((ushort)value)
                    }

                    : working with
                    {
                        Parameter = checked((ushort)value)
                    };
                    parameters.SetRow(Rows()[field]);
                };
                keypad.Show(field == 0 ? working.Value : working.Parameter);
            };
            parameters.Closing = (confirmed, _) =>
            {
                if (!confirmed)
                {
                    working = before;
                    script = beforeScript;
                    return;
                }
                decided = true;
            };
            parameters.Show(DialogKind.CompactForm, "효과 매개변수", Rows());
        };
        dialog.Closing = (confirmed, _) =>
        {
            if (confirmed)
            {
                current.Effects[slot] = working;
                current.ScriptEffects[slot] = script;
            }
        };
        var rows = new List<UiRow>
        {
            new(0, "(없음)", "이 효과 슬롯을 비웁니다.")
        };

        rows.AddRange(definitions.OrderBy(p => p.Key).Select(p => new UiRow(p.Key, p.Key.ToString(), p.Value.Template)));
        rows.AddRange(scripts.Select((effect, index) => new UiRow(1000 + index, effect.Name, effect.Description)));
        dialog.Show(DialogKind.List, "효과 선택", rows);
    }

    private string Describe(PersonalityEffect effect)
    {
        if (effect.Id == 0)
            return "(없음)";

        if (!definitions.TryGetValue(effect.Id, out var definition))
            return $"효과 {effect.Id} / 값 {effect.Value} / P {effect.Parameter}";

        string value = definition.Values.GetValueOrDefault(effect.Value, effect.Value.ToString());
        string parameter = definition.Parameters.GetValueOrDefault(effect.Parameter, effect.Parameter.ToString());

        return definition.Template.Replace("{value}", value).Replace("{param}", parameter) + $"  [값 {effect.Value} / P {effect.Parameter}]";
    }

    private static string VoiceLabel(ushort id) => $"{id} — {Voices.FirstOrDefault(v => v.Id == id).Label ?? "미등록"}";

    public void Dispose()
    {
        scene?.Dispose();
        scene = null;

        personalities.Clear();
        accepted.Clear();
        deleted.Clear();
        catalog = null;
        detailLabels.Clear();
        draft = null;
    }

    private sealed class Definition(string template)
    {
        public string Template { get; } = template;

        public Dictionary<int, string> Values { get; } = [];

        public Dictionary<int, string> Parameters { get; } = [];
    }

    private sealed class Draft(PersonalityComponent source, string name, string description)
    {
        public PersonalityComponent Source { get; } = source;

        public string OriginalDescription { get; } = description;

        public string Name = name, Description = description;
        public PersonalityEffect[] Effects = source.Effects.ToArray();
        public ushort? VoiceOverride;
        public ushort Voice => VoiceOverride ?? Source.Voice;
        public ushort Grade;
        public EffectSlot?[] ScriptEffects = new EffectSlot?[6];
    }

    // Mod configuration is not presented as an engine API. The existing catalog
    // service observes this file and applies name/description overrides to game getters.

    private sealed class Store
    {
        private readonly string path;
        private string? baseline;
        private JsonObject root;

        public Store(ModContext context)
        {
            path = TraitConfiguration.ConfigPath(context.ModDirectory);
            baseline = File.Exists(path) ? File.ReadAllText(path) : null;
            string defaults = TraitEditorModule.DefaultTraitsPath(context);
            string initial = baseline ?? (File.Exists(defaults) ? File.ReadAllText(defaults) : "{\"traits\":[]}");

            root = JsonNode.Parse(initial)!.AsObject();

            if (root["traits"] is not JsonArray || (root["customNames"] != null && root["customNames"] is not JsonObject))
                throw new InvalidDataException("The trait configuration schema is not supported.");
        }

        // Older saves appended rendered effect lines to "desc" and kept them in "scriptDesc";
        // the editor strips them, and saving drops them.
        public string BaseDescription(ushort id, string shown) =>
            root["customNames"]?[(id - 1).ToString()]?["scriptDesc"]?.GetValue<string>() is { } suffix
                && shown.EndsWith("\n" + suffix, StringComparison.Ordinal)
                ? shown[..^(suffix.Length + 1)]
                : shown;

        public string? Save(Draft draft)
        {
            if ((File.Exists(path) ? File.ReadAllText(path) : null) != baseline)
                return "기재 파일이 외부에서 변경되었습니다. 편집기를 다시 열어 주십시오.";

            var next = root.DeepClone().AsObject();
            var traits = next["traits"]!.AsArray();
            var row = traits.FirstOrDefault(n => n?["id"]?.GetValue<int>() == draft.Source.Id);

            if (row == null)
            {
                row = new JsonObject { ["index"] = draft.Source.Id - 1, ["id"] = (int)draft.Source.Id };
                traits.Add(row);
            }

            row["effects"] = new JsonArray(draft.Effects.Select(e => (JsonNode)new JsonObject { ["type"] = e.Id, ["value"] = e.Value, ["param"] = e.Parameter }).ToArray());
            var metadata = next["customNames"] as JsonObject ?? new JsonObject();

            if (next["customNames"] == null)
                next["customNames"] = metadata;

            var entry = metadata[(draft.Source.Id - 1).ToString()] as JsonObject ?? new JsonObject();

            if (metadata[(draft.Source.Id - 1).ToString()] == null)
                metadata[(draft.Source.Id - 1).ToString()] = entry;

            entry["name"] = draft.Name;
            entry["desc"] = draft.Description;
            entry.Remove("scriptDesc");
            entry["grade"] = draft.Grade;
            if (draft.VoiceOverride is ushort voice)
                entry["voice"] = voice;
            string content = next.ToJsonString(new JsonSerializerOptions { WriteIndented = true });

            Write(path, content);
            baseline = content;
            root = next;
            return null;
        }

        private static void Write(string target, string content)
        {
            string temporary = target + "." + Guid.NewGuid().ToString("N") + ".tmp";

            File.WriteAllText(temporary, content);
            File.Move(temporary, target, true);
        }

        public bool IsEmpty => root["traits"] is JsonArray { Count: 0 };

        public bool Changes(ushort id) =>
            root["traits"]!.AsArray().Any(n => n?["id"]?.GetValue<int>() == id) ||
            root["customNames"]?[(id - 1).ToString()] != null;

        // Removes the traits from the file (effects, names, voices): a custom ID becomes an
        // empty slot again and a game trait returns to the game's own values.
        public string? Delete(IReadOnlyCollection<ushort> ids)
        {
            if ((File.Exists(path) ? File.ReadAllText(path) : null) != baseline)
                return "기재 파일이 외부에서 변경되었습니다. 편집기를 다시 열어 주십시오.";

            var next = root.DeepClone().AsObject();
            var traits = next["traits"]!.AsArray();
            foreach (var row in traits.Where(n => n?["id"]?.GetValue<int>() is int id && ids.Contains((ushort)id)).ToArray())
                traits.Remove(row);
            if (next["customNames"] is JsonObject names)
                foreach (ushort id in ids)
                    names.Remove((id - 1).ToString());

            string content = next.ToJsonString(new JsonSerializerOptions { WriteIndented = true });
            Write(path, content);
            baseline = content;
            root = next;
            return null;
        }

        public ushort ReadGrade(ushort id, ushort fallback) =>
            root["customNames"]?[(id - 1).ToString()]?["grade"]?.GetValue<ushort>() ?? fallback;

        public ushort? ReadVoice(ushort id) =>
            root["customNames"]?[(id - 1).ToString()]?["voice"]?.GetValue<ushort>();
    }
}
