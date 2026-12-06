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
    private void OnSpyCouncil(CouncilEnteredInfo _) => ShowSpyReport(1);
    private void OnSpyReady()
    {
        if (World.PlayerReadyPlace is PlayerReadyPlace.CouncilEntry or PlayerReadyPlace.CouncilMenu)
            ShowSpyReport(1);
        else if (World.PlayerReadyPlace == PlayerReadyPlace.City)
            ShowSpyReport(2);
    }
    private void ShowSpyReport(int action)
    {
        int report = SpyReports(action);
        if (report == 0) return;
        var agent = (ushort)((report >> 8) & 0xffff);
        var city = CityName((ushort)(report & 0xff));
        EventEffects.Say(World, MessengerOfficer, (report >> 24) == 1
            ? $"{OfficerName(agent)}의 첩보가 도착했습니다. {city}의 정보를 확인할 수 있습니다."
            : $"{city}에 파견한 {OfficerName(agent)}의 첩보 임무가 중단되었습니다.");
        World.RequestPlayerReady();
    }
}
