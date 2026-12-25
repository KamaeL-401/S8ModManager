namespace S8.Scripting;

// 하대(Down)·대등(Level)·공대(Up).
public enum SpeechLevel { Down, Level, Up }

public enum PracticeResult { Failed = 0, Won = 1, Lost = 2, Refused = 3 }

// 원본 교류 대련·토론. 주인공과 상대 사이에 연다. 행동력 차감·보상·기록은 원본이 한다.
public static unsafe class Practice
{
    // 주인공이 치를 행동력. 읽지 못하면 -1.
    public static int Cost(ushort rival, bool debate)
    {
        long cost = Native.Call(Operation.StartPractice, rival, (debate ? 1 : 0) | 2);
        return cost >= 0 ? (int)cost : -1;
    }

    // 원본 대련·토론 수락 판정만 본다. 행동력·대사·기록은 건드리지 않는다.
    // anyone: 원본이 신분 때문에 거절하는 인물(현자 등)도 상대로 받는다.
    public static bool WouldAccept(ushort rival, bool debate, bool anyone = false) =>
        Native.Call(Operation.StartPractice, rival, (debate ? 1 : 0) | 4 | (anyone ? 16 : 0)) == 1;

    // 게임 작업 안(World.PlayerReady)에서만. 승부가 끝날 때까지 기다린다.
    // quiet: 원본의 수락·마무리 대사, 명성 외 보상(경험·친밀), 행동력 차감, 승패 기록을 건너뛰고 승부 장면만 연다.
    // 원작 장면 명령 800 으로 대사 도중 단기접전. 1 이김, 2 짐, 3 무승부, 10 이상은 못 엶(10 작업 없음, 11 장면기 없음, 12 안 열림).
    public static long SceneDuel(ushort rival) => Native.Call(Operation.SceneDuel, rival, 0);

    public static bool SetSceneAssassin(ushort rival, bool active) =>
        Native.Call(Operation.SceneAssassin, rival, active ? 1 : 0) == 1;

    public static bool PrepareAssassin(ushort rival, ushort hero) =>
        Native.Call(Operation.SceneAssassin, rival, 1 | (hero << 1)) == 1;

    public static PracticeResult Start(ushort rival, bool debate, bool quiet = false, bool anyone = false)
    {
        long result =
            Native.Call(Operation.StartPractice, rival, (debate ? 1 : 0) | (quiet ? 8 : 0) | (anyone ? 16 : 0));
        return result is >= 1 and <= 3 ? (PracticeResult)result : PracticeResult.Failed;
    }
}

// 낮 교류 명령띠의 모드 단추 「약속」. 눌리면 PlayerReady 가 PlayerReadyPlace.Exchange 로 온다.
public static unsafe class ExchangeCommand
{
    public static void SetEnabled(bool enabled) => Native.Call(Operation.ExchangeCommand, 0, enabled ? 1 : 2);

    // 지금(마지막으로 「약속」을 누른) 교류 상대 번호. 없으면 0.
    public static ushort Rival => (ushort)Native.Call(Operation.ExchangeCommand, 0, 0);

    // 「약속」 단추 막기: 막으면 교류 화면의 단추가 비활성이 된다(떠 있는 화면에도 다음 갱신에 적용).
    public static void SetBlocked(bool blocked) => Native.Call(Operation.ExchangeCommand, blocked ? 1UL : 0, 5);

    // 「약속」 단추의 상태별 그림 여섯 장(G1T, 상태 0~5). 판에 가득 채워 그려진다. 한 번만 받는다.
    public static bool SetPictures(IReadOnlyList<byte[]> pictures)
    {
        if (pictures.Count != 6)
            return false;

        var buffer = new List<byte>();
        foreach (var picture in pictures)
        {
            buffer.AddRange(BitConverter.GetBytes(picture.Length));
            buffer.AddRange(picture);
        }

        byte[] data = buffer.ToArray();
        fixed (byte* pointer = data)
            return Native.Call(Operation.ExchangeCommand, 0, 4, pointer, (uint)data.Length) == 0;
    }

    // 원본 대사 분기와 같은 말투: 말하는 쪽이 윗사람이면 하대, 아랫사람이면 공대, 그 밖은 대등.
    public static SpeechLevel Speech(ushort speaker, ushort listener) =>
        Native.Call(Operation.ExchangeCommand, (ulong)speaker | (ulong)listener << 16, 3) switch
        {
            0 => SpeechLevel.Down,
            1 => SpeechLevel.Up,
            _ => SpeechLevel.Level
        };
}

// 화자가 바뀌는 여러 줄(최대 10)을 원본 교류 대화 창 하나로 띄우고 닫힐 때까지 기다린다. 게임 작업 안에서만.
public static unsafe class TalkLines
{
    public static bool Show(params (ushort Speaker, string Text)[] lines) => Send(false, lines);

