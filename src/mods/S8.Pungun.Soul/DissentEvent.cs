using S8.Scripting;

namespace S8.Soul;

public sealed partial class SoulMod
{
    private void HearDissent(SoulSession current,MarchBloc bloc,LeadershipContest contest)
    {
        ushort hero=bloc.Leader, rival=contest.Candidate;
        bool Polite(ushort id)=>ExchangeCommand.Speech(id,hero)==SpeechLevel.Up;
        ushort reporter=bloc.Reporter(id=>current.Seat(id)?.Force==bloc.Force);
        if (!OfficerDialogue.ShowKeep(DissentScenes.Opening(bloc,reporter,OfficerName,Polite))) return;

        string title=DissentScenes.Title(bloc);
        bool advisor=bloc.Board?.Seats.Contains(rival)==true;
        int path=BoardAnswer($"「{title}」 어떻게 대응하시겠습니까?", "담판한다","문책한다","거취를 정한다");

        var (risk,failedPersuasion)=DissentPlan.Decide(bloc,DissentAction.Observe).Outcome switch
        {
            DissentOutcome.Transferred=>("동료들은 수장 교체를 지지합니다.","수장 교체"),
            DissentOutcome.Divided=>("동료들의 뜻이 갈려 일파가 분열됩니다.","일파 분열"),
            _=>("동료들은 현 수장을 지지합니다.","수장 유지")
        };

        int choice=path switch
        {
            0=>BoardAnswer($"회유 실패 시 {failedPersuasion}, 설전 패배 시 수장 교체","회유한다","설전한다"),
            1 when advisor=>BoardAnswer("어떤 처분을 내리시겠습니까?","직책 해임","일파 제명"),
            1=>1,
            2=>BoardAnswer(risk,"물러난다","동료에게 맡긴다"),
            _=>-1
        };

        var action=(path,choice) switch
        {
            (0,0)=>DissentAction.Persuade,
            (0,1)=>DissentAction.Debate,
            (1,0)=>DissentAction.Dismiss,
            (1,1)=>DissentAction.Expel,
            (2,0)=>DissentAction.Yield,
            (2,1)=>DissentAction.Observe,
            _=>DissentAction.Defer
        };

        int score=0;
        var debate=MarchDebate.None;
        if (action==DissentAction.Persuade)
        {
            score=bloc.Persuasion(current.OfficeSkill(hero,3),current.PoliticalBond(rival,hero));
            OfficerDialogue.Show((hero,"그동안 내 말만 앞세웠군.\n다음에는 그대가 먼저 뜻을 펼쳐 보시오."),
                (rival,score>=75 ? Polite(rival) ? "그 약속을 믿고 동료들을 설득하겠습니다."
                    : "그 말이라면 동료들도 마음을 돌릴 거요."
                    : Polite(rival) ? "이미 여러 번 기다렸습니다.\n이제 동료들에게 물어 보시지요."
                    : "그 말을 몇 번이나 들었는지 모르겠소.\n이제 동료들의 뜻을 물읍시다."));
        }

        if (action==DissentAction.Debate)
        {
            OfficerDialogue.Show((hero,"좋소. 누가 앞장설 만한지\n모두가 보는 앞에서 겨뤄 봅시다."));
            debate=current.CouncilBridge.DebateCommand(hero,rival);
        }

        var plan=DissentPlan.Decide(bloc,action,score,debate);
        if (action==DissentAction.Expel)
        {
            string warning=bloc.Members.Length-plan.Departed.Length<2 ? "일파가 해산됩니다." :
                plan.Departed.Length>1 ? $"동조자 {plan.Departed.Length-1}명도 떠납니다." : "일파에서 내보냅니다.";
            if (BoardAnswer($"{OfficerName(rival)} 제명 시 {warning}","제명한다","보류한다")!=0)
                plan=DissentPlan.Decide(bloc,DissentAction.Defer);
        }

        var before=current.Politics;
        current.SettleDissent(bloc,plan,
            World.TryGetOfficer(rival)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId);
        if (ReferenceEquals(before,current.Politics))
        {
            OfficerDialogue.Show((hero,"형편이 달라졌군. 사정을 다시 살펴봅시다."));
            return;
        }

        LogPolitics(before);
        File.AppendAllText(Path.Combine(Context.ModDirectory,"march-opinions.log"),
            $"{title} / 수장 {OfficerName(hero)} / 주동자 {OfficerName(rival)} / 동조 {string.Join(", ",contest.Followers.Select(id=>OfficerName(id)))} / 선택 {plan.Action} / 회유 {score} / 설전 {debate} / 결과 {plan.Outcome} / 이탈 {plan.Departed.Length}명\n");

        string ending=plan.Outcome switch
        {
            DissentOutcome.Unresolved when plan.Action==DissentAction.Defer=>
                "지금 답을 내리기엔 마음이 무겁군.\n다음 평정 때 다시 이야기합시다.",
            DissentOutcome.Reconciled=>"고맙소. 다시 한자리에 모여\n우리 앞날을 의논합시다.",
            DissentOutcome.Stayed when debate==MarchDebate.Won=>
                "오늘은 내가 이겼으나 그대 말도 일리가 있소.\n앞으로도 쓴소리를 아끼지 마시오.",
            DissentOutcome.Stayed=>"동료들이 내게 다시 한번 맡기겠다 하는군.\n그 뜻을 저버리지 않겠소.",
            DissentOutcome.Transferred when debate==MarchDebate.Lost=>
                "내가 졌소. 약속대로 물러나겠소.\n이제 동료들을 잘 부탁하오.",
            DissentOutcome.Transferred=>"이제부터 그대가 앞장서시오.\n나도 한 사람의 동료로 힘을 보태겠소.",
            DissentOutcome.Divided=>"끝내 한뜻을 이루지 못했군.\n그대와 뜻이 맞는 이들을 데리고 따로 나서시오.",
            DissentOutcome.Dismissed=>"오늘부로 자문위원 자리에서 물러나시오.\n일파에 남아 지켜볼 기회는 주겠소.",
            DissentOutcome.Expelled when bloc.Members.Length-plan.Departed.Length<2=>
                "다들 떠나고 나만 남았군…\n우리 일파도 오늘로 끝이로다.",
            DissentOutcome.Expelled when plan.Departed.Length>1=>
                $"그대를 내보내니 {plan.Departed.Length-1}명이나 함께 떠났군.\n남은 이들과 길을 찾아야겠어.",
            DissentOutcome.Expelled=>"오늘로 그대와의 연은 여기까지요.\n이제 우리 일파에서 떠나시오.",
            _=>"오늘은 승부를 가리지 못했군.\n다음 평정까지는 그대로 두겠소."
        };

        OfficerDialogue.Show((hero,ending));
    }
}
