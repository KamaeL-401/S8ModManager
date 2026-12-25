using S8.Soul;

internal static unsafe partial class Program
{
    // 이전 빌드와 새 빌드에서 같은 장부를 진행한다. 난수는 사건 발생 여부와 무관하게 분기마다 한 번만 뽑는다.
    static void SimulateFactions()
    {
        for (int seed=1;seed<=12;seed++)
        {
            var dice=new Random(seed);
            var seats=Enumerable.Range(1,18).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
            seats[18]=new(1,1);
            MarchBloc first=new(1,MarchDemand.Advance,1,1,[1,2,3,4,5,6,7,8,9,10]);
            MarchBloc second=new(1,MarchDemand.Guard,1,11,[11,12,13]);
            MarchBloc third=new(1,MarchDemand.Guard,1,14,[14,15]);
            MarchLedger book=new(2401,[],[first,second,third],Treaties:[new(1,1,11,-2),new(1,1,14,-2)]);
            book=book.Measure(seats);

            MarchLedger grievance=new(2401,[],[]);
            int raids=0,operations=0,hits=0,spies=0;
            int Skill(ushort id,int slot)=>55+(id*17+slot*13+seed*11)%41;

            for (int q=1;q<=120;q++)
            {
                int date=2401+3*q;
                int Bond(ushort officer,ushort leader)=>officer>=16 && officer!=18
                    ? (leader==1 ? 1 : (officer+leader+seed+q/4)%3) : 0;
                var prior=book;
                book=book.Reorganize(date,seats,18);

                // 매년 같은 시기에 수장 간 대립과 내부 불만을 다시 일으킨다.
                if (q%4==1)
                {
                    foreach (var bloc in book.Blocs.Where(b=>b.Leader!=1))
                        book=book.RecordAccord(book.Relation(1,1,bloc.Leader).Shift(-1,AccordEvent.Dispute));
                    book=book with { Blocs=book.Blocs.Select(b=>b.ShiftTrust(b.Members[^1],-2,date)).ToArray() };
                }

                book=book.RunFactionPolitics(prior,18,seats,Bond,Skill,_=>new Profile(1,-1,0));
                book=book.ReviewSuccession(seats,18,(id,_)=>id is 5 or 6,(_,_)=>0);

                foreach (var op in book.Operations ?? [])
                    if (op.Date==date)
                    {
                        operations++;
                        if (op.Success) hits++;
                    }

                spies+=book.Insiders?.Count(i=>i.Date==date) ?? 0;
                var row=new CouncilRow(date,18,1,11,1,1,CouncilKind.Dispute,2,0);
                grievance=(grievance with { Council=date }).ObserveSilence(row,1,_=>null)
                    .ResolveSilence(SilenceReply.Refuse,MarchDebate.None,0);
                int roll=dice.Next(100);

                if (roll<grievance.Silence!.RaidChance)
                {
                    grievance=grievance.ScheduleRaid(roll).ScheduleRaid(null);
                    raids++;
                }

                if (q%4==0)
                {
                    book=MarchLedger.Restore(book.Pack());
                    grievance=MarchLedger.Restore(grievance.Pack());
                    Check(book.Blocs.SelectMany(b=>b.Members).Distinct().Count()==book.Blocs.Sum(b=>b.Members.Length)
                        && book.Blocs.All(b=>b.Members.Contains(b.Leader) && b.Influence<=100),
                        "장기 진행 중 소속·대표·영향력 보존");
                }

                if (q%40==0)
                {
                    int support=book.Blocs.Where(b=>b.Camp?.Support>0).GroupBy(b=>b.Camp!.Support)
                        .Select(g=>g.Count()).DefaultIfEmpty().Max();
                    Console.WriteLine(
                        $"{seed},{q/4},{book.Blocs.Length},{book.Blocs.Max(b=>b.Members.Length)},{operations},{hits},{spies},{raids},{support}");
                }
            }
        }
    }

