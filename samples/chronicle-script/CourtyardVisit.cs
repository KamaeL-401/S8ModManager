using S8.Scripting;

namespace ChronicleSample;

public sealed class SampleMod : ScriptMod
{
    protected override void OnLoad() { }
}

public sealed class SampleSetup : WorldSetup
{
    public override void Configure(GameWorld world) => world.Events.Attach(new CourtyardVisit());
}

public sealed class CourtyardVisit() : ChronicleScript("sample.courtyard.visit", VisitSlot)
{
    private const int VisitSlot = 1;
    private const string ReportKey = "sample.courtyard.report";

    protected override bool IsComplete(GameWorld world) => world.SaveData.Get<bool>(ReportKey);

    protected override ChronicleDefinition Describe(GameWorld world) =>
        new(ChronicleKind.Exchange, "서재 방문", "문관의 보고",
            Representatives: world.Protagonist?.GetComponent<OfficerComponent>() is { } hero ? [hero.Id] : null,
            ResultPreview: "문관의 보고를 들은 사실을 기록한다.")
        {
            Conditions = [new("보고를 아직 듣지 않았다", !IsComplete(world))]
        };

    protected override IEnumerable<ChronicleStep> Run(GameWorld world)
    {
        var stage = new ChronicleStage(ChronicleBackground.Study, ChronicleMusic.WaterMirror,
            SceneActor.Protagonist, SceneActor.CivilOfficer);
        yield return stage.Play(stage.Right("장터를 살펴보고 돌아왔습니다. 보고를 들으시겠습니까?"));

        var choice = new ChronicleChoice<bool>("문관의 보고",
            [new(true, "듣는다", "장터의 사정을 묻는다."), new(false, "나중에", "다음에 다시 듣는다.")],
            "보고를 들으시겠습니까?");
        yield return choice;
        if (!choice.TryGetSelection(out bool listen) || !listen)
            yield break;

        world.SaveData.Set(ReportKey, true);
        yield return stage.Play(stage.Left("상인들의 이야기를 들려주게."),
            stage.Right("남문의 장이 서자 이웃 고을에서도 물자가 들어오고 있습니다."));
    }
}
