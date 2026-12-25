using S8.Scripting;

namespace S8.Soul;

internal enum SilenceReply { Mediate, Debate, Admit, Refuse }
internal enum RaidResult { Failed, Won, Draw, Escaped, Fatal }

internal readonly record struct ReprisalMotive(int First,int Second)
{
    internal static int Score(CouncilSeat seat,int good)=>
        seat.Defection+(good<=-40 ? 1 : good>=40 ? -1 : 0);
}

internal sealed record CouncilSilence(ushort Hero,byte Force,int Date,int Count,ushort First,ushort Second,
    Dictionary<ushort,int> Trust,bool Pending=false,int Reprisals=0,int? RaidRoll=null,ushort Sponsor=0,ushort Patron=0)
{
    internal bool Blocks(byte force,ushort hero,int opposed,int present)=>
        Reprisals>0 && Force==force && Hero==hero && opposed*2>present;
    public int LastRaid { get; init; }
    internal bool RaidReady=>LastRaid==0 || Date-LastRaid>=12;
    internal int RaidChance=>Reprisals==3 && RaidReady ? 5 : 0;

    internal static int AssassinStrength(int heroStrength)=>Math.Clamp(heroStrength,81,95);
    internal int DeathChance=>10*Reprisals;

    internal RaidResult RaidOutcome(long duel,int roll)=>duel switch
    {
        1=>RaidResult.Won,
        2 when roll<DeathChance=>RaidResult.Fatal,
        2=>RaidResult.Escaped,
        3=>RaidResult.Draw,
        _=>RaidResult.Failed
    };

    internal bool Valid()=>Hero>0 && Date>0 && Count is >=1 and <=5 && (!Pending || Count==5) &&
        LastRaid>=0 && LastRaid<=Date && Reprisals is >=0 and <=3 && (Reprisals==0 || Count==5) &&
        // 구판에서 이미 예약한 습격은 당시의 추첨 범위로 복원한다.
        (RaidRoll==null || !Pending && RaidRoll>=0 && RaidRoll<20*Reprisals) &&
        (Sponsor==0 ? Patron==0
            : RaidRoll!=null && Sponsor!=Hero && (Sponsor==First || Sponsor==Second) && Patron!=Hero) &&
        First>0 && Second>0 && First!=Second && Trust!=null &&
        Trust.All(p=>p.Key>0 && p.Value is >=-3 and <=1);

    internal int Penalty(ushort id,byte force)=>id==Hero && force==Force ? Count switch
    {
        3=>1,4=>2,5=>3,_=>0
    } : 0;
}

internal sealed partial record MarchLedger
{
    internal int PersuasionLoss(byte force,ushort leader,ushort officer)=>
        Silence is { } s && (s.Hero==leader || s.Hero==officer) ? 5*s.Penalty(s.Hero,force) : 0;

    internal int SilenceTrust(byte force,ushort proposer,ushort member)=>
        Silence is { } s && s.Hero==proposer && s.Force==force
            ? s.Trust.GetValueOrDefault(member) - (s.Reprisals==0 ? 0 : 3+s.Reprisals) : 0;

