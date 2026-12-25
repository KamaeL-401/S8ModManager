#if PUNGUN_NEXT_ESTATE
using System.IO.Compression;

namespace S8.Titles;

// 그림과 글자의 순서와 크기는 고정한다. 게임 캔버스는 처음 만든 노드를 계속 갱신한다.
internal readonly record struct EstateLayer(string Value, int X, int Y, int Width, int Height,
    int Font = 0, bool Ink = false, bool Visible = true);

internal static class EstateScene
{
    public const int Back = 1, Tour = 2, Lot = 10;

    public static byte[] Texture(string name)
    {
        using var zip = new ZipArchive(typeof(Estate).Assembly.GetManifestResourceStream("Estate.pack")
            ?? throw new InvalidDataException("Estate.pack"));
        var entry = zip.GetEntry(name) ?? throw new InvalidDataException(name);
        using var stream = entry.Open();
        byte[] bytes = new byte[entry.Length];
        stream.ReadExactly(bytes);

        return bytes;
    }

    // The focus rectangle includes both the plaque and the painted footprint.
    // The same hot spots must remain usable before and after construction.
    private readonly record struct Site(int X, int Ground, int Size, int Width, int Height, bool FaceLeft)
    {
        public int Top => Ground - Height;
        public int Badge => Top + Height / 2;
    }

    private static readonly Site[] Sites =
    [
        new(953, 503, 336, 390, 347, true),
        new(1460, 401, 198, 282, 225, true),
        new(602, 486, 216, 282, 240, false),
        new(1438, 684, 252, 294, 276, true),
        new(770, 802, 255, 294, 289, false)
    ];

    public static (int X, int Y, int W, int H) Bounds(int slot)
    {
        var site = Sites[slot];
        return (site.X - site.Width / 2, site.Top, site.Width, site.Height);
    }

    // Derive the appearance from the same monthly clock as completion, including after a reload.
    private readonly record struct WorkScene(string? Art, string Step, bool Crew);

    private static WorkScene Construction(EstateWork work, int month)
    {
        var kind = work.Target.Kind;
        if (Estate.IsRoom(kind))
            return new(null, "실내 목공", true);

        int months = Estate.Months(work.Target);
        int left = Math.Clamp(work.FinishMonth - month, 1, months);
        bool outdoors = kind is EstateBuilding.Yard or EstateBuilding.Garden;
        if (outdoors && left == 1 && months > 1)
            return new(null, kind == EstateBuilding.Garden ? "조경 마무리" : "울타리 마감", true);
        if (outdoors && left < 3)
            return kind == EstateBuilding.Garden
                ? new("WorkGarden", "연못 조성", false)
                : new("WorkYard", "울타리 설치", false);

        string site = kind == EstateBuilding.House ? "WorkHouse" : "WorkHall";
        return left switch
        {
            3 => new(site + "Base", "기초 다지기", false),
            1 when months > 1 => new(site + "Roof", "지붕 마감", false),
            _ => new(site + "Frame", "골조 세우기", false)
        };
    }

    private static IEnumerable<EstateLayer> Buildings(EstateState state, WorkScene construction)
    {
        // Separate art and control passes keep the tiles behind all nameplates.
        for (int i = 0; i < Sites.Length; i++)
        {
            var site = Sites[i];
            var lot = state.Lots[i];
            string key = i == 0 ? $"House{Math.Max(lot.Level, 1)}"
                : lot.Level == 0 ? "Study" : lot.Kind.ToString();
            bool active = state.Work?.Slot == i;
            if (active && construction.Art is { } art)
                key = art;
            if (site.FaceLeft) key += "-left";

            int size = site.Size;
            yield return new(key, site.X - size / 2, site.Ground - size + size / 12,
                size, size, Visible: lot.Level > 0 || active);

            // Keep the finished house visible when fitting out a room. The crew works by the gate.
            int crew = size * 2 / 5;
            yield return new("Carpenters", site.X + (site.FaceLeft ? -size / 3 : size / 3) - crew / 2,
                site.Ground - crew * 2 / 3, crew, crew, Visible: active && construction.Crew);
        }
    }

