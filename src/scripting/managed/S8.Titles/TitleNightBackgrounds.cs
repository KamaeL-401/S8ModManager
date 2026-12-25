using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    // 밤 배경: 그림 p 의 밤 그림 키는 NightKeyBase | p. 그림은 files/night.append.lz4 로 배경 꾸러미에
    // 붙는다(tools/pack_night_backgrounds.ps1). 66~99 는 계절 모드가 고르는 가을·겨울 그림 번호다.
    public const uint NightKeyBase = 0x4E7A0000;

    // 계절 그림이 없는 배경.
    private static readonly byte[] PlainNightPictures = [1, 2, 3, 6, 8, 9, 11, 14, 38, 39];

    // 배경, 가을 그림, 겨울 그림. 계절 모드가 없어도 달에 따라 가을·겨울 밤 그림을 쓴다.
    private static readonly (byte Day, byte Fall, byte Winter)[] SeasonNightPictures =
    [
        (5, 76, 77), (34, 67, 72), (35, 68, 73), (36, 69, 74), (37, 70, 75),
        (42, 98, 99), (43, 88, 89), (44, 90, 91), (45, 92, 93),
    ];

    // 가을 7~9월, 겨울 10~12월(계절 모드와 같은 기준).
    private static int NightSeason(int month) => month is >= 7 and <= 9 ? 1 : month >= 10 ? 2 : 0;

    // 모드를 읽는 동안에는 게임 연결이 없어 거부되므로, 게임이 처음 배경을 물을 때 등록하고
    // 달이 바뀌면 계절에 맞게 다시 건다.
    private int nightSeasonSet = -1;

    private void RegisterNightBackgrounds()
    {
        World.BackgroundRequested += request => SetNightBackgrounds(request.Month);
        World.MonthChanged += _ => SetNightBackgrounds(World.Date is { } date ? date.Month : 0);
    }

    private void SetNightBackgrounds(int month)
    {
        var season = NightSeason(month);
        if (month == 0 || season == nightSeasonSet)
            return;

        nightSeasonSet = season;
        foreach (var day in PlainNightPictures)
            World.SetNightPicture(day, NightKeyBase | day);

        foreach (var (day, fall, winter) in SeasonNightPictures)
        {
            var shown = season == 1 ? fall : season == 2 ? winter : day;
            World.SetNightPicture(day, NightKeyBase | shown);
            World.SetNightPicture(fall, NightKeyBase | fall);
            World.SetNightPicture(winter, NightKeyBase | winter);
        }
    }
}
