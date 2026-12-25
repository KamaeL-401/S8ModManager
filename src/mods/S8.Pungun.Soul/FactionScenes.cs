using S8.Scripting;

namespace S8.Soul;

internal enum EpisodeKind { Letter, Meeting, Report, Betrayal, Peace }

internal sealed record EpisodeScript(string Kind,string Title,string Opening,string Speech,string Question,
    string First,string Second,string Accept,string Refuse,string FirstEnding,string SecondEnding)
{
    internal EventTalkLine[] Lines(ushort hero,ushort speaker) =>
    [
        EventTalkLine.Narration(Opening),
        new(hero,speaker,false,OfficerDialogue.Apply(speaker,Speech)),
        .. EventTalkLine.Question(hero,speaker,Question,First,Second),
        EventTalkLine.Branch(hero,speaker,EventTalkControl.FirstAnswer),
        new(hero,speaker,true,OfficerDialogue.Apply(hero,Accept)),
        EventTalkLine.Narration(FirstEnding),
        EventTalkLine.Branch(hero,speaker,EventTalkControl.SecondAnswer),
        new(hero,speaker,true,OfficerDialogue.Apply(hero,Refuse)),
        EventTalkLine.Narration(SecondEnding),
        EventTalkLine.Branch(hero,speaker,EventTalkControl.Join)
    ];
}

internal sealed record FactionEpisode(int Date,EpisodeKind Kind,ushort Hero,ushort Peer,ushort Speaker,bool First=false)
{
    internal bool Valid(int now)=>Date>0 && Date<=now && Enum.IsDefined(Kind) && Hero!=0 && Peer!=0 &&
        Speaker!=0 && Hero!=Peer && Hero!=Speaker &&
        (Speaker==Peer)==(Kind is EpisodeKind.Meeting or EpisodeKind.Peace);

    internal EpisodeScript Script(Func<ushort,string> name)=>Kind switch
    {
        EpisodeKind.Letter=>new("밀서","봉인이 뜯긴 서찰",
            $"깊은 밤, {name(Speaker)}의 소매에서\n봉인이 뜯긴 서찰 한 통이 나왔다.",
            $"{name(Peer)} 일파의 일은 전에도 알려 드렸지요?\n다음에도 이리로 가져오면 되겠습니까?",
            "밀서를 어찌 처리할까?","밀서를 받아 둔다","상대 수장에게 돌려보낸다",
            "서찰은 두고 가시오. 다음에도 이 문으로 오시오.",
            "이건 그대의 수장에게 직접 돌려주겠소.\n…다시는 이 문을 넘지 마시오.",
            "밀서를 건넨 이는 문밖을 한참 살피더니\n골목길로 사라졌다.",
            "서찰을 돌려받은 수장은 봉인을 살피더니\n그 자리에서 서찰을 불살랐다."),
        EpisodeKind.Meeting=>new("밀회","등잔 아래의 맹약",
            "하인들이 물러가자 두 수장은\n등잔 하나를 사이에 두고 마주 앉았다.",
            "평정 때마다 혼자서 참 애쓰시더군.\n어떻소, 이참에 나와 손을 잡는 게?",
            "두 일파의 연대를 맺을까?","연대를 맺는다","독자 노선을 지킨다",
            "좋소. 내일은 내가 먼저 그대 곁에 앉겠소.",
            "그때 가서야 어찌 될지 누가 알겠소?\n미리 약조할 수는 없구려.",
            "등잔이 꺼지기 전, 두 일파는 연대를 맺었다.",
            "한동안 말이 없었다.\n마침내 맞은편에서 먼저 자리를 떴다."),
        EpisodeKind.Report=>new("고변","문틈으로 새어 든 말",
            $"한밤중에 {name(Speaker)}의 목소리가 들렸다.\n다급히 문을 두드리는 소리에 온 집안이 깨어났다.",
            $"놈들을 뒤쫓아 봤더니…\n글쎄, {name(Peer)} 일파와 한패였습니다!",
            "역추적한 사실을 밝힐까?","상대 수장에게 항의한다","고변자를 감싸 준다",
            "그자에게 당장 서한을 보내시오!\n언제까지 감출 수 있을 줄 알았느냐고!",
            "걱정 마시오. 그대가 일러 줬다는 말은\n내 입에서 나가지 않을 테니.",
            "항의 서한을 들고 갔던 심부름꾼은\n답장 한 장 받지 못하고 돌아왔다.",
            "고변자는 몇 번이나 허리를 굽혀 절하고는\n어둠 속으로 사라졌다."),
        EpisodeKind.Betrayal=>new("배신","찢어진 맹세",
            $"{name(Peer)} 일파와 내통하다 붙잡힌\n{name(Speaker)}의 이마에 땀이 맺혔다.",
            "자, 잠깐만 제 말을 들어 주십시오!\n오죽 답답했으면 제가 그자들을 찾았겠습니까!",
            "내통한 동료를 어찌 대할까?","불만을 듣고 용서한다","엄히 질책한다",
            "…좋소. 오늘은 그 죄를 묻지 않겠소.\n대체 무엇이 그리 답답했는지 말해 보시오.",
            "그래서 우리 사정을 모조리 팔아넘겼단 말이오!\n썩 물러가시오!",
            "두 사람이 이야기를 마쳤을 때는\n벌써 첫닭이 울고 있었다.",
            "끝내 대답은 없었다.\n뒤이어 문이 쾅 닫혔다."),
        EpisodeKind.Peace=>new("화해","다시 채운 술잔",
            "두 수장 사이에 빈 술잔이 놓였다.\n한참 만에 맞은편에서 술병을 들었다.",
            "우리 둘이 등을 돌리고 지내니 아랫사람들까지\n길을 돌아간다 하오. 이쯤에서 그만둡시다.",
            "화해의 잔을 받을까?","잔을 받는다","잔을 엎어 둔다",
            "첫 잔은 그대가 따랐으니 다음 잔은 내 차례요.",
            "아직은 그대와 한 상에서 술을 마실 수 없소.",
            "술병을 두어 번 더 들이고 나서야\n두 수장의 웃음소리가 잦아들었다.",
            "탁, 하는 소리에 술병을 든 손이 멎었다.\n한동안 아무도 입을 열지 않았다."),
        _=>throw new ArgumentOutOfRangeException(nameof(Kind))
    };
}

