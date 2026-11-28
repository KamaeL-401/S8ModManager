using System.Text.Json;
using S8.Scripting;

namespace S8.Titles;

public sealed partial class TitleMod
{
    private const int BattleGroupChronicleSlot = 0;
    private const uint BattleGroupChronicleDescription = 216 * 20000 + 440;
    private const string BattleGroupStoryId = "s8.pungun.battle-group.founding";

    private sealed record StoryLine(string Speaker, string Text);
    private sealed record BattleGroupStory(string GroupTitle, string Title, string Caption, string ResultPreview,
        StoryLine[] Intro, Dictionary<string, StoryLine[]> Chosen, StoryLine[] Outro, StoryLine[]? Muster = null);

    private BattleGroupStory? battleGroupStory;
    private FoundingEvent? foundingEvent;

    private BattleGroupStory? GroupStory() =>
        battleGroupStory ??= File.Exists(Asset("battle-group-story.json"))
            ? JsonSerializer.Deserialize<BattleGroupStory>(File.ReadAllText(Asset("battle-group-story.json")),
                new JsonSerializerOptions(JsonSerializerDefaults.Web))
            : null;

    private void RegisterProtagonistBattleGroupEvent()
    {
        World.SessionStarted += AttachFoundingEvent;
        World.SessionEnded += DetachFoundingEvent;
        if (World.SessionId != 0)
            AttachFoundingEvent(World.SessionId);
    }

    private void UnregisterProtagonistBattleGroupEvent()
    {
        World.SessionStarted -= AttachFoundingEvent;
        World.SessionEnded -= DetachFoundingEvent;
        DetachFoundingEvent(World.SessionId);
    }

    private void AttachFoundingEvent(ulong _)
    {
        if (foundingEvent is null && GroupStory() is { } story && GroupTable() is { } table)
            foundingEvent = World.Events.Attach(new FoundingEvent(this, story, table));
    }

    private void DetachFoundingEvent(ulong _)
    {
        if (foundingEvent is not null)
            World.Events.Detach(foundingEvent.Id);
        foundingEvent = null;
    }

    private void RefreshBattleGroupChronicle() => foundingEvent?.Refresh();

