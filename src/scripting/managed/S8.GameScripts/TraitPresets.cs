using System.Text.Json;
using System.Text.Json.Nodes;
using S8.Scripting;

namespace S8.GameScripts;

public sealed partial class TraitEditorModule
{
    private void ShowPresets()
    {
        string directory = Path.Combine(context.GameDirectory, "z_preset_traits");
        var paths = Directory.Exists(directory)
            ? Directory.GetFiles(directory, "*.json")
            .OrderBy(Path.GetFileName, StringComparer.CurrentCultureIgnoreCase).ToArray()
            : [];
        if (paths.Length == 0)
        {
            pendingError = "통합치트에서 기재 프리셋을 저장한 뒤 다시 열어 주세요.";
            ShowPendingError();
            return;
        }

        var list = scene!.Create("TraitPresets");
        bool applied = false;

        list.Selected = index =>
        {
            try
            {
                var preset = store.LoadPreset(paths[index]);
                PreviewPreset(Path.GetFileNameWithoutExtension(paths[index]), preset, () => applied = true);
            }
            catch (Exception error) when (error is IOException or UnauthorizedAccessException or JsonException
                or InvalidDataException)
            {
                pendingError = "프리셋을 열 수 없습니다. " + error.Message;
                ShowPendingError();
            }
        };

        list.Resumed = () => { if (applied) list.Close(false); };
        list.Show(DialogKind.List, "프리셋 불러오기", paths.Select((path, i) =>
            new UiRow(i, Path.GetFileNameWithoutExtension(path), "편집값을 미리 봅니다. 뒤로 가면 변경을 버립니다."))
            .ToArray(), false);
    }

    private void PreviewPreset(string name, Preset preset, Action finish)
    {
        var list = scene!.Create("TraitPresetPreview");
        UiRow Row(int id)
        {
            var item = preset.Items[id - 1];
            return new(id, $"{id}  {(item.Name.Length == 0 ? "빈 칸" : item.Name)}", item.Description);
        }

        bool applied = false;
        int changed = 0;

        list.Selected = id =>
        {
            if (id == 0)
            {
                var confirm = scene.Create("TraitPresetConfirm");
                confirm.Closing = (ok, choice) =>
                {
                    if (!ok || choice != 1) return;

                    Shared.Log.Write($"프리셋 적용 시작 수정={preset.Edited.Count}");
                    try
                    {
                        pendingError = store.ApplyPreset(preset);
                    }
                    catch (Exception error) when (error is IOException or UnauthorizedAccessException)
                    {
                        pendingError = "저장하지 못했습니다. " + error.Message;
                    }

                    Shared.Log.Write(pendingError == null ? "프리셋 적용 완료" : $"프리셋 적용 중단 {pendingError}");
                    if (pendingError != null) return;

                    applied = true;
                    finish();
                    accepted.Clear();
                    deleted.Clear();
#if S8_EXPERIMENTAL
                    ScriptedTraits.Reload();
#endif
                    pendingError = "저장했습니다. 통합치트에서 기재를 다시 불러오세요.";
                };

                confirm.Show(DialogKind.List, "공통 기재 202개를 바꿀까요?",
                    [new(0, "취소", "편집 화면으로 돌아갑니다."),
                     new(1, "전체 저장", "현재 파일을 백업하고 공통 기재를 교체합니다. 확장 기재는 유지됩니다.")]);
                return;
            }

            var item = preset.Items[id - 1];
            draft = new Draft(item.Id, item.Name, item.Description, item.Effects.ToArray(), item.Voice)
            {
                Grade = item.Grade, VoiceOverride = item.VoiceOverride, ScriptEffects = item.ScriptEffects.ToArray()
            };

            ShowDetail(store, edited =>
            {
                preset.Items[id - 1] = edited;
                preset.Edited.Add(edited.Id);
                changed = id;
            });
        };

        list.Resumed = () =>
        {
            if (applied)
            {
                list.Close(false);
                return;
            }

            if (changed != 0)
            {
                list.SetRow(Row(changed));
                changed = 0;
            }

            ShowPendingError();
        };

        list.Show(DialogKind.List, $"프리셋 · {name}",
            [new(0, "전체 저장", "아래 기재를 선택해 수정하세요. 뒤로 가면 모두 취소합니다."),
             .. Enumerable.Range(1, preset.Items.Length).Select(Row)], false);
    }

    private sealed record Preset(Draft[] Items, JsonObject Data)
    {
        public HashSet<ushort> Edited { get; } = [];
    }

