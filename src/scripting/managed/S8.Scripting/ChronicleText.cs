using System.Text.RegularExpressions;

namespace S8.Scripting;

/// <summary>Inline spans for native chronicle text. Use flat, paired tags around the words to color.</summary>
public static partial class ChronicleText
{
    // PK Korean GameMsg 23/3413 (force), 23/5789 (keyword), 10/349 (warning).
    // EventView receives the UTF-16 result of the game's message decoder.
    [GeneratedRegex(@"<(force|keyword|warning)>([^<>\r\n]+)</\1>")]
    private static partial Regex ColorSpan();

    public static string Format(string text) => ColorSpan().Replace(text, match =>
    {
        string color = match.Groups[1].Value switch
        {
            "force" => "^0B",
            "keyword" => "^0C",
            "warning" => "^0D",
            _ => throw new InvalidOperationException()
        };

        return string.Concat(color, match.Groups[2].Value, "^00");
    });
}