    private sealed class FoundingEvent(TitleMod mod, BattleGroupStory story, BattleGroupTable table)
        : ChronicleScript(BattleGroupStoryId, BattleGroupChronicleSlot)
    {
        private static bool InForce(GameWorld world) =>
            world.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is not null;

        protected override bool IsComplete(GameWorld world) => mod.LoadBattleGroups().ProtagonistKey is not null;

        protected override ChronicleDefinition Describe(GameWorld world) =>
            new(ChronicleKind.Goal, story.GroupTitle, story.Title, BattleGroupChronicleDescription,
                Representatives: world.Protagonist?.GetComponent<OfficerComponent>() is { } hero ? [hero.Id] : null,
                ResultPreview: ChronicleText.Format(story.ResultPreview))
            {
                Conditions = [
                    new("주인공이 세력에 소속되어 있다", InForce(world)),
                    new(ChronicleText.Format("<keyword>직속 전투단</keyword>을 아직 창설하지 않았다"), !IsComplete(world))
                ]
            };

        protected override IEnumerable<ChronicleStep> Run(GameWorld world)
        {
            if (world.Protagonist?.GetComponent<OfficerComponent>() is not { } hero)
                yield break;
            ushort id = hero.Id;
            string name = hero.Name;
            var choices = table.ProtagonistChoicesFor(id).ToArray();
            if (choices.Length == 0) yield break;

            mod.ProbeSchemeBattle($"전투단 창설 시작: 주인공 {id}");
            if (story.Intro.Length > 0)
            {
                var intro = Scene(ChronicleBackground.GateNight, ChronicleMusic.BorderBandits, story.Intro, name);
                yield return intro;
                if (!intro.AllLinesShown) yield break;
            }
            if (story.Muster is { Length: > 0 } muster)
            {
                var gathering = Scene(ChronicleBackground.Camp, ChronicleMusic.WaterMirror, muster, name);
                yield return gathering;
                if (!gathering.AllLinesShown) yield break;
            }

            mod.ProbeSchemeBattle($"전투단 창설 후보: {string.Join(", ", choices.Select(group => group.Name))}");
            var choice = new ChronicleChoice<BattleGroupDefinition>(story.Title, choices.Select(group =>
                new ChronicleOption<BattleGroupDefinition>(group, ChronicleText.Format($"<force>{group.Name}</force>"),
                    DescribeBattleGroup(group, 1))), ChronicleText.Format(story.Caption));
            yield return choice;
            if (!choice.TryGetSelection(out var selected))
            {
                mod.ProbeSchemeBattle("전투단 창설 종료: 선택 취소");
                yield break;
            }

            var current = mod.LoadBattleGroups();
            if (world.Protagonist?.GetComponent<OfficerComponent>()?.Id != id || !InForce(world) ||
                current.ProtagonistKey is not null || !table.ProtagonistChoicesFor(id).Contains(selected))
                yield break;

            mod.SaveBattleGroups(BattleGroups.ChooseProtagonist(current, selected));
            mod.ProbeSchemeBattle($"전투단 창설 지급: 주인공 {id} {selected.Name} ★1");
            if (story.Chosen.GetValueOrDefault(selected.Key) is { Length: > 0 } drill)
            {
                var (place, music) = selected.Key switch
                {
                    "xianzhen" => (ChronicleBackground.Stockade, ChronicleMusic.MartialTraining),
                    "hefei" => (ChronicleBackground.MountedTroops, ChronicleMusic.BanditHunt),
                    "wunan" => (ChronicleBackground.ForestPath, ChronicleMusic.WaterMirror),
                    "hufen" => (ChronicleBackground.BattleStandards, ChronicleMusic.JingConquest),
                    "bingzhou" or "feixiong-lord" => (ChronicleBackground.MountedTroops, ChronicleMusic.Revenge),
                    "jiaodao" => (ChronicleBackground.SpearRanks, ChronicleMusic.MartialTraining),
                    "yanyun" => (ChronicleBackground.PlainNight, ChronicleMusic.BanditHunt),
                    "baiqi" => (ChronicleBackground.CampNight, ChronicleMusic.BorderBandits),
                    "huwei" => (ChronicleBackground.Winter, ChronicleMusic.JingConquest),
                    "huochuan" or "louchuan" => (ChronicleBackground.Fleet, ChronicleMusic.JingConquest),
                    "baima-lord" or "tuji" => (ChronicleBackground.Plain, ChronicleMusic.BanditHunt),
                    "xiandeng-lord" => (ChronicleBackground.Siege, ChronicleMusic.MartialTraining),
                    "wudang-lord" => (ChronicleBackground.MountainPass, ChronicleMusic.WaterMirror),
                    "baier-lord" => (ChronicleBackground.BattleStandards, ChronicleMusic.MartialTraining),
                    "jiefan-lord" => (ChronicleBackground.Warship, ChronicleMusic.WaterMirror),
                    "sisi" => (ChronicleBackground.CityGate, ChronicleMusic.MartialTraining),
                    "mufu" => (ChronicleBackground.CommandRoom, ChronicleMusic.WaterMirror),
                    _ => (ChronicleBackground.Camp, ChronicleMusic.MartialTraining)
                };
                yield return Scene(place, music, drill, name, selected.Name);
            }
            if (story.Outro.Length > 0)
                yield return Scene(ChronicleBackground.CommandTent, ChronicleMusic.WaterMirror, story.Outro, name, selected.Name);
            yield return new ChronicleResult(ChronicleText.Format($"직속 전투단 「<force>{selected.Name}</force>」(★1)을 창설했다."));
            mod.ProbeSchemeBattle("전투단 창설 종료: 결과 장면 닫힘");
        }

        private static ChronicleScene Scene(ChronicleBackground place, ChronicleMusic music, StoryLine[] lines,
            string name, string group = "")
        {
            bool soldier = lines.Any(line => line.Speaker == "soldier");
            bool clerkOnLeft = soldier && lines.Any(line => line.Speaker == "aide");
            var stage = new ChronicleStage(place, music,
                clerkOnLeft ? SceneActor.CivilOfficer : SceneActor.Protagonist,
                soldier ? SceneActor.Soldier : SceneActor.CivilOfficer);
            return stage.Play(lines.Select(line =>
            {
                string text = ChronicleText.Format(line.Text).Replace("{protagonist}", name).Replace("{group}", group);
                return line.Speaker switch
                {
                    "protagonist" when !clerkOnLeft => stage.Left(text),
                    "aide" => clerkOnLeft ? stage.Left(text) : stage.Right(text),
                    "soldier" => stage.Right(text),
                    _ => throw new InvalidDataException($"알 수 없는 창설 대사 화자: {line.Speaker}")
                };
            }).ToArray());
        }
    }
}
