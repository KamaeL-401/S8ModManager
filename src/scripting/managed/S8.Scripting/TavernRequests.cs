using System.Runtime.InteropServices;

namespace S8.Scripting;

// 주점 청부 목록에 얹는 모드 의뢰 하나. Id 는 게임이 쓰지 않는 청부 기록 574~600 중 하나,
// Command 는 단추가 생길 시설 명령(게임 의뢰가 쓰는 번호), Client 는 현장·완료 대사를 말하는 일반 인물.
public sealed record TavernRequest(ushort Id, byte Command, ushort Client, string Title);

public static unsafe class TavernRequests
{
    [StructLayout(LayoutKind.Sequential)]
    private struct NativeTavernRequest
    {
        public ushort Id, Client;
        public byte Command, Reserved0, Reserved1, Reserved2;
        public char* Title;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct NativeTavernRequests
    {
        public NativeTavernRequest* Requests;
        public int Count, Offers;
        public uint DialogBase;
        public ushort Host, Cost;
    }

    // 등록을 푼다. 모드가 꺼질 때 불러야 다시 켤 때 Register 가 받아들여진다.
    public static void Unregister() => Native.Call(Operation.RegisterTavernRequests);

    // 해제 전까지 한 번만 받는다. 게임 문구에는 의뢰마다 수락·현장·완료 세 줄이 dialogBase 부터
    // 등록 순서대로 있어야 한다. 매달 offers 개가 목록에 뜨고, 수락에 행동력 cost 가 든다.
    public static bool Register(IReadOnlyList<TavernRequest> requests, int offers, uint dialogBase, ushort host, ushort cost)
    {
        var titles = new List<nint>();
        try
        {
            var native = new NativeTavernRequest[requests.Count];
            for (int i = 0; i < requests.Count; ++i)
            {
                nint title = Marshal.StringToHGlobalUni(requests[i].Title);
                titles.Add(title);
                native[i] = new NativeTavernRequest
                {
                    Id = requests[i].Id, Client = requests[i].Client, Command = requests[i].Command, Title = (char*)title
                };
            }
            fixed (NativeTavernRequest* pointer = native)
            {
                var spec = new NativeTavernRequests
                {
                    Requests = pointer, Count = requests.Count, Offers = offers, DialogBase = dialogBase, Host = host, Cost = cost
                };
                return Native.Call(Operation.RegisterTavernRequests, data: &spec, bytes: (uint)sizeof(NativeTavernRequests)) == 0;
            }
        }
        finally
        {
            foreach (nint title in titles)
                Marshal.FreeHGlobal(title);
        }
    }
}

public static unsafe class GameFiles
{
    // 켜진 모드가 이번 실행에서 이 게임 파일("gameFiles" 의 대상 경로)을 통째로 바꿨으면 true.
    public static bool IsReplaced(string target)
    {
        fixed (char* text = target)
            return Native.Call(Operation.IsGameFileReplaced, data: text, bytes: (uint)(target.Length * sizeof(char))) == 1;
    }
}
