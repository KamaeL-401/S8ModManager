namespace S8.Scripting;

// The base class a mod derives from. The SDK owns event routing: a mod registers
// menus and window rows with callbacks, and dialog events reach the UiScene that
// created the dialog without any forwarding code in the mod.
public abstract class ScriptMod : IScriptModule
{
    private readonly Dictionary<int, Action> menuActions = [];
    private readonly Dictionary<int, WindowRow> windowRows = [];
    private readonly Dictionary<int, WindowRow> openWindows = [];
    private readonly Dictionary<int, Action<bool, int>> windowNumbers = [];
    private MenuExtensionComponent? menus;
    private GameApplication? application;
    // The mod's options tabs by label: the native owner id and the row callback.
    private readonly Dictionary<string, int> optionsOwners = [];
    private readonly Dictionary<int, Action<int, int>> optionChanged = [];
    private BattleEffects? effects;

    public ModContext Context { get; private set; } = null!;

    public GameApplication Application => application
        ?? throw new InvalidOperationException("The mod is not loaded yet.");

    public GameWorld World => Application.World;

    // Battle effects defined by Lua mods. Registration is internal: only S8.LuaHost defines effects.
    public BattleEffects Effects => effects ??= new BattleEffects(World);

    // Return false while the mod holds unsaved state that a live reload would lose.
    public virtual bool CanReload => true;

    // Register menus and window rows and load mod assets here.
    protected abstract void OnLoad();

    // The whole native dialog stack closed. Release per-open state here.
    protected virtual void OnUiClosed() { }

    // Events the SDK does not route (battle, activity and similar notifications,
    // and Configure, which also follows a change to the set of running mods).
    protected virtual void OnEvent(ScriptEvent kind, int owner, int value) { }

    protected virtual void OnUnload() { }

    // The mod manager switched this mod off during the run (OnUnload follows).
    // Undo changes the mod applied to the game; a reload does not call this.
    protected virtual void OnDisabled() { }

    void IScriptModule.Disable() => OnDisabled();

    // Returns the menu's action, for SetMenuHidden.
    protected int AddMenu(MenuSurface surface, string label, Action clicked, int templateId = 5, int insertAfter = 5)
    {
        int action = Native.NewUiId();
        menuActions.Add(action, clicked);
        Menus.Add(surface, action, label, templateId, insertAfter);

        return action;
    }

    // Leaves a menu added by AddMenu out of its menu (or brings it back) from the next time the menu opens.
    protected static unsafe void SetMenuHidden(int action, bool hidden) =>
        Native.Call(Operation.SetMenuHidden, (ulong)action, hidden ? 1 : 0);

    // Keeps a menu added by AddMenu in its menu but greyed out (or lets it be chosen again), at once.
    // The council's plot menu and facility menus draw this; it also shows a menu that was hidden.
    // A facility menu shows reason in its hover strip: why it is greyed out, or what it does while it can be chosen.
    protected static unsafe void SetMenuDisabled(int action, bool disabled, string? reason = null)
    {
        if (string.IsNullOrEmpty(reason))
        {
            Native.Call(Operation.SetMenuHidden, (ulong)action, disabled ? 2 : 0);
            return;
        }

        fixed (char* text = reason)
            Native.Call(Operation.SetMenuHidden, (ulong)action, disabled ? 2 : 0, text,
                checked((uint)(reason.Length * sizeof(char))));
    }

    // From a window row's clicked callback: opens the game keypad over that edit window,
    // like the game's own value rows. completed receives (accepted, value).
    protected unsafe bool EditWindowNumber(int window, int initial, Action<bool, int> completed,
        int minimum = 0, int maximum = 65535)
    {
        int* config = stackalloc int[4] { initial, minimum, maximum, 0 };
        if (Native.Call(Operation.InputNumber, (ulong)window, data: config, bytes: 16) != 0)
            return false;

        windowNumbers[window] = completed;
        return true;
    }

    // clicked receives the game window id; closing receives it with whether the window was accepted.
    protected void AddWindowRow(int slot, string label, string button, Action<int> clicked,
        Action<int, bool>? closing = null)
    {
        int action = Native.NewUiId();
        windowRows.Add(action, new WindowRow(clicked, closing));
        Menus.AddWindowRow(slot, action, label, button);
    }