    internal MarchLedger ObserveSilence(CouncilRow row,byte role,Func<ushort,Profile?> read)
    {
        if (row.Kind is not (CouncilKind.Dispute or CouncilKind.Discussion)) return this;

        var last=Silence?.Hero==row.Hero && Silence.Force==row.Force ? Silence : null;
        if (last!=null && last.Date>=row.Date) return this;
        if (row.Choice!=2) return this with { Silence=null };

        int count=Math.Min(5,(last?.Count ?? 0)+1);
        var trust=last==null ? new Dictionary<ushort,int>() : new(last.Trust);
        bool leader=Blocs.Any(b=>b.Force==row.Force && b.Leader==row.Hero);
        // 첫 침묵은 중립이다. 유지·안전·은둔을 꿈꾸는 장수도 거듭되는 침묵에는 실망한다.
        if (count>=2)
        {
            foreach (ushort id in new[]{row.First,row.Second})
            {
                bool cautious=read(id)?.Dream is 7 or 8 or 10;
                int change=cautious && count==2 ? 1 : role is >=1 and <=6 || leader ? -2 : -1;
                trust[id]=Math.Clamp(trust.GetValueOrDefault(id)+change,-3,1);
            }
        }

        var state=new CouncilSilence(row.Hero,row.Force,row.Date,count,row.First,row.Second,trust,count==5,
            last?.Reprisals ?? 0)
            { LastRaid=last?.LastRaid ?? 0 };

        var next=this with { Silence=state };
        if (count<3) return next;

        // 일반 장수는 자기 일파에서, 수장은 동료들 사이에서, 군주는 세력 전체에서 신뢰를 잃는다.
        return next with { Blocs=Blocs.Select(b=>
        {
            if (b.Force!=row.Force || b.Leader==0 || role!=1 && !b.Members.Contains(row.Hero)) return b;

            var board=b.BoardState(row.Date);
            var opinions=new Dictionary<ushort,BoardOpinion>(board.Opinions);
            IEnumerable<ushort> affected=b.Leader==row.Hero || role==1
                ? b.Members.Where(id=>id!=b.Leader)
                    .OrderByDescending(id=>id==row.First || id==row.Second)
                    .ThenByDescending(id=>b.Board?.Seats.Contains(id)==true)
                    .ThenBy(id=>id).Take(b.Leader==row.Hero ? 2 : 1)
                : [row.Hero];

            foreach (var id in affected)
            {
                var old=opinions.GetValueOrDefault(id) ?? new BoardOpinion(0,row.Date,0,BoardCause.Decision);
                int loss=role is >=2 and <=6 && count==3 ? 2 : 1;
                int value=Math.Max(-3,old.Trust-loss);
                opinions[id]=old with { Trust=value,Round=row.Date,
                    Start=value,Net=0,OfficeTrust=old.OfficeTrust ?? old.Trust };
            }

            return b with { Internal=board with { Opinions=opinions } };
        }).ToArray() };
    }

    internal MarchLedger ResolveSilence(SilenceReply reply,MarchDebate debate,int skill,ReprisalMotive motive=default)
    {
        if (Silence is not { Pending:true } s) return this;

        int remaining=reply switch
        {
            SilenceReply.Mediate=>skill>=70 ? 0 : 2,
            SilenceReply.Debate when debate==MarchDebate.Won=>0,
            SilenceReply.Debate when debate==MarchDebate.Lost=>4,
            SilenceReply.Admit=>2,
            _=>5
        };

        var trust=new Dictionary<ushort,int>(s.Trust);
        if (remaining==2)
            foreach (var id in trust.Keys.ToArray()) trust[id]=Math.Min(0,trust[id]+1);
        if (reply==SilenceReply.Refuse)
        {
            // 거절을 당한 두 사람만 원한을 더 쌓거나 누그러뜨린다.
            void React(ushort id,int score)
            {
                if (score==0 || id==s.Hero) return;
                int prior=trust.GetValueOrDefault(id);
                if (score>0 || prior<0) trust[id]=Math.Max(-3,prior-Math.Sign(score));
            }

            React(s.First,motive.First);
            React(s.Second,motive.Second);
        }

        return this with { DiscussionDate=Council,Silence=remaining==0 ? null :
            s with { Count=remaining,Pending=false,Trust=trust,Reprisals=remaining<5 ? 0 :
                reply==SilenceReply.Refuse ? Math.Min(3,s.Reprisals+1) : s.Reprisals } };
    }
}

internal sealed partial class SoulSession
{
    internal void ConsumeRaid()=>SavePolitics(Politics.ScheduleRaid(null));
    internal void FinishInquiry(RaidInquiry inquiry)=>SavePolitics(Politics.ResolveInquiry(inquiry));
    internal void SkipSilence()=>SavePolitics(Politics with { Silence=Politics.Silence! with { Pending=false } });

    internal int AnswerSilence(SilenceReply reply,MarchDebate debate,int skill,int roll)
    {
        if (reply!=SilenceReply.Refuse)
        {
            SavePolitics(Politics.ResolveSilence(reply,debate,skill));
            return 0;
        }

        int Motive(ushort id)=>ReprisalMotive.Score(Seat(id).GetValueOrDefault(),bridge.Get(id)?.Good ?? 0);
        var s=Politics.Silence!;
        var motive=new ReprisalMotive(Motive(s.First),Motive(s.Second));
        var next=Politics.ResolveSilence(reply,debate,skill,motive);
        SavePolitics(next.ScheduleRaid(roll,motive,Motive,out int chance));

        return chance;
    }
}

public sealed partial class SoulMod
{
    private bool hearingSilence;

