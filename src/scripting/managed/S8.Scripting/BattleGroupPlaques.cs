using System.Text;

namespace S8.Scripting;

// 고정 명판과 전투 지도 장식은 게임에 넘길 형식 그대로 읽어 여러 부대장이 공유한다.
public sealed class BattleGroupImage
{
    internal readonly byte[] Data;

    public BattleGroupImage(Stream source, int length, string name = "")
    {
        Data = new byte[checked(sizeof(int) + length + Encoding.Unicode.GetByteCount(name) + sizeof(char))];
        BitConverter.TryWriteBytes(Data, length);
        source.ReadExactly(Data.AsSpan(sizeof(int), length));
        Encoding.Unicode.GetBytes(name, Data.AsSpan(sizeof(int) + length));
    }
}

public sealed unsafe partial class GameWorld
{
    public const ushort BattleGroupDefaultPlaque = 0xFFFF;

    public bool SetBattleGroupPlaque(ushort officer, BattleGroupImage image) =>
        SendBattleGroupImage(officer, 0, image.Data);

    public bool SetPreparedBattleGroupMark(ushort officer, BattleGroupImage frame, BattleGroupImage panel) =>
        SendBattleGroupImage(officer, 1, frame.Data) & SendBattleGroupImage(officer, 2, panel.Data);

    private static bool SendBattleGroupImage(ushort officer, long kind, byte[] data)
    {
        fixed (byte* bytes = data)
            return Native.Call(Operation.SetBattleGroupPlaque, officer, kind, bytes, (uint)data.Length) == 0;
    }

    // 출진 부대 상세 화면의 부대장 이름 아래 명판(그림 G1T 와 그 위 이름). officer 가 BattleGroupDefaultPlaque 면
    // 명판을 따로 받지 않은 부대장 모두의 것이다. 누르면 ScriptEvent.BattleGroupPlaqueClicked(owner = 부대장)가 온다.
    public bool SetBattleGroupPlaque(ushort officer, byte[] picture, string name)
    {
        var data = new byte[checked(4 + picture.Length + Encoding.Unicode.GetByteCount(name) + sizeof(char))];
        BitConverter.TryWriteBytes(data, picture.Length);
        picture.CopyTo(data, 4);
        Encoding.Unicode.GetBytes(name, data.AsSpan(4 + picture.Length));

        return SendBattleGroupImage(officer, 0, data);
    }

    // 전투맵 표시: 지도 위 부대 번호표의 테두리(128 x 128 G1T)와 양쪽 정보판의 장식(512 x 512 BGRA G1T).
    // 그 부대장이 이끄는 부대에만 그려진다. ClearBattleGroupPlaques 가 함께 지운다.
    public bool SetBattleGroupMark(ushort officer, byte[] numberFrame, byte[] panelOrnament) =>
        SetBattleGroupMark(officer, 1, numberFrame) & SetBattleGroupMark(officer, 2, panelOrnament);

    private bool SetBattleGroupMark(ushort officer, long kind, byte[] picture)
    {
        var data = new byte[4 + picture.Length + sizeof(char)];
        BitConverter.TryWriteBytes(data, picture.Length);
        picture.CopyTo(data, 4);

        return SendBattleGroupImage(officer, kind, data);
    }

    // 그 부대장의 전투맵 표시를 지운다.
    public void ClearBattleGroupMark(ushort officer)
    {
        Native.Call(Operation.SetBattleGroupPlaque, officer, 1, null, 0);
        Native.Call(Operation.SetBattleGroupPlaque, officer, 2, null, 0);
    }

    // 그 부대장의 명판을 지운다(기본 명판으로 돌아간다).
    public void ClearBattleGroupPlaque(ushort officer) =>
        Native.Call(Operation.SetBattleGroupPlaque, officer, 0, null, 0);

    // 모든 명판을 지운다. 기본 명판도 없으므로 명판이 보이지 않는다.
    public void ClearBattleGroupPlaques() => Native.Call(Operation.SetBattleGroupPlaque, 0xFFFFFFFFUL, 0, null, 0);
}
