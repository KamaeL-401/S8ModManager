using S8.Scripting;

namespace S8.Titles;

// 「새벽」과 교류 연의전 「퇴청 후의 주점」(12-07 사용자 지시).
// 야간 평정을 마치고 도시로 나오면 그 밤은 새벽이 된다(도시가 밝아지는 모습을 새벽으로 삼는다).
// 새벽마다 같은 도시·같은 세력 장수 다섯을 무작위로 뽑아 두고, 연의전에서 실행하면 그들과의 친밀이 크게 오른다.
// 조건은 연의전 716 「어전문답의 고지」와 같은 「주인공이 세력에 소속」에 새벽을 더한다. 야간 평정마다 다시 열린다.
public sealed record DawnTavern(ushort Year, byte Month, ushort City, ushort[] Officers, bool Done);

public sealed partial class TitleMod
{
    private const string DawnSaveKey = "s8.pungun.dawn-tavern.v1";
    private const string DawnTavernId = "s8.pungun.dawn-tavern";
    private const int DawnTavernSlot = 1; // 0 은 전투단 창설
    private const int DawnTavernGuests = 5;
    private const int DawnIntimacyGain = 20; // 약속 주연(한 명 +12, 술·행동력 소모)보다 크게, 대신 야간 평정 한 번에 한 차례

    private DawnTavernEvent? dawnTavernEvent;

    private void RegisterDawnTavern()
    {
        World.SessionStarted += AttachDawnTavern;
        World.SessionEnded += DetachDawnTavern;
        if (World.SessionId != 0)
            AttachDawnTavern(World.SessionId);
    }

    private void UnregisterDawnTavern()
    {
        World.SessionStarted -= AttachDawnTavern;
        World.SessionEnded -= DetachDawnTavern;
        DetachDawnTavern(World.SessionId);
    }

    private void AttachDawnTavern(ulong _) => dawnTavernEvent ??= World.Events.Attach(new DawnTavernEvent(this));

    private void DetachDawnTavern(ulong _)
    {
        if (dawnTavernEvent is not null)
            World.Events.Detach(dawnTavernEvent.Id);
        dawnTavernEvent = null;
    }

    private DawnTavern? LoadDawn() => World.SaveData.Get<DawnTavern>(DawnSaveKey);

    // 이번 밤의 새벽: 같은 달·같은 도시에서 야간 평정을 마친 뒤.
    private DawnTavern? CurrentDawn()
    {
        var current = IsCityNight() && LoadDawn() is { } dawn && World.Date is { } date && dawn.Year == date.Year &&
            dawn.Month == date.Month && ProtagonistCity() == dawn.City ? dawn : null;
        SetCityDawn(current is not null); // 도시 모듈이 새벽에 주점·자택 외 건물을 막는다
        return current;
    }

    private static void SetCityDawn(bool dawn)
    {
        nint module = LoadedModule("S8.Pungun.Cities.dll");
        if (module != 0 &&
            System.Runtime.InteropServices.NativeLibrary.TryGetExport(module, "S8SetCityDawn", out nint export))
            System.Runtime.InteropServices.Marshal.GetDelegateForFunctionPointer<DawnSetter>(export)(dawn);
    }

    [System.Runtime.InteropServices.UnmanagedFunctionPointer(System.Runtime.InteropServices.CallingConvention.Cdecl)]
    private delegate void DawnSetter(
        [System.Runtime.InteropServices.MarshalAs(System.Runtime.InteropServices.UnmanagedType.U1)] bool dawn);

    // 야간 평정에서 도시로 나올 때 부른다. 손님 다섯은 이때 정해 둔다(연의전 대표 얼굴과 실행 대상이 같도록).
    private void BeginDawn()
    {
        if (!IsCityNight() || World.Date is not { } date || ProtagonistCity() is not { } city ||
            World.Protagonist?.GetComponent<OfficerComponent>() is not { } self)
            return;

        var guests = NightCityOfficers().Where(id => id != self.Id && World.TryGetOfficer(id)?
                .GetComponent<OfficerAffiliationComponent>()?.Read() is { RoleId: not (0 or (>= 11 and <= 14)) })
            .OrderBy(_ => Random.Shared.Next()).Take(DawnTavernGuests).ToArray();
        World.SaveData.Set(DawnSaveKey, new DawnTavern(date.Year, (byte)date.Month, city, guests, false));
        SetCityDawn(true);
        ProbeSchemeBattle($"새벽: 주점 손님 {string.Join(", ", guests)}");

        dawnTavernEvent?.Refresh();
        World.Notify("평정을 마치니 어느덧 동이 터 옵니다.");
    }

    private sealed class DawnTavernEvent(TitleMod mod) : ChronicleScript(DawnTavernId, DawnTavernSlot)
    {
        private static bool InForce(GameWorld world) =>
            world.Protagonist?.GetComponent<OfficerAffiliationComponent>()?.Read().ForceId is not null;

        // 새벽이 아니면 끝난 것으로 둔다(목록에서 빠진다). 새 야간 평정이 새 새벽을 만들면 다시 열린다.
        protected override bool IsComplete(GameWorld world) => mod.CurrentDawn() is not { Done: false };

