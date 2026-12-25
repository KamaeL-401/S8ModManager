using System.Buffers.Binary;
using S8.Scripting;

namespace S8.Titles;

// 외출 지도 왼쪽 위의 주인공 판(tools/wind-travel/hud.py 의 그림).
public sealed partial class TitleMod
{
    private const int HudX = 31, HudY = 16, MovingPlace = 3;
    private const float HudScale = 1.4f; // 받은 배치 자료(622x174)를 키워 그린다
    private const int ForceColors = 0x2C06C10, ForceColorCount = 135; // 세력색 표(빨강·초록·파랑·불투명)
    // 게임의 신분 번호 차례(글자 표 19399 부터). 10 부터는 재야다.
    private static readonly string[] RoleNames =
        ["", "군주", "도독", "태수", "군사", "군사", "군사", "일반", "두령", "동지"];
    private static readonly string[] LongFamilyNames = ["사마", "제갈", "공손", "하후", "황보", "태사", "관구"];

    private int travelGold, travelPoints;
    private List<int> travelHudNodes = []; // 전국 지도를 펴면 감춘다

    private void BuildTravelHud(GameCanvas canvas, OfficerComponent hero)
    {
        byte[] Art(string name) => textures.Read(Asset($"travel-hud-{name}.g1t"));
        int Scaled(float value) => (int)MathF.Round(value * HudScale);
        int Place(int image, int x, int y, int width, int height, int page = -1, int action = -1) =>
            canvas.Image(image, HudX + Scaled(x), HudY + Scaled(y), Scaled(width), Scaled(height), page, action);
        void Picture(byte[] image, int x, int y, int width, int height) =>
            travelHudNodes.Add(Place(canvas.LoadImage(image), x, y, width, height));

        // y 는 글자의 세로 가운데다.
        int Text(string text, int x, int y, int size, int palette = 0)
        {
            int font = Scaled(size);
            int node = canvas.Text(text, HudX + Scaled(x), HudY + Scaled(y) - font / 2,
                (int)(text.Length * font * 1.1f) + 20, font + 12, font, -1, palette);
            travelHudNodes.Add(node);

            return node;
        }

        void Centered(string text, int x, int y, int size, int palette = 0) =>
            travelHudNodes.Add(canvas.Text(text, HudX + Scaled(x - 45), HudY + Scaled(y - 15), Scaled(90), Scaled(30),
                Scaled(size) | TextCenter, -1, palette));

        var place = World.Protagonist!.GetComponent<OfficerAffiliationComponent>()!.Read();
        var stats = World.Protagonist.GetComponent<OfficerStatsComponent>()!;
        var fame = World.Protagonist.GetComponent<OfficerFameComponent>()!;
        var lord = place.LordId is { } id ? World.GetOfficer(id).GetComponent<OfficerComponent>() : null;

        travelHudNodes = [];
        Picture(Art("strip"), 87, 119, 467, 32);
        byte[] face =
            TitlePortrait.Read(Context.GameDirectory, MemoryAccess.Read<ushort>(hero.Memory.Offset(0x2e)), small: true);
        if (face.Length > 0) Picture(TitlePortrait.Round(face), 17, 7, 119, 122);
        Picture(Art("base"), 0, 0, 618, 132);

        if (lord != null)
        {
            Picture(TravelFlag(lord), 139, 11, 38, 71);
            string family = TravelFamily(lord.Name);
            Centered(family, 158, 36, family.Length > 1 ? 14 : 19);
        }

        string rank = lord is null ? "" : RoleNames.ElementAtOrDefault(place.RoleId) ?? "";
        string home = place.CityId is { } city ? TravelCityName(city) : "";
        Text(hero.Name, 185, 32, 23);
        if (World.Date is { } date) Text($"{date.Year}년 {date.Month}월", 365, 33, 17);
        Text(string.Join("  ",
            new[] { lord is null ? "재야" : lord.Name + "군", rank, home }.Where(text => text != "")), 185, 61, 17);
        travelGold = Text(GoldText(stats), 185, 84, 17);
        travelPoints = Text(PointsText(stats), 362, 84, 17);
        Text($"무명  {fame.Get(OfficerFame.Martial)}", 129, 135, 16);
        Text($"문명  {fame.Get(OfficerFame.Civil)}", 269, 135, 16);
        Text($"악명  {fame.Get(OfficerFame.Infamy)}", 411, 135, 16);

        var saved = World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey)?.GetValueOrDefault(hero.Id);
        string title = saved?.Title is { } owned ? saved.UniqueTitle ?? TitleLineages.DisplayName(owned) : "없음";
        Centered("위명", 569, 47, 13, 36);
        Centered(title, 569, 68, Math.Clamp(62 / title.Length, 10, 17));

        // 원판은 이동·정지를 보여 주고, 마우스를 올리면 「귀환」이 된다.
        Picture(Art("stop"), 43, 94, 74, 74);
        int going = Place(canvas.LoadImage(Art("go")), 43, 94, 74, 74);
        canvas.SetVisible(going, false);
        canvas.TrackTravelPlace(going, MovingPlace, HudX + Scaled(43), HudY + Scaled(94));

        int blank = canvas.LoadImage(textures.Screen(Asset("travel-blank.g1t"))), lit = canvas.LoadImage(Art("return"));
        travelButtons[TravelReturn] = (Place(blank, 43, 94, 74, 74, 0, TravelReturn), blank, lit);
        Place(blank, 0, 0, 618, 152, 0, TravelPanel); // 판을 눌러도 지도가 눌리지 않게 받아만 둔다
    }

    private static string GoldText(OfficerStatsComponent stats) => $"소지금  {stats.Gold:N0}";
    private static string PointsText(OfficerStatsComponent stats) => $"행동력  {stats.ActionPoints}";

    // 길에서 교류하면 소지금과 행동력이 달라진다.
    private void RefreshTravelHud(GameCanvas view)
    {
        if (World.Protagonist?.GetComponent<OfficerStatsComponent>() is not { } stats) return;
        view.SetText(travelGold, GoldText(stats));
        view.SetText(travelPoints, PointsText(stats));
    }

    private static string TravelFamily(string lord) => LongFamilyNames.FirstOrDefault(lord.StartsWith) ?? lord[..1];

    // 흰 깃발 천을 세력색으로 물들이고 청동 테를 얹는다.
    private byte[] TravelFlag(OfficerComponent lord)
    {
        ulong force = MemoryAccess.Read<ulong>(lord.Memory.Offset(0x18));
        int index = force == 0 ? 0 : GameCode.Read((nint)force + 9, 1)[0];
        byte[] color = GameCode.Read(GameCode.ModuleBase + ForceColors + 4 * (index < ForceColorCount ? index : 0), 4);
        byte[] flag = [.. textures.Read(Asset("travel-hud-flag.g1t"))];
        byte[] trim = textures.Read(Asset("travel-hud-flag-trim.g1t"));

        for (int i = TitlePortrait.PixelStart; i < flag.Length; i += 4) // 그림은 파랑·초록·빨강·불투명 차례다
        {
            int over = trim[i + 3] * 255, under = flag[i + 3] * (255 - trim[i + 3]), total = over + under;
            if (total == 0) continue;

            for (int c = 0; c < 3; c++)
                flag[i + c] = (byte)((trim[i + c] * over + flag[i + c] * color[2 - c] / 255 * under) / total);
            flag[i + 3] = (byte)(total / 255);
        }

        return flag;
    }
}
