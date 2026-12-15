using System.Runtime.InteropServices;
using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, ExactSpelling = true)]
    private static extern nint GetModuleHandleW(string module);
    [DllImport("kernel32.dll", CharSet = CharSet.Ansi, ExactSpelling = true)]
    private static extern nint GetProcAddress(nint module, string name);
    private delegate int SpyCouncil(int action);
    private SpyCouncil? spyCouncil;
    private SpyCouncil? spyAssigned;
    private SpyCouncil? spyReportedMerit;
    // 주인공 첩보의 정산 보고: 태수와의 대화를 한 줄씩 띄우고, 끝나면 공적 안내를 띄운다.
    private readonly Queue<System.Action> spyReportSteps = new();
    private bool SpyAssigned(ushort officer)
    {
        if (spyAssigned is null)
        {
            nint cities = GetModuleHandleW("S8.Pungun.Cities.dll");
            nint address = cities == 0 ? 0 : GetProcAddress(cities, "S8SpyAssigned");
            if (address == 0) return false;
            spyAssigned = Marshal.GetDelegateForFunctionPointer<SpyCouncil>(address);
        }
        return spyAssigned(officer) != 0;
    }

    private int SpyReports(int action)
    {
        if (spyCouncil is null)
        {
            nint cities = GetModuleHandleW("S8.Pungun.Cities.dll");
            if (cities == 0) return 0;
            nint address = GetProcAddress(cities, "S8SpyCouncil");
            if (address == 0) return 0;
            spyCouncil = Marshal.GetDelegateForFunctionPointer<SpyCouncil>(address);
        }
        return spyCouncil(action);
    }

    private void RequestSpyReport(MonthChangedInfo _)
    {
        if (SpyReports(0) != 0) World.RequestPlayerReady();
    }
    private void OnSpyCouncil(CouncilEnteredInfo _)
    {
        SyncSpyCampaignCities(LoadCampaigns()); // 불러온 판의 첫 평정 전에도 전역 지방을 맞춘다
        ShowSpyReport(1);
    }
    private void OnSpyReady()
    {
        if (spyReportSteps.Count > 0)
        {
            if (World.PlayerReadyPlace is PlayerReadyPlace.War or PlayerReadyPlace.Exchange)
                return;
            spyReportSteps.Dequeue()();
            World.RequestPlayerReady(); // 다음 줄, 다 끝났으면 다음 보고
            return;
        }
        if (World.PlayerReadyPlace is PlayerReadyPlace.CouncilEntry or PlayerReadyPlace.CouncilMenu)
            ShowSpyReport(1);
        else if (World.PlayerReadyPlace == PlayerReadyPlace.City)
            ShowSpyReport(2);
    }
    private delegate void SpyCampaignCities(byte[] cities, int count);
    private SpyCampaignCities? spyCampaignCities;

    // 전역 지방의 도시를 도시 모드에 알린다. 그 도시끼리의 첩보는 파견으로 미루지 않고 원본처럼 바로 끝나며,
    // 이미 보낸 것은 이때 정산된다(spy_missions.cpp 의 S8SpyCampaignCities).
    private void SyncSpyCampaignCities(CampaignState state)
    {
        if (spyCampaignCities is null)
        {
            nint cities = GetModuleHandleW("S8.Pungun.Cities.dll");
            nint address = cities == 0 ? 0 : GetProcAddress(cities, "S8SpyCampaignCities");
            if (address == 0) return;
            spyCampaignCities = Marshal.GetDelegateForFunctionPointer<SpyCampaignCities>(address);
        }
        var regions = state.Active.Select(campaign => campaign.Region).ToHashSet();
        byte[] list = [.. Enumerable.Range(1, World.MaxCityId).Where(city => regions.Contains(CampaignRegionOf(city))).Select(city => (byte)city)];
        spyCampaignCities(list, list.Length);
        if (SpyReports(0) != 0) World.RequestPlayerReady(); // 방금 정산된 첩보의 보고
    }

    private int SpyReportedMerit()
    {
        if (spyReportedMerit is null)
        {
            nint cities = GetModuleHandleW("S8.Pungun.Cities.dll");
            nint address = cities == 0 ? 0 : GetProcAddress(cities, "S8SpyReportedMerit");
            if (address == 0) return 0;
            spyReportedMerit = Marshal.GetDelegateForFunctionPointer<SpyCouncil>(address);
        }
        return spyReportedMerit(0);
    }

    // 주인공이 보고할 윗사람: 소속 도시의 태수, 주인공이 태수면 군주. 둘 다 주인공이면 없다.
    private ushort? SpyReportSuperior(ushort self)
    {
        if (World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read() is not { } mine)
            return null;
        ushort? governor = mine.CityId is { } home
            ? World.TryGetCity(home)?.GetComponent<CityAffiliationComponent>()?.Read().GovernorId
            : null;
        if (governor is { } g && g != self) return g;
        return mine.LordId is { } lord && lord != self ? lord : null;
    }

    private void ShowSpyReport(int action)
    {
        if (spyReportSteps.Count > 0) return; // 앞 보고의 대화가 아직 남았다
        int report = SpyReports(action);
        if (report == 0) return;
        var agent = (ushort)((report >> 8) & 0xffff);
        var city = CityName((ushort)(report & 0xff));
        // 주인공이 맡았던 첩보(spy_missions.cpp, 이슈 43): 대상 도시를 찾아갔으면 공적 정산, 못 갔으면 중단을 알린다.
        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id == agent)
        {
            bool done = (report >> 24) == 1;
            int merit = SpyReportedMerit();
            bool campaign = !done && merit < 0; // 찾아가기 전에 전역이 벌어져 거둔 임무
            string notice = merit > 0 ? $"{city} 첩보의 공적이 정산되었습니다.\n공적 +{merit}" : $"{city} 첩보의 공적이 정산되었습니다.";
            if (SpyReportSuperior(agent) is { } superior)
            {
                EventEffects.Say(World, superior, done
                    ? $"{city}의 사정을 잘 살피고 돌아왔구려.\n그대가 가져온 소식이 큰 도움이 되겠소."
                    : campaign
                        ? $"전역이 벌어져 {city} 첩보는 거두기로 했소.\n그대의 탓이 아니니 마음 쓰지 마시오."
                        : $"{city}에는 끝내 다녀오지 못했구려.\n이번 첩보는 없던 일로 하겠소.");
                spyReportSteps.Enqueue(() => EventEffects.Say(World, agent,
                    done ? "맡은 바를 다했을 뿐입니다." : campaign ? "알겠습니다." : "면목 없습니다."));
            }
            else if (!done)
                EventEffects.Say(World, MessengerOfficer, campaign
                    ? $"전역이 벌어져 {city} 첩보 임무를 거두었습니다."
                    : $"기한 안에 {city}을(를) 찾아가지 못해 첩보 임무가 중단되었습니다.");
            if (done)
                spyReportSteps.Enqueue(() => World.Notify(notice));
        }
        else
            EventEffects.Say(World, MessengerOfficer, (report >> 24) == 1
                ? $"{OfficerName(agent)}의 첩보가 도착했습니다. {city}의 정보를 확인할 수 있습니다."
                : $"{city}에 파견한 {OfficerName(agent)}의 첩보 임무가 중단되었습니다.");
        World.RequestPlayerReady();
    }
}
