using S8.Scripting;

namespace S8.Titles;

// 「아내의 술버릇」: 삼국지 10PK 대사(data2/MSG/S10M30PK.s10 1107~1152번)를 옮긴 사건. 밤에 배우자(여성)에게 술을 기증해
// 즉석 주연(TitlePresentFeast.cs)이 열리면 10% 확률로 이어진다(12-06 사용자 결정). 원본 교류 중 무작위 사건처럼 사건 장면으로
// 넘어가 대사를 띄운 채 묻는다(장면 제어 25 글 지정 질문, 19·20 갈래, 24 합류).
// 따르면 아내가 취해 주정하고 잠든 뒤, 다음 날 사과하며 받은 술을 돌려준다(원작은 사죄로 다시 사 온다). 금 선물 칸 「술」로
// 시작했으면 돌려줄 명품이 없어 그 줄은 건너뛴다. 원작 대사에 수치 효과가 없으므로 수치는 바꾸지 않는다.
// 원작 대사를 그대로 옮기면 번역투라 뜻만 살려 다시 썼다(12-06 사용자 지시).
public sealed partial class TitleMod
{
    private const int WifeDrinkingChancePercent = 10;
    // 제목 띠는 원작 교류 밤 사건 198 「밤새도록 이야기를 나누다」를 빌린다(밤에 시작해 아침에 끝나는 장면).
    private const ushort WifeDrinkingEvent = 198, WifeDrinkingPlace = 53, WifeDrinkingMorningPlace = 5,
        WifeDrinkingMusic = 23; // 원작 교류 사건처럼 밤 월창 방(53)·곡 23

    private void MaybeWifeDrinking(ushort me, ushort wife, ushort item)
    {
        if (!World.Officer(wife).IsFemale || Random.Shared.Next(100) >= WifeDrinkingChancePercent)
            return;
        Guard("아내의 술버릇", () => PlayWifeDrinking(me, wife, item));
    }

    private void PlayWifeDrinking(ushort me, ushort wife, ushort item)
    {
        EventTalkLine Me(string text) => new(me, wife, true, text);
        EventTalkLine Her(string text) => new(me, wife, false, text);

        // 장면을 나눠 띄우면 사이마다 화면이 나갔다 들어오므로 한 장면 안에서 갈래로 잇는다.
        List<EventTalkLine> lines =
        [
            Her("저기요, 조금만 더 마셔도 될까요?"),
            Me("(벌써 꽤 마셨는데……. 어찌한다?)"),
            .. EventTalkLine.Question(me, wife, "술을 더 따라 주겠습니까?", "따라 준다", "그만 마시게 한다"),
            EventTalkLine.Branch(me, wife, EventTalkControl.FirstAnswer),
            Me("그럽시다. 오늘은 마음껏 드시오."),
            Her("어머, 고마워요. 그럼 한 잔만 더!"),
            Me("……부인, 그쯤 해 두는 게 어떻겠소?"),
            Her("제가 마시자고 한 술인데 왜 당신이 말려요? 어서 따르기나 하세요."),
            Me("부, 부인?"),
            Her("당신도 멀뚱히 있지 말고 드세요. 설마 제가 따른 술은 못 마시겠다는 거예요?"),
            Me("아, 아니오. 마시겠소, 마시고말고."),
            Her("하아……. 술맛 참 좋다."),
            Me("(부인에게 이런 술버릇이 있었을 줄이야…….)"),
            Her("방금 뭐라고 하셨어요?"),
            Me("아무것도 아니오. 어서 드시오."),
            Her("아함…… 졸려라. 저 먼저 잘게요……."),
            Me("그만큼 마셨으니 쓰러질 만도 하지. ……어? 술이 한 방울도 안 남았잖아!"),
            .. EventTalkLine.Transition(me, wife, WifeDrinkingMorningPlace),
            Her("저, 어젯밤에 제가 무슨 실수라도 했나요? 중간부터 기억이 하나도 없어서요……."),
            Me("아무 일도 없었소. 부인은 어느새 잠들었을 뿐이오."),
        ];
        if (item != 0)
            lines.AddRange([Her("술병이 다 비어 있던데……. 미안해요. 이 술은 돌려드릴게요."),
                Me("괜찮소. 덕분에 즐거운 밤이었소.")]);
        else
            lines.Add(Me("덕분에 즐거운 밤이었소. 다음에 또 함께 마십시다."));
        lines.AddRange(
        [
            EventTalkLine.Branch(me, wife, EventTalkControl.SecondAnswer),
            Me("오늘은 이쯤 합시다. 술도 다 떨어졌소."),
            Her("그래요……? 조금 아쉽네요."),
            Me("둘이 마시니 금방 비는구려."),
            Her("그럼 다음에 또 같이 마셔요."),
            EventTalkLine.Branch(me, wife, EventTalkControl.Join)
        ]);
        int? choice = EventTalk.PlayWaitingChoice(lines, WifeDrinkingEvent, WifeDrinkingPlace, WifeDrinkingMusic);
        if (choice == 0)
            AddDeed($"{OfficerName(World.Officer(wife))}의 술버릇을 알게 되었다", wife);
        if (choice == 0 && item != 0)
            OfficerItems.Give(item, wife, me);
    }
}
