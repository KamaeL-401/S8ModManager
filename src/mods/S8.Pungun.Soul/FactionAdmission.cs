using System.Numerics;

namespace S8.Soul;

// tools/soul-eval/simulation/soul.py의 DV 순서와 코사인 유사도. 주된 꿈과 보조꿈을 3대 1로 합친다.
internal readonly record struct Admission(int Adjustment=0,string? Reason=null,bool Incompatible=false,
    int Independence=0,
    byte? ApplicantDream=null)
{
    private static readonly Vector4[] Dreams=Array.ConvertAll<Vector4,Vector4>(
    [
        new(1,.6f,.1f,-.2f), new(.3f,1,0,-.5f), new(0,.1f,.2f,1),
        new(-1,-.1f,.7f,.8f), new(-.4f,-.4f,1,.5f), new(0,-.6f,.2f,1),
        new(-.5f,-.2f,-.2f,.7f), new(.5f,.3f,-.8f,0), new(.2f,0,-1,-.5f),
        new(.1f,.8f,.2f,-.7f), new(0,.2f,-.7f,-1)
    ],Vector4.Normalize);

    internal static int Reluctance(byte? dream) => dream switch { 8=>1, 10=>3, _=>0 };

    private static Vector4 Aim(Profile p) => Vector4.Normalize(3*Dreams[p.Dream]+Dreams[p.Secondary]);

    internal static Admission Assess(MarchBloc bloc,ushort candidate,Func<ushort,Profile?>? read)
    {
        if (read==null || read(bloc.Leader) is not { } chief || read(candidate) is not { } applicant)
            return default;
        if (chief.Good>=40 && applicant.Good<=-40)
            return new(0,"수장이 어진 정치를 함께할 수 없다며 거절했습니다.",true);
        if (chief.Good<=-40 && applicant.Good>=40)
            return new(0,"수장이 명분을 앞세우는 이와는 뜻을 함께할 수 없다며 거절했습니다.",true);

        var aim=Aim(applicant);
        float alignment=Vector4.Dot(Aim(chief),aim);
        int dream=alignment switch { >=.65f=>1, <=-.65f=>-2, <=-.35f=>-1, _=>0 };
        int gap=Math.Abs(chief.Good-applicant.Good);
        int morals=gap switch { >=80=>-3, >=55=>-2, >=35=>-1, <=15 when Math.Abs((int)chief.Good)>=30=>1, _=>0 };

        int policy=bloc.Board?.Policy switch
        {
            Direction.Advance when aim.Z<-.5f => -1,
            Direction.Guard when aim.Z>.5f => -1,
            Direction.Advance when aim.Z>.5f => 1,
            Direction.Guard when aim.Z<-.5f => 1,
            Direction.Intrigue when applicant.Good>=40 => -1,
            _ => 0
        };

        // 수장을 뺀 구성원 중 두 명 이상이 같은 방향으로 기울어야 한 점만 반영한다.
        int consensus=0;
        foreach (ushort member in bloc.Members)
        {
            if (member==bloc.Leader || read(member) is not { } peer) continue;

            float likeness=Vector4.Dot(aim,Aim(peer));
            int distance=Math.Abs(peer.Good-applicant.Good);
            if (distance>=60 || likeness<=-.65f) consensus--;
            else if (distance<=25 && likeness>=.65f) consensus++;
        }

        int group=consensus switch { >=2=>1, <=-2=>-1, _=>0 };
        int score=morals+dream+policy+group;
        string? reason=score>=0 ? null :
            morals<0 && morals<=dream ? "선악에 대한 두 사람의 생각이 너무 달라 합류가 거절됐습니다." :
            dream<0 ? "수장과 이루려는 꿈이 달라 합류가 거절됐습니다." :
            policy<0 ? "일파의 정책과 뜻이 맞지 않아 합류가 거절됐습니다." :
            "동료들의 뜻과 맞지 않아 합류가 거절됐습니다.";

        return new(Math.Clamp(score,-4,2),reason,Independence:Reluctance(applicant.Dream),
            ApplicantDream:applicant.Dream);
    }

    internal string? Objection(int bond) =>
        Incompatible || Adjustment+Math.Min(2,bond)<=-2 ? Reason : null;
}

