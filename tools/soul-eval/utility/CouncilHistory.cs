namespace SoulUtility;

// One instance per campaign. Only identical, finalized proposal revisions share an agenda ID.
internal sealed class CouncilHistory
{
    private readonly Dictionary<(int Force, int Council, string Agenda, int Officer), string> positions = [];

    public void Record(int force, int council, string agenda, int officer, string stance)
    {
        if (stance is not ("support" or "oppose" or "defer"))
            throw new ArgumentOutOfRangeException(nameof(stance));
        var key = (force, council, agenda, officer);
        if (!positions.TryAdd(key, stance) && positions[key] != stance)
            throw new InvalidOperationException("이미 확정한 입장입니다. 수정안은 새 안건으로 기록하세요.");
    }

    public bool IsAllianceCandidate(int force, int first, int second)
    {
        if (first == second) return false;

        var councils = new HashSet<int>();
        int agreements = 0;

        foreach (var (key, stance) in positions)
        {
            if (key.Force != force || key.Officer != first || stance == "defer") continue;
            if (positions.GetValueOrDefault((force, key.Council, key.Agenda, second)) != stance) continue;

            agreements++;
            councils.Add(key.Council);
        }

        return agreements >= 3 && councils.Count >= 2;
    }
}
