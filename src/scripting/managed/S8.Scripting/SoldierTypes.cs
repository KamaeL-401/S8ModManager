namespace S8.Scripting;

public sealed unsafe partial class GameWorld
{
    // 출진 편제의 병종 목록에 붙일 추가 병종(hid.dll 의 17~20, 모드의 21~29; 표에 있는 것만 붙는다). 병종 번호 목록이 비면 지운다.
    public void SetForceSoldierTypes(byte forceId, IEnumerable<int> soldierTypes)
    {
        uint mask = 0;
        foreach (int type in soldierTypes)
            if (type is >= 17 and <= 29)
                mask |= 1u << (type - 1);
        Native.Call(Operation.SetForceSoldierTypes, forceId, mask);
    }

    public void ClearForceSoldierTypes() => Native.Call(Operation.SetForceSoldierTypes, 0, 0);

    // 내정 치안이 ceiling 미만일 때 오른 양에 percent% 를 더한다(더한 몫은 ceiling 까지). percent 0 이면 지운다.
    public void SetForcePublicOrderBonus(byte forceId, int percent, int ceiling) =>
        Native.Call(Operation.SetForcePublicOrderBonus, forceId, Math.Clamp(percent, 0, 100) | (Math.Clamp(ceiling, 0, 100) << 8));

    public void ClearForcePublicOrderBonus() => Native.Call(Operation.SetForcePublicOrderBonus, 0, 0);

    // 수비전에서 이 세력의 방어시설이 받는 피해를 percent% 줄인다(0 이면 지운다).
    public void SetForceBuildingGuard(byte forceId, int percent) =>
        Native.Call(Operation.SetForceBuildingGuard, forceId, Math.Clamp(percent, 0, 90));

    public void ClearForceBuildingGuard() => Native.Call(Operation.SetForceBuildingGuard, 0, 0);
}
