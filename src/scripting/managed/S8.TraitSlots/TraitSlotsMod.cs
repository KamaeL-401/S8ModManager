using S8.Scripting;

namespace S8.TraitSlots;

// Data by SAM8RPKER (CT 99000). Officers get a third trait slot (officer+0x98, backed up at editor+0x238). The game
// already stores it; this mod applies the CT 99000 patch set (TraitViewerData): the slot
// in the roster, badges, battle and officer screens, both editors (with click order,
// change detection and cancel restore). Nothing is written unless every guard and
// original byte matches; switching the mod off puts the original bytes back.
public sealed class TraitSlotsMod : ScriptMod
{
    private readonly CodePatchSet patches = new(TraitViewerData.All());

    protected override void OnLoad() => Report(patches.Apply(), "적용");

    protected override void OnDisabled() => Report(patches.Remove(), "해제");

    protected override void OnUnload()
    {
        if (patches.Applied)
            Report(patches.Remove(), "해제");
    }

    private void Report(CodePatchStatus status, string action)
    {
        if (status is CodePatchStatus.Applied or CodePatchStatus.Disabled)
            return;
        string reason = status switch
        {
            CodePatchStatus.UnsupportedVersion => "게임 코드가 예상과 다릅니다",
            CodePatchStatus.AllocationFailed => "코드 공간을 잡지 못했습니다",
            CodePatchStatus.LiveObjects => "게임 화면이 아직 패치된 코드를 쓰고 있습니다",
            _ => "다른 도구가 같은 자리를 바꿔 일부를 되돌리지 않았습니다",
        };

        File.AppendAllText(Path.Combine(Context.ModDirectory, "traitslots.log"),
            $"{DateTime.Now:s} {action} 실패: {reason} ({patches.Failed}){Environment.NewLine}");
    }
}
