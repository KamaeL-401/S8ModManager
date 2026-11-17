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
        return 3;
    }
}
