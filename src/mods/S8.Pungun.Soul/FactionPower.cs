namespace S8.Soul;

internal enum PowerStage { Majority, Refused, Delegated, Control, Weakened }

internal sealed record FactionPower(ushort Chief,ushort Lord,int Held,int Total,
    PowerStage Stage=PowerStage.Majority,int Date=0)
{
    internal string Status=>Stage switch
    {
        PowerStage.Refused=>"압박 거절", PowerStage.Delegated=>"정무 위임",
        PowerStage.Control=>"실권 장악", PowerStage.Weakened=>"실권 약화", _=>Held==Total ? "요직 독점" : "요직 과반"
    };

    internal int Support=>Stage switch { PowerStage.Delegated=>1,PowerStage.Control=>2,_=>0 };

    internal bool Valid(MarchBloc bloc,int now)=>Chief!=0 && Chief==bloc.Leader && Lord!=0 &&
        Held>=2 && Held<=bloc.Members.Length && Total>=Held && Total-Held<Held && Enum.IsDefined(Stage) &&
        (Stage==PowerStage.Majority ? Date==0 : Chief!=Lord && Date>0 && Date<=now);
}

internal sealed partial record MarchBloc
{
    internal FactionPower? MeasurePower(Dictionary<ushort,CouncilSeat> seats,ushort lord,int total,int date)
    {
        if (lord==0 || Leader==0 || total<2 || !seats.TryGetValue(Leader,out var chief) || chief.Force!=Force)
            return null;

        int held=Members.Count(id=>seats.TryGetValue(id,out var seat) && seat.Force==Force && seat.Role is >=2 and <=6);
        if (held<2 || held<=total/2) return null;
        if (Power is not { } prior || prior.Chief!=Leader || prior.Lord!=lord ||
            prior.Stage is PowerStage.Delegated or PowerStage.Refused or PowerStage.Weakened && date-prior.Date>=6)
            return new(Leader,lord,held,total);
        if (prior.Stage==PowerStage.Control && date-prior.Date>=12 &&
            (Satisfaction<0 || Contest!=null || held*3<total*2))
            return new(Leader,lord,held,total,PowerStage.Weakened,date);

        return prior with { Held=held,Total=total };
    }

    internal bool CanPressure(int date)=>Power is { Stage:PowerStage.Majority or PowerStage.Delegated } p &&
        p.Lord!=Leader && Contest==null && Offer==null && date>0 && (p.Date==0 || date-p.Date>=3);
}

internal sealed partial record MarchLedger
{
    internal MarchLedger PressLord(byte force,ushort chief,ushort lord,bool? concede,Func<ushort,ushort,int> bond)
    {
        var bloc=Blocs.FirstOrDefault(b=>b.Force==force && b.Leader==chief);
        if (bloc?.Power is not { } p || p.Lord!=lord || !bloc.CanPressure(Council)) return this;

        // 군주와의 친분, 독점 여부, 세력 안에서의 지지와 파벌 내부 반발을 함께 본다.
        bool accepted=concede ?? (bond(lord,chief)+(p.Held==p.Total ? 1 : 0)+(bloc.Influence>=40 ? 1 : 0)
            +Math.Sign(bloc.Satisfaction)+(bloc.Working(Duty.Negotiate) ? 1 : 0)>=1);
        var stage=!accepted ? PowerStage.Refused :
            p.Stage==PowerStage.Delegated ? PowerStage.Control : PowerStage.Delegated;
        var changed=bloc with { Power=p with { Date=Council,Stage=stage } };

        return this with { Blocs=Blocs.Select(b=>b==bloc ? changed : b).ToArray() };
    }

    internal MarchLedger ReviewPressure(ushort hero,Func<ushort,ushort,int> bond,Dictionary<ushort,CouncilSeat> seats,
        Func<ushort,Profile?>? profile=null)
    {
        if (Council%3!=1) return this;

        var next=this;
        foreach (var b in Blocs)
            if (b.Power is { } p && b.Leader!=hero && p.Lord!=hero && b.CanPressure(Council) &&
                seats.GetValueOrDefault(b.Leader).PursuesPower(Council,b.Leader,profile?.Invoke(b.Leader)?.Dream))
                next=next.PressLord(b.Force,b.Leader,p.Lord,null,bond);
        return next;
    }
}

internal sealed partial class SoulSession
{
    internal string ResolvePressure(byte force,FactionPower demand,bool? concede)
    {
        ushort chief=demand.Chief,lord=demand.Lord;
        if (marchHero!=(concede.HasValue ? lord : chief)) return "당사자가 바뀌었습니다.";

        roster=null;
        var current=Politics.Measure(Roster());
        var next=current.Blocs.Any(b=>b.Force==force && b.Power==demand)
            ? current.PressLord(force,chief,lord,concede,PoliticalBond) : current;
        SavePolitics(next);
        if (next==current) return "요직과 수장 또는 군주의 상황이 바뀌어 요구를 철회했습니다.";

        return next.Blocs.First(b=>b.Leader==chief).Power!.Stage switch
        {
            PowerStage.Control=>"일파가 실권을 장악했습니다. 수장 안건과 공동 건의에 지지가 2 늘어납니다.",
            PowerStage.Delegated=>"군주가 정무를 맡겼습니다. 지지가 1 늘어납니다. 석 달 뒤 다시 압박할 수 있습니다.",
            _=>"군주가 요구를 거절했습니다. 일파가 여섯 달간 군주의 안건에 반발합니다."
        };
    }
}
