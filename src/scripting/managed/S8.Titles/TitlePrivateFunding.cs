using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private GameCanvas? fundingCanvas;
    private System.Action<ScriptEvent, int>? fundingInput;

    private void OpenPrivateFunding()
    {
        if (fundingCanvas is not null || canvas is not null || World.Protagonist is not { } protagonist ||
            protagonist.GetComponent<OfficerComponent>() is not { } officer)
            return;

        ushort id = officer.Id;
        var affiliation = protagonist.GetComponent<OfficerAffiliationComponent>()!.Read();
        ulong session = World.SessionId;
        var save = World.SaveData;
        var title = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(id)?.Title;
        var effects = title is null ? [] : referenceEffects[title];
        bool improved = effects.Any(effect => effect.AsSpan().TrimEnd('*') is "사재조달+");
        bool canSupply = improved || effects.Any(effect => effect.AsSpan().TrimEnd('*') is "사재조달");
        bool canDeposit = effects.Any(effect => effect.AsSpan().TrimEnd('*') is "국고납입");

        if (affiliation is not { ForceId: not null, CityId: { } cityId } || (!canSupply && !canDeposit))
        {
            EventEffects.Say(World, id, "소속 도시에서 사재조달 또는 국고납입 효과가 있는 위명을 착용해야 합니다.");
            return;
        }

        var cityObject = World.GetCity(cityId);
        var city = cityObject.GetComponent<CityAdministrationComponent>()!;
        var resources = World.GetPlayer().Resources;
        uint money = resources.Money;
        var offers = new List<(CityValue Field, string Label, uint Units, uint Price)>(3);

        if (canSupply)
        {
            offers.Add((CityValue.Grain, "병량", improved ? 2u : 1u, 1));
            offers.Add((CityValue.Troops, "병력", 1, improved ? 1u : 2u));
        }

        if (canDeposit)
            offers.Add((CityValue.Gold, "도시 금", 1, 1));

        const uint CityStockLimit = 999_999;
        uint[] before = new uint[offers.Count];
        int[] maximum = new int[offers.Count];

        for (int index = 0; index < offers.Count; index++)
        {
            var (field, _, units, price) = offers[index];
            before[index] = city.Get(field);
            uint limit = field == CityValue.Troops
                ? Math.Min(city.Get(CityValue.TroopLimit), CityStockLimit) : CityStockLimit;
            uint available = limit - Math.Min(limit, before[index]);
            uint lots = Math.Min(Math.Min(money, int.MaxValue) / price, available / units);
            maximum[index] = (int)(lots * price);
        }

        int choice = Array.FindIndex(maximum, amount => amount > 0);
        if (choice < 0)
        {
            EventEffects.Say(World, id, "현재 보충할 수 있는 자원이 없습니다.");
            return;
        }

        const int Number = 3, Confirm = 4, Back = 5;
        var view = new GameCanvas();
        view.Open();
        fundingCanvas = view;

        bool ready = false;
        try
        {
            const int DarkText = 1;
            view.SetGlobalBarHidden(true);
            view.NativeImage(0x452, 220, 365, 1480, 365);
            view.NativeImage(0x452, 435, 440, 1050, 210);
            view.Text(!canSupply ? "국고납입" : improved ? "사재조달+" : "사재조달",
                465, 383, 280, 46, 32, palette: DarkText);
            view.Text("개인 소지금에서 지출할 금액을 입력해 주십시오", 688, 668, 580, 40, 24, palette: DarkText);

            for (int index = 0; index < offers.Count; index++)
            {
                int x = 796 + index * 179;
                view.NativeImage(0x93, x, 383, 148, 46, index);
                view.Text(offers[index].Label, x + 32, 388, 115, 38, 27);
            }

            view.NativeImage(0x93, 1190, 545, 180, 52, Number);
            int number = view.Text("", 1214, 552, 145, 40, 28);
            view.NativeImage(0x42, 470, 464, 260, 47);
            view.NativeImage(0x42, 1140, 464, 280, 47);
            view.Text(cityObject.GetComponent<CityComponent>()!.Name, 515, 471, 195, 43, 30);
            view.Text(officer.Name, 1185, 471, 215, 43, 30);

            int cityAmount = view.Text("", 465, 550, 285, 44, 25, palette: DarkText);
            int moneyAmount = view.Text("", 1140, 607, 315, 36, 25, palette: DarkText);
            int decide = view.NativeImage(0x93, 838, 959, 115, 53, Confirm);
            int decideLabel = view.Text("결정", 870, 966, 98, 43, 28);
            view.NativeImage(0x93, 978, 959, 115, 53, Back);
            view.Text("뒤로", 1010, 966, 98, 43, 28);

            int slider = view.Slider(758, 555, 335, 0, maximum[choice], 0);

            void CloseFunding()
            {
                view.Close();
                fundingCanvas = null;
                fundingInput = null;
            }

            void Redraw()
            {
                var (_, label, units, price) = offers[choice];
                uint lots = (uint)view.SliderValue(slider) / price;
                uint cost = lots * price;
                view.SetText(number, $"{cost:N0}");
                view.SetText(cityAmount, $"{label} {before[choice]:N0} → {before[choice] + lots * units:N0}");
                view.SetText(moneyAmount, $"소지금 {money:N0} → {money - cost:N0}");
                view.SetVisible(decide, cost > 0);
                view.SetVisible(decideLabel, cost > 0);
            }

            fundingInput = (kind, value) =>
            {
                if (kind == ScriptEvent.SliderChanged)
                    Redraw();
                if (kind != ScriptEvent.Click)
                    return;
                if (value is -1 or Back)
                    CloseFunding();
                else if ((uint)value < (uint)offers.Count)
                {
                    choice = value;
                    view.SetSlider(slider, 0, maximum[choice], 0);
                    Redraw();
                }
                else if (value == Number)
                    view.EditSliderNumber(slider);
                else if (value == Confirm)
                {
                    var (field, _, units, price) = offers[choice];
                    uint lots = (uint)view.SliderValue(slider) / price;
                    if (lots == 0)
                        return;

                    if (World.SessionId == session &&
                        World.Protagonist?.GetComponent<OfficerComponent>()?.Id == id &&
                        protagonist.GetComponent<OfficerAffiliationComponent>()!.Read() == affiliation &&
                        save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(id)?.Title == title)
                    {
                        uint cost = lots * price, amount = lots * units;
                        uint currentMoney = resources.Money, current = city.Get(field);
                        uint limit = field == CityValue.Troops
                            ? Math.Min(city.Get(CityValue.TroopLimit), CityStockLimit) : CityStockLimit;
                        if (currentMoney >= cost && limit - Math.Min(limit, current) >= amount)
                        {
                            bool applied = false;
                            try
                            {
                                if (resources.SetMoney(currentMoney - cost) == currentMoney - cost)
                                    applied = city.Set(field, current + amount) == current + amount;
                            }
                            finally
                            {
                                if (!applied)
                                {
                                    resources.SetMoney(currentMoney);
                                    city.Set(field, current);
                                }
                            }
                        }
                    }

                    CloseFunding();
                }
            };

            Redraw();
            ready = true;
        }
        finally
        {
            if (!ready)
            {
                view.Close();
                fundingCanvas = null;
                fundingInput = null;
            }
        }
    }
}
