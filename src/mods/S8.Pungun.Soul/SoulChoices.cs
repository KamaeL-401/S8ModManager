namespace S8.Soul;

internal sealed partial class SoulSession
{
    // 진행 자료의 일부만 읽는다. 기존 저장에서 주인공을 알 수 없는 선택은 소급하지 않는다.
    private sealed record SpouseChoice(int Stage, int Choice, string? End, ushort ChoiceHero, ushort EndHero);
    private sealed record TitleChoices(string[]? CompletedStories, Dictionary<string, byte>? StoryChoices);
    private static readonly ushort[] SpouseIds =
        [4034, 4035, 4036, 4037, 4038, 4039, 4040, 4052, 4053, 4054, 4055, 4056, 4057, 4058, 4059];

    private static bool ChoiceKey(string[] parts) => parts switch
    {
        ["Spouse", var number, "A" or "B" or "Married" or "Friend"] =>
            ushort.TryParse(number, out var id) && number == id.ToString() && SpouseIds.Contains(id),
        ["User", var guid, "0" or "1" or "2" or "3", "A" or "B"] =>
            Guid.TryParseExact(guid, "N", out var parsed) && guid == parsed.ToString("N"),
        _ => false
    };

    // 장면 종료 알림은 결과 확정이 아니다. 풍운이 결과와 함께 저장한 선택만 읽는다.
    public void ReconcileChoices()
    {
        if (state is null || storage is null) return;

        Dictionary<ushort, History> changes = [];
        Dictionary<ushort, Profile> profiles = [];
        List<Experience> memories = [];

        void Accept(ushort hero, string prefix, string result, string other, ushort partner = 0)
        {
            if (hero is 0 or ushort.MaxValue) return;

            var key = prefix + result;
            if (!ChoiceKey(key.Split('.'))) return;

            var h = changes.GetValueOrDefault(hero) ?? GetHistory(hero) ?? new History();
            if (h.Events is { } seen && (seen.ContainsKey(key) || seen.ContainsKey(prefix + other)))
                return;

            var events = h.Events is null ? new Dictionary<string, uint>() : new(h.Events);
            events[key] = 1;
            changes[hero] = h with { Events = events };
            Remember(hero, key, changes, memories, MemoryKind.Choice, partner, result);
            Score(profiles, hero, key);
        }

        foreach (var id in SpouseIds)
        {
            var progress = storage.Get<SpouseChoice>($"spouse-chronicle-{id}");
            if (progress is not { Stage: >= 2 and <= 4 }) continue;

            var prefix = $"Spouse.{id}.";
            if (progress.Choice is 1 or 2)
                Accept(progress.ChoiceHero, prefix, progress.Choice == 1 ? "A" : "B",
                    progress.Choice == 1 ? "B" : "A", id);
            if (progress.Stage == 4 && progress.End is "married" or "friend")
                Accept(progress.EndHero, prefix, progress.End == "married" ? "Married" : "Friend",
                       progress.End == "married" ? "Friend" : "Married", id);
        }

        var titles = storage.Get<Dictionary<ushort, TitleChoices>>("s8.titles.officers.v1");
        if (titles != null)
            foreach (var (hero, title) in titles)
            {
                if (title is not { CompletedStories: { } completed, StoryChoices: { } choices }) continue;
                foreach (var (story, branch) in choices)
                {
                    if (branch is not (1 or 2) || !story.StartsWith("user.", StringComparison.Ordinal) ||
                        !completed.Contains(story, StringComparer.Ordinal)) continue;
                    Accept(hero, "User." + story[5..] + ".", branch == 1 ? "A" : "B", branch == 1 ? "B" : "A");
                }
            }

        Commit(profiles, changes, state.DreamHero, memories);
    }
}
