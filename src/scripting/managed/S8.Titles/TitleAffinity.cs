using static S8.Titles.TitleLineages;

namespace S8.Titles;

// 주인공 외 장수가 능력치에 맞는 위명을 고르는 기준.
// 3티어 위명마다 주 능력치와 보조 능력치를 두고, 2티어는 고른 3티어의 부모로 정한다.
internal static class TitleAffinity
{
    internal enum Stat { Leadership, Strength, Intelligence, Politics, Charm }

    // 보조 능력치가 없는 순수형 위명이 받는 고정 점수. 보조 능력치가 이 값보다 낮으면 순수형이 이긴다.
    private const int PureScore = 70;
    // 악명 위명은 악명이 무명·문명보다 높은 장수만 후보로 삼고, 그때는 순수형보다 앞선다.
    private const int NotoriousScore = 80;
    // 악명 높은 문관이 논객보다 선동가를 고르도록 선동가만 따로 높게 둔다.
    private const int AgitatorScore = 100;
    // 비슷한 능력치의 장수가 한 위명으로 몰리지 않도록 장수마다 위명별로 더하는 가산점의 폭.
    private const int JitterRange = 30;
    // 장수마다 계통별로 더하는 성향 가산점의 폭. 버금 능력치가 받쳐 주는 장수는 다른 계통으로도 간다.
    private const int LineageJitterRange = 40;
    // 이상위명이 있는 장수가 그 위명의 계통을 우선하는 비율(백분율).
    private const int IdealLineagePercent = 60;

    private static readonly Dictionary<string, (Stat Primary, Stat? Secondary, int Bonus)> ThirdTier = new()
    {
        ["효장"] = (Stat.Leadership, Stat.Strength, 0),
        ["의장"] = (Stat.Leadership, Stat.Charm, 0),
        ["명장"] = (Stat.Leadership, null, PureScore),
        ["병법가"] = (Stat.Leadership, Stat.Intelligence, 0),
        ["수전교자"] = (Stat.Leadership, Stat.Politics, 0),
        ["달인"] = (Stat.Strength, null, PureScore),
        ["맹장"] = (Stat.Strength, Stat.Leadership, 0),
        ["용장"] = (Stat.Strength, Stat.Intelligence, 0),
        ["호용"] = (Stat.Strength, Stat.Politics, 0),
        ["참모"] = (Stat.Intelligence, Stat.Leadership, 0),
        ["모장"] = (Stat.Intelligence, null, PureScore),
        ["명사"] = (Stat.Intelligence, Stat.Charm, 0),
        ["능리"] = (Stat.Politics, null, PureScore),
        ["관료"] = (Stat.Politics, Stat.Leadership, 0),
        ["논객"] = (Stat.Politics, Stat.Intelligence, 0),
        ["선동가"] = (Stat.Politics, null, AgitatorScore),
        ["대협객"] = (Stat.Charm, null, PureScore),
        ["도적장"] = (Stat.Leadership, null, NotoriousScore),
        ["자객"] = (Stat.Strength, null, NotoriousScore),
        ["대상인"] = (Stat.Politics, Stat.Charm, 0)
    };

    // 계통을 고른 뒤 그 안에서만 더하는 보정. 그 계통 장수에게 흔히 낮은 보조 능력치의 위명을 올려
    // 한 계통 안의 위명이 고르게 나오게 한다. 계통 선택에는 영향을 주지 않는다.
    private static readonly Dictionary<string, int> Balance = new()
    {
        ["의장"] = 2,
        ["명장"] = 5,
        ["병법가"] = 8,
        ["수전교자"] = 16,
        ["달인"] = 6,
        ["용장"] = 21,
        ["호용"] = 32,
        ["참모"] = 11,
        ["명사"] = 2,
        ["능리"] = 6,
        ["관료"] = 30
    };

    // stats 는 Stat 순서의 능력치 다섯 개, rank 는 1(2티어) 또는 2(3티어).
    // seed 는 장수 번호. 같은 장수는 달이 바뀌어도 위명별로 같은 가산점을 받아 선택이 흔들리지 않는다.
    internal static (Lineage Lineage, Title Title) Choose(Lineage[] lineages, int[] stats, bool notorious, int rank,
        int seed)
    {
        Lineage? selected = null;
        Title? winner = null;
        int best = int.MinValue;

        foreach (var lineage in lineages)
        {
            int bias = Jitter(seed, lineage.Name, LineageJitterRange);
            int raw = int.MinValue, adjusted = int.MinValue;
            Title? local = null;

            foreach (var title in lineage.Titles)
            {
                if (title.Rank != 2 || (!notorious && title.Requirement == Measure.Infamy)) continue;

                var (primary, secondary, bonus) = ThirdTier[title.Name];
                int rest = secondary is { } stat ? stats[(int)stat] : 0;
                int score = 2 * stats[(int)primary] + rest + bonus + Jitter(seed, title.Name, JitterRange) + bias;
                raw = Math.Max(raw, score);
                score += Balance.GetValueOrDefault(title.Name);
                if (score <= adjusted) continue;

                adjusted = score;
                local = title;
            }

            // 계통은 보정 전 최고점으로 정하고, 동점이면 먼저 나온 후보를 유지한다.
            if (raw <= best) continue;

            best = raw;
            selected = lineage;
            winner = local;
        }

        if (selected is null || winner is null) throw new InvalidOperationException("선택할 위명이 없습니다.");

        return (selected, rank == 2 ? winner : selected.Titles[winner.Parent]);
    }

    // 이상위명이 있는 장수가 그 계통 안에서만 고를지 여부. 장수마다 고정이다.
    internal static bool PrefersIdealLineage(int seed) => Jitter(seed, "이상위명", 100) < IdealLineagePercent;

    // 장수와 이름(위명 또는 계통) 조합마다 고정된 0 이상 range 미만의 가산점.
    private static int Jitter(int seed, string name, int range)
    {
        uint hash = (uint)seed * 2654435761u;
        foreach (char character in name) hash = hash * 31 + character;
        hash ^= hash >> 15;
        hash *= 0x2c1b3c6d;

        hash ^= hash >> 12;
        return (int)(hash % (uint)range);
    }
}
