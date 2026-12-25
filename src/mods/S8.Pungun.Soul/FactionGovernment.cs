namespace S8.Soul;

internal sealed partial record MarchBloc
{
    internal MarchBloc Govern(int date,Profile profile,Func<ushort,int,int> skill,
        Func<ushort,bool> active,bool allied,bool hostile,CouncilSeat chief)
    {
        var seats=AdvisoryBoard.Rank(this,active,skill);
        var current=ChangeOffices(Board?.Seats ?? seats,seats,date,skill);
        bool discontent=current.Internal!.Opinions.Values.Any(o=>o.Trust<0);
        bool shortHanded=Members.Length<5;
        var preference=chief.Pursuit(profile.Dream).Policy(shortHanded,allied);
        bool avoidPlot=profile.Dream is 0 or 1 or 7 or 8 or 9 or 10 && chief.Drive!=0;

        var policy=(Satisfaction,profile.Dream) switch
        {
            (<=-2,_) => Direction.Guard,
            _ when Members.Length==2 => Direction.Recruit,
            _ when preference is { } direction => direction,
            (_,3 or 4) => Direction.Advance,
            (_,7 or 8 or 10) => Direction.Guard,
            (_,2) => Direction.Develop,
            _ when hostile && profile.Good<0 && chief.Loyalty<=0 && !avoidPlot => Direction.Intrigue,
            _ when chief.Drive>0 && !shortHanded => Direction.Advance,
            _ when chief.Drive<0 && !shortHanded => Direction.Develop,
            _ when shortHanded => Direction.Recruit,
            _ when Demand==MarchDemand.Advance => Direction.Advance,
            _ when Demand==MarchDemand.Guard => Direction.Guard,
            _ => Direction.Develop
        };

        Duty[] duties=[
            discontent ? Duty.Unity : hostile && chief.Loyalty<=0 && !avoidPlot ? Duty.Disrupt : Duty.Research,
            policy==Direction.Recruit ? Duty.Scout : policy==Direction.Advance ? Duty.March : Duty.Military,
            discontent ? Duty.Reconcile : chief.Drive>0 && profile.Dream is 2 or 5 ? Duty.Recommend : Duty.Assist,
            chief.Drive>0 && allied && profile.Dream is 3 or 9 ? Duty.Coalition :
                shortHanded ? Duty.Invite : allied ? Duty.Coalition : Duty.Negotiate
        ];
        var jobs=seats.Select((id,i)=>id==0 ? null : new Assignment(duties[i],skill(id,i))).ToArray();
        return current with { Board=new(Leader,seats,policy,jobs) };
    }
}

