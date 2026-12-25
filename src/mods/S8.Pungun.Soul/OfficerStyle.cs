namespace S8.Soul;

internal static class OfficerStyle
{
    private static readonly (byte Style, byte Variant)[] Voices = new (byte, byte)[1001];

    static OfficerStyle()
    {
        using var reader =
            new StreamReader(typeof(OfficerStyle).Assembly.GetManifestResourceStream("officer-styles.csv")!);
        reader.ReadLine();

        while (reader.ReadLine() is { } row)
        {
            string[] cells = row.Split(',');
            Voices[int.Parse(cells[0])] = (byte.Parse(cells[2]), byte.Parse(cells[4]));
        }
    }

    internal static int Of(ushort id) => id < Voices.Length ? Voices[id].Style : 0;
    internal static int Variant(ushort id) => id < Voices.Length ? Voices[id].Variant : 0;
}
