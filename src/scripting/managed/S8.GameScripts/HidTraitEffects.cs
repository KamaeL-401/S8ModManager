using System.Text.Json.Nodes;
using S8.Scripting;

namespace S8.GameScripts;

internal static class HidTraitEffects
{
    private const string Prefix = "s8.lua-effect.";

    internal static bool Merge(JsonArray rows, JsonObject local, Dictionary<ushort, EffectSlot?[]> bindings,
        JsonArray overflow, bool convertToScript)
    {
        bool changed = false;
        var localRows = local["traits"]!.AsArray();
        var existing = localRows.Select(node => node!.AsObject())
            .GroupBy(node => node["id"]!.GetValue<ushort>()).ToDictionary(group => group.Key, group => group.Last());
        foreach (var row in rows.Select(node => node!.AsObject()).GroupBy(node => node["id"]!.GetValue<ushort>()).Select(group => group.Last()))
        {
            ushort id = row["id"]!.GetValue<ushort>();
            var effects = row["effects"]!.AsArray();
            if (effects.Count != 6 || row["index"]!.GetValue<int>() != id - 1)
                throw new InvalidDataException("가져올 기재의 번호 또는 효과 칸이 잘못되었습니다.");
            if (id is < 1 or > 254)
            {
                overflow.Add(row.DeepClone());
                continue;
            }
            var input = effects.Select(node => (Type: node!["type"]!.GetValue<ushort>(),
                Value: node["value"]!.GetValue<ushort>(), Param: node["param"]!.GetValue<ushort>())).ToArray();
            var slots = bindings.GetValueOrDefault(id) ?? new EffectSlot?[6];
            if (!existing.TryGetValue(id, out var destination))
            {
                destination = new JsonObject { ["index"] = id - 1, ["id"] = id, ["effects"] = new JsonArray(
                    Enumerable.Range(0, 6).Select(_ => (JsonNode?)new JsonObject { ["type"] = 0, ["value"] = 0, ["param"] = 0 }).ToArray()) };
                localRows.Add((JsonNode)destination);
            }
            var native = destination["effects"]!.AsArray();
            var existingScripts = slots.ToArray();
            var consumed = new bool[6];
            var pending = new List<(int Order, int[] Sources, EffectSlot? Script, string? Previous)>();

            void Bind(string name, int value, int? parameter, int[] sources, string? previous = null)
            {
                pending.Add((sources.Min(), sources,
                    new EffectSlot(Prefix + name, value, parameter), previous == null ? null : Prefix + previous));
                foreach (int index in sources)
                    consumed[index] = true;
            }

            int Find(int type, int? value = null) => Array.FindIndex(input, effect =>
                effect.Type == type && (value == null || effect.Value == value));

            int support = Find(249), rally = Find(250, 27), heal = Find(250, 29);
            if (convertToScript && support >= 0 && rally >= 0 && heal >= 0)
                Bind("support-unit", input[rally].Param, input[heal].Param, [support, rally, heal]);
            int sabotage = Find(66), incite = Find(67);
            if (convertToScript && sabotage >= 0 && incite >= 0 && input[sabotage].Value == input[incite].Value)
                Bind("saboteur", input[sabotage].Value, null, [sabotage, incite]);
            int defenseA = Find(198), defenseB = Find(200);
            if (convertToScript && defenseA >= 0 && defenseB >= 0 && input[defenseA].Value == input[defenseB].Value)
                Bind("defense-down", input[defenseA].Value, null, [defenseA, defenseB]);
            int siege = Find(267), siegePower = Find(269);
            if (convertToScript && siege >= 0 && siegePower >= 0 && input[siege].Value is 36 or 38)
            {
                int tactic = input[siege].Value;
                Bind("siege-tactic-extra-use", tactic, null, [siege]);
                Bind(tactic == 36 ? "ram-assault" : "catapult-assault", input[siegePower].Value, null, [siegePower]);
                if (tactic == 38)
                    Bind("catapult-range", 4, null, [siegePower]);
            }

            for (int i = 0; i < input.Length; ++i)
            {
                if (consumed[i])
                    continue;
                var (type, value, parameter) = input[i];
                string? field = value switch { 1 => "commerce", 2 => "development", 3 => "public_order", 4 => "defense", _ => null };
                (string? Name, int Amount, int? Param, string? Previous) converted = type switch
                {
                    54 or 55 when field != null => ($"season-{field}-{(type == 54 ? "up" : "down")}", parameter, (int?)null, (string?)null),
                    56 => ("gold-income-down", value, null, null),
                    57 => ("gold-income-up", value, null, null),
                    59 => ("gold-upkeep-up", value, null, null),
                    60 => ("gold-upkeep-down", value, null, null),
                    61 => ("grain-income-down", value, null, null),
                    62 => ("grain-income-up", value, null, null),
                    63 => ("grain-upkeep-up", value, null, null),
                    64 => ("grain-upkeep-down", value, null, null),
                    65 => ("troop-income-down", value, null, null),
                    94 => ("harvest-prayer", value, null, null),
                    161 when (id, value) is (123, 29) or (124, 27) => ("block-tactic", value, null, null),
                    195 => ("initiative-up", value, null, null),
                    196 => ("initiative-down", value, null, null),
                    203 when value == 4 => ("seasick", parameter, null, null),
                    204 when value == parameter => ("fall-from-horse", value, null, null),
                    205 => ("defense-up", value, null, null),
                    206 => ("defending-attack-up", value, null, null),
                    207 => ("high-morale-attack", value, parameter, null),
                    209 when value is 3 or 5 => (value == 3 ? "weak-to-archers" : "weak-to-strategy", parameter, null, null),
                    211 => ("weak-to-fire", value, null, null),
                    213 when parameter == 70 => ("brutal", value, null, null),
                    214 => ("confidence", value, null, null),
                    215 => ("rally", value, null, null),
                    216 => ("prey-on-weak", value, parameter, null),
                    217 => ("outnumber-attack", value, null, null),
                    218 => ("last-stand-defense", parameter, value, null),
                    232 => ("nearby-enemy-attack", value, parameter, "nearby-enemy-stats"),
                    233 => ("nearby-enemy-defense", value, parameter, "nearby-enemy-stats"),
                    234 => ("nearby-allied-attack", value, parameter, "nearby-allied-stats"),
                    235 => ("nearby-allied-defense", value, parameter, "nearby-allied-stats"),
                    236 => ("natural-recovery", value, parameter, null),
                    237 => ("wind-stage-attack", parameter, value, "wind-attack"),
                    242 => ("rain-stage-defense", parameter, value, "rain-defense"),
                    245 => ("terrain-attack", parameter, value == 17 ? 12 : value, "rough-terrain-attack"),
                    250 => ("starting-tactic-uses", parameter, value, "disable-tactic"),
                    251 => ("archer-range-up", value, null, null),
                    252 => ("unrivaled-infantry", 1, null, null),
                    253 => ("fire-cavalry", 1, null, null),
                    254 => ("morale-band", 1, null, null),
                    255 => ("martial-god", 1, null, null),
                    256 => ("repeat-attack", 1, null, null),
                    257 => ("ambush-assault", 1, null, null),
                    258 => ("taunt-area", 1, null, null),
                    259 => ("land-admiral", 1, null, null),
                    260 => ("land-marine", 1, null, null),
                    261 => ("burn-damage-up", value, null, null),
                    262 when value == 100 => ("burn-immunity", 1, null, null),
                    263 => ("grand-strategist", 1, null, null),
                    264 when value is 21 or 22 or 23 => ("selected-tactic-environment", value,
                        value switch { 21 => 25, 22 => 9, _ => 27 }, "terrain-tactic-twice"),
                    265 => ("healing-art", 1, null, null),
                    266 => ("commander-in-chief", 1, null, null),
                    270 => ("composure", 1, null, null),
                    271 => ("absolute-composure", 0, null, null),
                    272 => ("rough-terrain-movement", 1, null, null),
                    273 => ("trap-specialist", value, null, null),
                    274 => ("ambush-detection-bypass", 1, null, null),
                    _ => ((string?)null, 0, null, null)
                };
                if (convertToScript && converted.Name != null)
                    Bind(converted.Name, converted.Amount, converted.Param, [i], converted.Previous);
                else if (type != 0)
                    pending.Add((i, [i], null, null));
            }

            foreach (var effect in pending.OrderBy(effect => effect.Order))
            {
                var matches = effect.Script == null ? [] : Enumerable.Range(0, 6).Where(i =>
                    effect.Sources.Any(source => JsonNode.DeepEquals(native[i], effects[source]))).ToArray();
                bool duplicate = effect.Script is { } script
                    ? slots.Contains(script)
                    : native.Any(entry => JsonNode.DeepEquals(entry, effects[effect.Order]));
                bool conflicts = effect.Script is { } candidate && existingScripts.Any(slot => slot is { } held &&
                    ((held.Id == candidate.Id && (held.Parameter == candidate.Parameter || held.Parameter == null)) ||
                     held.Id == effect.Previous ||
                     (candidate.Id == Prefix + "starting-tactic-uses" &&
                      held.Id == Prefix + "terrain-tactic-twice" && held.Value == candidate.Parameter)));
                int at = conflicts ? -1 : matches.FirstOrDefault(i => slots[i] == null, -1);
                if (at < 0 && !conflicts)
                    at = Enumerable.Range(0, 6).FirstOrDefault(i =>
                        slots[i] == null && native[i]!["type"]!.GetValue<int>() == 0, -1);
                if (!duplicate && at < 0)
                {
                    var skipped = new JsonObject
                    {
                        ["id"] = id,
                        ["reason"] = conflicts ? "existing-script" : "no-slot",
                        ["effects"] = new JsonArray(effect.Sources.Select(i => effects[i]!.DeepClone()).ToArray()),
                    };
                    if (effect.Script is { } missed)
                        skipped["script"] = new JsonObject { ["id"] = missed.Id, ["value"] = missed.Value, ["param"] = missed.Parameter };
                    overflow.Add((JsonNode)skipped);
                    continue;
                }
                foreach (int match in matches)
                    native[match] = new JsonObject { ["type"] = 0, ["value"] = 0, ["param"] = 0 };
                if (duplicate)
                    continue;
                if (effect.Script is { } converted)
                {
                    slots[at] = converted;
                    bindings[id] = slots;
                    changed = true;
                }
                else
                    native[at] = effects[effect.Order]!.DeepClone();
            }
        }
        return changed;
    }
}
