using S8.Scripting;

namespace S8.Titles;

// 도시 장수의 분기 임무를 풍운의 우선순위로 나눈다. 게임 값은 TitleWorkPlan 이 읽어 넘긴다.
// 1. 치안: 95 가 될 때까지 붙인다(급하면 여럿).
// 2. 상업 → 개간: 예측 금수지·군량수지가 적자면 흑자가 될 때까지 붙인다(금이 있어야 군량도 사므로 상업이 먼저).
//    보수가 1000 이하면 이 자리에 보수가 먼저 온다(보수를 1000 넘게).
// 3. 건설: 공사 중인 건설 카드에 한 명씩 돌아가며, 정치가 높은 장수부터(카드마다 정원까지).
// 4. 기술: 고급 연구가 열리는 기술(rules.json research.requiredTechnology, 기본 2000)이 될 때까지.
// 5. 비축이 부족한 도시의 상업·개간 한 자리를 먼저 확보하고, 열린 연구 갈래에 고르게 붙인다.
// 6. 보수(급하지 않으면 3명까지).
// 7. 흑자인 상업 → 개간(각 3명까지).
// 8. 남은 장수는 단련: 그 장수의 가장 낮은 능력(같으면 카드 왼쪽, 통솔부터).
//    단련을 여는 보주가 없으면 단련은 헛일이므로, 더 올릴 수 있는 임무에 한 명씩 돌아가며 붙인다.
// 임명은 단련까지 합쳐 도시 한도(12)를 넘지 않는다. 한도 밖의 장수는 명령이 없다.
// 장수 한 명의 예측은 게임의 카드처럼 분기 세 번 실행 몫이고, 값의 상한을 넘겨 셈하지 않는다.
public sealed record WorkOfficer(ushort Id, IReadOnlyList<int> Gains, IReadOnlyList<int> Stats, int Research);

// Values·Limits 는 CityWork 번호(1~5) 차례, Gains·Stats 와 같이 0 번은 비운다(Stats 는 0~4 통솔·무력·지력·정치·매력).
// GoldBalance·GrainBalance 는 상업·개발이 그만큼 더 오를 때의 예측 수지다. ResearchRooms 는 갈래마다 더 붙일 수 있는 수.
// UrgentStock 은 재고가 바닥난 것을 만드는 준비 갈래다: 연구보다 먼저 장수를 받는다.
// ConstructionRooms 는 공사 중인 건설 카드(0~4)마다 더 붙일 수 있는 수.
public sealed record WorkCity(
    IReadOnlyList<int> Values, IReadOnlyList<int> Limits, Func<int, int> GoldBalance, Func<int, int> GrainBalance,
    int OrderLimit, IReadOnlyDictionary<ResearchTrack, int> ResearchRooms,
    IReadOnlySet<ResearchTrack>? UrgentStock = null, IReadOnlyDictionary<int, int>? ConstructionRooms = null,
    IReadOnlyList<CityWork>? ReserveNeeds = null, bool TrainingOpen = true);

// Research·Construction 몫은 게임에는 기술 임무다(연구·건설이 그 임무에 얹힌다).
public readonly record struct WorkAssignment(ushort Officer, CityWork Work, WorkTraining Training,
    ResearchTrack? Research = null, int? Construction = null);

public static class WorkPlan
{
    public const int OrderTarget = 95, RepairLow = 1000, QuarterRuns = 3, CalmCap = 3;

    // 연구 문턱 설정을 따른다: 낮추면 기술 대신 연구로 일찍 가고, 높이면 그 문턱까지 기술을 올려 연구가 열린다.
    public static long TechnologyTarget => SchemeWorkshop.RequiredTechnology;

    public static IReadOnlyList<CityWork> ReserveNeeds(long gold, long grain, long troops, bool canTrade, bool canFarm)
    {
        var needs = new List<CityWork>(2);
        if (gold < ForceOutlook.GoldPerCity && canTrade)
            needs.Add(CityWork.Commerce);
        if (grain < troops && canFarm)
            needs.Add(CityWork.Farming);

        return needs;
    }

