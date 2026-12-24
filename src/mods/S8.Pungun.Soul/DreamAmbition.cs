namespace S8.Soul;

// 주된 꿈은 야망을 쏟는 방향을 정한다. 보통 야망과 꿈 미조회 시에는 기존 판단을 유지한다.
internal readonly record struct DreamAmbition(byte? Dream,int Drive)
{
    internal int Power => (Dream,Drive) switch
    {
        (0 or 7 or 8 or 10,1) => -1, // 왕좌·유지·안전·은둔
        (1 or 2 or 4 or 6 or 9,1) => 0, // 민생·재능·원정·지역 기반·의협
        _ => Drive
    };

    internal int Revolt => (Dream,Drive) switch
    {
        (6,1) => 2, // 할거는 중앙의 실권보다 독립을 선호한다.
        (0 or 10,1) => -2,
        (4,1) => 0,
        _ => Power
    };

    internal int Career => (Dream,Drive) switch
    {
        (5,1) => 2,
        (1 or 2 or 9,1) => 0,
        (8 or 10,1) => -1,
        _ => Drive
    };

    internal Direction? Policy(bool small,bool allied) => (Dream,Drive) switch
    {
        (0,1) => small ? Direction.Recruit : Direction.Advance,
        (1,1) or (2,1) => Direction.Develop,
        (3,1) => small ? Direction.Recruit : Direction.Advance,
        (3,-1) or (4,-1) => Direction.Develop,
        (4,1) or (5,1) => Direction.Advance,
        (6,1) => small ? Direction.Recruit : Direction.Guard,
        (7 or 8,1) => Direction.Guard,
        (9,1) => allied ? Direction.Guard : Direction.Recruit,
        (10,1) => Direction.Develop,
        _ => null
    };

    internal int Aim(CouncilKind kind,bool vulnerable) => (Dream,Drive,kind) switch
    {
        (1 or 9,1,CouncilKind.Sabotage or CouncilKind.Agitation or CouncilKind.Discord or CouncilKind.Collusion) => -1,
        (1 or 9,1,CouncilKind.Conscription or CouncilKind.March) when vulnerable => -1,
        (1 or 2 or 6 or 7 or 8 or 10,1,CouncilKind.Technology) => 1,
        (2,1,CouncilKind.March or CouncilKind.Conscription) => 0,
        (6 or 7 or 8 or 10,1,CouncilKind.March) => -1,
        (8 or 10,1,>=CouncilKind.Discord) => -1,
        (10,1,CouncilKind.Conscription) => -1,
        (_,_,CouncilKind.Technology) => -Drive,
        _ => Drive
    };
}