    private void HearSilence()
    {
        if (hearingSilence || World.PlayerReadyPlace!=PlayerReadyPlace.CouncilMenu ||
            session is not { NeedsDream:false,Politics.Silence:{ Pending:true } s } current ||
            dreamView!=null || current.PendingLeadership!=null || approvedOrder!=null ||
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id!=s.Hero ||
            current.Seat(s.Hero)?.Force!=s.Force) return;

        var before=current.Politics;
        discussionDue=false;
        hearingSilence=true;

        try
        {
            if (current.Seat(s.First)?.Force!=s.Force || current.Seat(s.Second)?.Force!=s.Force)
            {
                current.SkipSilence();
                File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                    "침묵의 대가 / 논쟁 당사자의 소속 변경으로 대화 생략\n");
                return;
            }

            if (!OfficerDialogue.ShowKeep(
                (s.First,"지난번에도 입을 다무시더니\n이번에도 저희끼리 다투게 두시는 겁니까?"),
                (s.Second,"어느 쪽에도 미움을 사지 않으시겠다,\n그런 뜻입니까?"),
                (s.First,"한마디면 될 것을…\n저희더러 대체 누굴 믿고 따르란 말씀이십니까!"))) return;

            int answer=BoardAnswer("「침묵의 대가」 어떻게 답하시겠습니까?","직접 중재한다","설전으로 답한다",
                "다른 대응");
            if (answer==2)
            {
                string warning=s.Reprisals>=2 && s.RaidReady
                    ? "거절하면 자객이 찾아올 수 있습니다.\n접전에서 패하면 목숨을 잃을 수 있습니다."
                    : "계속 외면하면 장수들의 반발이 거세집니다.";
                int response=BoardAnswer(warning,"잘못을 인정한다","끝까지 관여하지 않는다");
                if (response<0) return;

                answer=response+2;
            }

            if (answer<0) return;

            var reply=answer switch { 0=>SilenceReply.Mediate,1=>SilenceReply.Debate,2=>SilenceReply.Admit,
                _=>SilenceReply.Refuse };
            int skill=current.OfficeSkill(s.Hero,3);
            var debate=MarchDebate.None;
            if (reply==SilenceReply.Debate)
            {
                OfficerDialogue.Show((s.Hero,"말을 아낀 데도 까닭이 있소.\n그대와 시비를 가려 보리다."));
                debate=current.CouncilBridge.DebateCommand(s.Hero,s.First);
            }

            int raidRoll=reply==SilenceReply.Refuse ? Random.Shared.Next(100) : 0;
            int raidChance=current.AnswerSilence(reply,debate,skill,raidRoll);

            string line=reply switch
            {
                SilenceReply.Mediate=>"진정들 하시오! 둘이 한꺼번에 떠들면\n내 어찌 시비를 가리겠소?",
                SilenceReply.Admit=>"…미안하오. 내 진작 나섰어야 했는데.\n다음엔 이런 일이 없을 거요.",
                SilenceReply.Debate when debate==MarchDebate.Won=>
                    "그대들의 말을 끝까지 듣고 싶었소.\n성급히 한쪽을 편들 수는 없었지.",
                SilenceReply.Debate when debate==MarchDebate.Lost=>
                    "허어, 내가 졌소.\n입을 다물고 있으면 그만인 줄 알았는데…",
                SilenceReply.Debate=>"이거야 원… 밤을 새워도 끝이 없겠군.\n내일 다시 봅시다.",
                _=>"두 사람이 알아서 정하시오.\n나는 이 일에 끼어들지 않겠소."
            };

            string closing=current.Politics.Silence?.Count switch
            {
                null=>"진작 그리 말씀하시지요!\n…저희도 언성을 높여 죄송합니다.",
                2=>"그 말씀을 믿고 한 번 더 기다리겠습니다.",
                4=>"그러시다면 다음에는 먼저 나서 주십시오.",
                _ when reply==SilenceReply.Debate=>"다음에는 부디 그 뜻을 밝혀 주십시오.",
                _=>"…잘 알겠습니다. 저희도 저희끼리 정하지요.\n나중에 딴말씀 마십시오!"
            };

            File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                $"침묵의 대가 / {OfficerName(s.Hero)} / {OfficerName(s.First)}, {OfficerName(s.Second)} / 선택 {reply} / 교섭 {skill} / 설전 {debate} / 방관 5→{current.Politics.Silence?.Count ?? 0}\n");
            LogPolitics(before);
            OfficerDialogue.Show((s.Hero,line),(s.Second,closing));
            if (reply==SilenceReply.Refuse)
            {
                var backlash=current.Politics.Silence!;
                bool due=backlash.RaidRoll.HasValue;
                File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
                    $"방관 보복 {backlash.Reprisals}단계 / 자객 {raidChance}% / 추첨 {raidRoll} / {(due ? "도시 습격 예약" : "습격 없음")}\n");
            }
        }
        finally { hearingSilence=false; }
    }

    private void AmbushAtRest(bool night)
    {
        if (session is not { Politics.Silence:{ RaidRoll:int roll } s } current) return;

        string log=Path.Combine(Context.ModDirectory,"march-opinions.log");
        if (World.Date is not { } date || date.Year*12+date.Month!=s.Date ||
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id!=s.Hero || current.Seat(s.Hero)?.Force!=s.Force)
        {
            current.ConsumeRaid();
            File.AppendAllText(log,"자객 예약 취소 / 날짜, 주인공 또는 세력 변경\n");
            return;
        }

        var epoch=World.SessionId;
        bool SameHero()=>World.SessionId==epoch && session==current &&
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id==s.Hero;
        ushort rival=0;

        for (ushort id=5001;id<5200;id++)
        {
            if (id==s.Hero || World.TryGetOfficer(id) is not { } actor ||
                actor.GetComponent<OfficerAffiliationComponent>()!.Read().RoleId!=14) continue;
            if (actor.GetComponent<OfficerComponent>()!.Name=="자객")
            {
                rival=id;
                break;
            }

            if (id==5017) rival=id;
        }

        if (rival==0 || !Practice.PrepareAssassin(rival,s.Hero))
        {
            File.AppendAllText(log,"자객 이름 또는 사건용 인물 준비 실패\n");
            return;
        }

        RaidResult result;
        try
        {
            // 대화 중 다시 휴양 신호가 와도 같은 습격을 두 번 열지 않는다.
            current.ConsumeRaid();
            File.AppendAllText(log,
                $"자객 습격 / {(night ? "야간 진입" : "월말 직전")} / {OfficerName(s.Hero)} / 추첨 {roll}\n");
            if (!OfficerDialogue.Show(
                (s.Hero,night ? "누구냐! 이 밤에 담을 넘다니!" : "거기 멈춰라! 소매 속에 숨긴 게 뭐냐!"),
                (rival,"입을 다물고 지낸 덕에 원한을 샀더군.\n그 입을 영영 닫아 달라는 부탁을 받았다!"),
                (s.Hero,"자객이었구나! 순순히 당할 줄 아느냐!")) || !SameHero()) return;

            var assassin=World.Officer(rival);
            int original=assassin.Strength;
            int strength=World.Officer(s.Hero).Strength;
            long duel;

            try
            {
                assassin.Strength=CouncilSilence.AssassinStrength(strength);
                File.AppendAllText(log,$"자객 접전 무력 / 주인공 {strength} / 자객 {assassin.Strength}\n");
                duel=Practice.SceneDuel(rival);
            }
            finally
            {
                if (World.SessionId==epoch) assassin.Strength=original;
            }

            if (!SameHero()) return;

            // 장면 명령 800 뒤에는 연의전 후속 장면이 없다. 대화와 계승 일람 전에 도시를 다시 밝힌다.
            if (duel is 1 or 2 or 3 or 12) Practice.SceneDuel(0);
            int deathRoll=duel==2 ? Random.Shared.Next(100) : -1;
            result=s.RaidOutcome(duel,deathRoll);
            File.AppendAllText(log,
                $"자객 {rival} / 단기접전 {duel} / 패배 시 사망 {s.DeathChance}% / 추첨 {deathRoll} / {result}\n");

            switch (result)
            {
                case RaidResult.Won:
                    OfficerDialogue.Show((rival,"이런…… 칼끝조차 닿지 않다니!"),
                        (s.Hero,"칼을 놓고 물러가라!\n네 주인에게는 내게 직접 오라 전해라."));
                    break;
                case RaidResult.Draw:
                    OfficerDialogue.Show((rival,"칫… 누가 온다!"),
                        (s.Hero,"이봐라! 저놈을 쫓아라!\n…젠장, 벌써 담을 넘었나."));
                    break;
                case RaidResult.Escaped:
                    var hero=World.Officer(s.Hero);
                    int lost=Math.Min(1,hero.StrategyPoints);
                    if (lost>0) hero.StrategyPoints-=lost;
                    OfficerDialogue.Show((rival,"여기까지다! ……칫, 벌써 호위병이 왔나!"),
                        (s.Hero,lost>0 ? "크윽… 하마터면 목이 달아날 뻔했군.\n(전략점수 1 감소)" :
                            "크윽… 하마터면 목이 달아날 뻔했군."));
                    break;

                case RaidResult.Fatal:
                    OfficerDialogue.Show((rival,"이제 그 입을 영영 열지 못하겠군."),
                        (s.Hero,"한마디만 해 달라던 그들의 말을……\n그때 들었어야 했거늘……"));
                    break;
            }
        }
        finally { Practice.SetSceneAssassin(rival,false); }

        if (result is RaidResult.Won or RaidResult.Draw or RaidResult.Escaped && SameHero() && s.Sponsor!=0)
        {
            var book=current.Politics;
            var own=book.Blocs.FirstOrDefault(b=>b.Force==s.Force && b.Members.Contains(s.Hero));
            int skill=current.OfficeSkill(s.Hero,0);
            if (own?.Board?.Seats[0] is ushort spy && spy!=0 && own.Regard(spy)>-2)
                skill=Math.Max(skill,current.OfficeSkill(spy,0));

            bool tracedPatron=own!=null && book.HasEvidence(s.Force,own.Leader,s.Patron);
            int chance=Math.Clamp(skill/2+(result==RaidResult.Won ? 50 : result==RaidResult.Draw ? 35 : 20)
                +(own?.Working(Duty.Scout)==true ? 10 : 0)+(tracedPatron ? 15 : 0),15,95);
            int clue=Random.Shared.Next(100);
            var verdict=InquiryResult.Abandoned;
            if (!OfficerDialogue.Show((s.Hero,"자객이 흘린 전낭에 전표가 들었군.\n돈을 댄 자를 알아낼 수도 있겠어.")) ||
                !SameHero()) return;

            int follow=BoardAnswer((tracedPatron ? "방첩 기록과 일치합니다. " : "")
                +$"전표의 출처를 조사하시겠습니까?  성공 {chance}%","배후를 추적한다","여기서 멈춘다");
            if (!SameHero()) return;

            if (follow==0)
            {
                if (clue>=chance) verdict=InquiryResult.Unsolved;
                else
                {
                    string evidence=s.Patron==0 ? $"{OfficerName(s.Sponsor)} 개인이 은자를 내주었군." :
                        $"{OfficerName(s.Patron)} 일파의 장부와 일치한다.\n{OfficerName(s.Sponsor)}의 이름도 적혀 있군.";
                    if (!OfficerDialogue.Show((s.Hero,evidence)) || !SameHero()) return;

                    int choice=BoardAnswer("배후를 밝혔습니다. 어떻게 하시겠습니까?","증거를 공개한다","용서한다",
                        "비밀에 부친다");
                    if (!SameHero()) return;

                    verdict=choice switch { 0=>InquiryResult.Exposed,1=>InquiryResult.Pardoned,
                        _=>InquiryResult.Concealed };
                }
            }

            current.FinishInquiry(new(s.Date,s.Force,s.Hero,s.Sponsor,s.Patron,chance,clue,verdict));
            LogPolitics(book);
            File.AppendAllText(log,
                $"자객 배후 / 의뢰인 {OfficerName(s.Sponsor)} / 자금 {(s.Patron==0 ? "개인" : OfficerName(s.Patron)+" 일파")} / 성공률 {chance} / 추첨 {clue} / {verdict}\n");
            OfficerDialogue.Show((s.Hero,verdict switch
            {
                InquiryResult.Unsolved=>"전표의 인장이 뭉개져 있군.\n이걸로는 누구의 소행인지 알 수 없다.",
                InquiryResult.Exposed=>"이 전표를 평정에 내놓겠다.\n누가 칼을 사주했는지 모두 알게 되겠지.",
                InquiryResult.Pardoned=>"…됐다. 이번 한 번만 눈감아 주자.",
                InquiryResult.Concealed=>"아직은 밝힐 때가 아니다. 전표는 간직해 두자.",
                _=>"더 깊이 파고들지는 않겠다."
            }));
        }

        if (result!=RaidResult.Fatal || !SameHero()) return;

        File.AppendAllText(log,"자객 습격 / 주인공 사망 처리 시작\n");
        bool sent=OfficerFate.Kill(s.Hero);
        if (World.SessionId!=epoch || session!=current) return;

        byte? role=World.TryGetOfficer(s.Hero)?.GetComponent<OfficerAffiliationComponent>()?.Read().RoleId;
        File.AppendAllText(log,
            $"사망 명령 반환 {sent} / 기존 신분 {role} / 현재 주인공 {World.Protagonist?.GetComponent<OfficerComponent>()?.Id}\n");
    }
}