    // 마지막 줄 뒤 창을 닫지 않는다. 곧바로 TalkChoice.Ask 로 질문을 얹을 때 쓴다(다음 Show 가 닫는다).
    public static bool ShowKeep(params (ushort Speaker, string Text)[] lines) => Send(true, lines);

    private static bool Send(bool keep, (ushort Speaker, string Text)[] lines)
    {
        var buffer = new List<byte>();
        foreach (var (speaker, text) in lines)
        {
            buffer.AddRange(BitConverter.GetBytes(speaker));
            buffer.AddRange(BitConverter.GetBytes(checked((ushort)text.Length)));
            buffer.AddRange(System.Text.Encoding.Unicode.GetBytes(text));
        }

        byte[] data = buffer.ToArray();
        fixed (byte* pointer = data)
            return Native.Call(Operation.ShowTalkLines, 0, keep ? 1 : 0, pointer, (uint)data.Length) > 0;
    }
}

// 대화 장면 위 원본 질문 띠와 가로 단추 2~3개. 게임 작업 안에서만. 고른 단추 번호(0부터), 고르지 않으면 -1.
public static unsafe class TalkChoice
{
    public static int Ask(string question, params string[] labels)
    {
        var buffer = new List<byte>();
        buffer.AddRange(BitConverter.GetBytes(checked((ushort)labels.Length)));

        foreach (var text in labels.Prepend(question))
        {
            buffer.AddRange(BitConverter.GetBytes(checked((ushort)text.Length)));
            buffer.AddRange(System.Text.Encoding.Unicode.GetBytes(text));
        }

        byte[] data = buffer.ToArray();
        fixed (byte* pointer = data)
            return (int)Native.Call(Operation.AskTalkChoice, 0, 0, pointer, (uint)data.Length);
    }
}

// 원본 「기라성」 장면의 기재 고르기 창. 게임 작업 안에서만. 기재가 바뀌었으면 참.
public static unsafe class TalentPick
{
    public static bool Show(ushort officer) => Native.Call(Operation.PickTalent, officer, 0) == 1;
}

// 장수가 머무는 도시(장수 +0x20)를 바꾼다. 도시 장수 목록은 이 칸만 보고 거른다. 앞 도시 번호를 돌려준다(없으면 0, 실패 -1).
public static unsafe class OfficerStay
{
    public static int Move(ushort officer, ushort city)
    {
        long previous = Native.Call(Operation.SetOfficerCity, officer, city);
        return previous >= 0 ? (int)previous : -1;
    }
}

// 원작 장면 명령으로 장수 운명을 바꾼다(사망 750·신분 720·부부 풀기 675). 성공하면 true.
public static unsafe class OfficerFate
{
    public static bool Kill(ushort officer) => Native.Call(Operation.OfficerFate, officer, 1L << 16) == 1;
    public static bool SetRole(ushort officer, byte role) =>
        Native.Call(Operation.OfficerFate, officer, (2L << 16) | role) == 1;
    public static bool Divorce(ushort officer, ushort spouse) =>
        Native.Call(Operation.OfficerFate, officer, (3L << 16) | spouse) == 1;

    // 전체 장수 목록에 올린다(이미 있으면 그대로). 여기 없으면 도시가 있어도 도시의 장수로 나오지 않는다.
    public static bool Enlist(ushort officer) => Native.Call(Operation.OfficerFate, officer, 4L << 16) == 1;
}

// 「중원의 논객」 현자 효과용 장수 칸.
public static unsafe class SageOfficer
{
    // 원본 연명 표식(사망 연도 +20년). 켜져 있으면 다시 늘릴 수 없다.
    public static bool HasLongevity(ushort officer) => Native.Call(Operation.SageOfficer, officer, 0) == 1;
    public static bool GrantLongevity(ushort officer) => Native.Call(Operation.SageOfficer, officer, 1) == 1;

    // 주인공의 자식인가(아버지·어머니 칸).
    public static bool IsProtagonistChild(ushort officer) => Native.Call(Operation.SageOfficer, officer, 2) == 1;

    // 행동력 상한(원본 0x16F6330). 못 읽으면 -1.
    public static int ActionPointCap(ushort officer) => (int)Native.Call(Operation.SageOfficer, officer, 13);
}

public static unsafe class SageGrowth
{
    // 다섯 능력 경험치를 원본 명령 621 단계 3(각 100)으로 더한다. 상한을 지키고 등장 전 장수는 원본이 건너뛴다.
    public static void Train(ushort officer)
    {
        for (int kind = 3; kind <= 7; ++kind)
            Native.Call(Operation.SageOfficer, officer, kind);
    }

    // ability(1~5) 능력 경험치를 amount 만큼(25 단위로 내림) 원본 621 경로로 더한다. 상한은 원본이 지킨다.
    public static void AddExperience(ushort officer, int ability, int amount)
    {
        if (ability is < 1 or > 5)
            return;
        for (; amount >= 100; amount -= 100)
            Native.Call(Operation.SageOfficer, officer, ability + 2);
        for (; amount >= 25; amount -= 25)
            Native.Call(Operation.SageOfficer, officer, ability + 7);
    }
}

