using System.Reflection;
using S8.Scripting;
using S8.Titles;

// 풍운이 매달 고르는 주점 의뢰: 개수, 시설 명령 겹침 없음, 달마다 다른 묶음.
internal static class TitleRequestChecks
{
    public static int Run()
    {
        const BindingFlags statics = BindingFlags.Static | BindingFlags.NonPublic;
        var table = (TavernRequest[])typeof(TitleMod).GetField("TitleRequestTable", statics)!.GetValue(null)!;
        var choose = typeof(TitleMod).GetMethod("ChooseTitleRequests", statics)!;
        ushort[] Pick(int seed) => (ushort[])choose.Invoke(null, [table, 4, new Random(seed)])!;

        var seen = new HashSet<string>();
        for (int seed = 0; seed < 50; ++seed)
        {
            var ids = Pick(seed);
            if (ids.Length != 4 || ids.Distinct().Count() != 4)
                throw new InvalidOperationException("의뢰는 서로 다른 네 개가 골라져야 합니다.");

            var commands = ids.Select(id => table.Single(request => request.Id == id).Command);
            if (commands.Distinct().Count() != 4)
                throw new InvalidOperationException("같은 시설 명령의 의뢰가 함께 골라졌습니다.");

            seen.Add(string.Join(',', ids.Order()));
        }

        if (seen.Count < 40)
            throw new InvalidOperationException($"의뢰 묶음이 고르게 섞이지 않습니다: 50번 중 {seen.Count}가지.");

        var requests = TitleMod.RequestNames([]);
        foreach (var request in table)
            if (TitleMod.RecordText($"주점 의뢰 {request.Id}번 완료", id => requests[id], _ => null)
                != $"주점 의뢰 「{request.Title}」 완료")
                throw new InvalidOperationException("풍운 주점 의뢰 제목 누락");
        string Label(string text) => TitleMod.RecordText(text, _ => null,
            id => id == ChronicleEvents.EventId(ChronicleEvents.Unit(ChronicleEvents.LegacySlots, 2))
                ? "길 위의 인연 · 낯선 손님" : null);
        if (Label("연의전 1098번 완료") != "연의전 「길 위의 인연 · 낯선 손님」 완료" ||
            Label("연의전 「한중왕 즉위」 완료") != "연의전 「한중왕 즉위」 완료" ||
            Label("연의전 9999번 완료") != "연의전 9999번 완료")
            throw new InvalidOperationException("기존 기록서 연의전 제목 변환 오류");

        return 3 + table.Length + 3;
    }
}
