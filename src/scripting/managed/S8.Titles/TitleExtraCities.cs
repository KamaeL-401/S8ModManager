using S8.Scripting;

namespace S8.Titles;

// 시나리오 고르기로 시작한 새 판은 더한 도시 등록이 판을 열면서 빠져 이주 지도에서 회색이 된다(12-07).
// 세션 시작 때 도시 모듈에 한 번 더 잇게 한다(내정 값이 비었으면 그것도 채운다).
public sealed partial class TitleMod
{
    private void RegisterExtraCityRefresh()
    {
        World.SessionStarted += RefreshExtraCities;
        if (World.SessionId != 0)
            RefreshExtraCities(World.SessionId);
    }

    private void UnregisterExtraCityRefresh() => World.SessionStarted -= RefreshExtraCities;

    private void RefreshExtraCities(ulong _)
    {
        // 혼인 전용 장수 기록도 판마다 쓴다(원본 표의 빈 칸이라 새 판·불러오기마다 비어 있을 수 있다).
        if (World.Date is { } date)
            World.WriteWindOfficers(date.Year);
        nint module = LoadedModule("S8.Pungun.Cities.dll");
        if (module != 0
            && System.Runtime.InteropServices.NativeLibrary.TryGetExport(module, "S8RefreshExtraCities",
                out nint export))
            System.Runtime.InteropServices.Marshal.GetDelegateForFunctionPointer<ExtraCityRefresher>(export)();
    }

    [System.Runtime.InteropServices.UnmanagedFunctionPointer(System.Runtime.InteropServices.CallingConvention.Cdecl)]
    private delegate void ExtraCityRefresher();
}