    public static IReadOnlyList<WorkAssignment> Plan(WorkCity city, IReadOnlyList<WorkOfficer> officers)
    {
        var free = officers.ToList();
        var result = new List<WorkAssignment>();
        var planned = new int[6];
        var count = new int[6];

        int Room(CityWork work) => city.Limits[(int)work] - city.Values[(int)work] - planned[(int)work];
        int Reached(CityWork work) => city.Values[(int)work] + planned[(int)work];
        bool Open() => free.Count > 0 && result.Count < city.OrderLimit;

        // 그 임무를 가장 잘하는 남은 장수 하나를 붙인다. 올릴 것이 없으면 false.
        bool Take(CityWork work)
        {
            if (!Open() || Room(work) <= 0)
                return false;

            var best = free.OrderByDescending(officer => officer.Gains[(int)work])
                .ThenBy(officer => officer.Id).First();
            if (best.Gains[(int)work] <= 0)
                return false;

            free.Remove(best);
            result.Add(new(best.Id, work, WorkTraining.None));
            planned[(int)work] = Math.Min(planned[(int)work] + best.Gains[(int)work] * QuarterRuns,
                city.Limits[(int)work] - city.Values[(int)work]);
            ++count[(int)work];

            return true;
        }

        void Fill(CityWork work, Func<bool> needed)
        {
            while (needed() && Take(work)) { }
        }

        bool goldShort = city.GoldBalance(0) < 0, grainShort = city.GrainBalance(0) < 0;
        bool repairLow = city.Values[(int)CityWork.Repair] <= RepairLow;

        Fill(CityWork.PublicOrder, () => Reached(CityWork.PublicOrder) < OrderTarget);
        if (repairLow)
            Fill(CityWork.Repair, () => Reached(CityWork.Repair) <= RepairLow);
        Fill(CityWork.Commerce, () => city.GoldBalance(planned[(int)CityWork.Commerce]) < 0);
        Fill(CityWork.Farming, () => city.GrainBalance(planned[(int)CityWork.Farming]) < 0);

        var builds = (city.ConstructionRooms ?? new Dictionary<int, int>()).Where(room => room.Value > 0)
            .ToDictionary(room => room.Key, room => room.Value);
        while (builds.Count > 0 && Open())
            foreach (int card in builds.Keys.Order().ToArray())
            {
                if (!Open())
                    break;

                var best = free.OrderByDescending(officer => officer.Stats[3]).ThenBy(officer => officer.Id).First();
                free.Remove(best);
                result.Add(new(best.Id, CityWork.Technology, WorkTraining.None, Construction: card));
                if (--builds[card] == 0)
                    builds.Remove(card);
            }

        Fill(CityWork.Technology, () => Reached(CityWork.Technology) < TechnologyTarget);

        if (city.ReserveNeeds is { Count: > 0 } needs && !needs.Any(work => count[(int)work] > 0))
            foreach (var work in needs)
                if (Take(work))
                    break;

        // 고급 연구: 바닥난 재고의 준비 → 연구(비책·방책·기법) → 준비 차례로, 같은 차례 안에서는 갈래를 돌며
        // 한 명씩, 연구 기여가 큰 장수부터.
        int Tier(ResearchTrack track) =>
            city.UrgentStock?.Contains(track) == true ? 0 : track.IsStock() ? 2 : 1;
        var rooms = city.ResearchRooms.Where(room => room.Value > 0).ToDictionary(room => room.Key, room => room.Value);

        foreach (var tier in rooms.Keys.GroupBy(Tier).OrderBy(group => group.Key))
        {
            var open = tier.OrderBy(track => track).ToList();
            while (open.Count > 0 && Open())
                foreach (var track in open.ToArray())
                {
                    if (!Open())
                        break;

                    var best = free.OrderByDescending(officer => officer.Research)
                        .ThenBy(officer => officer.Id).First();
                    free.Remove(best);
                    result.Add(new(best.Id, CityWork.Technology, WorkTraining.None, track));
                    if (--rooms[track] == 0)
                        open.Remove(track);
                }
        }

        Fill(CityWork.Repair, () => count[(int)CityWork.Repair] < CalmCap);
        if (!goldShort)
            Fill(CityWork.Commerce, () => count[(int)CityWork.Commerce] < CalmCap);
        if (!grainShort)
            Fill(CityWork.Farming, () => count[(int)CityWork.Farming] < CalmCap);

        if (!city.TrainingOpen)
        {
            CityWork[] extra =
                [CityWork.Commerce, CityWork.Farming, CityWork.Repair, CityWork.Technology, CityWork.PublicOrder];
            while (extra.Count(Take) > 0) { }
            return result;
        }

        foreach (var officer in free.ToArray())
        {
            if (!Open())
                break;

            int lowest = Enumerable.Range(0, 5).OrderBy(stat => officer.Stats[stat]).ThenBy(stat => stat).First();
            free.Remove(officer);
            result.Add(new(officer.Id, CityWork.None, (WorkTraining)(lowest + 1)));
        }

        return result;
    }
}
