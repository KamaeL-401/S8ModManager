using S8.Scripting;

namespace S8.GameScripts;

public sealed partial class ModApplication : ScriptMod
{
    private SharedTraitVoices? voices;
    private readonly TraitEditorModule traits = new();
    private readonly JewelEditorModule jewels = new();
#if S8_EXPERIMENTAL
    private ScriptedTraitCatalog scriptedTraits = null!;
#endif

    public override bool CanReload => !jewels.HasDrafts;

    protected override void OnLoad()
    {
        traits.Initialize(Context);
        if (traits.Shared.Enabled) voices = new SharedTraitVoices(Context.ModDirectory);
#if S8_EXPERIMENTAL
        // Effects come from Lua mods; this mod only owns which traits hold them.
        scriptedTraits = new ScriptedTraitCatalog(Context, traits.Shared);
        traits.ScriptedTraits = scriptedTraits;
#endif
        jewels.Initialize(Context);

        AddMenu(MenuSurface.TitleEdit, "기재 편집", traits.Open);
        AddMenu(MenuSurface.InGameEdit, "기재", traits.Open);
        AddWindowRow(4, "보주", "보주편집", jewels.Open, jewels.CloseWindow);
    }

    protected override void OnEvent(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.Configure)
            SetOptionsTab("@s8.editors", [new(0, "편집기", "편집할 항목을 선택하세요.", ["열기"])], EditWorkbench);
        if (!traits.Shared.Enabled) return;

        if (World.SessionId != 0 && kind is ScriptEvent.Configure or ScriptEvent.PlayerReady
            or ScriptEvent.MarchStarting
            or ScriptEvent.BattleTurnStarted or ScriptEvent.MonthChanged or ScriptEvent.BattleStatRequested)
            voices?.Refresh(kind != ScriptEvent.BattleStatRequested);
#if S8_EXPERIMENTAL
        if (kind is ScriptEvent.Configure or ScriptEvent.TitleScreenShown or ScriptEvent.PlayerReady)
            traits.Shared.Register(scriptedTraits.Effects);
        if (kind is ScriptEvent.Configure or ScriptEvent.TitleScreenShown or ScriptEvent.PlayerReady
            or ScriptEvent.MarchStarting or ScriptEvent.BattleTurnStarted or ScriptEvent.BattleStatRequested)
            scriptedTraits.Refresh();
#endif
    }

    protected override void OnUiClosed()
    {
        traits.Dispose();
        jewels.CloseUi();
    }

    // Switched off by the manager: the game's own traits and jewel effects return.
    protected override void OnDisabled()
    {
        if (voices != null && World.SessionId != 0) voices.Clear();
        if (!traits.Shared.Enabled) TraitCatalog.Publish(new TraitDefinition?[TraitCatalog.Count]);
        JewelComponent.RestoreForced(new ulong[8]);
    }

    protected override void OnUnload()
    {
        if (voices != null && World.SessionId != 0) voices.Clear();
#if S8_EXPERIMENTAL
        if (scriptedTraits != null)
        {
            traits.Shared.Register([]);
            scriptedTraits.Dispose();
        }
#endif
        traits.Dispose();
        workTraits?.Dispose();
        jewels.Dispose();
    }
}
