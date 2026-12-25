#if PUNGUN_NEXT_ESTATE
using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    // 주인공의 사유지는 도시 건설, 사병, 공용 자금과 분리한다.
    private const string EstateKey = "s8.pungun.estate.v1";
    private GameCanvas? estateCanvas;
    private UiScene? estateList;
    private ulong estateSession;
    private ushort estateOwner, estateCity;
    private readonly Dictionary<string, int> estateImages = [];

    private readonly List<(int Id, EstateLayer Layer)> estateNodes = [];
    private int estateFocus, estateAction;
    private bool estateTour;

    private void RegisterEstate()
    {
        AddMenu(MenuSurface.Shrine, "사유지", OpenEstate, templateId: 0, insertAfter: 0);
        World.MonthChanged += FinishEstates;
        World.SessionEnded += EndEstate;
    }

    private void UnregisterEstate()
    {
        World.MonthChanged -= FinishEstates;
        World.SessionEnded -= EndEstate;
        CloseEstate();
    }

    private void EndEstate(ulong session)
    {
        if (session == estateSession)
            CloseEstate(alreadyClosed: true);
    }

    private Dictionary<ushort, EstateState> ReadEstates() =>
        World.SaveData.Get<Dictionary<ushort, EstateState>>(EstateKey) ?? [];

    private void FinishEstates(MonthChangedInfo change)
    {
        var estates = ReadEstates();
        int month = change.Current.Year * 12 + change.Current.Month;
        bool changed = false;

        foreach (var (owner, state) in estates.ToArray())
        {
            if (state.Work is null || state.Work.FinishMonth > month)
                continue;
            estates[owner] = state.At(month);
            changed = true;
        }

        if (changed)
            World.SaveData.Set(EstateKey, estates);
        if (estateCanvas is { } view && estateList is null && EstateCurrent())
            RefreshEstate(view, EstateOf(estates));
    }

    private int EstateImage(GameCanvas view, string key)
    {
        if (!estateImages.TryGetValue(key, out int image))
            estateImages[key] = image = view.LoadImage(EstateScene.Texture(key));
        return image;
    }

    private bool EstateCurrent() => estateCanvas is not null && estateSession == World.SessionId &&
        estateOwner == ProtagonistId() && estateCity == ProtagonistCity() && CurrentMonthIndex > 0;

    private EstateState EstateOf(Dictionary<ushort, EstateState> estates) =>
        (estates.GetValueOrDefault(estateOwner) ?? EstateState.Empty(estateCity)).At(CurrentMonthIndex);

    private void OpenEstate()
    {
        if (estateCanvas is not null || World.SessionId == 0 || CurrentMonthIndex <= 0 ||
            ProtagonistId() is not { } actor || ProtagonistCity() is not { } city || city == 0)
            return;

        estateOwner = actor;
        estateCity = city;
        estateSession = World.SessionId;
        var state = EstateOf(ReadEstates());
        var view = new GameCanvas();
        view.OpenHidden();
        estateCanvas = view;

        bool ready = false;
        try
        {
            view.SetGlobalBarHidden(true);
            estateFocus = estateAction = 0;
            estateTour = false;
            RefreshEstate(view, state);

            for (int i = 0; i < 5; i++)
            {
                var (x, y, w, h) = EstateScene.Bounds(i);
                view.HitArea(x, y, w, h, EstateScene.Lot + i);
            }

            view.HitArea(60, 958, 230, 76, EstateScene.Back);
            view.HitArea(845, 978, 230, 76, EstateScene.Tour);
            view.RevealWithFade();
            ready = true;
        }
        finally
        {
            if (!ready)
                CloseEstate();
        }
    }

    private void RefreshEstate(GameCanvas view, EstateState state, string? notice = null)
    {
        int i = 0;
        foreach (var layer in EstateScene.Draw(state, OfficerName(estateOwner), CityName(state.City),
            PlayerMoney(), CurrentMonthIndex, estateFocus, estateAction, estateTour, state.City == estateCity, notice))
        {
            bool picture = layer.Font == 0;
            if (i == estateNodes.Count)
            {
                int node = picture
                    ? view.Image(EstateImage(view, layer.Value), layer.X, layer.Y, layer.Width, layer.Height)
                    : view.Text(layer.Value, layer.X - TextWidth(layer.Value, layer.Font) / 2, layer.Y,
                        600, layer.Height, layer.Font, palette: layer.Ink ? 1 : 0);
                estateNodes.Add((node, layer));
                if (!layer.Visible)
                    view.SetVisible(node, false);
            }
            else
            {
                var (id, old) = estateNodes[i];
                if (layer != old)
                {
                    if (picture)
                    {
                        if (layer.Value != old.Value)
                            view.SetImage(id, EstateImage(view, layer.Value));
                        if (layer.X != old.X || layer.Y != old.Y)
                            view.SetPosition(id, layer.X, layer.Y);
                    }
                    else
                        Recenter(view, id, layer.Value, layer.X, layer.Y, layer.Font);

                    if (old.Visible != layer.Visible)
                        view.SetVisible(id, layer.Visible);
                    estateNodes[i] = (id, layer);
                }
            }

            i++;
        }
    }

    private void ShowEstateList(GameCanvas view, int slot)
    {
        var state = EstateOf(ReadEstates());
        var plans = Estate.Options(state, slot).ToArray();
        if (state.City != estateCity || plans.Length == 0)
        {
            RefreshEstate(view, state);
            return;
        }

        var scene = estateList = new UiScene();
        var list = scene.Create("EstateList");
        int selected = -1;
        list.Selected = row => selected = row;

        list.Closing = (accepted, _) =>
        {
            if (scene != estateList)
                return;

            scene.Dispose();
            estateList = null;
            if (accepted && selected >= 0 && selected < plans.Length && estateCanvas == view && EstateCurrent())
                StartEstate(view, plans[selected]);
        };

        try
        {
            list.Show(DialogKind.List, slot == 0 ? "본채 관리" : $"별채 {slot} 건설",
                plans.Select((plan, i) => new UiRow(i, plan.Name, plan.Details)).ToArray(),
                caption: $"소지금 {PlayerMoney():N0}   결정하면 공사비를 지불합니다.");
        }
        catch
        {
            scene.Dispose();
            estateList = null;
            throw;
        }
    }

    private void StartEstate(GameCanvas view, EstatePlan plan)
    {
        var all = ReadEstates();
        var state = EstateOf(all);
        var funds = World.GetPlayer().Resources;
        uint before = funds.Money;

        if (state.City != estateCity || Estate.Start(state, plan, CurrentMonthIndex, before) is not { } next)
        {
            RefreshEstate(view, state, before < plan.Gold ? "소지금이 부족합니다." : "공사 조건이 바뀌었습니다.");
            return;
        }

        bool staged = false;
        try
        {
            if (funds.SetMoney(before - plan.Gold) == before - plan.Gold)
            {
                all[estateOwner] = next;
                World.SaveData.Set(EstateKey, all);
                staged = ReadEstates().GetValueOrDefault(estateOwner)?.Work == next.Work;
            }
        }
        finally
        {
            if (!staged)
                funds.SetMoney(before);
        }

        RefreshEstate(view, staged ? next : state, staged ? null : "공사를 시작하지 못했습니다.");
    }

    private bool HandleEstateEvent(ScriptEvent kind, int owner, int value)
    {
        if (estateCanvas is not { } view || view.Owner != owner ||
            kind is not (ScriptEvent.Click or ScriptEvent.Select or ScriptEvent.Closing))
            return false;
        if (kind == ScriptEvent.Closing)
            CloseEstate(alreadyClosed: true);
        else if (estateList is null)
        {
            int slot = value - EstateScene.Lot;
            if (kind == ScriptEvent.Click && (value is -1 or EstateScene.Back || !EstateCurrent()))
            {
                if (estateTour && EstateCurrent())
                {
                    estateTour = false;
                    RefreshEstate(view, EstateOf(ReadEstates()));
                }
                else
                    CloseEstate();
            }
            else if (kind == ScriptEvent.Select && estateAction != value && EstateCurrent())
            {
                estateAction = value;
                if (!estateTour && slot is >= 0 and < 5)
                    estateFocus = slot;
                RefreshEstate(view, EstateOf(ReadEstates()));
            }
            else if (kind == ScriptEvent.Click && value == EstateScene.Tour)
            {
                estateTour = !estateTour;
                RefreshEstate(view, EstateOf(ReadEstates()));
            }
            else if (kind == ScriptEvent.Click && !estateTour && slot is >= 0 and < 5)
            {
                estateFocus = slot;
                RefreshEstate(view, EstateOf(ReadEstates()));
                ShowEstateList(view, slot);
            }
        }

        return true;
    }

    private void CloseEstate(bool alreadyClosed = false)
    {
        var view = estateCanvas;
        estateCanvas = null;
        estateList?.Dispose();
        estateList = null;
        estateImages.Clear();
        estateNodes.Clear();

        if (!alreadyClosed && view is not null)
        {
            view.SetGlobalBarHidden(false);
            view.CloseWithFade();
        }
    }
}
#endif
