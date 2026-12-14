namespace S8.Titles;

// 혼인 장수·10PK 배우자 초상(얼굴 7984~7999)을 게임 얼굴 추가 칸(문서\KoeiTecmo\SAN8R\ADD_FACE 984~999)에 깐다.
// 매니저 1.2.16 부터는 mod.json 의 addFaces 로 매니저가 게임 시작 전에 깔므로 여기서는 바뀐 것이 없다.
// 옛 매니저에서는 이 예비 경로가 깔고, 게임이 이미 칸을 읽은 뒤라 다음 실행부터 보인다.
// 같은 칸에 다른 그림이 있으면 덮기 전에 ADD_FACE\s8.pungun-backup 에 한 번 옮겨 둔다.
internal static class TitleFaceInstall
{
    private const int SlotCount = 1000;

    public static void Install(string source)
    {
        string folder = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
            "KoeiTecmo", "SAN8R", "ADD_FACE");
        string backup = Path.Combine(folder, "s8.pungun-backup");
        var slots = new List<int>();
        foreach (string file in Directory.EnumerateFiles(source, "*.bin.zp", SearchOption.AllDirectories))
        {
            string name = Path.GetFileName(file);
            if (!int.TryParse(name[(name.LastIndexOf('_') + 1)..name.IndexOf(".bin.zp", StringComparison.Ordinal)], out int slot) ||
                slot is < 0 or >= SlotCount)
                continue;
            slots.Add(slot);
            string relative = Path.GetRelativePath(source, file);
            string target = Path.Combine(folder, relative);
            byte[] data = File.ReadAllBytes(file);
            if (File.Exists(target))
            {
                if (File.ReadAllBytes(target).AsSpan().SequenceEqual(data))
                    continue;
                string saved = Path.Combine(backup, relative);
                if (!File.Exists(saved))
                {
                    Directory.CreateDirectory(Path.GetDirectoryName(saved)!);
                    File.Copy(target, saved);
                }
            }
            Directory.CreateDirectory(Path.GetDirectoryName(target)!);
            File.WriteAllBytes(target, data);
        }

        string management = Path.Combine(folder, "S8RMngDa.bin");
        bool missing = !File.Exists(management);
        byte[] flags = missing ? new byte[SlotCount * 3] : File.ReadAllBytes(management);
        if (flags.Length < SlotCount * 3)
            Array.Resize(ref flags, SlotCount * 3);
        bool changed = missing && slots.Count > 0;
        foreach (int slot in slots)
        {
            changed |= flags[slot * 3] != 1;
            flags[slot * 3] = 1;
        }
        if (changed)
            File.WriteAllBytes(management, flags);
    }
}
