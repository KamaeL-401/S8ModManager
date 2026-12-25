using S8.Scripting;
using S8.Soul;

internal static unsafe partial class Program
{
    private static void CheckOfficerSpeech()
    {
        HashSet<(int,int)> keys = new();
        var warnings = new HashSet<string>();
        var clues = new HashSet<string>();
        HashSet<string> betrayal = new(), rebellion = new(), answers = new();

        for (ushort id = 1; id <= 1000; ++id)
        {
            keys.Add((OfficerStyle.Of(id), OfficerStyle.Variant(id)));
            var plea = CommandReview.Advice(CouncilKind.Conscription, MarchReason.Unrest, SpeechLevel.Level, id);
            warnings.Add(plea.Split('\n')[1]);
            clues.Add(OfficerDialogue.Apply(id, "자객이 흘린 전낭에 전표가 들었군.\n돈을 댄 자를 알아낼 수도 있겠어.")
                .Split('\n')[1]);

            string warning = OfficerDialogue.Apply(id, "급보입니다.\n조조 일파가 강릉에서 거병하려 한다니…");
            if (!warning.StartsWith("급보입니다.\n조조 일파가 강릉에서 "))
                throw new Exception($"거병 장소 또는 주체 변경 {id}");

            rebellion.Add(warning);
            answers.Add(OfficerDialogue.Apply(id, "지금은 때를 기다립시다."));
            betrayal.Add(OfficerDialogue.Apply(id,
                "자, 잠깐만 제 말을 들어 주십시오!\n오죽 답답했으면 제가 그자들을 찾았겠습니까!"));
        }

        var zhang = CommandReview.Advice(CouncilKind.Conscription, MarchReason.Unrest, SpeechLevel.Level, 656)
            .Split('\n');
        var zhuge = CommandReview.Advice(CouncilKind.Conscription, MarchReason.Unrest, SpeechLevel.Level, 440)
            .Split('\n');
        Check(zhang[0] != zhuge[0] && zhang[1] != zhuge[1] && warnings.Count >= 10 && clues.Count >= 3 &&
              warnings.Concat(clues).All(x => x.Length is > 0 and <= 27), "징병 반대와 배후 추적의 독립된 뒷말");
        Console.WriteLine($"장비 {string.Join(" / ", zhang)}\n제갈량 {string.Join(" / ", zhuge)}");
        Check(keys.Count == 1000 && OfficerStyle.Of(656) == 2 && OfficerStyle.Of(565) == 10,
              "고정 화자 번호와 장수별 화법표");
        Check(betrayal.Count >= 5 && rebellion.Count >= 3 && answers.Count >= 12 &&
              betrayal.Concat(rebellion).Concat(answers).All(x => x.Split('\n').All(s => s.Length <= 27)),
              "내통·거병·보류 문안과 길이");
        Check(OfficerDialogue.Apply(0, "지문") == "지문" &&
              OfficerDialogue.Apply(1001, "지금은 때를 기다립시다.") == "지금은 때를 기다립시다.",
              "지문 및 추가 장수의 원래 발언 유지");
    }
}
