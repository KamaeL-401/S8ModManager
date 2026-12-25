using S8.Scripting;

namespace S8.Soul;

internal sealed record FactionPage(string Title, ForceDetailsRow[] Rows, bool Roster = false);

internal static class FactionView
{
    internal static List<FactionPage> Pages(MarchLedger book, byte force, ushort hero, OfficerAffiliation viewer,
        ushort? governor, Func<ushort, OfficerAffiliation?> affiliation, Func<ushort, string> name,
        Func<ushort, string> city)
    {
        List<FactionPage> pages = [];
        bool lord = viewer.LordId == hero;
        List<ForceDetailsRow> overview = [];
        List<FactionPage> rosters = [];

        foreach (var bloc in book.Blocs.Where(b => b.Force == force).OrderByDescending(b => b.Members.Contains(hero)))
        {
            bool leader = bloc.Leader == hero;
            bool member = bloc.Members.Contains(hero);
            string title = bloc.Leader == 0 ? "수장 추대 중" : $"{name(bloc.Leader)} 일파";

            string purpose = bloc.Demand switch
            {
                MarchDemand.Advance => $"{city(bloc.Focus)}에서 진출",
                MarchDemand.Guard => $"{city(bloc.Focus)} 수비",
                MarchDemand.BackProposer => $"{name(bloc.Focus)} 지지",
                _ => $"{name(bloc.Focus)} 견제"
            };

            var core = book.Issues.Skip(bloc.Start).Where(i => i.Council > 0 && bloc.Concerns(i)).ToArray();
            List<ForceDetailsRow> rows = [];
            bool jurisdiction = false;

            foreach (ushort id in bloc.Members.OrderByDescending(id => id == bloc.Leader)
                .ThenByDescending(id => id == hero))
            {
                if (affiliation(id) is not { } post || post.ForceId != force) continue;

                bool local = governor == hero && viewer.CityId is { } home && post.CityId == home;
                jurisdiction |= local;
                if (!member && !lord && !local) continue;

                string trend = "—";
                if ((leader || lord || local) && id != hero)
                {
                    int rounds = MarchLedger.OppositionRounds(core, id, bloc.Side);
                    trend = rounds switch
                    {
                        2 when leader => "두 평정 연속 반대 · 이탈 조짐",
                        2 => "이탈 조짐",
                        1 when leader => "최근 평정에서 이견을 보임",
                        _ => "특이 동향 없음"
                    };
                }

                rows.Add(new(id == bloc.Leader ? "수장" : "일원", name(id),
                    post.CityId is { } place ? city(place) : "—", trend,
                    id == hero ? "본인" : local ? "관할" : "—"));
            }

            bool detail = leader || lord || jurisdiction;
            string influence = bloc.Influence switch
            {
                < 5 => "미미", < 15 => "약소", < 30 => "보통", < 50 => "강대", _ => "압도적"
            };

            string mood = bloc.Satisfaction switch
            {
                -3 => "적대", < 0 => "불만", 0 => "보통", 3 => "신임", _ => "만족"
            };

            if (detail)
            {
                influence += $" {bloc.Influence:0.#}%";
                mood += $" ({bloc.Satisfaction:+0;-0;0})";
            }

            overview.Add(new(leader ? "수장" : member ? "소속" : jurisdiction ? "관할" : "—",
                title, influence, purpose, detail || member ? mood : "비공개"));
            string scope = member || lord ? "구성원" : "관할 무장";
            foreach (var chunk in rows.Chunk(ForceDetailsTab.RowsPerPage))
                rosters.Add(new($"{title}  ·  {purpose}  ·  {scope} {rows.Count}명", chunk, true));
        }

        foreach (var chunk in overview.Chunk(ForceDetailsTab.RowsPerPage))
            pages.Add(new($"파벌 일람  ·  {overview.Count}개" +
                (rosters.Count > 0 ? "     일람 뒤에 구성원 명단이 이어집니다" : ""), chunk));
        pages.AddRange(rosters);
        return pages;
    }
}

public sealed partial class SoulMod
{
    private void ShowFactions(byte force, int index)
    {
        if (session == null || World.Protagonist?.GetComponent<OfficerComponent>() is not { } hero ||
            hero.GameObject.GetComponent<OfficerAffiliationComponent>()?.Read() is not { } viewer ||
            viewer.ForceId != force || viewer.RoleId is < 1 or > 7)
        {
            ForceDetailsTab.ShowFactions("파벌 일람", "소속 세력의 파벌만 살펴볼 수 있습니다.", [], 1, false);
            return;
        }

        ushort? governor = viewer.CityId is { } city
            ? World.GetCity(city).GetComponent<CityAffiliationComponent>()?.Read().GovernorId : null;
        var pages = FactionView.Pages(session.Politics, force, hero.Id, viewer, governor,
            id => World.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?.Read(),
            OfficerName, id => World.City(id).Name);
        if (pages.Count == 0)
        {
            ForceDetailsTab.ShowFactions("파벌 일람", "아직 결성된 파벌이 없습니다.", [], 1, false);
            return;
        }

        var page = pages[Math.Min(index, pages.Count - 1)];
        ForceDetailsTab.ShowFactions(page.Title, "", page.Rows, pages.Count, page.Roster);
    }
}