internal sealed partial record MarchLedger
{
    internal FactionEpisode? ChooseEpisode(byte force,ushort hero,HashSet<ushort> present)
    {
        if (Episode!=null && Episode.Date>Council-6) return null;

        var leaders=Blocs.Where(b=>b.Force==force && b.Leader!=0 && b.Contest==null && b.Offer==null)
            .ToDictionary(b=>b.Leader);
        if (!leaders.TryGetValue(hero,out var own)) return null;

        foreach (var spy in (Insiders ?? []).Reverse())
        {
            if (spy.Force!=force || spy.Date<=Council-6 || !present.Contains(spy.Officer) ||
                !leaders.TryGetValue(spy.Source,out var source) || !source.Members.Contains(spy.Officer) ||
                !leaders.ContainsKey(spy.Contact)) continue;
            if (spy.Source==hero && spy.Result==Betrayal.Caught)
                return new(Council,EpisodeKind.Betrayal,hero,spy.Contact,spy.Officer);
            if (spy.Contact==hero && spy.Result==Betrayal.Leak)
                return new(Council,EpisodeKind.Letter,hero,spy.Source,spy.Officer);
        }

        ushort witness=
            own.Members.Where(id=>id!=hero && present.Contains(id)).OrderByDescending(own.Regard).FirstOrDefault();
        if (witness!=0 && Operations?.LastOrDefault(o=>o.Force==force && o.Target==hero && o.Traced &&
            o.Date>Council-6 && leaders.ContainsKey(o.Actor)) is { } attack)
            return new(Council,EpisodeKind.Report,hero,attack.Actor,witness);

        foreach (var peer in leaders.Keys)
        {
            if (peer==hero || !present.Contains(peer)) continue;

            var pact=Relation(force,hero,peer);
            if (pact.Allied || pact.Promise!=null || pact.LastTalk==Council ||
                Episode is { } last && last.Hero==hero && last.Peer==peer && last.Date>Council-12) continue;
            if (pact.Trust>=2) return new(Council,EpisodeKind.Meeting,hero,peer,peer);
            if (pact.Trust<0) return new(Council,EpisodeKind.Peace,hero,peer,peer);
        }

        return null;
    }

    internal MarchLedger ResolveEpisode(byte force,FactionEpisode scene,bool first)
    {
        var next=this with { Episode=scene with { First=first } };
        if (scene.Kind==EpisodeKind.Betrayal || scene.Kind==EpisodeKind.Letter && first ||
            scene.Kind==EpisodeKind.Report && !first)
        {
            int shift=scene.Kind switch
            {
                EpisodeKind.Betrayal=>first ? 2 : -1,
                EpisodeKind.Letter=>-1,
                _=>1
            };

            ushort leader=scene.Kind==EpisodeKind.Letter ? scene.Peer : scene.Hero;
            return next with { Blocs=Blocs.Select(b=>b.Force==force && b.Leader==leader
                ? b.ShiftTrust(scene.Speaker,shift,Council) : b).ToArray() };
        }

        var pact=Relation(force,scene.Hero,scene.Peer);
        var changed=scene.Kind switch
        {
            EpisodeKind.Letter=>pact.Shift(1,AccordEvent.Conciliation),
            EpisodeKind.Report=>pact.Shift(-1,AccordEvent.Disclosed),
            EpisodeKind.Meeting when first=>pact with { Allied=true,Result=AccordEvent.Alliance },
            EpisodeKind.Peace when first=>pact.Shift(2,AccordEvent.Conciliation),
            _=>pact.Shift(-1,AccordEvent.Rejected)
        };

        return next.RecordAccord(changed with { LastTalk=Council });
    }
}

internal sealed partial class SoulSession
{
    internal void AnswerEpisode(byte force,FactionEpisode scene,bool first)=>
        SavePolitics(Politics.ResolveEpisode(force,scene,first));
}

public sealed partial class SoulMod
{
    private bool DiscussEpisode(SoulSession current,byte force,ushort hero,HashSet<ushort> present)
    {
        var before=current.Politics;
        if (before.ChooseEpisode(force,hero,present) is not { } scene) return false;

        var epoch=World.SessionId;
        var script=scene.Script(OfficerName);

        // 교류 사건의 밤 방과 음악을 사용한다.
        int? choice;
        try { choice=EventTalk.PlayWaitingChoice(script.Lines(hero,scene.Speaker),198,53,23,script.Title); }
        catch (EngineCallException error) when (error.Status is ConnectionStatus.InvalidApi
            or ConnectionStatus.InvalidBinding)
        {
            choice=null;
        }

        if (World.SessionId!=epoch || session!=current || current.Politics!=before ||
            World.Protagonist?.GetComponent<OfficerComponent>()?.Id!=hero) return true;
        if (choice==null) return false;

        if (choice is 0 or 1)
        {
            current.AnswerEpisode(force,scene,choice==0);
            LogPolitics(before);
        }

        return true;
    }
}
