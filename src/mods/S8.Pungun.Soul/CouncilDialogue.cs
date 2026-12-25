namespace S8.Soul;

internal static class CouncilDialogue
{
    internal static string Proposal(MarchDemand demand, string subject, bool alternate) => (demand, alternate) switch
    {
        (MarchDemand.Advance, false) => $"{subject}에서 군사를 내시려거든\n지금부터 군량을 모아 두셔야 합니다.",
        (MarchDemand.Advance, true) => $"{subject}에서 적진까지 며칠이나 걸릴지…\n제가 먼저 길을 살펴보겠습니다.",
        (MarchDemand.Guard, false) => $"{subject}의 수비가 먼저입니다.\n성벽을 손보고 수비병을 늘려야 합니다.",
        (MarchDemand.Guard, true) => $"우선 {subject}의 성문부터 돌아보시지요.\n저만한 군사로 밤을 지킬 수 있겠습니까?",
        (MarchDemand.BackProposer, false) =>
            $"잠깐, {subject}의 생각도 한번 들어 보시지요.\n분명 무슨 수가 있을 겁니다.",
        (MarchDemand.BackProposer, true) => $"{subject}의 계책이라면 저도 따르겠습니다.\n한번 맡겨 보시지요!",
        (MarchDemand.OpposeProposer, false) =>
            $"또 {subject}의 말대로 하시렵니까?\n다른 장수들은 어찌 불러 모으셨습니까!",
        (MarchDemand.OpposeProposer, true) =>
            $"아무리 {subject}의 계책이라 해도…\n달리 좋은 수가 없는지 더 들어 보시지요.",
        _ => throw new ArgumentOutOfRangeException(nameof(demand))
    };

    // 반대편도 자신이 주장하는 방침을 기준으로 말한다.
    internal static string Argument(MarchDemand demand, int turn) => (demand, turn % 3) switch
    {
        (MarchDemand.Advance, 0) => "언제까지 성문만 걸어 잠그고 있을 겁니까!\n적이 전열을 갖추기 전에 쳐야 합니다.",
        (MarchDemand.Advance, 1) => "옳소! 그러자면 군마에 먹일 꼴도\n지금부터 모아 두어야 합니다.",
        (MarchDemand.Advance, 2) => "길을 아는 자를 미리 구해 두면\n출진하는 날 한나절은 벌 수 있습니다.",
        (MarchDemand.Guard, 0) => "군사를 내보낸 사이 적이 들이치면\n누가 이 성을 지키겠습니까?",
        (MarchDemand.Guard, 1) => "그렇습니다. 성벽이 아무리 높아도\n지킬 군사가 없으면 무슨 소용입니까?",
        (MarchDemand.Guard, 2) => "봉화가 오른 뒤에야 군사를 모으겠습니까?\n지금 망루마다 파수를 늘려야 합니다.",
        (MarchDemand.BackProposer, 0) => "아니, 끝까지 들어 보지도 않고\n어찌 그르다 하십니까?",
        (MarchDemand.BackProposer, 1) => "저도 그분을 믿습니다.\n이번 한 번만 맡겨 보십시오.",
        (MarchDemand.BackProposer, 2) => "벌써부터 의심하실 것 있습니까?\n먼저 무슨 수가 있는지 들어 보시지요.",
        (MarchDemand.OpposeProposer, 0) => "한 사람 말만 들으실 바에야\n저희는 이만 물러가도 되겠습니까?",
        (MarchDemand.OpposeProposer, 1) => "이 자리에 모인 장수가 어디 한둘입니까?\n제게도 할 말이 있습니다!",
        (MarchDemand.OpposeProposer, 2) =>
            "그 계책 말고는 정녕 달리 길이 없겠습니까?\n다른 이의 말도 좀 들어 주십시오.",
        _ => throw new ArgumentOutOfRangeException(nameof(demand))
    };

    internal static string MarchObjection(MarchReason reason) => reason switch
    {
        MarchReason.Governor or MarchReason.Exposed => "지금 군사를 내보내면 이 성은 누가 지키겠습니까?",
        MarchReason.Recovery => "지난 싸움에서 다친 이들이 아직도\n일어나지 못하는데 또 싸우란 말씀이십니까?",
        MarchReason.Betrayal => "한 번 등을 돌린 분께\n또다시 군사를 맡기라니요!",
        MarchReason.Distant => "흠… 대체 무슨 수로 이긴다는 겁니까?",
        MarchReason.Cautious => "먼저 척후를 보내 돌아올 길을 살피시지요.\n군사를 내는 것은 그 뒤에도 늦지 않습니다.",
        MarchReason.Consolidation => "지금은 성을 굳게 지키고\n군량부터 넉넉히 쌓아 두시지요.",
        MarchReason.DreamAim => "먼 땅을 탐하다가 제 집을 잃겠습니다.\n우선 이곳부터 지키시지요.",
        MarchReason.DutyBound => "우리가 떠난 사이 적이 들이닥치면\n성안의 백성은 누가 지킵니까?",
        MarchReason.Grudge => "제 가족의 목숨을 빼앗고도 모자라\n이젠 저더러 죽으러 가란 말씀이십니까!",
        MarchReason.Directive => "제가 꼭 말려 달라는 부탁을 받고 왔습니다.\n부디 출진만은 거두어 주십시오!",
        MarchReason.HeirRival => "아직 후계도 정하지 못했는데\n벌써 병권까지 쥐여 주시렵니까?",
        MarchReason.Strategist => "책사의 말이 옳습니다.\n적이 우릴 꾀어내려는 거라면 어쩌시겠습니까?",
        MarchReason.Stability => "백성들이 겨우 한숨 돌리게 됐는데\n또 군사를 일으키시겠다니요!",
        MarchReason.Humane => "이길 가망도 없는 싸움에\n애먼 장졸들만 죽어 나갑니다!",
        MarchReason.Bloc => "저만 말리는 줄 아십니까?\n둘러보십시오. 다들 고개를 젓고 있지 않습니까!",
        MarchReason.Military => "군무를 맡은 이조차 말리고 있습니다.\n지금은 때가 아닙니다!",
        MarchReason.Overruled => "지난번에도 그렇게 말렸건만…\n이번만은 제발 저희 말을 들어 주십시오!",
        MarchReason.Silence => "그때는 아무 말씀도 없으시더니\n이제 와서 당장 군사를 내라니요!",
        _ => "적이 어찌 나오는지 먼저 보시지요.\n그 뒤에 군사를 내도 늦지 않습니다."
    };
}