// 장수의 소지 명품(번호·종류·이름). Release 는 그 장수의 명품을 주인 없음으로 돌린다(원본 소유자 바꾸기).
// Ability 는 명품이 올리는 능력(1~5 통솔·무력·지력·정치·매력, 0 없음), Amount 는 그 수치.
public readonly record struct OwnedItem(ushort Id, ushort Kind, string Name, byte Ability = 0, byte Amount = 0);

public static unsafe class OfficerItems
{
    public static List<OwnedItem> List(ushort officer)
    {
        var items = new List<OwnedItem>();
        Read(officer, items, null);
        return items;
    }

    public static bool HasAnyKind(ushort officer, IReadOnlySet<ushort> kinds) =>
        Read(officer, null, kinds);

    private static bool Read(ushort officer, List<OwnedItem>? items, IReadOnlySet<ushort>? kinds)
    {
        const int capacity = 200 * 70;
        var buffer = System.Buffers.ArrayPool<byte>.Shared.Rent(capacity);

        try
        {
            long count;
            fixed (byte* pointer = buffer)
                count = Native.Call(Operation.OfficerItems, officer, 0, pointer, capacity);

            for (int i = 0, at = 0; i < count; i++)
            {
                ushort kind = BitConverter.ToUInt16(buffer, at + 2);
                if (kinds?.Contains(kind) == true) return true;

                int length = BitConverter.ToUInt16(buffer, at + 6) * 2;
                items?.Add(new OwnedItem(BitConverter.ToUInt16(buffer, at), kind,
                    System.Text.Encoding.Unicode.GetString(buffer, at + 8, length), buffer[at + 4], buffer[at + 5]));
                at += 8 + length;
            }

            return false;
        }
        finally
        {
            System.Buffers.ArrayPool<byte>.Shared.Return(buffer);
        }
    }

    // owner 의 명품을 to 장수에게 넘긴다(원본 소유자 바꾸기).
    public static bool Give(ushort item, ushort owner, ushort to)
    {
        ushort receiver = to;
        return Native.Call(Operation.MoveItem, item, owner, &receiver, sizeof(ushort)) == 1;
    }

    public static bool Release(ushort item, ushort owner) => Native.Call(Operation.MoveItem, item, owner) == 1;
}

// 모드가 직접 여는 평정실 장면과 그 안의 원본 임무명령 창(야간 평정). 게임 작업 안에서만.
public static unsafe class CouncilRoomScene
{
    // 궁성 단추를 감춘 채 평정실 장면을 연다. 준비되면 ScriptEvent.CouncilRoomReady 가 온다.
    public static long Open() => Native.Call(Operation.OpenCouncilRoom, argument: 1);

    // 야간 평정: 방이 불러와지면 원본 명령 메뉴를 띄운다. 준비되면 CouncilRoomReady(값 1).
    // allowSortie: 전역 중인 도시라 출진·모의 출진을 막지 않는다(외교는 그대로 막는다).
    public static long OpenWithCommands(bool allowSortie = false) =>
        Native.Call(Operation.OpenCouncilRoom, argument: allowSortie ? 7 : 3);

    public static long Close() => Native.Call(Operation.CloseCouncilRoom);

    // 장면 안에 주인공 도시의 원본 임무명령 창을 연다. 0 성공, -2 태수 아님. 닫히면 ScriptEvent.NightWorkClosed.
    public static long OpenWorkDecide() => Native.Call(Operation.NightWorkDecide);
}

// 분기 임무의 실적과 공적(야간 정산). 게임 작업 안에서만.
public static unsafe class DutyMerit
{
    // 지금 임무(0 없음)와 이번 분기 임무실적 합.
    public static (int Duty, int Total) Read(ushort officer)
    {
        long value = Native.Call(Operation.DutyMerit, officer, 0);
        return value < 0 ? (0, 0) : ((int)(value >> 16), (int)(value & 0xFFFF));
    }

    // 원본 공적 계산(1759CA0, 우수 가산 없는 갈래)으로 이미 정산한 합을 넘는 실적만 공적으로 바꾼다. 오른 공적.
    public static int Settle(ushort officer, int alreadySettled) =>
        (int)Math.Max(0, Native.Call(Operation.DutyMerit, officer, 1 | ((long)alreadySettled << 2)));

    public static void Take(ushort officer, int merit) =>
        Native.Call(Operation.DutyMerit, officer, 2 | ((long)merit << 2));
}

// 원작 외교 판정을 대화·실행 없이 묻는다.
public static unsafe class Diplomacy
{
    // 원작 동맹 수락 예상(0x1940860). envoy 사절 장수, targetLord 상대 군주. 인공지능과 같은 금 예물로 잰다.
    public static bool PredictAlliance(ushort envoy, ushort targetLord) =>
        Native.Call(Operation.PredictAlliance, envoy, targetLord) is var result && result > 0 && (result & 0xFF) == 1;
}
