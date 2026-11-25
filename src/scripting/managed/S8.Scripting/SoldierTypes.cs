namespace S8.Scripting;

public sealed unsafe partial class GameWorld
{
    // 출진 편제의 병종 목록에 붙일 추가 병종(17~20, 게임 표에 있는 것만 붙는다). 병종 번호 목록이 비면 지운다.
    public void SetForceSoldierTypes(byte forceId, IEnumerable<int> soldierTypes)
    {
        uint mask = 0;
        foreach (int type in soldierTypes)
            if (type is >= 17 and <= 20)
                mask |= 1u << (type - 1);
        Native.Call(Operation.SetForceSoldierTypes, forceId, mask);
    }

    public void ClearForceSoldierTypes() => Native.Call(Operation.SetForceSoldierTypes, 0, 0);
}
