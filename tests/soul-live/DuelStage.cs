using S8.Scripting;

namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal void ScheduleTestAmbush(ushort hero, int date)
    {
        byte force=Seat(hero)!.Value.Force;
        var rivals=LocalCandidates(force).Where(id=>id!=hero).Take(2).ToArray();
        var silence=new CouncilSilence(hero,force,date,5,rivals[0],rivals[1],
            new() { [rivals[0]]=-3,[rivals[1]]=-2 },Reprisals:3);
        Politics=(Politics with { Silence=silence }).ScheduleRaid(0);
    }
}

public sealed partial class SoulMod
{
    // 휴양을 확정했을 때 습격만 예약한다. 사건용 인물과 접전 결과는 게임에서 결정한다.
    private void StageDuel(bool night)
    {
        var hero=World.Protagonist!.GetComponent<OfficerComponent>()!.Id;
        var today=World.Date!.Value;
        session!.ScheduleTestAmbush(hero,today.Year*12+today.Month);
        string before=OfficerName(5017);
        int strength=World.Officer(5017).Strength;
        var epoch=World.SessionId;
        AmbushAtRest(night);
        if (World.SessionId==epoch)
            File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                $"실전 시험 / 사건 인물 5017 전후 {before} {strength} → {OfficerName(5017)} {World.Officer(5017).Strength} / 예약 해제 {session.Politics.Silence?.RaidRoll==null}\n");
    }
}
