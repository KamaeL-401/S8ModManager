using S8.Scripting;

namespace S8.Titles;

// 연구는 게임의 기술 임무와 떨어져 있다. 임무 창에서는 연구자가 기술(3)로 지원·배정되지만(게임의 목록과 인원 세기를
// 쓰려고), 분기 임무가 확정되면(Committed) 연구자의 분기 임무(장수 +F8)를 0 으로 지운다. 그러면 게임이 달마다 하는
// 임무 실행이 그들을 건너뛰어 도시 기술이 오르지 않는다. 분기 평가는 임무가 있는 장수의 임무실적만 공적으로 바꾸므로
// 평가하는 동안만(Evaluating ~ Evaluated) 기술로 되돌려 게임의 계산대로 공적을 받게 한다.
// 주인공의 연구는 공방의 「연구」로 게임의 기술 실행 화면에서 한다. 화면이 열려 있는 동안만(Run ~ RunEnded) 주인공과
// 같은 연구를 맡은 그 도시 장수를 기술로 되돌린다: 연계후보와 연계, 행동력, 임무실적이 게임의 기술 실행 그대로다.
public sealed partial class TitleMod
{
    private const string DetachedSaveKey = "s8.pungun.research.detached.v1";
    // 떼어 낸 장수 가운데 건설 장수. 평가 표의 이름표(「건설」/「연구」)를 정한다: 평가 직전 완공으로 카드에서 빠져도 남는다.
    private const string DetachedBuildersSaveKey = "s8.pungun.construction.detached.v1";
    private const uint DutyOffset = 0xF8;
    private const byte TechnologyDuty = 3;

    // 평가하는 동안, 「연구」 실행 화면이 열려 있는 동안 기술로 되돌린 장수(끝나면 다시 0).
    private readonly List<ushort> evaluating = [], running = [];

    private MemoryReference? DutySlot(ushort officer) =>
        World.TryGetOfficer(officer)?.GetComponent<OfficerComponent>()?.Memory.Offset(DutyOffset);

    private byte? Duty(ushort officer) => DutySlot(officer) is { } slot ? MemoryAccess.Read<byte>(slot) : null;

    private void SetDuty(ushort officer, byte duty)
    {
        if (DutySlot(officer) is { } slot)
            MemoryAccess.Write(slot, duty);
    }

    private ushort? CityOf(ushort officer) =>
        World.TryGetOfficer(officer)?.GetComponent<OfficerAffiliationComponent>()?.Read().CityId;

    private List<ushort> LoadDetached() => World.SaveData.Get<List<ushort>>(DetachedSaveKey) ?? [];

    private List<ushort> LoadDetachedBuilders() => World.SaveData.Get<List<ushort>>(DetachedBuildersSaveKey) ?? [];

    private void OnResearchDuty(WorkResearchRequest request)
    {
        ushort city = request.Officer;
        switch (request.Action)
        {
            case WorkResearchAction.Committed:
                DetachResearchers(officer => CityOf(officer) == city);
                UpdateResearchCommand(LoadResearch());
                break;
            case WorkResearchAction.Evaluating:
                evaluating.Clear();
                var detached = LoadDetached();
                if (detached.Count == 0)
                    break;

                var builders = World.SaveData.Get<List<ushort>>(DetachedBuildersSaveKey);
                // 건설 명단이 없는 옛 저장에서만 연구 과제로 소속을 판단한다.
                var researching = builders is null
                    ? LoadResearch().Projects.SelectMany(project => project.Officers).ToHashSet() : null;

                foreach (ushort officer in detached)
                {
                    if (CityOf(officer) != city || Duty(officer) != 0)
                        continue;

                    SetDuty(officer, TechnologyDuty);
                    World.SetWorkDutyLabel(officer, builders?.Contains(officer) ?? !researching!.Contains(officer));
                    evaluating.Add(officer);
                }

                break;

            case WorkResearchAction.Evaluated:
                foreach (ushort officer in evaluating.Where(officer => Duty(officer) == TechnologyDuty))
                    SetDuty(officer, 0);
                World.ClearWorkDutyLabels();
                evaluating.Clear();
                break;

            case WorkResearchAction.Run:
                RestoreForRun();
                break;
            case WorkResearchAction.RunEnded:
                foreach (ushort officer in running.Where(officer => Duty(officer) == TechnologyDuty))
                    SetDuty(officer, 0);
                running.Clear();
                break;
        }
    }

    // 연구자(골라낸 도시의) 가운데 분기 임무가 기술인 장수를 임무 없음으로 둔다. 떼어 낸 장수는 저장해 두었다가
    // 그 도시의 분기 평가 때 기술로 되돌린다.
    private void DetachResearchers(Func<ushort, bool> chosen, bool night = false)
    {
        var researchers = DutyOfficers().Distinct().Where(chosen).ToList();
        var detached = LoadDetached().Where(officer => !chosen(officer)).ToList();
        var builders = LoadDetachedBuilders().Where(officer => !chosen(officer)).ToList();
        var building = LoadConstructionDuty().Duties.SelectMany(duty => duty.Officers).ToHashSet();

        foreach (ushort officer in researchers)
        {
            // 야간 재배정 때 그대로 둔 연구자는 이미 분리되어 있다. 평가 명단에는 남긴다.
            var duty = Duty(officer);
            if (duty == TechnologyDuty)
                SetDuty(officer, 0);
            else if (!night || duty != 0)
                continue;
            detached.Add(officer);
            if (building.Contains(officer))
                builders.Add(officer);
        }

        World.SaveData.Set(DetachedSaveKey, detached);
        World.SaveData.Set(DetachedBuildersSaveKey, builders);
    }

    // 이 판 이전 저장(연구자가 아직 기술 임무)을 불러오면 그 자리에서 떼어 낸다.
    private void DetachLoadedResearchers(ulong session)
    {
        var known = LoadDetached().ToHashSet();
        var researchers = DutyOfficers().ToHashSet();
        if (researchers.Any(officer => !known.Contains(officer) && Duty(officer) == TechnologyDuty))
            DetachResearchers(officer => researchers.Contains(officer) && !known.Contains(officer));
    }

    // 기술 임무에 얹힌 장수: 연구자와 건설 장수(구주의 번영).
    private IEnumerable<ushort> DutyOfficers() =>
        LoadResearch().Projects.SelectMany(project => project.Officers)
            .Concat(LoadConstructionDuty().Duties.SelectMany(duty => duty.Officers));

    // 주인공과, 주인공이 맡은 연구를 같은 도시에서 함께 맡은 장수.
    private void RestoreForRun()
    {
        running.Clear();
        if (World.Protagonist?.GetComponent<OfficerComponent>()?.Id is not { } self ||
            SchemeResearch.ProjectOf(LoadResearch(), self) is not { } project)
            return;

        foreach (ushort officer in project.Officers.Where(officer =>
            officer == self || CityOf(officer) == project.City))
            if (Duty(officer) == 0)
            {
                SetDuty(officer, TechnologyDuty);
                running.Add(officer);
            }
    }

    // 「연구」 화면이 열리지 않은 채 남았을 때를 대비해, 달이 바뀌면 떼어 낸 장수를 다시 임무 없음으로 둔다.
    private void RedetachResearchers(MonthChangedInfo month)
    {
        if (evaluating.Count > 0)
            return;
        foreach (ushort officer in LoadDetached().Where(officer => Duty(officer) == TechnologyDuty))
            SetDuty(officer, 0);
        running.Clear();
    }
}
