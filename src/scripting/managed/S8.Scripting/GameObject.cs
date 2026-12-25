namespace S8.Scripting;

public sealed class GameObject : IDisposable
{
    private readonly List<Component?> components;
    // 장수의 기본 구성 요소 순서는 조회 순서와 무관하다. 빈 자리는 처음 조회할 때 채운다.
    private static readonly (Type Type, Func<OfficerDataComponent> Create)[] officerSlots =
    [
        (typeof(OfficerStatsComponent), static () => new OfficerStatsComponent()),
        (typeof(OfficerFameComponent), static () => new OfficerFameComponent()),
        (typeof(OfficerTrainingComponent), static () => new OfficerTrainingComponent()),
        (typeof(OfficerTraitsComponent), static () => new OfficerTraitsComponent()),
        (typeof(OfficerAffiliationComponent), static () => new OfficerAffiliationComponent()),
        (typeof(OfficerActionsComponent), static () => new OfficerActionsComponent())
    ];
    private bool disposed;
    private GameApplication? application;

    public string Name { get; }

    public GameApplication? Application
    {
        get => application ?? World?.Application;
        internal set => application = value;
    }

    public GameWorld? World { get; internal set; }

    public GameScene? Scene { get; internal set; }

    internal GameObject(string name, int componentCapacity = 0)
    {
        Name = name;
        components = new(componentCapacity);
    }

    internal GameObject(GameWorld world, WorldEntityBinding officer)
    {
        World = world;
        Name = $"Officer:{officer.Id}";
        components = new(1 + officerSlots.Length);
        AddComponent<OfficerComponent>().Apply(officer);
        foreach (var slot in officerSlots)
            components.Add(null);
    }

    private Component ActivateOfficerSlot(int index)
    {
        var component = officerSlots[index - 1].Create();
        component.GameObject = this;
        components[index] = component;
        component.OnEnable();

        return component;
    }

    public T AddComponent<T>(Action<T>? initialize = null)
        where T : Component, new()
    {
        ObjectDisposedException.ThrowIf(disposed, this);
        var component = new T
        {
            GameObject = this
        };

        initialize?.Invoke(component);
        components.Add(component);
        component.OnEnable();
        return component;
    }

    public T? GetComponent<T>()
        where T : Component
    {
        for (int i = 0; i < components.Count; ++i)
        {
            var component = components[i];
            if (component is T match)
                return match;
            if (component is null && typeof(T).IsAssignableFrom(officerSlots[i - 1].Type))
                return (T)ActivateOfficerSlot(i);
        }

        return null;
    }

    public T[] GetComponents<T>()
        where T : class
    {
        for (int i = 1; i < components.Count; ++i)
            if (components[i] is null && typeof(T).IsAssignableFrom(officerSlots[i - 1].Type))
                ActivateOfficerSlot(i);
        return components.OfType<T>().ToArray();
    }

    public bool RemoveComponent(Component component)
    {
        int index = components.IndexOf(component);
        if (index < 0 || component is null)
            return false;

        // 앞쪽을 지우면 뒤쪽의 기본 자리 번호와 장수 참조가 달라진다.
        for (int i = index + 1; i < components.Count; ++i)
            if (components[i] is null)
                ActivateOfficerSlot(i);
        components.RemoveAt(index);
        component.OnDisable();

        return true;
    }

    public void Dispose()
    {
        if (disposed)
            return;

        disposed = true;

        for (int i = components.Count - 1; i >= 0; --i)
            components[i]?.OnDisable();

        components.Clear();
    }
}

public abstract class Component
{
    public GameObject GameObject { get; internal set; } = null!;

    public virtual void OnEnable()
    {
    }

    public virtual void OnDisable()
    {
    }
}

// ModDirectory is the mod's own folder: read assets from AssetDirectory and keep
// every file the mod writes under ModDirectory. GameDirectory is for reading only.
public sealed record ModContext(string GameDirectory, string ModDirectory)
{
    public string AssetDirectory => Path.Combine(ModDirectory, "assets");
}

public interface IScriptModule : IDisposable
{
    bool CanReload => true;

    void Initialize(ModContext context);

    void Dispatch(ScriptEvent kind, int owner, int value);

    // The mod manager switched this mod off; Dispose follows. Undo what the mod
    // applied to the game. Not called when a reload replaces the module.
    void Disable() { }
}
