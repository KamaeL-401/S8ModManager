using S8.Scripting;

namespace S8.Soul;

internal sealed partial class SoulSession
{
    internal MarchBloc? PendingLeadership => Politics.Blocs.FirstOrDefault(b => b.Offer?.Hero == marchHero ||
        b.Contest is { } c && (c.Candidate == marchHero || b.Leader == marchHero));

    internal void DecideLeadership(LeadershipOffer offer, bool accept)
    {
        if (marchHero == offer.Hero) SavePolitics(Politics.Answer(offer, accept));
    }
}

internal static class LeadershipScene
{
    internal static bool? Ask(LeadershipOffer offer, string cause, int peers, SpeechLevel tone)
    {
        if (!OfficerDialogue.ShowKeep((offer.Deputy, cause), (offer.Deputy, Invite(offer.Succession, tone))))
            return null;

        int choice;
        try
        {
            choice = TalkChoice.Ask($"동료 {peers}명의 추대를 받아들이시겠습니까?", "수락한다", "사양한다");
        }
        // 원작의 미선택 반환값 -1은 공용 호출부에서 예외로 변환된다.
        catch (EngineCallException error) when (error.Status == ConnectionStatus.InvalidApi)
        {
            choice = -1;
        }

        if (choice is 0 or 1) return choice == 0;

        OfficerDialogue.Show((offer.Hero, "조금 더 생각할 시간을 주시오."));
        return null;
    }

    internal static string Cause(MarchDemand demand, string focus, bool self) => demand switch
    {
        MarchDemand.Advance => $"{focus}에서 군사를 내어\n우리의 강토를 넓힐 때입니다.",
        MarchDemand.Guard => $"지금은 {focus}의 성벽을 굳게 지키고\n백성을 돌보는 일이 먼저입니다.",
        MarchDemand.BackProposer when self => "그간 내신 계책을 듣고 뜻을 함께한 이들이\n이제는 한자리에 모였습니다.",
        MarchDemand.BackProposer => $"{focus} 공의 출진 계책에 힘을 보태자고\n여럿이 뜻을 모았습니다.",
        _ => $"{focus} 공이 또다시 출진을 청하면\n이번에는 다 함께 만류할 생각입니다."
    };

    internal static string Invite(bool succession, SpeechLevel level)
    {
        string opening = succession ? "앞장서던 이가 떠나 자리가 비었소." : "우리의 뜻을 한목소리로 전하고 싶소.";
        return level switch
        {
            SpeechLevel.Up =>
                (succession ? "이제 저희를 이끌 분이 필요합니다." : "저희가 의논한 끝에 뜻을 모았습니다.") +
                "\n부디 저희를 이끌어 주십시오.",
            SpeechLevel.Down => (succession ? "이제 그대가 앞장설 차례일세." : "다들 그대라면 믿고 따르겠다더군.") +
                "\n우리의 뜻을 대변해 주겠는가?",
            _ => opening + "\n그대가 우리를 이끌어 주겠소?"
        };
    }

    internal static string Reply(bool accept, SpeechLevel level) => (accept, level) switch
    {
        (true, SpeechLevel.Up) => "저를 믿어 주시니 힘이 납니다.\n앞으로는 제가 앞장서겠습니다.",
        (true, SpeechLevel.Down) => "좋네. 내가 앞장서겠네.\n그대도 옳다 여기는 바를 기탄없이 말해 주게.",
        (true, _) => "좋소. 그대들과 뜻을 함께한 만큼\n앞장서는 일도 내가 맡겠소.",
        (false, SpeechLevel.Up) => "뜻은 변함없습니다만, 앞장서는 일은\n다른 분께 맡기고 싶습니다.",
        (false, SpeechLevel.Down) => "나는 그대가 나서는 편이 좋겠네.\n곁에서 힘을 보태겠네.",
        _ => "그 뜻에는 나도 변함이 없소.\n이번에는 그대가 앞장서 주시오."
    };
}

public sealed partial class SoulMod
{
    private bool offeringLeadership;
    private string OfficerName(ushort id) =>
        World.TryGetOfficer(id)?.GetComponent<OfficerComponent>()?.Name ?? $"장수 {id}";

    private void OfferLeadership()
    {
        if (offeringLeadership || session is not { NeedsDream: false, PendingLeadership: { } bloc }
            || dreamView != null) return;

        if (World.PlayerReadyPlace is not (PlayerReadyPlace.City or PlayerReadyPlace.CouncilMenu))
        {
            if (World.PlayerReadyPlace is PlayerReadyPlace.SaveOpening or PlayerReadyPlace.CouncilOpening)
                World.RequestScreenReady();
            return;
        }

        if (bloc.Contest is { } contest)
        {
            if (World.PlayerReadyPlace != PlayerReadyPlace.CouncilMenu) return;

            offeringLeadership = true;
            try { DiscussLeadership(session, bloc, contest); }
            finally { offeringLeadership = false; }
            return;
        }

        if (bloc.Offer is not { } offer) return;

        ushort hero = offer.Hero, speaker = offer.Deputy;
        if (session.Seat(hero)?.Force != bloc.Force || session.Seat(speaker)?.Force != bloc.Force) return;

        string focus = bloc.Demand is MarchDemand.Guard or MarchDemand.Advance
            ? World.City(bloc.Focus).Name : OfficerName(bloc.Focus);
        string cause = LeadershipScene.Cause(bloc.Demand, focus, bloc.Focus == hero);
        var tone = ExchangeCommand.Speech(speaker, hero);
        var reply = ExchangeCommand.Speech(hero, speaker);
        offeringLeadership = true;

        try
        {
            if (LeadershipScene.Ask(offer, cause, bloc.Members.Length - 1, tone) is not bool accept) return;

            var before = session.Politics;
            session.DecideLeadership(offer, accept);
            if (ReferenceEquals(before, session.Politics)) return;

            LogPolitics(before);
            OfficerDialogue.Show((hero, LeadershipScene.Reply(accept, reply)),
                (speaker, accept
                    ? tone == SpeechLevel.Down ? "든든하군. 나도 힘껏 돕겠네."
                    : "마음이 놓입니다. 저도 힘껏 돕겠습니다."
                    : tone == SpeechLevel.Down ? "그렇다면 내가 맡겠네. 잘 부탁하네."
                    : "그렇다면 제가 맡겠습니다. 앞으로도 힘을 보태 주십시오."));
        }
        finally { offeringLeadership = false; }
    }
}
