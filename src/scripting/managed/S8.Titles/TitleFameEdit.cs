using S8.Scripting;

namespace S8.Titles;

// 게임 편집 창 5번 줄의 「명성 조정」: 우호의 증표처럼 단추를 누르면 숫자 패드가 뜨고,
// 주인공의 위명 명성을 고친다. 편집 창을 확인으로 닫을 때만 세이브에 쓴다.
public sealed partial class TitleMod
{
    private const int FameEditRow = 5;
    private readonly Dictionary<int, int> fameDrafts = [];

    private void RegisterFameEdit() =>
        AddWindowRow(FameEditRow, "위명 명성", "명성 조정", OpenFameEdit, CloseFameEdit);

    private void OpenFameEdit(int window)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } protagonist)
            return;

        int saved = (World.SaveData.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [])
            .GetValueOrDefault(protagonist.Id)?.Points ?? balance.StartingPoints;
        int shown = fameDrafts.GetValueOrDefault(window, saved);
        EditWindowNumber(window, Math.Clamp(shown, 0, 65535), (accepted, value) =>
        {
            if (!accepted)
                return;
            fameDrafts[window] = value;
            MenuExtensionComponent.SetWindowDirty(window, value != saved);
        });
    }

    private void CloseFameEdit(int window, bool accepted)
    {
        if (!fameDrafts.Remove(window, out int value) || !accepted ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } protagonist)
            return;

        var save = World.SaveData;
        var titles = save.Get<Dictionary<ushort, OfficerTitle>>(SaveKey) ?? [];
        var current = titles.GetValueOrDefault(protagonist.Id) ?? new OfficerTitle(balance.StartingPoints, null);
        if (current.Points == value)
            return;

        titles[protagonist.Id] = current with { Points = value };
        save.Set(SaveKey, titles);
    }
}
