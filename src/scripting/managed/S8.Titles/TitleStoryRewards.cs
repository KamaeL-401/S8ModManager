using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private sealed record FameStory(string Id, int Reward);

    private static readonly FameStory MissingMerchant = new("tavern.missing-merchant", 8);

    private bool AwardStoryFame(FameStory story)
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
            CompletedStories = [.. current.CompletedStories ?? [], story.Id]
        };
        save.Set(SaveKey, titles);
        return true;
    }
}
