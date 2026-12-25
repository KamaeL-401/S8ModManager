using S8.GameScripts;
using S8.Scripting;

internal static class TraitConfigurationChecks
{
    static ushort liveVoice;
    static int writes;
    static string? extraHelp;
    static byte extraPresent;

    [System.Runtime.InteropServices.UnmanagedCallersOnly(CallConvs =
        [typeof(System.Runtime.CompilerServices.CallConvCdecl)])]
    static unsafe long Invoke(int command, ulong target, long session, void* data, uint bytes)
    {
        if ((Operation)command == Operation.SetTraitCatalog)
        {
            var entry = (byte*)data + 137 * (bytes / TraitCatalog.Count);
            var description = ((char**)entry)[1];
            extraHelp = description == null ? null : new string(description);
            extraPresent = entry[2 * sizeof(nint) + 18 * sizeof(ushort)];

            return 0;
        }

        if ((Operation)command == Operation.GetPersonality && target == 71)
        {
            *(PersonalityRecord*)data =
                new PersonalityRecord { Id = 71, Memory = new MemoryReference(0x20000, 5), Voice = liveVoice };
            return 1;
        }

        if ((Operation)command == Operation.WriteMemory && target == 0x20030 && bytes == 2 && session == 5)
        {
            liveVoice = *(ushort*)data;
            writes++;
            return 1;
        }

        return -1;
    }

