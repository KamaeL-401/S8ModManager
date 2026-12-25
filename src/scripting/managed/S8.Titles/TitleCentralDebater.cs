using System.Text.Json;
using S8.Scripting;

namespace S8.Titles;

// 이번 달 주인공 도시에 머무는 현자 한 명. Origin 은 옮기기 전 도시(없으면 0)이고, 떠날 때 그 자리로 되돌린다.
// Greeted 는 주점 도착 장면을 본 뒤, Done 은 설전을 치른 뒤.
public sealed record SageVisit(ushort Year, byte Month, ushort City, ushort Sage, ushort Origin, bool Greeted = false,
    bool Done = false);

// 각본 한 줄. speaker 는 hero(주인공) 또는 sage. 말씨 세 가지.
public sealed record SageLine(string Speaker, string Down, string Level, string Up);
public sealed record SageScript(string Name, Dictionary<string, List<SageLine>> Scenes,
    Dictionary<string, string> Notices, Dictionary<string, string> Picker);

// 「중원의 논객」: 달이 바뀔 때 5% 확률로 현자(사마휘·화타·좌자·관로, 5005~5008) 한 명이 원래 자리를 떠나 주인공이
// 있는 도시로 그달만 옮겨 온다. 밤 주점 「논객 설전」으로 설전을 청하고, 이기면 현자별 원본 사건과 같은 결과를 준다.
// 설전을 치르면 곧바로, 치르지 않으면 달이 바뀔 때 원래 자리로 돌아간다. 각본은 docs/design/Wind_Central_Debater_Sages_Script.md
// (tools/scheme-title/build_sage_script.py 로 assets/sage-script.json 을 만든다). 칭호는 없다(12-06 사용자 결정).
public sealed partial class TitleMod
{
    private const string SageSaveKey = "s8.pungun.sage.v2";
    private const int SageChancePercent = 5;
    private const ushort SimaHui = 5005, HuaTuo = 5006, ZuoCi = 5007, GuanLu = 5008;
    private static readonly ushort[] Sages = [SimaHui, HuaTuo, ZuoCi, GuanLu];
    private Dictionary<ushort, SageScript> sageScripts = [];
    private int sageMenu;
    private bool sagePending;
    // 화타 연명 대상 고르기. 고른 장수 번호(0 은 그만둠). 고르기 창이 닫힌 뒤 다시 청한 PlayerReady 에서 적용한다.
    private ushort? huaTuoChoice;
    private UiScene? huaTuoScene;
    private ushort huaTuoCity;
    // 관로의 축복: 주인공 능력이 99 에 닿으면 100 으로 올려 상한을 120 으로 연다(hid.dll 「한계돌파」와 같은 방식).
    private const string GuanLuSaveKey = "s8.pungun.sage-guanlu.v1";

    private void RegisterCentralDebater()
    {
        var options = new JsonSerializerOptions(JsonSerializerDefaults.Web);
        sageScripts =
            JsonSerializer.Deserialize<Dictionary<string, SageScript>>(
                File.ReadAllText(Asset("sage-script.json")), options)!
            .ToDictionary(pair => ushort.Parse(pair.Key), pair => pair.Value);
        if (Sages.Any(sage => !sageScripts.ContainsKey(sage)))
            throw new InvalidDataException("현자 각본이 빠졌습니다.");

        sageMenu = AddMenu(MenuSurface.Tavern, "논객 설전", OpenSageDebate, templateId: 0, insertAfter: 0);
    }

    private SageVisit? LoadSageVisit()
    {
        var visit = World.SaveData.Get<SageVisit>(SageSaveKey);
        return visit is not null && World.Date is { } date && visit.Year == date.Year && visit.Month == date.Month
            ? visit
            : null;
    }

    private void SaveSageVisit(SageVisit? visit) => World.SaveData.Set(SageSaveKey, visit);

    // 현자를 원래 자리로 돌려보낸다.
    private static void ReturnSage(SageVisit visit) => OfficerStay.Move(visit.Sage, visit.Origin);

