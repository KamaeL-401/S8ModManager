using S8.Scripting;

namespace S8.Titles;

// 부상병: 전투에서 돌아오는 부대마다 잃은 병사의 일부를 도시에 남기고, 달마다 나은 만큼 병역인구에 넣는다.
// 규칙은 Wounded 에 있다. 치유지책(SchemeEffects.Heal)은 한꺼번에 병력으로 되돌린다. 화면에는 보여 주지 않는다.
public sealed partial class TitleMod
{
    private const string WoundedKey = "s8.pungun.wounded.v1";

    private void RegisterWounded()
    {
        World.UnitReturned += OnWoundedUnitReturned;
        World.BattleReplayStarting += SettleWoundedBeforeReplay;
    }

    private void UnregisterWounded()
    {
        World.UnitReturned -= OnWoundedUnitReturned;
        World.BattleReplayStarting -= SettleWoundedBeforeReplay;
    }

    private WoundedState LoadWounded() => World.SaveData.Get<WoundedState>(WoundedKey) ?? WoundedState.Empty;

    // 이미 끝난 전투의 부상병까지 주인을 가린 상태. 전투가 정산되는 도중에는 부르지 않는다.
    private WoundedState SettledWounded()
    {
        var state = LoadWounded();
        var settled = Wounded.Settle(state, CityForce);
        if (!ReferenceEquals(settled, state))
            World.SaveData.Set(WoundedKey, settled);

        return settled;
    }

    private int WoundedOf(byte force) => Wounded.Total(SettledWounded(), force);

    private void OnWoundedUnitReturned(UnitReturnInfo unit)
    {
        int count = Wounded.From(unit.Deployed, unit.Survivors);
        if (count <= 0)
            return;

        World.SaveData.Set(WoundedKey, Wounded.Add(LoadWounded(), unit.City, count));
        ProbeSchemeBattle($"부상병: 도시 {unit.City} 출진 {unit.Deployed} 생존 {unit.Survivors} 부상 {count}");
    }

    // 다음 전투의 결과가 적용되기 전: 앞 전투로 바뀐 도시의 주인이 이제 정해져 있다.
    private void SettleWoundedBeforeReplay(BattleReplayInfo _) => SettledWounded();

    // 막 끝난 달의 회복. OnSchemeMonth 가 달을 넘기고 끝난 효과를 지우기 전에 부른다.
    private void RecoverWounded()
    {
        var active = activeEffects;
        int month = SchemeMonth();
        var poisoned = new HashSet<byte>();
        ProbeSchemeBattle(
            $"달 {month} 효과 {string.Join(" ", active.Select(e => $"{e.Scheme}:{e.Force}>{e.Target}~{e.Until}"))}");
        ReturnWounded(Wounded.Recover(LoadWounded(), CityForce, force =>
            SchemeEffects.IsUnder(active, SchemeEffects.Poison, force, month) && (poisoned.Add(force) || true)),
            toTroops: false);
        if (poisoned.Count > 0)
            ProbeSchemeBattle($"독천: 세력 {string.Join(",", poisoned)}의 부상병이 낫지 못하고 죽음");
    }

    // 치유지책. 돌아온 병사 수를 돌려준다.
    private int HealWounded(byte force) => ReturnWounded(Wounded.Heal(LoadWounded(), force, CityForce), toTroops: true);

    private int ReturnWounded((WoundedState State, IReadOnlyDictionary<ushort, int> Recovered) result, bool toTroops)
    {
        World.SaveData.Set(WoundedKey, result.State);
        foreach (var (city, count) in result.Recovered)
        {
            if (toTroops)
                World.City(city).Troops += count;
            else
                World.City(city).Conscripts += count;
        }

        if (result.Recovered.Count > 0)
            ProbeSchemeBattle($"부상병 {(toTroops ? "병력 복귀" : "병역인구 편입")}: " +
                string.Join(", ",
                    result.Recovered.Select(pair =>
                        $"{pair.Key}:{pair.Value}→{(toTroops ? World.City(pair.Key).Troops : World.City(pair.Key).Conscripts)}")));
        return result.Recovered.Values.Sum();
    }
}
