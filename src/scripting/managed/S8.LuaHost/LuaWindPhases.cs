using MoonSharp.Interpreter;
using S8.Scripting;

namespace S8.LuaHost;

// 풍운의 「밤이 됨」「새벽이 됨」. 밤은 휴양에서 야간 활동을 고른 때, 새벽은 야간 평정을 마치고 도시로 나온 때다.
// 두 신호 모두 화면이 바뀌는 도중에 오므로, 플레이어가 도시를 조작할 수 있게 된 때 이 모드의 차례에서 실행한다.
// 밤이나 새벽에 저장한 세이브를 불러올 때는 다시 오지 않는다.
public sealed partial class LuaMod
{
    private const string WindNight = "mod_p_wind_night", WindDawn = "mod_p_wind_dawn";

    // 풍운이 새벽을 시작할 때 부르는 함수를 두는 이름(S8.Titles/WindCodes.cs 의 DawnSignal 과 같다).
    private const string WindDawnSignal = "s8.pungun.dawn.v1";

    private sealed record WindPhase(string Name, ulong Session, GameDate Date);

    private readonly List<(string Phase, string Id, DynValue Function)> windEffects = [];
    private readonly List<(string Phase, DynValue Function)> windEvents = [];
    private WindPhase? windPhase;
    private bool hearsWind;

    private void AddWindEffect(string phase, string id, DynValue function)
    {
        if (function.IsNil())
            return;
        if (function.Type != DataType.Function)
            throw new ArgumentException($"{phase}: 함수가 필요합니다.");
        windEffects.Add((phase, id, function));
        HearWind();
    }

    private void AddWindEvent(string phase, DynValue function)
    {
        windEvents.Add((phase, function));
        HearWind();
    }

    private void HearWind()
    {
        if (hearsWind)
            return;
        hearsWind = true;
        World.CityRestConfirmed += OnCityRest;
        World.PlayerReady += RunWindPhase;
        AppDomain.CurrentDomain.SetData(WindDawnSignal,
            Delegate.Combine(AppDomain.CurrentDomain.GetData(WindDawnSignal) as Action, (Action)OnWindDawn));
    }

    private void ForgetWind()
    {
        if (hearsWind)
        {
            World.CityRestConfirmed -= OnCityRest;
            World.PlayerReady -= RunWindPhase;
            AppDomain.CurrentDomain.SetData(WindDawnSignal,
                Delegate.Remove(AppDomain.CurrentDomain.GetData(WindDawnSignal) as Action, (Action)OnWindDawn));
        }

        hearsWind = false;
        windPhase = null;
        windEffects.Clear();
        windEvents.Clear();
    }

    private void OnCityRest(bool night)
    {
        if (night)
            WaitWindPhase(WindNight);
    }

    private void OnWindDawn() => WaitWindPhase(WindDawn);

    private void WaitWindPhase(string name)
    {
        // 새벽 신호는 풍운의 처리 안에서 온다. 여기서 난 오류가 풍운을 멈추게 하지 않는다.
        try
        {
            World.RefreshSession();
            if (World.Date is not { } date)
                return;
            windPhase = new(name, World.SessionId, date);
            World.RequestPlayerReady();
        }
        catch (Exception error) { Log($"오류: {name} 준비 {error.Message}"); }
    }

    private void RunWindPhase()
    {
        if (windPhase is not { } phase)
            return;
        // 기다리는 사이 다른 세이브를 불러왔거나 달이 넘어갔으면 버린다.
        if (phase.Session != World.SessionId || World.Date != phase.Date)
        {
            windPhase = null;
            return;
        }
        if (World.PlayerReadyPlace != PlayerReadyPlace.City)
        {
            World.RequestPlayerReady();
            return;
        }
        windPhase = null;

        foreach (var (name, function) in windEvents.ToArray())
        {
            if (name != phase.Name)
                continue;
            var t = new Table(script);
            t["year"] = (double)phase.Date.Year;
            t["month"] = (double)phase.Date.Month;
            Invoke(function, DynValue.NewTable(t));
        }

        var effects = windEffects.Where(effect => effect.Phase == phase.Name)
            .Select(effect => (effect.Id, effect.Function)).ToList();
        if (effects.Count != 0)
            RunHolders(effects, phase.Date, phase.Name == WindNight ? "밤이 됨" : "새벽이 됨");
    }
}
