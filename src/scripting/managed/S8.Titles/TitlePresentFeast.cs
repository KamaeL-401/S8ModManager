using S8.Scripting;

namespace S8.Titles;

// 기증 즉석 주연(docs/design/Wind_Travel_Night_Facilities.md 「장수 교류의 기증과 약속」): 낮 교류 「기증」으로 술에
// 흥미가 있는 장수에게 술을 건네 받아들여지면, 교류 화면으로 돌아온 그 자리에서 상대가 잔을 내는 짧은 주연을 보여 준다.
// 술은 명품 종류 23(199~218)과 금으로 사는 선물 칸 「술」(251)이다. 소유권·행동력·친밀은 원래 기증 결과 그대로이고
// 이 장면은 아무것도 더 바꾸지 않는다. 기증을 취소하거나 상대가 거절하면 PresentCompleted 가 오지 않는다.
// 밤에는 술 흥미와 관계없이 배우자에게 술을 건넸을 때 같은 장면을 연다(12-06 사용자 요청). 낮의 배우자는 흥미를 따른다.
public sealed partial class TitleMod
{
    private const ushort GiftWineSlot = 251;
    private (ushort Partner, string? Wine, bool Night, ushort Item)? presentFeast;
    private bool exchangeReadyClaimed; // 이번 교류 PlayerReady 는 즉석 주연 것이다(약속 단추 처리가 받지 않게)

    private void OnPresentCompleted(PresentInfo present)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self || present.Officer.Id != self.Id)
            return;

        bool night = IsCityNight();
        bool invited = night
            ? World.Officer(self.Id).Relation(present.Partner) == OfficerRelation.Spouse
            : present.PartnerLikesWine;
        if (!invited)
            return;

        string? wine = null;
        if (present.Item != GiftWineSlot)
        {
            var owned = OfficerItems.List(present.Partner.Id).FirstOrDefault(item => item.Id == present.Item);
            if (owned.Id == 0 || !WineKinds.Contains(owned.Kind))
                return;
            wine = owned.Name;
        }

        presentFeast = (present.Partner.Id, wine, night, wine is null ? (ushort)0 : present.Item);
        World.RequestPlayerReady();
    }

    private void RunPresentFeast()
    {
        if (presentFeast is not { } feast || World.PlayerReadyPlace != PlayerReadyPlace.Exchange)
            return;

        presentFeast = null;
        exchangeReadyClaimed = true;
        Guard("기증 주연", () =>
        {
            if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            ushort me = self.Id, rival = feast.Partner;
            string wine = feast.Wine is { Length: > 0 } name ? $"이 {name}" : "이 좋은 술";
            TalkLines.Show(
                (rival, Line(rival, me,
                    ($"{wine}을(를) 어찌 혼자 마시겠나? 한 잔 받게.",
                        $"{wine}을(를) 어찌 혼자 마시겠소? 한 잔 받으시오.",
                        $"{wine}을(를) 어찌 혼자 마시겠습니까? 한 잔 받으십시오."))),
                (me, Line(me, rival,
                    ("고맙네. 그럼 한 잔만 하지.", "고맙소. 그럼 한 잔만 합시다.",
                        "감사합니다. 그럼 한 잔만 받겠습니다."))),
                feast.Night
                    ? (rival, Line(rival, me,
                        ("이런 밤엔 둘이 마시는 술이 제일이지.", "이런 밤엔 둘이 마시는 술이 제일이오.",
                            "이런 밤엔 둘이 마시는 술이 제일입니다.")))
                    : (rival, Line(rival, me,
                        ("낮술도 좋은 벗과 마시면 꿀맛이로군.", "낮술도 좋은 벗과 마시니 꿀맛이구려.",
                            "낮술도 좋은 분과 마시니 꿀맛입니다."))));
            if (feast.Night)
                MaybeWifeDrinking(me, rival, feast.Item);
        });
    }
}
