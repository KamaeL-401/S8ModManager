using System.Text.Json;
using S8.Titles;

// 부상병: 생기는 수, 주인 가리기, 달마다의 복귀, 치유.
internal static class WoundedChecks
{
    private const byte Us = 1, Them = 2;

    private static void Expect(bool condition, string message)
    {
        if (!condition)
            throw new InvalidOperationException(message);
    }

    public static int Run()
    {
        int checks = 0;
        byte? Holder(ushort city) => city == 10 || city == 11 ? Us : city == 20 ? Them : null;

        // 잃은 병사의 30%가 부상병이 되고, 전멸한 부대와 피해가 없는 부대는 남기지 않는다
        Expect(Wounded.From(10000, 6000) == 1200 && Wounded.From(10000, 0) == 0 && Wounded.From(8000, 8000) == 0,
            "부대가 돌아올 때 생기는 부상병 수가 다릅니다.");
        checks += 1;

        // 돌아온 부상병은 전투가 끝난 뒤 그 도시를 가진 세력의 것이 된다
        var pending = Wounded.Add(Wounded.Add(WoundedState.Empty, 10, 1200), 10, 300);
        Expect(Wounded.Total(pending, Us) == 0 && Wounded.Total(Wounded.Settle(pending, Holder), Us) == 1500,
            "주인을 가리기 전의 부상병이 세력에 잡히거나, 가린 뒤에 잡히지 않습니다.");
        var settled = Wounded.Settle(Wounded.Add(pending, 20, 500), Holder);
        Expect(Wounded.Of(settled, 10, Us) == 1500 && Wounded.Of(settled, 20, Them) == 500 &&
            settled.Pending.Count == 0,
            "부상병이 돌아간 도시의 세력에 쌓이지 않았습니다.");

        // 도시를 빼앗은 쪽의 부상병이 들어오면 앞 주인이 남긴 것은 사라진다
        var taken = Wounded.Settle(Wounded.Add(settled, 20, 400), city => city == 20 ? Us : Holder(city));
        Expect(Wounded.Of(taken, 20, Us) == 400 && Wounded.Of(taken, 20, Them) == 0,
            "빼앗긴 도시에 앞 주인의 부상병이 남았습니다.");
        checks += 3;

        // 달마다 30%가 돌아오고, 100명 아래로 남으면 한꺼번에 돌아온다. 주인이 바뀐 도시의 것은 버린다
        var (month1, back1) = Wounded.Recover(settled, Holder);
        Expect(back1[10] == 450 && back1[20] == 150 && Wounded.Of(month1, 10, Us) == 1050,
            "달이 바뀔 때 돌아오는 부상병 수가 다릅니다.");
        var small = Wounded.Settle(Wounded.Add(WoundedState.Empty, 11, 250), Holder);
        var (month2, back2) = Wounded.Recover(small, Holder);
        var (month3, back3) = Wounded.Recover(month2, Holder);
        var (month4, back4) = Wounded.Recover(month3, Holder);
        Expect(back2[11] == 100 && back3[11] == 100 && back4[11] == 50 && month4.Cities.Count == 0,
            "적게 남은 부상병이 한꺼번에 돌아오지 않습니다.");
        var (lost, backLost) = Wounded.Recover(settled, city => city == 10 ? Them : Holder(city));
        Expect(!backLost.ContainsKey(10) && Wounded.Of(lost, 10, Us) == 0 && Wounded.Of(lost, 10, Them) == 0,
            "주인이 바뀐 도시의 부상병이 남거나 돌아왔습니다.");
        checks += 3;

        // 독천: 걸린 세력의 도시만 나았을 몫이 돌아오지 않고 죽는다
        var (poisonedState, backPoison) = Wounded.Recover(settled, Holder, force => force == Us);
        Expect(!backPoison.ContainsKey(10) && backPoison[20] == 150 && Wounded.Of(poisonedState, 10, Us) == 1050,
            "독천에 걸린 세력의 부상병이 돌아왔거나 줄지 않았습니다.");
        checks += 1;

        // 치유: 그 세력의 부상병만 모두 돌아온다
        var (healed, backHeal) = Wounded.Heal(Wounded.Add(settled, 11, 200), Us, Holder);
        Expect(backHeal[10] == 1500 && backHeal[11] == 200 && !backHeal.ContainsKey(20) &&
               Wounded.Total(healed, Us) == 0 && Wounded.Of(healed, 20, Them) == 500,
            "치유가 자기 세력의 부상병만 모두 돌려보내지 않았습니다.");
        Expect(SchemeEffects.Find(SchemeEffects.Heal) is { Target: TimedTarget.Self, Months: 0, Counter: null } &&
               !SchemeEffects.BeforeBattle(SchemeEffects.Heal),
            "치유가 기간 없는 자기 세력용 비책이 아닙니다.");
        checks += 2;

        // 독천 3개월: 건 달부터 세 달 동안 걸려 있어, 그 세 달이 끝날 때의 회복 세 번을 막는다(회복은 끝난 달로 셈한다)
        const int cast = 2382;
        var poison = SchemeEffects.Find(SchemeEffects.Poison)!;
        var cursed = new[] { new ActiveEffect(SchemeEffects.Poison, Them, Us, 20, [10], cast + poison.Months - 1) };
        Expect(poison.Months == 3 && Enumerable.Range(cast, 4).Select(ended =>
                SchemeEffects.IsUnder(cursed, SchemeEffects.Poison, Us, ended))
                .SequenceEqual([true, true, true, false]),
            "독천이 건 달부터 세 번의 회복을 막지 않습니다.");
        checks += 1;

        // 저장 왕복
        var loaded = JsonSerializer.Deserialize<WoundedState>(JsonSerializer.Serialize(Wounded.Add(settled, 11, 70)))!;
        Expect(Wounded.Of(loaded, 10, Us) == 1500 && loaded.Pending["11"] == 70, "저장 뒤 불러온 부상병이 다릅니다.");
        checks += 1;

        return checks;
    }
}