    // 지난달 현자는 원래 자리로 돌아가고(설전을 안 했으면 알림), 새로 굴린다.
    private void RollSageOnMonth(MonthChangedInfo month)
    {
        if (World.SaveData.Get<SageVisit>(SageSaveKey) is { } previous)
        {
            if (!previous.Done)
            {
                ReturnSage(previous);
                World.Notify(SageNotice(previous.Sage, "⑥ 그달 안 하고 떠남", previous.City));
            }

            SaveSageVisit(null);
        }

        if (World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is not { } city ||
            Random.Shared.Next(100) >= SageChancePercent)
            return;

        var sage = Sages[Random.Shared.Next(Sages.Length)];
        int origin = OfficerStay.Move(sage, city);
        if (origin < 0)
            return;

        SaveSageVisit(new SageVisit(month.Current.Year, month.Current.Month, city, sage, (ushort)origin));
    }

    private bool SageHere(out SageVisit visit)
    {
        visit = LoadSageVisit()!;
        return IsCityNight() && visit is { Done: false } &&
               World.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId == visit.City;
    }

    // 밤에, 현자가 머무는 도시에 주인공이 있을 때만 보인다. 처음 누르면 주점 도착 장면부터 띄운다.
    private void RefreshSageMenu()
    {
        if (sageMenu == 0)
            return;
        SetMenuHidden(sageMenu, !SageHere(out _));
    }

    private void OpenSageDebate()
    {
        sagePending = true;
        World.RequestPlayerReady();
    }