        protected override ChronicleDefinition Describe(GameWorld world)
        {
            var dawn = mod.CurrentDawn();
            return new(ChronicleKind.Exchange, "퇴청 후의 주점", "퇴청 후의 주점", 0,
                Representatives: dawn?.Officers.Take(3).ToArray(), // 연의전 목록 얼굴 칸은 셋까지
                ResultPreview: $"함께한 장수({DawnTavernGuests}명까지)와의 친밀이 크게 오른다(+{DawnIntimacyGain}).")
            {
                Conditions = [
                    new("주인공이 세력에 소속되어 있다", InForce(world)),
                    new("야간 평정을 마친 새벽이다", dawn is not null),
                    new("같은 도시에 함께할 장수가 있다", dawn is { Officers.Length: > 0 })
                ]
            };
        }

        protected override IEnumerable<ChronicleStep> Run(GameWorld world)
        {
            if (mod.CurrentDawn() is not { Done: false, Officers.Length: > 0 } dawn ||
                world.Protagonist?.GetComponent<OfficerComponent>() is not { } hero)
                yield break;
            var guests = dawn.Officers.Where(id => world.TryGetOfficer(id)?.GetComponent<OfficerAffiliationComponent>()?
                .Read().CityId == dawn.City).ToArray();
            if (guests.Length == 0)
                yield break;
            ushort host = guests[0];
            if (world.TryGetOfficer(host)?.GetComponent<OfficerComponent>() is not { } first)
                yield break;

            // 첫 잔은 첫째 손님과, 이어서 둘째·셋째 손님이 차례로 잔을 건네고, 끝은 넷째(없으면 첫째) 손님이 맺는다.
            ChronicleStage Table(ushort guest) => new(ChronicleBackground.Tavern, ChronicleMusic.WaterMirror,
                SceneActor.Protagonist,
                SceneActor.FromOfficer(world.TryGetOfficer(guest)?.GetComponent<OfficerComponent>() ?? first));
            ushort Nth(int index) => guests[index];

            var stage = Table(host);
            yield return stage.Play([
                stage.Right(Line(host, hero.Id,
                    ("평정이 길었네. 어서 앉게.", "평정이 길었구려. 어서 앉으시오.",
                        "평정이 길었습니다. 어서 앉으십시오."))),
                stage.Left(Line(hero.Id, host,
                    ("기다리게 해서 미안하네. 다들 모였군.", "기다리게 해서 미안하오. 다들 모였구려.",
                        "기다리시게 해서 송구합니다. 다들 모이셨군요."))),
                stage.Right(Line(host, hero.Id,
                    ("동이 트기 전에 한 잔씩 돌리세.", "동이 트기 전에 한 잔씩 돌립시다.",
                        "동이 트기 전에 한 잔씩 올리겠습니다.")))
            ]);

            if (guests.Length >= 2)
            {
                ushort second = Nth(1);
                stage = Table(second);
                yield return stage.Play([
                    stage.Right(Line(second, hero.Id,
                        ("밤새 애 많이 썼네. 자, 한 잔 받게.", "밤새 애 많이 쓰셨소. 자, 한 잔 받으시오.",
                            "밤새 고생하셨습니다. 자, 한 잔 받으십시오."))),
                    stage.Left(Line(hero.Id, second,
                        ("고맙네. 자네도 한 잔 들게.", "고맙소. 그대도 한 잔 드시오.", "고맙습니다. 함께 드시지요.")))
                ]);
            }

            if (guests.Length >= 3)
            {
                ushort third = Nth(2);
                stage = Table(third);
                yield return stage.Play([
                    stage.Right(Line(third, hero.Id,
                        ("밖이 벌써 밝아 오는군.", "밖이 벌써 밝아 오는구려.", "밖이 벌써 밝아 옵니다."))),
                    stage.Left(Line(hero.Id, third,
                        ("밤을 새웠으니 그럴 만하지. 술맛은 좋군.", "밤을 새웠으니 그럴 만하오. 술맛이 좋구려.",
                            "밤을 새웠으니 그럴 만하지요. 술맛이 좋습니다.")))
                ]);
            }

            ushort closer = guests.Length >= 4 ? Nth(3) : host;
            stage = Table(closer);
            yield return stage.Play([
                stage.Right(Line(closer, hero.Id,
                    ("이런 밤이면 또 모이고 싶군.", "이런 밤이면 또 모이고 싶구려.",
                        "이런 밤이면 또 모이고 싶습니다."))),
                stage.Left(Line(hero.Id, closer,
                    ("그러세. 다음에도 한잔하세.", "그럽시다. 다음에도 한잔합시다.",
                        "그러지요. 다음에도 한잔하시지요.")))
            ]);

            // 실행 직전에 다시 확인한다(같은 새벽에 두 번 받지 않는다).
            if (mod.CurrentDawn() is not { Done: false } now ||
                (now.Year, now.Month, now.City) != (dawn.Year, dawn.Month, dawn.City))
                yield break;
            var me = world.Officer(hero.Id);

            foreach (ushort id in guests)
            {
                var guest = world.Officer(id);
                me.SetIntimacy(guest, me.Intimacy(guest) + DawnIntimacyGain);
            }

            world.SaveData.Set(DawnSaveKey, dawn with { Done = true });
            string names = string.Join(", ", guests.Select(id => mod.OfficerName(world.Officer(id))));
            yield return new ChronicleResult(
                [ChronicleText.Format($"{names}와(과)의 친밀이 크게 올랐다(+{DawnIntimacyGain}).")]);
        }
    }
}