    public static unsafe int Run()
    {
        int checks = 0;
        void Check(bool result, string message)
        {
            if (!result)
                throw new Exception(message);
            ++checks;
        }

        var effects = Enumerable.Range(0, 6).Select(i => new { type = i == 0 ? 30001 : 0, value = 5, param = 70 });
        byte[] json = System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(new
        {
            traits = new[] { new { index = 137, id = 138, effects } },
            customNames = new Dictionary<string, object> { ["137"] = new { name = "치유시험", grade = 1 } }
        });
        var row = TraitConfiguration.Read(json, out var error)?[137];
        Check(error == null && row?.Name == "치유시험", "공유 기재 이름");
        Check(row?.Effects?[0] == new TraitEffectValue(30001, 5, 70), "루아 효과 번호와 값");
        Check(row?.Effects?.Skip(1).All(e => e.Type == 0) == true, "나머지 효과 칸");

        var root = System.Text.Json.Nodes.JsonNode.Parse(json)!.AsObject();
        var incoming = System.Text.Json.Nodes.JsonNode.Parse(json)!.AsObject();
        incoming["traits"]![0]!["effects"]![0]!["value"] = 99;
        incoming["customNames"]!["137"]!["voice"] = 42;

        var original = root.DeepClone().AsObject();
        var untouched = original["traits"]![0]!.DeepClone();
        untouched["index"] = 253;
        untouched["id"] = 254;
        original["traits"]!.AsArray().Add(untouched);

        var bundle = TraitConfiguration.Read(System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(incoming), out _)!;
        var merged = TraitConfiguration.MergeBundle(original, bundle);
        Check(original["traits"]![0]!["effects"]![0]!["value"]!.GetValue<int>() == 5, "미리 보기 원본 유지");
        Check(merged["traits"]!.AsArray().Count == 2, "같은 번호 중복 없이 교체");

        var reread = TraitConfiguration.Read(System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(merged), out _)!;
        Check(reread[137]?.Voice == 42 && reread[137]?.Effects?[0].Value == 99, "묶음 음성과 효과 적용");
        Check(reread[253]?.Effects?[0].Value == 5, "묶음 밖 추가 기재 보존");
        string saved = TraitConfiguration.WriteShared(root);
        var lines = saved.Split('\n');
        Check(lines.Count(line => line.Contains("\"effects\"") && line.Contains("\"index\"") &&
            line.Contains("\"type\":30001")) == 1, "통합치트 기재 한 줄");
        Check(lines.Any(line => line.Contains("\"137\":") && line.Contains("치유시험")), "이름 한 줄");
        Check(TraitConfiguration.Read(System.Text.Encoding.UTF8.GetBytes(saved), out _)?[137]?.Effects?[0]
            == row?.Effects?[0], "공유 파일 다시 읽기");
        byte[] extra = System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(new
        {
            traits = new[] { new { index = 1000, id = 1001, effects }, new { index = 1299, id = 1300, effects } },
            customNames = new Dictionary<string, object> { ["1000"] = new { name = "확장시험", grade = -1 } }
        });

        var extended = TraitConfiguration.Read(extra, out _, extended: true);
        Check(extended is { Length: 300 } && extended[0]?.Name == "확장시험" &&
            extended[299]?.Effects?[0] == row?.Effects?[0], "확장판 양 끝 기재와 미지정 등급");
        Check(TraitConfiguration.Read(extra, out _) == null &&
            TraitConfiguration.Read(json, out _, extended: true) == null, "일반 및 확장 기재 번호 분리");
        var dir = Directory.CreateTempSubdirectory("s8-voices");
        string history = Path.Combine(dir.FullName,"edit_history_personKR_pk.bin");
        string legacy = Path.Combine(dir.FullName,"edit_legacy_personKR_pk.bin");
        string file = Path.Combine(dir.FullName, TraitVoices.FileName);

        NativeApi api =
            new() { Connection = new() { Capabilities = NativeCapability.Memory | NativeCapability.GameData },
                Invoke = &Invoke };

        var previous = Native.Enter(&api);
        try
        {
            foreach (var (path,count,start) in new[]{(history,1000,1),(legacy,100,2001)})
            {
                var data = new byte[count*250];
                for (int i=0;i<count;++i)
                {
                    data[i*250+2]=12;
                    data[i*250+3]=4;
                }

                var last = data.AsSpan(data.Length-250);
                System.Buffers.Binary.BinaryPrimitives.WriteUInt16LittleEndian(last,(ushort)(start+count-1));
                last[232]=1;
                last[236]=254;
                File.WriteAllBytes(path,data);
            }

            var imported = TitleTraitAssignments.Read(dir.FullName);
            Check(imported.Count==2 && imported[1000].SequenceEqual(new ushort[]{1,0,254}) &&
                imported[2100].SequenceEqual(imported[1000]),"사실·고대 무장 끝 번호와 빈칸 유지");
            var damaged = File.ReadAllBytes(legacy);

            foreach (int offset in new[]{0,2,232,-1})
            {
                var sample = (byte[])damaged.Clone();
                if (offset<0) Array.Resize(ref sample,sample.Length-1);
                else sample[sample.Length-250+offset]=255;
                File.WriteAllBytes(legacy,sample);
                bool rejected=false;
                try { TitleTraitAssignments.Read(dir.FullName); }
                catch (InvalidDataException) { rejected=true; }
                Check(rejected,"타이틀 편집 자료 오류 거부 " + offset);
            }

            Check(Enumerable.Range(1,254).Count(TraitConfiguration.Official) == 72 &&
                TraitConfiguration.Official(202) && !TraitConfiguration.Official(71), "원작 기재 경계");
            var traits = new SharedTraits(new ModContext(dir.FullName,dir.FullName));
            traits.DescribeEffect = e => $"시험 효과 {e.Value}";
            root["customNames"]!["137"]!["desc"] = "기본 설명";

            var catalog = System.Text.Json.JsonSerializer.SerializeToUtf8Bytes(root);
            File.WriteAllBytes(traits.Path,catalog);
            Check(TraitConfiguration.Publish(traits) == null && extraHelp == "기본 설명 · 시험 효과 5" &&
                extraPresent == 1,
                "추가 기재 설명 생성");
            traits.Display[-3] = 0;
            Check(TraitConfiguration.Publish(traits) == null && extraHelp == "기본 설명" && extraPresent == 1,
                "추가 설명만 해제");
            traits.Display[-1] = 0;
            Check(TraitConfiguration.Publish(traits) == null && extraPresent == 0 &&
                File.ReadAllBytes(traits.Path).SequenceEqual(catalog), "추가 기재 비활성화와 원본 유지");
            File.WriteAllLines(traits.Path + ".display", ["-1=0","-2=1","101=4","102=9"]);

            var reopened = new SharedTraits(new ModContext(dir.FullName,dir.FullName));
            Check(!reopened.Active(138) && reopened.Active(201) && reopened.Display[-2] == 1 &&
                reopened.Display[101] == 4 && !reopened.Display.ContainsKey(102), "기재 설정과 효과 색상 다시 읽기");
            var voices = new SharedTraitVoices(dir.FullName);
            File.WriteAllText(file, """{"71":13,"1300":7}""");
            liveVoice = 99;
            writes = 0;
            voices.Refresh(true);
            Check(liveVoice == 13 && writes == 1, "일반 기재 음성만 변경");
            voices.Refresh(true);
            Check(writes == 1, "같은 음성 중복 적용 금지");
            liveVoice = 3;
            voices.Refresh(true);
            Check(liveVoice == 13, "외부 갱신 후 음성 재적용");
            File.WriteAllText(file, """{"71":0}""");
            File.SetLastWriteTimeUtc(file, DateTime.UtcNow.AddSeconds(5));
            voices.Refresh(true);
            Check(liveVoice == 0, "무음");
            File.Delete(file);
            voices.Refresh(true);
            Check(liveVoice == 3, "설정 해제 시 최근 원래 음성 복원");
            File.WriteAllText(file, """{"71":13}""");
            voices.Refresh(true);
            liveVoice = 24;
            voices.Clear();
            Check(liveVoice == 24, "다른 편집기가 나중에 바꾼 음성 보존");
        }
        finally
        {
            Native.Leave(previous);
            File.Delete(history);
            File.Delete(legacy);
            File.Delete(file);

            string config = Path.Combine(dir.FullName,TraitConfiguration.FileName);
            File.Delete(config + ".display");
            File.Delete(config);
            File.Delete(Path.Combine(dir.FullName,"traits.log"));
            dir.Delete();
        }

        return checks;
    }
}
