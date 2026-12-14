using System.IO.Compression;

namespace S8.Titles;

// 혼인 장수·10PK 배우자 초상(얼굴 7984~7999)을 게임 얼굴 추가 칸(문서\KoeiTecmo\SAN8R\ADD_FACE 984~999)에 깐다.
// 게임은 그 폴더의 EDIT_KAO_<종류>_<칸>.bin.zp 와 관리 파일 S8RMngDa.bin(칸×3 바이트, 첫 바이트 1 = 사용 중)을 읽는다.
// 같은 칸에 다른 그림이 있으면 덮기 전에 ADD_FACE\s8.pungun-backup 에 한 번 옮겨 둔다.
internal static class TitleFaceInstall
{
    private const int FirstSlot = 984;
    private const int LastSlot = 999;
    private const int ManagementSize = 3000;

    public static void Install(string archive)
    {
        string folder = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
            "KoeiTecmo", "SAN8R", "ADD_FACE");
        string backup = Path.Combine(folder, "s8.pungun-backup");
        using var zip = ZipFile.OpenRead(archive);
        foreach (var entry in zip.Entries)
        {
            using var stream = entry.Open();
            using var memory = new MemoryStream();
            stream.CopyTo(memory);
            byte[] data = memory.ToArray();
            string target = Path.Combine(folder, entry.FullName.Replace('/', Path.DirectorySeparatorChar));
            if (File.Exists(target))
            {
                if (File.ReadAllBytes(target).AsSpan().SequenceEqual(data))
                    continue;
                string saved = Path.Combine(backup, entry.FullName.Replace('/', Path.DirectorySeparatorChar));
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
        byte[] flags = File.Exists(management) ? File.ReadAllBytes(management) : new byte[ManagementSize];
        if (flags.Length < ManagementSize)
            Array.Resize(ref flags, ManagementSize);
        bool changed = !File.Exists(management);
        for (int slot = FirstSlot; slot <= LastSlot; slot++)
        {
            if (flags[slot * 3] == 1)
                continue;
            flags[slot * 3] = 1;
            changed = true;
        }
        if (changed)
            File.WriteAllBytes(management, flags);
    }
}
