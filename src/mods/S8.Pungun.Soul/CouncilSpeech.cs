using S8.Scripting;

namespace S8.Soul;

internal static partial class CouncilSpeech
{
    // 간언 첫 줄에서 명령을 지목하고, 다음 줄에서 반대 사유를 밝힌다.
    internal static string Plea(ushort id, CouncilKind kind, SpeechLevel tone, string original)
    {
        if (id is 0 or > 1000) return original;

        string name = CommandReview.Name(kind);
        bool final = kind != CouncilKind.Sabotage;
        string means = name + (final && kind != CouncilKind.Technology ? "으로" : "로");
        string topic = name + (final ? "은" : "는");
        string target = name + (final ? "을" : "를");

        string Say(string down, string level, string up) => tone switch
        {
            SpeechLevel.Down => down, SpeechLevel.Level => level, _ => up
        };

        bool brief = (OfficerStyle.Variant(id) & 1) == 0;
        return OfficerStyle.Of(id) switch
        {
            1 => brief ? Say($"{name}? 기다리게!", $"{name}? 이보시오, 잠깐!", $"{name} 말씀이십니까? 잠깐만요!")
                       : Say($"자네, {name} 이야기는 접어 두게!", $"{name} 이야기는 그만둡시다!",
                           $"부디 {name}만은 거두어 주십시오!"),
            2 => brief ? Say($"뭐? {name} 말인가?", $"허, {topic} 무슨 {name}!", $"뭐요? 지금 {name} 말씀이슈?")
                       : Say($"이봐, {name} 따윈 집어치워!", $"아니, 하필 지금 {name} 말이우?",
                           $"잠깐만 기다리쇼! 웬 {name}입니까?"),
            3 => brief ? Say($"{topic} 안 되네.", $"{topic} 안 되오.", $"소인은 {name}에 반대합니다.")
                       : Say($"음. {topic} 미루게.", $"음. {topic} 이르오.", $"소견으로는 {topic} 아직 이릅니다."),
            4 => brief ? Say($"{topic} 좀 더 살펴보게.", $"{topic} 더 살펴봅시다.", $"{topic} 좀 더 살펴 주시지요.")
                       : Say($"{name} 이야기는 들었네만…", $"{target} 서두르다간 큰일이오.",
                           $"송구하오나 {name}만은 재고해 주십시오."),
            5 => brief ? Say($"{name}에 앞서 묻겠네.", $"{name}에 앞서 하나 묻겠소.",
                $"{name}에 앞서 한 가지 여쭙겠습니다.")
                       : Say($"{name}의 득실을 따져 보았나?", $"{means} 얻을 게 무엇이오?",
                           $"과연 {means} 무엇을 얻겠습니까?"),
            6 => brief ? Say($"흠… {name} 말인가.", $"흠… 고작 {name} 말이오?", $"글쎄요. {name} 말씀이십니까?")
                       : Say($"그래서 내놓은 수가 {name}뿐인가?", $"허어, 묘안이란 게 {name} 말이오?",
                           $"허어… 그 묘안이 {name}입니까?"),
            7 => brief ? Say($"{topic} 허락하지 않겠다.", $"{topic} 받아들일 수 없소.",
                $"{topic} 거두어 주셔야겠습니다.")
                       : Say($"내 앞에서 {target} 입에 올리다니!", $"내 어찌 {name}에 찬성하겠소!",
                           $"저로서는 {name}에 찬성할 수 없습니다."),
            8 => brief ? Say($"자네, {topic} 좀 미루세.", $"이거 참… {topic} 좀 미룹시다.",
                $"저… {topic} 좀 미루시면 어떨지요?")
                       : Say($"말려서 미안하네만, {topic} 곤란하네.", $"{topic} 차마 권하지 못하겠소.",
                           $"말씀은 알겠습니다만… {topic} 곤란합니다."),
            9 => brief ? Say($"잠깐, {name} 말인가?", $"가만, {name} 말이오?", $"잠깐만요. 지금 {name} 말씀이세요?")
                       : Say($"이런, {topic} 뜻밖이군.", $"내 귀를 의심했소. {name} 말이오!",
                           $"이런… {topic} 미처 생각도 못 했습니다."),
            10 => brief ? Say($"왜 하필 {name} 말이냐?", $"왜 하필 {name} 말이죠?",
                $"왜 하필 지금 {target} 택하십니까?")
                        : Say($"난 {topic} 싫다!", $"난 {name}엔 찬성 못 해요!", $"전 {name}엔 찬성 못 하겠습니다!"),
            11 => brief ? Say($"{topic} 미뤄 주겠나?", $"{topic} 미뤄 주시겠소?", $"청컨대 {target} 미뤄 주십시오.")
                        : Say($"부탁이네. {topic} 그만두게.", $"부디 {name}만은 거두어 주시오.",
                            $"외람되오나 {name}만은 거두어 주시옵소서."),
            _ => original
        };
    }

    private static readonly string[] Markers =
        ["허, ", "흠… ", "이런… ", "옳소! ", "그렇습니다. ", "아니, ", "하하, ", "아, ", "그렇군요! "];