    static void TestLongTermBalance()
    {
        var seats=Enumerable.Range(1,9).ToDictionary(n=>(ushort)n,n=>new CouncilSeat(1,7));
        MarchBloc a=new(1,MarchDemand.Advance,1,1,[1,2,3,4,5]);
        MarchBloc b=new(1,MarchDemand.Guard,1,6,[6,7]);
        MarchLedger raw=new(100,[],[a,b],Treaties:[new(1,1,6,-2)]);
        var start=raw.Measure(seats);
        var calm=MarchLedger.Restore(start.ReviewAccords(1,(_,_)=>0,[]).Pack());
        MarchLedger Settle(MarchLedger state,int date)=>(state with { Council=date }).ReviewAccords(1,(_,_)=>0,[]);
        var thaw=Settle(calm,112);
        Check(Settle(calm,109).Relation(1,1,6).Trust==-2 && thaw.Relation(1,1,6).Trust==-1 &&
            Settle(Settle(thaw,124),136).Relation(1,1,6).Trust==0,"무분쟁 1년마다 중립까지만 관계 회복");

        var clash=Settle(calm,109).Operate(1,1,6,Embassy.Leak,(_,_)=>70,99);
        var repeat=Settle(clash,112).Operate(1,1,6,Embassy.Leak,(_,_)=>70,99);
        Check(Settle(clash,112).Relation(1,1,6).Trust==-3 && repeat.Operations![^1].Chance==65 &&
            Settle(clash,121).Operate(1,1,6,Embassy.Leak,(_,_)=>70,99).Operations![^1].Chance==75,
            "발각 후 관계 회복 재시작과 반복 공작 감점 만료");
        var spy=start with { Blocs=[a.ShiftTrust(2,-2,100),b], Insiders=[new(99,1,1,6,2,Betrayal.Leak)] };
        Check((spy with { Council=103 }).ReviewInsiders(1,seats,(_,_)=>0).Insiders!.Length==1 &&
            (spy with { Council=112 }).ReviewInsiders(1,seats,(_,_)=>0).Insiders is [{ Date:112 }],
            "같은 내통자의 반복 유출은 1년간 차단");

        var pact=start.RecordAccord(new(1,1,6,2,true));
        Check(pact.MergeObstacle(pact.Blocs[0],pact.Blocs[1],false)!=null &&
            pact.RecordAccord(new(1,1,6,3,true)).MergeObstacle(pact.Blocs[0],pact.Blocs[1],false)==null,
            "거대 일파 흡수 시 최고 신뢰 요구");
        Check(start.MoveMember(1,1,8,1,seats,(_,_)=>1,0,40,out _).Blocs[0].Members.Length==5 &&
            start.MoveMember(1,1,8,1,seats,(_,_)=>2,0,40,out _).Blocs[0].Members.Length==6,
            "거대 일파 영입은 강한 유대로 극복 가능");
        CouncilSilence silence=new(1,1,100,5,6,7,new(),Reprisals:3);
        var used=MarchLedger.Restore((start with { Silence=silence }).ScheduleRaid(0).ScheduleRaid(null).Pack());
        MarchLedger Refuse(int date)=>(used with { Council=date }).ObserveSilence(
            new(date,1,6,7,1,1,CouncilKind.Dispute,2,0),7,_=>null)
            .ResolveSilence(SilenceReply.Refuse,MarchDebate.None,0);
        Check(Refuse(111).ScheduleRaid(0).Silence is { RaidRoll:null,RaidChance:0 } &&
            Refuse(112).ScheduleRaid(0).Silence?.RaidRoll==0,"자객 습격 후 저장해도 1년 동안 재습격 차단");
        seats[1]=new(1,3);
        seats[2]=new(1,4);
        seats[9]=new(1,1);

        var control=a with { Power=new(1,9,2,2,PowerStage.Control,100), Satisfaction=-1 };
        var weak=control.MeasurePower(seats,9,2,112)!;
        Check(control.MeasurePower(seats,9,2,109)?.Stage==PowerStage.Control &&
            (control with { Satisfaction=0 }).MeasurePower(seats,9,2,112)?.Stage==PowerStage.Control &&
            weak.Stage==PowerStage.Weakened && weak.Support==0 &&
            (control with { Power=weak }).MeasurePower(seats,9,2,118)?.Stage==PowerStage.Majority,
            "실권 유지 심사와 약화 이후 재압박 유예");
        var revolt=raw with { Blocs=[a with { Satisfaction=-2 },b], Uprisings=[new(100,1,6,9,2,2,[])] };
        RebelPlot? Seek(int date)=>
            (revolt with { Council=date }).FindRebellion(9,seats,id=>(byte)(id==1 ? 2 : 1),(_,_)=>0,_=>null);
        Check(Seek(109)==null && Seek(112)!=null,"독립 직후 같은 세력 다른 수장의 연쇄 반란 방지");

        var rivals=new MarchLedger(100,[],[a with { Members=[1,2] },b with { Members=[6,5] },
            new(1,MarchDemand.Guard,1,3,[3,4])]);
        var election=rivals.ReviewSuccession(seats,9,(id,_)=>id is 2 or 4 or 7 or 8,(_,id)=>id is 7 or 8 ? 0 : -1,_=>7);
        Check(election.Blocs.Count(x=>x.Camp!.Support==7)==2 && election.Blocs.Count(x=>x.Camp!.Support==8)==1,
            "중립 수장은 지지가 몰린 후보 대신 대등한 다른 후보를 고려");
    }
}
