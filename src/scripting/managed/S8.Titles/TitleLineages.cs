namespace S8.Titles;

internal static class TitleLineages
{
    internal enum Measure { MartialFame, CivilFame, Infamy, Gold }

    internal sealed record Title(string Name, int Parent, int Rank, double Row, string OriginalEffect,
        Measure? Requirement = null);
    internal sealed record OriginalBattleInfo(string? Order, string[] Tactics);

    internal sealed record Lineage(string Name, bool RequiresService, Measure Requirement, Title[] Titles);

    internal static readonly Lineage[] All =
    [
        new("장군", true, Measure.MartialFame,
        [
            new("장관", -1, 0, 2, "모병 · 사병훈련"),
            new("양장", 0, 1, 1, "교련"),
            new("지장", 0, 1, 3.5, "사색", Measure.CivilFame),
            new("효장", 1, 2, 0, "교련+ · 용병술"),
            new("의장", 1, 2, 1, "공개교련 · 징발"),
            new("명장", 1, 2, 2, "정예사병"),
            new("병법가", 2, 2, 3, "병법해석 · 재치", Measure.CivilFame),
            new("수전교자", 2, 2, 4, "건축+ · 견뢰", Measure.CivilFame),
            new("비장군", 3, 3, 0, "대교련 · 무위발양"),
            new("충용의열", 4, 3, 1, "관병식 · 의용병모집"),
            new("천하명장", 5, 3, 2, "친위대 · 대영지"),
            new("지용겸비", 6, 3, 3, "병법숙달 · 기지", Measure.CivilFame),
            new("금강불괴", 7, 3, 4, "축성 · 견뢰견고", Measure.CivilFame)
        ]),
        new("무관", true, Measure.MartialFame,
        [
            new("무인", -1, 0, 2, "훈련"),
            new("맹자", 0, 1, 1, "무기단련"),
            new("용사", 0, 1, 3.5, "요충조사"),
            new("달인", 1, 2, 0.5, "수련 · 기백"),
            new("맹장", 1, 2, 2, "사병훈련 · 사냥경쟁"),
            new("용장", 2, 2, 3, "출장훈련 · 정신집중"),
            new("호용", 2, 2, 4, "요충시찰"),
            new("만부부당", 3, 3, 0, "도전 · 일기당천"),
            new("무술사범", 3, 3, 1, "지도 · 연무"),
            new("저돌맹진", 4, 3, 2, "사냥대회 · 만용"),
            new("귀신", 5, 3, 3, "수행 · 명상"),
            new("호용무쌍", 6, 3, 4, "요충사찰")
        ]),
        new("군사", true, Measure.CivilFame,
        [
            new("변사", -1, 0, 2, "사색 · 천거"),
            new("책사", 0, 1, 1, "사색+ · 개수"),
            new("유지", 0, 1, 3.5, "천거+ · 환담"),
            new("참모", 1, 2, 0, "책모 · 점거"),
            new("모장", 1, 2, 1.5, "책모 · 조략"),
            new("명사", 2, 2, 3.5, "위로 · 명사교류"),
            new("신기묘산", 3, 3, 0, "점탈 · 진법"),
            new("영리교활", 4, 3, 1, "이간 · 유언비어"),
            new("명경지수", 4, 3, 2, "궤계백출 · 병략"),
            new("국사", 5, 3, 3, "임용 · 인심장악"),
            new("거괴", 5, 3, 4, "인심조작 · 직언극간")
        ]),
        new("관리", true, Measure.CivilFame,
        [
            new("소리", -1, 0, 2, "임시징집 · 공적보고"),
            new("관리", 0, 1, 0.75, "상주 · 임시수입"),
            new("설객", 0, 1, 3.5, "주선 · 외교술"),
            new("능리", 1, 2, 0, "국고정사 · 세율조작"),
            new("관료", 1, 2, 1.5, "장부조작 · 국고납입"),
            new("논객", 2, 2, 3, "중재 · 외교술"),
            new("선동가", 2, 2, 4, "악평 · 합종", Measure.Infamy),
            new("재상", 3, 3, 0, "발탁 · 세제관리"),
            new("집정", 4, 3, 1, "사재조달+ · 백관농락"),
            new("권위", 4, 3, 2, "국고장악 · 뒷거래", Measure.Gold),
            new("고론탁설", 5, 3, 3, "풍설유포 · 조약체결"),
            new("요언혹중", 6, 3, 4, "합종 · 종횡책", Measure.Infamy)
        ]),
        new("협객", false, Measure.MartialFame,
        [
            new("유협", -1, 0, 2, "모병 · 순행 · 권유"),
            new("협객", 0, 1, 0.5, "순회 · 풍격"),
            new("적도", 0, 1, 3, "징병 · 약탈", Measure.Infamy),
            new("대협객", 1, 2, 0.5, "모병행각 · 권유+"),
            new("도적장", 2, 2, 2.5, "징병+ · 강탈", Measure.Infamy),
            new("자객", 2, 2, 3.5, "습격 · 무기단련", Measure.Infamy),
            new("의협열사", 3, 3, 0, "의심환기 · 중재"),
            new("운룡풍호", 3, 3, 1, "권유+ · 파죽"),
            new("도적왕", 4, 3, 2.5, "강탈+ · 습격의뢰", Measure.Infamy),
            new("암살자", 5, 3, 3.5, "암살 · 무기단련+", Measure.Infamy)
        ]),
        new("상인", false, Measure.Gold,
        [
            new("상인", -1, 0, 2, "상업 · 명품매입"),
            new("호상", 0, 1, 2, "투기 · 세력개입"),
            new("대상인", 1, 2, 2, "거래 · 투자"),
            new("백룡", 2, 3, 0.57, "대투자 · 세력지도"),
            new("흑룡", 2, 3, 3.43, "대투자 · 세력장악", Measure.Infamy)
        ])
    ];

    internal static string DisplayName(string? key) => key switch
    {
        null => "미선택",
        "수전교자" => "축성가",
        "호용" => "선봉무장",
        "저돌맹진" => "돌격대장",
        "유지" => "인재천거",
        "영리교활" => "이간책사",
        "거괴" => "천하명사",
        "소리" => "말단관리",
        "권위" => "국고실세",
        "고론탁설" => "외교명수",
        "요언혹중" => "혹세무민",
        "적도" => "도적",
        "충용의열" => "충의명장",
        "맹자" => "호걸",
        "호용무쌍" => "천하무쌍",
        "변사" => "모사",
        "명경지수" => "병략명수",
        "운룡풍호" => "풍운협객",

        "rebuild" => "재기의 기수",
        "restore" => "민생의 기둥",
        "protect" => "유랑의 결속자",
        "guard" => "성문의 방패",
        "envoy" => "교섭의 길잡이",
        "accord" => "맹약의 중재자",
        _ => key
    };
}
