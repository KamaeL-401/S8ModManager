using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private sealed record FameStory(string Id, int Reward);

    private FameStory? ChronicleReward(int group, int stage) =>
        balance.ChronicleFameByGroup.TryGetValue(group, out var reward) && reward.Endings.ContainsKey(stage)
            ? new FameStory($"chronicle.{group}", reward.Points) : null;

    private void HandleChronicleFame(ScriptEvent kind, int group, int stage)
    {
        if (ChronicleReward(group, stage) is not { } story)
            return;
        if (kind == ScriptEvent.ChronicleEventCompleted)
        {
            if (AwardStoryFame(story))
                ProbeSchemeBattle($"연의전 명성 지급 {group}/{stage} +{story.Reward}");
            return;
        }

        if (World.Protagonist?.GetComponent<OfficerComponent>() is { } protagonist &&
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(protagonist.Id)
                ?.CompletedStories?.Contains(story.Id, StringComparer.Ordinal) != true)
            EventEffects.SetChronicleResultFame(story.Reward);
    }

    private void ReconcileChronicleFameOnMonthChange(MonthChangedInfo _)
    {
        try { ReconcileChronicleFame(); }
        finally { monthlyTitles = default; }
    }

    private void ReconcileChronicleFame()
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } protagonist)
            return;

        EventEffects.ChronicleCompletion[] completions;
        try
        {
            completions = EventEffects.ReadChronicleCompletions(World);
        }
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi)
        {
            // An older manager does not expose completion history.
            return;
        }

        if (completions.Length == 0)
            return;

        var save = World.SaveData;
        var titles = ReadMonthlyTitles() ?? [];

        // Native history belongs to the playthrough, even after a protagonist change.
        // Never re-credit a past protagonist's recorded reward to their successor.
        var credited = titles.Values.SelectMany(t => t.CompletedStories ?? []).ToHashSet(StringComparer.Ordinal);
        List<string> missing = [];
        int points = 0;

        foreach (var (group, stage) in completions)
        {
            if (ChronicleReward(group, stage) is not { } story || !credited.Add(story.Id))
                continue;
            missing.Add(story.Id);
            points = checked(points + story.Reward);
        }

        if (missing.Count == 0)
            return;

        // Commit the entire catch-up in one world save update, including the receipt IDs.
        var current = titles.GetValueOrDefault(protagonist.Id) ?? new OfficerTitle(balance.StartingPoints, null);
        titles[protagonist.Id] = current with
        {
            Points = checked(current.Points + points),
            CompletedStories = [.. current.CompletedStories ?? [], .. missing]
        };

        save.Set(SaveKey, titles);
        ProbeSchemeBattle($"연의전 명성 보정 장수 {protagonist.Id} +{points} ({string.Join(", ", missing)})");
    }

    private bool AwardStoryFame(FameStory story, byte choice = 0)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } protagonist)
            return false;

        var save = World.SaveData;
        var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
        var current = titles.GetValueOrDefault(protagonist.Id) ?? new OfficerTitle(balance.StartingPoints, null);
        if (current.CompletedStories?.Contains(story.Id, StringComparer.Ordinal) == true)
            return false;

        titles[protagonist.Id] = current with
        {
            Points = checked(current.Points + story.Reward),
            CompletedStories = [.. current.CompletedStories ?? [], story.Id],
            StoryChoices = choice is 1 or 2
                ? new Dictionary<string, byte>(current.StoryChoices ?? []) { [story.Id] = choice }
                : current.StoryChoices
        };

        save.Set(SaveKey, titles);
        return true;
    }
}