    public static IEnumerable<EstateLayer> Draw(EstateState state, string owner, string city,
        uint money, int month, int focus, int action, bool tour, bool local, string? notice = null)
    {
        EstateLayer Label(string text,int center,int y,int size,bool ink=false,bool visible=true) =>
            new(text,center,y,0,size+14,size,ink,visible && text.Length>0);
        yield return new("grounds",0,0,1920,1080);
        yield return new("title",690,0,540,98);
        yield return Label($"{owner}의 사유지",960,21,35,true);
        yield return new("status",55,44,350,70,Visible:!tour);
        yield return Label($"{city}   ·   {(local ? "본거지" : "타지 체류 중")}",230,60,23,false,!tour);
        yield return new("status",1515,44,350,70,Visible:!tour);
        yield return Label($"소지금    {money:N0} 금",1690,60,23,false,!tour);
        WorkScene construction = state.Work is { } job ? Construction(job, month) : default;
        foreach (var building in Buildings(state, construction))
            yield return building;

        for (int i = 0; i < Sites.Length; i++)
        {
            var site = Sites[i];
            var lot = state.Lots[i];
            bool main = i == 0, built = lot.Level > 0, locked = i > state.Annexes;
            bool working = state.Work?.Slot == i;
            bool named = main || working || (built && focus == i);
            string name = built ? $"{Estate.Name(lot)}   {lot.Level}단계" : main ? "본채 터" : "별채 터";
            if (working) name = $"{Estate.Name(state.Work!.Target)}   공사 중";

            string icon = working ? "clock" : locked || !local ? "lock" : state.Work != null ? "wait"
                : Estate.Options(state, i).Any() ? "plus" : lot.Level == 3 ? "done" : "lock";
            int mid = site.X, badge = main ? 78 : 66;
            int cy = built || working ? site.Top + badge / 2 : site.Badge;
            int width = main ? 306 : 226;
            yield return new("strip", mid - width / 2, cy - 28, width, 58, Visible: named && !tour);
            yield return Label(name, mid - (main ? 0 : 9), cy - 16, main ? 24 : 21, true, named && !tour);
            yield return new("home", mid - width / 2 - badge / 2 + 6, cy - badge / 2,
                badge, badge, Visible: main && !tour);
            yield return new(icon + (focus == i ? "-on" : ""),
                mid + (named ? width / 2 - 6 : 0) - badge / 2, cy - badge / 2,
                badge, badge, Visible: !tour && (named || !built));
        }

        var current=state.Lots[focus];
        var options=Estate.Options(state,focus).ToArray();
        bool house=focus==0, unopened=focus>state.Annexes;
        string title=house?"본채":$"별채 {focus}";
        title+="   ·   "+(unopened?"미개방":current.Level==0?"빈 터":Estate.Name(current));

        string a,b,c;
        if(unopened)
        {
            a=$"본채 {Math.Max(1,focus-1)}단계 필요";
            b=$"개방한 별채 터   {state.Annexes} / 4";
            c=state.Annexes==0?"초당을 먼저 지으십시오":"본채를 증축하십시오";
        }
        else
        {
            if(house)
            {
                a=current.Level==0?"초당 완공 시 별채 2곳 개방"
                    :$"별채   {state.Lots.Count(t=>t.Level>0)-1} / {state.Annexes}곳     실내   {state.Rooms.Length} / {current.Level}칸";
                b=current.Level==0?"실내 1칸 증설 가능":state.Rooms.Length==0?"실내 증설 가능":Estate.RoomList(state);
            }
            else if(current.Level==0)
            {
                a="별채를 지을 수 있는 터";
                b=options.Length>0?$"건설 가능   {options.Length}종":"같은 건물은 한 채만 허용";
            }
            else
            {
                a=Estate.Purpose(current.Kind);
                b=$"현재 {current.Level}단계   ·   상한 {state.Lots[0].Level}단계";
            }

            c=options.Length==0 ? current.Level==3 ? "최고 단계" : $"본채 {current.Level+1}단계 필요"
                : !house && current.Level==0 ? $"신축 비용   {options.Min(p=>p.Gold):N0} 금부터"
                : $"{options[0].Name}   {options[0].Gold:N0} 금   {options[0].Months}개월";
        }

        if (house && current.Level is 1 or 2 && options.Length > 0)
            a=$"별채 {state.Annexes} → {state.Annexes+1}곳     실내 {current.Level} → {current.Level+1}칸";
        if (state.Work is { } work)
        {
            c = $"{Estate.Name(work.Target)} 공사 중   {work.FinishMonth - month}개월 남음";
            if (work.Slot == focus)
            {
                int duration = Estate.Months(work.Target);
                int step = Math.Clamp(duration - (work.FinishMonth - month) + 1, 1, duration);
                string type = Estate.IsRoom(work.Target.Kind) ? "증설" : current.Level == 0 ? "신축" : "증축";
                title = $"{Estate.Name(work.Target)} {type}";
                a = $"{construction.Step}   {step} / {duration}";
                b = Estate.IsRoom(work.Target.Kind) ? $"실내   {state.Rooms.Length} → {state.Rooms.Length+1}칸"
                    : current.Level == 0 ? $"완공 후   {Estate.Purpose(work.Target.Kind)}"
                    : $"{Estate.Name(current)} {current.Level}단계 → {work.Target.Level}단계";
                c = $"준공까지   {work.FinishMonth - month}개월";
            }
        }

        if(!local) c=$"{city} 사당에서 건설 가능";
        yield return new("info",39,116,386,284,Visible:!tour);
        yield return Label(title,232,143,29,false,!tour);
        yield return Label(a,242,217,22,false,!tour);
        yield return Label(b,242,265,22,false,!tour);
        yield return Label(notice??c,232,335,21,false,!tour);
        yield return new(action==Back?"button-on":"button",60,958,230,76);
        yield return Label("뒤로",175,975,25);
        yield return new(action==Tour?"button-on":"button",845,978,230,76);
        yield return Label(tour?"사유지 관리":"전경 감상",960,995,25);
    }
}
#endif
