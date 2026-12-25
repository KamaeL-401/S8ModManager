using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    static void CheckJewelGrowth(SoulBridge bridge, WorldSaveData data)
    {
        var original = saved;
        ushort ready = 0;
        int opened = 0;
        byte[] bits = new byte[34];

        var account = new SoulSession(bridge)
        {
            OpenEarned = (hero, earned) =>
            {
                if (hero != ready) return false;

                earned.CopyTo(bits);
                opened++;
                return true;
            }
        };

        account.Begin(data);
        account.Commit(new Dictionary<ushort,Profile> { [1001]=new(1,0,5), [5200]=new(4,0,4) },
            new Dictionary<ushort,History>());
        account.SelectPlayer(521);
        JewelStudent[] students = [new(521,100), new(1001,0), new(5200,10), new(5199,0)];
        account.GrowJewels(100, students);

        int writes = saveWrites;
        account.GrowJewels(100, students);
        Check(writes==saveWrites && data.Get<byte[]>(SoulSession.JewelKey)!.Length==22,
            "같은 달 중복, 주인공과 영혼 없는 장수 제외");
        students[1]=new(1001,1);
        for (int month=101; month<=103; month++) account.GrowJewels(month,students);
        rejectSave=true;

        Reject<EngineCallException>(()=>account.GrowJewels(104,students));
        rejectSave=false;
        ready=1001;
        account.SelectPlayer(1001);
        Check(opened==0,"저장 실패 시 미획득 상태 유지");
        account.SelectPlayer(521);
        account.GrowJewels(104,students);
        account.Begin(data);
        ready=0;
        account.SelectPlayer(1001);
        Check(opened==0,"교체 도중 다른 장수에게 개방 금지");
        ready=1001;
        account.RetryJewels();
        account.RetryJewels();
        int[] Unlocked()=>Enumerable.Range(0,272).Where(n=>(bits[n/8] & (1<<(n%8)))!=0).ToArray();
        Check(opened==1 && Unlocked() is [67 or 69 or 76 or 78 or 84 or 225],
            "공적 증가와 대의 꿈에 따른 매력 보주, 복원 후 교체 한 번만 반영");
        account.GrowJewels(105,students);
        ready=5200;
        account.SelectPlayer(5200);
        Check(opened==2 && Unlocked() is [188],"추가 장수의 통솔 보주로 전환");
        account.SelectPlayer(521);
        Check(opened==2,"보주 없는 주인공에게 이전 장수의 보주를 전송하지 않음");
        for (int month=106; month<800; month++) account.GrowJewels(month,students);
        account.SelectPlayer(5200);
        Check(Unlocked().SequenceEqual(StatJewel.Nodes.Select(n=>(int)n.Raw)) &&
            Unlocked().Distinct().Count()==28,"끝까지 성장해도 능력 보주 28개만 개방");

        var totals=StatJewel.Bonuses(StatJewel.All);
        Check(Enumerable.Range(0,5).All(index=>((totals>>(index*8)) & 255)==
            (ulong)StatJewel.Nodes.Where(n=>n.Stat==index+1).Sum(n=>n.Amount)), "능력별 가산 누계");
        Reject<InvalidDataException>(()=>account.RestoreJewels([1,0,0,0,1]));
        Reject<InvalidDataException>(()=>account.RestoreJewels([1,0,0,0,1,0,0,0,0,0,0,0,128]));
        account.End();
        saved=original;
    }
}