    // 말머리가 같은 장수라도 발언의 성격에 따라 반문·동의·만류를 나눈다.
    internal static string Opening(ushort id, string text, bool? support)
    {
        if (id is 0 or > 1000) return text;

        int style = OfficerStyle.Of(id);
        text = Continuation(id, text);

        var (yes, no, start) = style switch
        {
            1 => ("옳소! ", "어허! ", "자, "),
            2 => ("거 보슈! ", "아니, ", "이보쇼! "),
            3 => ("음. ", "잠깐. ", "음… "),
            4 => ("그렇지요. ", "허나… ", "가만요. "),
            5 => ("허면 ", "그렇다면… ", "우선 "),
            6 => ("호오… ", "글쎄요. ", "흠… "),
            7 => ("좋소! ", "잠깐! ", "자, "),
            8 => ("허허, ", "이거 참… ", "저… "),
            9 => ("하하, ", "이런! ", "어디… "),
            10 => ("그럼요! ", "잠깐만요! ", "자, "),
            11 => ("과연… ", "송구하나 ", "외람되오나 "),
            _ when (OfficerStyle.Variant(id) & 1) == 0 => ("그렇소. ", "다만 ", "음, "),
            _ => ("그러지요. ", "하지만 ", "잠시… ")
        };

        string head = support switch { true => yes, false => no, _ => start };
        int end = text.IndexOf('\n');
        if (end < 0) end = text.Length;

        foreach (var marker in Markers)
            if (text.StartsWith(marker, StringComparison.Ordinal)) {
                text = text[marker.Length..];
                end -= marker.Length;
                break;
            }

        if (text.StartsWith(head, StringComparison.Ordinal)) return text;
        if (head.Length + end <= 27) return head + text;

        return end == text.Length ? head.TrimEnd() + "\n" + text : text;
    }

    internal static string Challenge(ushort id, bool authority)
    {
        var (chief, adviser) = OfficerStyle.Of(id) switch
        {
            1 => ("좋다! 그럼 내 말도 한번 들어 보게!", "좋습니다! 제 말도 들어 주십시오!"),
            2 => ("이봐! 내 말은 끝까지 들어 봤나?", "잠깐만요! 제 말도 좀 들어 보슈!"),
            3 => ("음. 이제 내 차례군.", "소인도 한 말씀 올리겠습니다."),
            4 => ("자네가 놓친 대목이 하나 있네.", "염려하시는 바는 압니다. 허나…"),
            5 => ("허면 이것은 어찌 생각하나?", "허면 한 가지 더 여쭙겠습니다."),
            6 => ("호오… 그것까지 따져 봤을까?", "글쎄요… 한 가지 빠뜨리신 듯합니다만."),
            7 => ("들어라. 내 뜻을 밝히겠다.", "이번 일만은 저도 한 말씀 드려야겠습니다."),
            8 => ("이거 참… 내 말도 좀 들어 주게나.", "저… 제 생각도 잠시 들어 주시겠습니까?"),
            9 => ("하하, 그렇게 나올 줄 알았네!", "그럴 줄 알고 저도 한 수 생각해 뒀지요."),
            10 => ("벌써 결론을 내리면 어떡해요?", "아직 제 얘기는 듣지도 않으셨잖아요!"),
            11 => ("그럼 내 말도 잠시 들어 주시게.", "외람되오나 제게도 한 말씀 허락해 주십시오."),
            _ => ("그렇다면 내 생각을 들어 보게.", "제 생각도 들어 주십시오.")
        };

        return authority ? chief : adviser;
    }

    internal static string Deliberate(ushort id, bool? accepted)
    {
        if (id is 0 or > 1000) return accepted switch
        {
            true => "좋소. 그대 말대로 합시다!", false => "안 되오. 그 일은 허락할 수 없소.",
            _ => "흠… 내 좀 더 생각해 보리다."
        };

        var (yes, no, wait) = OfficerStyle.Of(id) switch
        {
            1 => ("좋다! 당장 그리합시다!", "됐소! 그 일은 여기서 끝이오!", "잠깐! 아직 답을 못 정했소."),
            2 => ("좋았어! 그리하자구!", "어림도 없소! 집어치우쇼!", "거, 조금만 더 기다려 보슈."),
            3 => ("음. 그리하시오.", "허락하지 않겠소.", "잠시 말미를 주시오."),
            4 => ("그리하되, 신중히 하시오.", "아무래도 아니 되겠소.", "혹 빠뜨린 게 없는지 살펴보리다."),
            5 => ("그 수라면 되겠소.", "그 수로는 안 되오.", "득실을 더 따져 보리다."),
            6 => ("허, 제법이군. 그리하시오.", "글쎄… 그걸 누가 허락하겠소?", "흠… 아직 내 대답은 이르오."),
            7 => ("허락하마. 물러가 준비하라!", "불허한다. 두 번 말하게 하지 마라.", "내가 답을 내릴 때까지 기다려라."),
            8 => ("허허, 그대 말대로 합시다.", "미안하오. 그 청은 들어줄 수 없구려.", "이거 참… 시간을 좀 주시오."),
            9 => ("하하, 그거 좋소! 해 봅시다!", "아깝구려. 허나 내 대답은 아니오.",
                "성미도 급하시지. 좀 더 기다리시오."),
            10 => ("좋아요! 그대로 하세요.", "안 돼요. 제 뜻은 분명해요.", "아직요. 조금 더 생각할래요."),
            11 => ("그 뜻에 따르겠습니다.", "송구하나 그 청은 받지 못하겠습니다.", "잠시만 더 생각할 틈을 주십시오."),
            _ => ("좋소. 그대 말대로 합시다!", "안 되오. 그 일은 허락할 수 없소.", "흠… 내 좀 더 생각해 보리다.")
        };

        return accepted switch { true => yes, false => no, _ => wait };
    }
}