    private void RunSageDebate()
    {
        if (huaTuoChoice is { } chosen)
        {
            huaTuoChoice = null;
            huaTuoScene?.Dispose();
            huaTuoScene = null;
            Guard("중원의 논객 화타", () => FinishHuaTuo(chosen));

            return;
        }

        if (!sagePending)
            return;

        sagePending = false;
        Guard("중원의 논객", () =>
        {
            if (!SageHere(out var visit) || World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
                return;

            var me = World.Officer(self.Id);
            if (!visit.Greeted)
            {
                visit = visit with { Greeted = true };
                SaveSageVisit(visit);
                PlaySageScene(visit.Sage, me.Id, "arrive");
            }

            ChallengeSage(visit, me);
        });
    }

    private void ChallengeSage(SageVisit visit, Officer me)
    {
        ushort sage = visit.Sage;
        string name = OfficerName(World.Officer(sage));
        int cost = Practice.Cost(sage, debate: true), before = me.ActionPoints;
        if (cost < 0)
        {
            World.Notify("설전을 시작하지 못했습니다.");
            return;
        }

        if (cost > before)
        {
            World.Notify("행동력이 모자라 설전할 수 없습니다.");
            return;
        }

        if (World.AskConfirm($"{name}에게 설전을 청하겠습니까?\n(행동력 {cost})") != true)
            return;

        PlaySageScene(sage, me.Id, "ask");
        var opponent = World.Officer(sage);
        var fame = (me.MartialFame, me.CivilFame, opponent.MartialFame, opponent.CivilFame);
        var result = Practice.Start(sage, debate: true, quiet: true, anyone: true);
        (me.MartialFame, me.CivilFame, opponent.MartialFame, opponent.CivilFame) = fame;

        if (result == PracticeResult.Failed)
        {
            World.Notify("설전을 시작하지 못했습니다.");
            return;
        }

        if (result == PracticeResult.Refused)
        {
            me.ActionPoints = before;
            return;
        }

        me.ActionPoints = Math.Max(0, before - cost);
        // 승패와 상관없이 현자는 곧바로 원래 자리로 돌아간다.
        ReturnSage(visit);
        SaveSageVisit(visit with { Done = true });
        RefreshSageMenu();

        if (result != PracticeResult.Won)
        {
            PlaySageScene(sage, me.Id, "lose");
            World.Notify(SageNotice(sage, "⑤ 패배 뒤", visit.City));
            return;
        }

        RewardSage(sage, me, visit.City);
    }

    // 이긴 뒤: ③(조건이 안 맞으면 ③-보조) → 효과 → ④ → 알림.
    private void RewardSage(ushort sage, Officer me, ushort city)
    {
        AddDeed($"{OfficerName(World.Officer(sage))}와(과)의 설전에서 이겼다", sage, DeedTag.SageDebateWon);
        var script = sageScripts[sage].Scenes;

        switch (sage)
        {
            case SimaHui:
                PlaySageLines(sage, me.Id, script["win"]);
                bool changed = TalentPick.Show(me.Id);
                PlaySageScene(sage, me.Id, "after");
                World.Notify(SageNotice(sage,
                    changed ? "효과 뒤(기재를 바꿈)" : "효과 뒤(고르기 창을 그냥 닫음)", city));
                return;

            case HuaTuo:
                var candidates = LongevityCandidates(me);
                if (candidates.Count == 0)
                {
                    PlaySageLines(sage, me.Id, [.. script["win"].Take(3), .. script["winAlt"]]);
                    World.Notify(SageNotice(sage, "고를 사람 없음", city));
                    return;
                }

                PlaySageLines(sage, me.Id, script["win"]);
                huaTuoCity = city;
                OpenLongevityPicker(candidates);
                return;

            case GuanLu:
                PlaySageLines(sage, me.Id, script["win"]);
                World.SaveData.Set(GuanLuSaveKey, true);
                OpenStatLimits(me);
                PlaySageScene(sage, me.Id, "after");
                World.Notify(SageNotice(sage, "효과 뒤", city));
                return;

            case ZuoCi:
                var children = ProtagonistChildren();
                if (children.Count == 0)
                {
                    PlaySageLines(sage, me.Id, [.. script["win"].Take(2), .. script["winAlt"]]);
                    World.Notify(SageNotice(sage, "자식 없음", city));
                    return;
                }

                PlaySageLines(sage, me.Id, script["win"]);
                foreach (var child in children)
                    TeachChild(child);
                PlaySageScene(sage, me.Id, "after");
                World.Notify(SageNotice(sage, "효과 뒤", city));

                return;
        }
    }

    private void PlaySageScene(ushort sage, ushort me, string scene) =>
        PlaySageLines(sage, me, sageScripts[sage].Scenes[scene]);

    private void PlaySageLines(ushort sage, ushort me, IEnumerable<SageLine> lines) =>
        TalkLines.Show([.. lines.Select(line =>
        {
            bool hero = line.Speaker == "hero";
            ushort speaker = hero ? me : sage, listener = hero ? sage : me;
            return (speaker, Line(speaker, listener, (line.Down, line.Level, line.Up)));
        })]);

    private string SageNotice(ushort sage, string key, ushort city, string target = "") =>
        sageScripts[sage].Notices.TryGetValue(key, out var text)
            ? text.Replace("{도시}", CityName(city))
                  .Replace("{주인공}",
                      World.Protagonist?.GetComponent<OfficerComponent>() is { } hero
                      ? OfficerName(World.Officer(hero.Id)) : "")
                  .Replace("{대상}", target)
            : "";

    // 화타가 살펴 줄 사람: 살아 있는(도시에 있는) 배우자·의형제와 신뢰 이상인 장수 가운데 아직 연명하지 않은 사람.
    private List<Officer> LongevityCandidates(Officer me)
    {
        var list = new List<Officer>();
        for (ushort id = 1; id < 0x1450; ++id)
        {
            if (id == me.Id || World.TryGetOfficer(id) is not { } handle ||
                handle.GetComponent<OfficerAffiliationComponent>()?.Read().CityId is null)
                continue;

            var other = World.Officer(id);
            bool close = me.Relation(other) is OfficerRelation.Spouse or OfficerRelation.SwornSibling ||
                         me.Stage(other) >= IntimacyStage.Trust;
            if (close && !SageOfficer.HasLongevity(id))
                list.Add(other);
        }

        return list;
    }

    private void OpenLongevityPicker(List<Officer> candidates)
    {
        var picker = sageScripts[HuaTuo].Picker;
        huaTuoScene?.Dispose();
        huaTuoScene = new UiScene();
        var menu = huaTuoScene.Create("HuaTuoLongevity");
        var me = World.Protagonist!.GetComponent<OfficerComponent>()!.Id;

        void Pick(ushort id)
        {
            if (huaTuoChoice is not null)
                return;
            huaTuoChoice = id;
            World.RequestPlayerReady();
        }

        menu.Selected = index =>
        {
            if (index < 0 || index >= candidates.Count)
                return;
            Pick(candidates[index].Id);
            menu.Close();
        };

        menu.Closing = (accepted, index) =>
        {
            if (accepted && index >= 0 && index < candidates.Count)
                Pick(candidates[index].Id);
            else
                Pick(0);
        };

        menu.Show(DialogKind.List, picker.GetValueOrDefault("제목", "누구의 수명을 늘리겠습니까"),
            [.. candidates.Select((other, index) =>
                new UiRow(index, OfficerName(other), RelationLabel(World.Officer(me), other)))],
            caption: picker.GetValueOrDefault("안내", ""));
    }

    private static string RelationLabel(Officer me, Officer other) => me.Relation(other) switch
    {
        OfficerRelation.Spouse => "배우자",
        OfficerRelation.SwornSibling => "의형제",
        _ => me.Stage(other) == IntimacyStage.Devotion ? "경애" : "신뢰"
    };

    private void FinishHuaTuo(ushort chosen)
    {
        if (World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        if (chosen == 0)
        {
            World.Notify(SageNotice(HuaTuo, "고르기 창을 그만둠", huaTuoCity));
            return;
        }

        SageOfficer.GrantLongevity(chosen);
        PlaySageScene(HuaTuo, self.Id, "after");
        World.Notify(SageNotice(HuaTuo, "효과 뒤", huaTuoCity, OfficerName(World.Officer(chosen))));
    }

    // 관로의 축복을 받은 주인공의 능력 중 99 인 것을 100 으로 올린다. 100 이상이면 원본 상한 계산(0x17B7E40)이 120 을 준다.
    // 전역 상한(+0x3BB12A8)은 hid.dll 「무장 능력 제한」이 쓰는 칸이라 건드리지 않는다.
    private static void OpenStatLimits(Officer me)
    {
        if (me.Leadership == 99) me.Leadership = 100;
        if (me.Strength == 99) me.Strength = 100;
        if (me.Intelligence == 99) me.Intelligence = 100;
        if (me.Politics == 99) me.Politics = 100;
        if (me.Charm == 99) me.Charm = 100;
    }

    private void OpenStatLimitsOnMonth(MonthChangedInfo _)
    {
        if (World.SaveData.Get<bool>(GuanLuSaveKey) && World.Protagonist?.GetComponent<OfficerComponent>() is { } self)
            OpenStatLimits(World.Officer(self.Id));
    }

    // 주인공의 자식: 아버지(+0x48)나 어머니(+0x50) 칸이 주인공인 장수(조사: docs/research/sage-effects.md).
    private List<ushort> ProtagonistChildren()
    {
        var list = new List<ushort>();
        for (ushort id = 1; id < 0x1450; ++id)
            if (World.TryGetOfficer(id) is not null && SageOfficer.IsProtagonistChild(id))
                list.Add(id);
        return list;
    }

    // 좌자의 가르침(12-06 사용자 결정): 가진 특기를 한 단계씩 올리고(최대 3), 다섯 능력 경험치를 원본 621 최대치(100)로 더한다.
    private void TeachChild(ushort child)
    {
        if (World.TryGetOfficer(child)?.GetComponent<OfficerTrainingComponent>() is { } training)
            for (byte skill = 1; skill <= 24; ++skill)
                if (training.GetSkill(skill) is var level && level is > TrainingLevel.Unlearned
                    and < TrainingLevel.Three)
                    training.SetSkill(skill, level + 1);
        SageGrowth.Train(child);
    }
}