    private sealed partial class Store
    {
        public Preset LoadPreset(string file)
        {
            const string invalid = "공통 기재 202개가 들어 있는 통합치트 프리셋을 선택하세요.";
            if (JsonNode.Parse(File.ReadAllText(file)) is not JsonObject source ||
                source["hidTraitPreset"]?.Deserialize<int>() != 1 ||
                source["traits"] is not JsonArray rows || rows.Count != shared.Limit ||
                source["customNames"] is not JsonObject names || names.Count != shared.Limit)
                throw new InvalidDataException(invalid);

            var next = root.DeepClone().AsObject();
            var metadata = next["customNames"] as JsonObject ?? new JsonObject();
            if (next["customNames"] == null) next["customNames"] = metadata;
            var items = new Draft[shared.Limit];
            var ordered = new JsonArray();
            for (int i = 0; i < items.Length; i++) ordered.Add(null);

            foreach (var row in rows)
            {
                if (row is not JsonObject entry || entry["index"]?.Deserialize<int>() is not int i ||
                    (uint)i >= items.Length || ordered[i] != null || entry["id"]?.Deserialize<int>() != i + 1 ||
                    entry["effects"] is not JsonArray { Count: 6 } effects ||
                    names[i.ToString()] is not JsonObject info || info["grade"]?.Deserialize<int>() is not int grade ||
                    grade is not (-1 or 1 or 2 or 3) || info["restoreOfficial"]?.Deserialize<int>() is not (0 or 1) ||
                    info["removed"]?.Deserialize<int>() is not (0 or 1))
                    throw new InvalidDataException(invalid);

                ushort id = (ushort)(i + 1);
                string key = i.ToString();
                string title = info["name"]?.Deserialize<string>() ?? "";
                string text = info["desc"]?.Deserialize<string>() ?? "";
                if (title.Contains('\0') || text.Contains('\0')) throw new InvalidDataException(invalid);

                bool removed = info["removed"]!.GetValue<int>() == 1;
                bool official = info["restoreOfficial"]!.GetValue<int>() == 1;
                var slots = new PersonalityEffect[6];
                var scripts = new EffectSlot?[6];

                for (int j = 0; j < slots.Length; j++)
                {
                    if (effects[j] is not JsonObject effect ||
                        effect["type"]?.Deserialize<ushort>() is not ushort type ||
                        effect["value"]?.Deserialize<ushort>() is not ushort value ||
                        effect["param"]?.Deserialize<ushort>() is not ushort param)
                        throw new InvalidDataException(invalid);

                    if (removed)
                    {
                        effect["type"] = 0;
                        effect["value"] = 0;
                        effect["param"] = 0;
                        continue;
                    }

                    slots[j] = new(type, value, param);
                    if (shared.Id(type) is string script) scripts[j] = new(script, value, param);
                }

                ordered[i] = entry.DeepClone();
                // 프리셋에 없는 복제 원본, 배경, 음성 정보는 기존 파일에서 유지한다.
                if (removed || grade == -1 && title.Length == 0 && slots.All(s => s.Id == 0))
                {
                    metadata.Remove(key);
                    title = text = "";
                }
                else
                {
                    if (metadata[key] is not JsonObject meta) metadata[key] = meta = new JsonObject();
                    meta.Remove("scriptDesc");
                    if (official)
                    {
                        meta["restoreOfficial"] = 1;
                        meta.Remove("name");
                        meta.Remove("desc");
                    }
                    else
                    {
                        meta.Remove("restoreOfficial");
                        meta["name"] = title;
                        meta["desc"] = text;
                    }

                    if (grade > 0) meta["grade"] = (ushort)grade;
                    else meta.Remove("grade");
                }

                items[i] = new Draft(id, title, text, slots, 0)
                {
                    Grade = (ushort)(grade > 0 ? grade : 2), VoiceOverride = ReadVoice(id), ScriptEffects = scripts
                };
            }

            next["traits"] = ordered;
            return new(items, next);
        }

        public string? ApplyPreset(Preset preset)
        {
            if (baseline == null || !File.Exists(path) || File.ReadAllText(path) != baseline)
                return "기재 파일이 없거나 외부에서 바뀌었습니다. 편집기를 다시 열어 주세요.";

            foreach (ushort id in preset.Edited) Put(preset.Data, preset.Items[id - 1]);
            string content = TraitConfiguration.WriteShared(preset.Data);
            File.Copy(path, path + $".{DateTime.Now:yyyyMMdd-HHmmss-fff}.bak");
            Write(path, content);
            baseline = content;
            root = preset.Data;

            return null;
        }
    }
}
