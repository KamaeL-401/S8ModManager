namespace S8.Soul;

internal static class DissentScenes
{
    private enum Scene { Majority, Advisor, Appointment, Council, Challenge }

    private static Scene Select(MarchBloc bloc)
    {
        var contest = bloc.Contest!;
        if (contest.Followers.Length * 2 > bloc.Members.Length) return Scene.Majority;
        if (bloc.Board?.Seats.Contains(contest.Candidate) == true) return Scene.Advisor;

        var opinion = bloc.Internal?.Opinions.GetValueOrDefault(contest.Candidate);
        if (opinion?.Cause is BoardCause.Dismissed or BoardCause.PassedOver or BoardCause.Outsider)
            return Scene.Appointment;

        return opinion is { Round: > 0, Net: < 0 } ? Scene.Council : Scene.Challenge;
    }

    internal static string Title(MarchBloc bloc) => Select(bloc) switch
    {
        Scene.Majority => "기울어진 저울",
        Scene.Advisor => "곁에 앉은 이의 간언",
        Scene.Appointment => "자리를 둘러싼 앙금",
        Scene.Council => "평정이 끝난 뒤",
        _ => "두 갈래 길"
    };

    internal static (ushort Speaker,string Text)[] Opening(MarchBloc bloc, ushort reporter,
        Func<ushort,string> name, Func<ushort,bool> polite)
    {
        var contest = bloc.Contest!;
        ushort rival = contest.Candidate;
        string who = name(rival);
        bool up = polite(rival);
        List<(ushort Speaker,string Text)> lines = [];

        if (reporter != 0)
        {
            int count = contest.Followers.Length;
            lines.Add((reporter, polite(reporter)
                ? $"큰일입니다! {who} 공을 비롯해\n{count}명이 수장을 바꾸자고 나섰습니다!"
                : $"이보시오, 소식 들었소?\n{who} 공을 비롯해 {count}명이 수장을 바꾸자 하오!"));
        }

        switch (Select(bloc))
        {
            case Scene.Majority:
                lines.Add((rival, up
                    ? "한 사람씩 뜻을 물어 보시지요.\n이미 절반이 넘는 이들이 제 편입니다."
                    : "동료들에게 직접 물어보시오.\n이미 절반이 넘는 이들이 내 편이오."));
                lines.Add((bloc.Leader, "허… 그대 혼자인 줄 알았더니\n그 많은 이들이 나를 등졌단 말인가?"));
                lines.Add((rival, up
                    ? "동료들이 둘로 갈라지기 전에\n제게 수장 자리를 넘겨 주십시오."
                    : "동료들이 두 편으로 갈라지기 전에\n내게 자리를 넘겨 주시오."));
                break;

            case Scene.Advisor:
                int slot = Array.IndexOf(bloc.Board!.Seats,rival);
                string office = FactionScreen.Offices[slot];
                lines.Add((rival, up
                    ? $"제게 {office} 자리를 맡기셨으니\n오늘은 쓴소리 좀 하겠습니다."
                    : $"내게 {office} 자리까지 맡기셨으니\n내 오늘은 한마디 해야겠소."));
                lines.Add((bloc.Leader, "그대가 오늘 하려는 말은…\n내게 물러나라는 뜻이오?"));
                lines.Add((rival, up
                    ? "예. …그 자리는 제가 맡겠습니다."
                    : "그렇소. 이제부터는 내가 맡겠소!"));
                break;

            case Scene.Appointment:
                var grievance = bloc.Internal!.Opinions[rival];
                string post = FactionScreen.Offices[grievance.Slot];
                lines.Add((rival, grievance.Cause == BoardCause.Outsider
                    ? up ? $"갓 들어온 이에게 {post} 자리를 주셨지요.\n그날부터 한 가지 묻고 싶었습니다."
                         : $"갓 들어온 이에게 {post} 자리를 주던 날,\n내 묻고 싶은 게 있었소."
                    : up ? $"제가 {post} 자리에서 물러나던 날,\n차마 여쭙지 못한 말이 있습니다."
                         : $"내가 {post} 자리에서 물러나던 날,\n미처 하지 못한 말이 있소."));
                lines.Add((rival, up
                    ? "저희가 맡은 자리는 바뀌는데\n어찌 수장 자리만은 그대로여야 합니까?"
                    : "우리가 맡은 자리는 바뀌는데\n어찌 수장 자리만은 그대로여야 하오?"));
                lines.Add((bloc.Leader, "옛 자리를 돌려 달라는 줄 알았더니…\n내 자리를 두고 하는 말이었군."));
                break;

            case Scene.Council:
                lines.Add((rival, up
                    ? "지난 평정 때까진 아무리 억울해도\n명이라면 따르려 했습니다."
                    : "지난 평정 때까진 아무리 억울해도\n명이라면 따르려 했소."));
                lines.Add((rival, up
                    ? "헌데 번번이 제 말은 듣지도 않으시니…\n무슨 낯으로 동료들을 보겠습니까?"
                    : "허나 번번이 내 말을 잘라 버리니…\n무슨 낯으로 동료들을 보겠소?"));
                lines.Add((bloc.Leader, "그래서… 이제는 그대가 내 자리에 앉겠다?"));
                lines.Add((rival, up ? "그렇습니다. 저를 따를 이들도 있습니다." : "그렇소. 나 혼자만의 뜻도 아니오."));
                break;

            default:
                lines.Add((rival, up
                    ? "저를 따르겠다는 이들이 있습니다.\n이제 제가 앞장서겠습니다."
                    : "나를 따르겠다는 이들이 있소.\n이제부터는 내가 앞장서겠소."));
                lines.Add((bloc.Leader, "잠깐! 그게 무슨 소리요?\n정녕 나와 갈라서겠다는 거요?"));
                break;
        }

        return lines.ToArray();
    }
}
