using S8.Scripting;

namespace S8.AiMod;

// The "인공지능" tab on the title screen's options and the strategic AI settings
// behind it. The native side only switches policy items and tuning values; which
// ones are on at each level is decided here.
public sealed class AiMod : ScriptMod
{
    protected override void OnLoad() => Refresh();

    protected override void OnEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.Configure)
            Refresh();
    }

    // Again on every Configure: the game may not have filled its settings on load.
    private void Refresh()
    {
        HidAi.ApplySaved(Context.GameDirectory);
        AiProfile.Apply(Context.GameDirectory);
        HistoricalRegions.Apply(Context);
        HistoricalEvents.Apply(Context);
        SetOptionsTab("인공지능",
            [.. AiProfile.Rows(Context.GameDirectory), HidAi.RowOf(Context.GameDirectory)], Changed);
    }

    // A toggle applies at once.
    // A tab can only be registered again on a load event, so a refused item shows as
    // unusable the next time the rows are rebuilt.
    private void Changed(int action, int choice)
    {
        if (action == HidAi.Row)
            HidAi.Set(Context.GameDirectory, choice == 1);
        else
            AiProfile.Set(Context.GameDirectory, action, choice);
    }
}
