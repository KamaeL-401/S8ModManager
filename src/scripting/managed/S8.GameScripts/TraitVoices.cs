using System.Text.Json;

namespace S8.GameScripts;

internal static class TraitVoices
{
    internal const string FileName = "san8r_trait_voices.json";
    internal static readonly (ushort Id, string Label)[] Options = [
        (0,"없음"), (3,"일신시담"), (7,"병귀신속"), (12,"노당익장"), (13,"복룡"),
        (14,"낭고"), (19,"만인적"), (22,"산도강습"), (24,"의협"), (60,"초세지걸"),
        (61,"금강불괴"), (99,"대덕"), (117,"금마초"), (118,"소패왕"), (139,"수화폐월"), (140,"괄목")
    ];

    // 키는 화면에 표시되는 기재 번호다. 키가 없으면 원래 음성, 0이면 무음이다.
    internal static Dictionary<ushort,ushort> Read(string? text)
    {
        Dictionary<ushort,ushort> voices = [];
        if (text == null) return voices;

        using var document = JsonDocument.Parse(text);
        foreach (var pair in document.RootElement.EnumerateObject())
        {
            if (!ushort.TryParse(pair.Name, out ushort id) || id is not (>= 1 and <= 202 or >= 1001 and <= 1300) ||
                !pair.Value.TryGetUInt16(out ushort voice) || !Options.Any(v => v.Id == voice) ||
                !voices.TryAdd(id,voice))
                throw new InvalidDataException($"기재 {pair.Name}의 발동 음성 설정을 확인하세요.");
        }

        return voices;
    }
}