    // The extra tab on the title screen's options (환경설정). Register it in OnLoad;
    // changed receives (row action, new choice index). A mod may register several
    // tabs; a call with a label it used before replaces that tab's rows.
    protected void SetOptionsTab(string label, IReadOnlyList<OptionRow> rows, Action<int, int> changed)
    {
        if (!optionsOwners.TryGetValue(label, out int tabOwner))
            optionsOwners[label] = tabOwner = OptionsTabNative.NewOwner();
        OptionsTabNative.Register(tabOwner, label, rows);
        optionChanged[tabOwner] = changed;
    }

    private MenuExtensionComponent Menus =>
        menus ??= Application.CreateObject("ModMenus").AddComponent<MenuExtensionComponent>();

    void IScriptModule.Initialize(ModContext context)
    {
        Context = context;
        application = new GameApplication(context, GetType().Assembly);
        bool loaded = false;
        var previous = UiScene.Dispatching;
        UiScene.Dispatching = this;

        try
        {
            OnLoad();
            application.Initialize();
            World.RefreshSession();
            loaded = true;
        }
        finally
        {
            UiScene.Dispatching = previous;
            if (!loaded)
                Dispose();
        }
    }

    void IScriptModule.Dispatch(ScriptEvent kind, int owner, int value)
    {
        var previous = UiScene.Dispatching;
        UiScene.Dispatching = this;

        try
        {
            // 세션 시작 중에도 구독이 바뀐다. 갱신 후 계산 요청은 해당 처리기로만 보낸다.
            var world = World;
            world.RefreshSession();
            if (!world.DispatchRequest(kind, owner, value))
                DispatchCore(kind, owner, value);
        }
        finally
        {
            UiScene.Dispatching = previous;
        }
    }

    private void DispatchCore(ScriptEvent kind, int owner, int value)
    {
        if (kind == ScriptEvent.ChronicleEventRun && World.Events.DispatchChronicleRun(owner, value != 0))
            return;

        if (kind == ScriptEvent.NumberInput && owner < 0 && windowNumbers.Remove(-owner, out var number))
        {
            number(value >= 0, value);
            return;
        }

        if (World.DispatchNotification(kind, owner, value) || Application.Dispatch(kind, owner, value)
            || World.Events.DispatchUi(kind, owner, value))
            return;

        switch (kind)
        {
            case ScriptEvent.OptionChanged:
                // Every mod receives the event; only the registering mod owns the tab.
                if (optionChanged.TryGetValue(owner, out var changed))
                    changed(value >> 16, value & 0xFFFF);
                return;

            case ScriptEvent.MenuClick:
                if (menuActions.TryGetValue(value, out var menu))
                    menu();
                return;

            case ScriptEvent.WindowClick:
                if (windowRows.TryGetValue(value, out var row))
                {
                    openWindows[owner] = row;
                    row.Clicked(owner);
                }

                return;

            case ScriptEvent.WindowClosing:
                if (openWindows.Remove(owner, out var closing))
                    closing.Closing?.Invoke(owner, value == 1);
                return;

            case ScriptEvent.Closed:
                OnUiClosed();
                return;

            case ScriptEvent.BattleTurnStarted or ScriptEvent.BattleUnitActionEnded or ScriptEvent.BattleTurnEnded:
                effects?.Dispatch(kind);
                OnEvent(kind, owner, value);
                return;

            case ScriptEvent.BattleSessionEnded:
                effects?.EndBattle();
                OnEvent(kind, owner, value);
                if (World.SessionId != 0)
                    World.Events.Signal(WorldEventTriggers.BattleEnded);

                return;
        }

        if (!UiScene.Route(kind, owner, value, this))
            OnEvent(kind, owner, value);
    }

    public void Dispose()
    {
        try
        {
            OnUnload();
            foreach (int tabOwner in optionsOwners.Values)
                OptionsTabNative.Release(tabOwner);
        }
        finally
        {
            optionChanged.Clear();
            optionsOwners.Clear();
            effects?.Dispose();
            effects = null;

            application?.Dispose();
            application = null;
            menus = null;
        }
    }

    private sealed record WindowRow(Action<int> Clicked, Action<int, bool>? Closing);
}
