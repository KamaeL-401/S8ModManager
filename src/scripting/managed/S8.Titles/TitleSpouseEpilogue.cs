using S8.Scripting;

namespace S8.Titles;

// 혼인 후일담: 연의전 결에서 혼인한 지 석 달이 지난 밤, 본거지 자택에 「부부의 밤」 명령이 나타난다(12-08 사용자 결정:
// 석 달 뒤 · 배우자당 하나 · 자택 밤 명령). 누르면 그 배우자의 후일담 장면(spouse-stories.json 의 epilogue)을 한 번 튼다.
// 배우자가 여럿이면 각본 순서대로 먼저 때가 된 한 명. 본 뒤에는 그 배우자의 진행 기록에 Epilogue 를 적어 다시 뜨지 않는다.
public sealed partial class TitleMod
{
    private const int EpilogueDelayMonths = 3;
    // 제목 띠·장소·곡은 아내 술자리와 같다(원작 교류 밤 사건 198 「밤새도록 이야기를 나누다」, 밤 월창 방 53, 곡 23).
    private const ushort EpilogueEvent = 198, EpiloguePlace = 53, EpilogueMusic = 23;
    private int epilogueMenu;
    private bool epiloguePending;

    private void RegisterSpouseEpilogue()
    {
        epilogueMenu = AddMenu(MenuSurface.Residence, "부부의 밤", () => {
            epiloguePending = true;
            World.RequestPlayerReady();
        },
            templateId: 0, insertAfter: 0);
    }

    private static int EpilogueMonth(GameWorld world) => world.Date is { } d ? d.Year * 12 + d.Month : 0;

    // 지금 후일담을 볼 수 있는 배우자: 결에서 혼인했고, 석 달이 지났고, 아직 안 봤고, 지금도 배우자이며 이 도시에 있다.
    private (SpouseStory Story, SpouseProgress Progress)? DueEpilogue()
    {
        if (!IsCityNight() || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self ||
            ProtagonistCity() is not { } city || !World.City(city).IsProtagonistHome ||
            LoadSpouseStories() is not { } stories)
            return null;

        var hero = World.Officer(self.Id);
        int now = EpilogueMonth(World);

        foreach (var story in stories.Spouses)
        {
            if (story.Epilogue is not { Length: > 0 } ||
                World.SaveData.Get<SpouseProgress>($"spouse-chronicle-{story.Id}") is not { End: "married",
                    Epilogue: false } progress)
                continue;

            int wed = progress.Wed != 0 ? progress.Wed : progress.Month; // 이 칸이 생기기 전 혼인은 결 직전 단계의 달로 센다
            if (now - wed < EpilogueDelayMonths || World.TryGetOfficer(story.Id) is null ||
                hero.Relation(World.Officer(story.Id)) != OfficerRelation.Spouse ||
                World.TryGetOfficer(story.Id)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId != city)
                continue;

            return (story, progress);
        }

        return null;
    }

    private void RefreshEpilogueMenu()
    {
        if (epilogueMenu != 0)
            // 시험 표식 epiloguemenu: 조건과 상관없이 보여 자택 메뉴에 버튼이 늘 때의 화면을 본다.
            SetMenuHidden(epilogueMenu, DueEpilogue() is null && !ConstructionProbe("epiloguemenu"));
    }

    private void RunSpouseEpilogue()
    {
        if (!epiloguePending)
            return;
        epiloguePending = false;
        Guard("부부의 밤", () =>
        {
            if (DueEpilogue() is not { } due || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            ushort me = self.Id, spouse = due.Story.Id;
            string heroName = self.Name, name = OfficerName(World.Officer(spouse));
            var lines = due.Story.Epilogue!.Select(line => new EventTalkLine(me, spouse, line.Who == "hero",
                line.Text.Replace("{hero}", heroName).Replace("{name}", name))).ToList();
            if (!EventTalk.PlayWaiting(lines, EpilogueEvent, EpiloguePlace, EpilogueMusic))
                return; // 띄우지 못했으면 보지 않은 것으로 둔다

            World.SaveData.Set($"spouse-chronicle-{spouse}", due.Progress with { Epilogue = true });
            AddDeed($"{name}와(과) 부부의 밤을 함께 보냈다", spouse);
            RefreshEpilogueMenu();
        });
    }
}
