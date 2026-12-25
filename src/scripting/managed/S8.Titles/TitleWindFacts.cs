using S8.Scripting;

namespace S8.Titles;

// 루아 효과 모드에 풍운 값을 알려 주는 창구. 수입 계산은 게임의 작업 스레드에서 돌아 저장을 읽지 않아야 하므로
// 미리 떠 둔 WindFacts 로만 답하고, 다른 시점에는 오래된 것을 새로 떠서 답한다.
public sealed partial class TitleMod
{
    private const long WindFactsLifetimeMs = 100;

    private sealed record WindFactsCache(ulong Session, long At, WindFacts Facts);

    private volatile WindFactsCache? windFacts;

    private void RegisterWindFacts()
    {
        World.SessionStarted += RefreshWindFactsOnSession;
        World.MonthChanged += RefreshWindFactsOnMonth;
        World.PlayerReady += RefreshWindFacts;
        AppDomain.CurrentDomain.SetData(WindCodes.Service, (Func<string, int, int, bool, double>)AskWind);
    }

    private void UnregisterWindFacts()
    {
        AppDomain.CurrentDomain.SetData(WindCodes.Service, null);
        World.SessionStarted -= RefreshWindFactsOnSession;
        World.MonthChanged -= RefreshWindFactsOnMonth;
        World.PlayerReady -= RefreshWindFacts;
        windFacts = null;
    }

    private void RefreshWindFactsOnSession(ulong session) => RefreshWindFacts();

    private void RefreshWindFactsOnMonth(MonthChangedInfo month) => RefreshWindFacts();

    private double AskWind(string key, int first, int second, bool live)
    {
        if (key == "state.active")
            return 1;
        if (key == "state.night")
            return IsCityNight() ? 1 : 0;

        var cache = windFacts;
        if (live && World.SessionId != 0 && (cache is null || cache.Session != World.SessionId ||
                                             Environment.TickCount64 - cache.At > WindFactsLifetimeMs))
        {
            RefreshWindFacts();
            cache = windFacts;
        }

        return cache is null || cache.Session != World.SessionId ? 0 : cache.Facts.Ask(key, first, second);
    }

    private void RefreshWindFacts()
    {
        if (World.SessionId == 0 || World.Date is not { } date)
            return;

        // 봉인은 걸린 효과 목록이 아니라 비책 기록에 남는다.
        var uses = LoadSchemeOps().LastUse;
        var seals = uses.Where(pair => pair.Key.StartsWith("sealed:", StringComparison.Ordinal)).Select(pair =>
        {
            byte target = byte.Parse(pair.Key["sealed:".Length..]);
            return new ActiveEffect(SchemeEffects.Seal, (byte)uses.GetValueOrDefault($"seal-source:{target}"), target, 0,
                [], pair.Value);
        });

        windFacts = new(World.SessionId, Environment.TickCount64, new WindFacts(
            World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [], balance.StartingPoints,
            LoadConstruction(), FacilityTable(), UniqueFacilities().Keys.ToHashSet(), [.. activeEffects, .. seals],
            LoadCampaigns().Active, SchemeMonth(), MonthIndex(date), CampaignMonths, CityForce,
            city => CampaignRegionOf(city)));
    }
}
