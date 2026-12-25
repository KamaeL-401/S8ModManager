using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using S8.Scripting;

internal static unsafe class EntityDataChecks
{
    [StructLayout(LayoutKind.Sequential)]
    private struct Request
    {
        public ulong Session;
        public uint Kind, Index;
        public long Value;
    }

    private static ulong session = 5;
    private static ushort personality;
    private static bool hasWine;
    private static ushort publishedProtagonist = ushort.MaxValue;
    private static uint saveGeneration;
    private static int contextReads;
    private static int battleReads;
    private static int cityCount = 51;
    private static Request last;
    private static ulong lastTarget, submittedMask;
    private static ushort submittedRaw;
    private static int tokenDelta;
    private static int incomeCalls;
    private static int cityResolutions, affiliationReads;
    private static long incomeDelta;
    private static bool emptyAffiliation, failAffiliation;

    private static readonly Dictionary<(ulong Id, uint Kind, uint Index), long> values = [];

    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    private static long Invoke(int operation, ulong target, long argument, void* data, uint bytes)
    {
        if ((Operation)operation is Operation.WatchBattleStat or Operation.WatchTacticReceive
            or Operation.WatchCityIncome)
            return 0;

        if (operation == (int)Operation.ReadBattleStatUnit)
        {
            ++battleReads;
            new Span<byte>(data, (int)bytes).Clear();
            return 0;
        }

        if (operation == (int)Operation.AddCityIncome)
        {
            ++incomeCalls;
            incomeDelta = unchecked((long)target);
            return 0;
        }

        if (operation == (int)Operation.GetWorldContext)
        {
            ++contextReads;
            new Span<byte>(data, (int)bytes).Clear();
            *(ulong*)data = session;
            *(ushort*)((byte*)data + 8) = publishedProtagonist;
            *(uint*)((byte*)data + 12) = saveGeneration;

            return 0;
        }

        if (operation == (int)Operation.OfficerItems)
        {
            if (bytes != 14000) return (int)ConnectionStatus.InvalidApi;

            var fields = new Span<ushort>(data, 11);
            fields.Clear();
            fields[0] = 7;
            fields[1] = 10;
            fields[3] = 2;
            fields[4] = '서';
            fields[5] = '적';
            fields[6] = 8;
            fields[7] = 23;
            fields[9] = 1;
            fields[10] = '술';

            return hasWine ? 2 : 1;
        }

        if (operation is 30 or 31)
        {
            if (operation == (int)Operation.ResolveCity)
                ++cityResolutions;
            new Span<byte>(data, (int)bytes).Clear();
            if (operation == (int)Operation.ResolveCity && (target < 1 || target > (ulong)cityCount))
                return 0;

            *(ulong*)data = 0x100000 + target * 0x1000;
            *(ulong*)((byte*)data + 8) = session;
            *(ushort*)((byte*)data + 16) = (ushort)target;
            if (operation == (int)Operation.ResolveOfficer)
                *(ushort*)((byte*)data + 18) = personality;

            return 1;
        }

        if (operation is 33 or 34 or 35)
        {
            if (bytes != 24 || argument != 0)
                return (int)ConnectionStatus.InvalidApi;

            last = *(Request*)data;
            lastTarget = target;
            if (last.Session == 0)
                return (int)ConnectionStatus.InvalidApi;
            if (last.Session != session)
                return (int)ConnectionStatus.StaleSession;

            var key = (target, last.Kind, last.Index);
            if (operation == 34)
                values[key] = last.Kind == 3 ? 987 : last.Value;
            if (operation == 35)
                values[key] = values.GetValueOrDefault(key) + last.Value;

            return values.GetValueOrDefault(key);
        }

        if (operation == 36)
        {
            lastTarget = target;
            tokenDelta = *(int*)data;
            return 0;
        }

        if (operation is 37 or 38)
        {
            if (operation == (int)Operation.ReadCityAffiliation)
            {
                ++affiliationReads;
                lastTarget = target;
                if (argument != (long)session)
                    return (int)ConnectionStatus.StaleSession;
            }

            if (failAffiliation)
                return (int)ConnectionStatus.InvalidBinding;

            new Span<byte>(data, (int)bytes).Clear();
            *(ushort*)data = (ushort)target;
            if (emptyAffiliation)
                return 0;

            *(ushort*)((byte*)data + 2) = 100;
            *(ushort*)((byte*)data + 4) = 565;
            ((byte*)data)[6] = 7;
            ((byte*)data)[8] = 5;
            ((byte*)data)[9] = 12;
            ((byte*)data)[10] = 1;
            ((byte*)data)[11] = 1 | 2 | 4 | 8 | 16 | 32;
            *(ulong*)((byte*)data + 16) = 3;

            return 0;
        }

        if (operation == 16)
        {
            new Span<byte>(data, (int)bytes).Clear();
            *(ulong*)data = session;
            *(ulong*)((byte*)data + 8) = 1UL << 2;
            ((byte*)data)[72 + (66 >> 3)] = 1 << (66 & 7);
            ((byte*)data)[106] = ((byte*)data)[107] = 1;

            return 0;
        }

        if (operation == 17)
        {
            submittedMask = *(ulong*)((byte*)data + 8);
            submittedRaw = *(ushort*)((byte*)data + 72);
            return 0;
        }

        return (int)ConnectionStatus.InvalidApi;
    }

    [MethodImpl(MethodImplOptions.NoInlining)]
    private static bool CheckWine(HashSet<ushort> kinds) => OfficerItems.HasAnyKind(565, kinds);

    public static int Run(bool measurePrevious = false)
    {
        int checks = 0;
        void Check(bool result, string message)
        {
            if (!result)
                throw new Exception(message);
            ++checks;
        }

        NativeApi api = new()
        {
            Version = NativeContract.Version,
            Size = (uint)sizeof(NativeApi),
            Connection = new() { Capabilities = NativeCapability.GameData | NativeCapability.Ui },
            Invoke = &Invoke
        };

        nint previous = Native.Enter(&api);
        try
        {
            var catalog = JewelCatalog.Load(Path.Combine("resources", "jewel_definitions.json"));
            using var world = new GameWorld(catalog);
            void UnexpectedIncome(in CityIncomeContext request, ref long delta) =>
                throw new InvalidOperationException("세션 없이 도시 수입 보정 호출");
            void UnexpectedRequest(CityIncomeRequest request) =>
                throw new InvalidOperationException("세션 없이 도시 수입 요청 전달");
            world.CityIncomeAdjusting += UnexpectedIncome;
            world.CityIncomeRequested += UnexpectedRequest;

            const int salary = (6 << 8) | (int)IncomeKind.Salary;
            incomeCalls = 0;
            Check(world.DispatchActivity(ScriptEvent.CityIncomeRequested, salary, 80)
                && world.DispatchActivity(ScriptEvent.CityIncomeRequested, salary | 0x10000, 80)
                && incomeCalls == 0, "세션이 없으면 예상 봉록과 정산 봉록 모두 보정 생략");
            world.CityIncomeAdjusting -= UnexpectedIncome;
            world.CityIncomeRequested -= UnexpectedRequest;
            world.BeginSession(session, 565);

            long initial = GC.GetAllocatedBytesForCurrentThread();
            for (ushort id = 1; id <= 5200; ++id)
                _ = world.GetOfficer(id).GetComponent<OfficerAffiliationComponent>();
            long created = GC.GetAllocatedBytesForCurrentThread() - initial;
            Console.WriteLine($"장수 5200명 생성 및 소속 조회 할당 {created}바이트");

            var sample = world.GetOfficer(1);
            var actions = sample.GetComponent<OfficerActionsComponent>();
            var firstData = sample.GetComponent<OfficerDataComponent>();
            Check(firstData is OfficerStatsComponent && firstData == sample.GetComponent<OfficerStatsComponent>(),
                "기본 자료 구성 요소의 순서와 동일성 유지");
            Check(sample.GetComponents<Component>().Select(c => c.GetType()).SequenceEqual(new[]
                {
                    typeof(OfficerComponent), typeof(OfficerStatsComponent), typeof(OfficerFameComponent),
                    typeof(OfficerTrainingComponent), typeof(OfficerTraitsComponent),
                    typeof(OfficerAffiliationComponent), typeof(OfficerActionsComponent)
                }) && actions == sample.GetComponent<OfficerActionsComponent>(), "전체 조회 순서와 동작 객체 유지");

            var removed = world.GetOfficer(2);
            var fame = removed.GetComponent<OfficerFameComponent>()!;
            Check(removed.RemoveComponent(fame) && removed.GetComponent<OfficerFameComponent>() is null &&
                removed.GetComponent<OfficerTrainingComponent>()?.GameObject == removed, "삭제한 자리 복원 방지");
            var other = world.GetOfficer(3);
            var added = other.AddComponent<OfficerTrainingComponent>();
            Check(other.GetComponents<OfficerTrainingComponent>() is [var original, var extra]
                && original != added && extra == added, "추가한 구성 요소보다 기본 요소 우선");
            world.EndSession();
            Check(sample.GetComponent<OfficerComponent>() is null && !world.Officers.Any(),
                "회차 종료 후 장수 참조 해제");
            world.BeginSession(session, 565);

            foreach (int count in new[] { 65, 51, 65 })
            {
                world.EndSession();
                cityCount = count;
                world.BeginSession(session, 565);
                Check(world.MaxCityId == count, $"City enumeration after loading a {count}-city scenario");
                for (ushort id = 51; id <= 66; ++id)
                    Check(world.TryGetCity(id)?.GetComponent<CityComponent>()?.Id == (id <= count ? id : (ushort?)null),
                        $"City lookup {id} in a {count}-city scenario");
            }

            using (var obj = new GameObject("Lookup"))
            {
                var firstCity = obj.AddComponent<CityComponent>();
                var secondCity = obj.AddComponent<CityComponent>();
                Check(obj.GetComponent<Component>() == firstCity && obj.GetComponent<OfficerComponent>() == null,
                    "Component lookup returns the first assignable component or null");
                obj.RemoveComponent(firstCity);
                Check(obj.GetComponent<CityComponent>() == secondCity, "Lookup follows component removal");
            }

            var lastCity = world.GetCity(65);
            var binding = lastCity.GetComponent<CityComponent>()!;
            cityCount = 51;
            Check(world.TryGetCity(65) == null && !binding.IsBound, "Failed resolution invalidates the previous city");
            cityCount = 65;
            Check(world.TryGetCity(65) == lastCity && binding.IsBound,
                "City resolution restores the existing component");

            long cityBytes = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
                world.TryGetCity(65);
            cityBytes = GC.GetAllocatedBytesForCurrentThread() - cityBytes;
            Console.WriteLine($"도시 반복 조회 1만 회 할당 {cityBytes}바이트");
            Check(cityBytes == 0, "Repeated city lookup does not allocate");

            incomeCalls = 0;
            const int forecast = (37 << 8) | (int)IncomeKind.Grain;
            CityIncomeRequest? first = null;
            int legacyForecasts = 0;

            void Adjust(CityIncomeRequest request)
            {
                first ??= request;
                request.Delta -= 12;
            }

            void Offset(CityIncomeRequest request)
            {
                if (request.Delta != -12 || request.SessionId != session || request.CityId != 37
                    || request.Kind != IncomeKind.Grain || request.Amount != 80)
                    throw new InvalidOperationException("기존 수입 요청 값 또는 보정 순서 오류");
                if (!request.Settling)
                    ++legacyForecasts;
                request.Delta += request.Settling ? 2 : 12;
            }

            world.CityIncomeRequested += Adjust;
            world.CityIncomeRequested += Offset;
            Check(world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80)
                && first is { Settling: false } && incomeCalls == 0,
                "Zero net income adjustment skips the native call");
            Check(world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast | 0x10000, 80)
                && first?.Delta == 0 && incomeCalls == 1 && incomeDelta == -10,
                "Settlement sends one signed adjustment");
            world.CityIncomeRequested -= Offset;
            world.CityIncomeRequested -= Adjust;
            Check(world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80),
                "Unobserved income is handled");

            long incomeBytes = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
                world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80);
            incomeBytes = GC.GetAllocatedBytesForCurrentThread() - incomeBytes;
            Console.WriteLine($"도시 수입 미구독 1만 회 할당 {incomeBytes}바이트");
            Check(incomeBytes == 0 && incomeCalls == 1, "Unsubscribed income skips allocation and adjustment");

            world.CityIncomeRequested += Adjust;
            world.CityIncomeRequested += Offset;
            long legacyStart = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
                world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80);

            long legacyBytes = GC.GetAllocatedBytesForCurrentThread() - legacyStart;
            world.CityIncomeRequested -= Offset;
            world.CityIncomeRequested -= Adjust;

            int valueForecasts = 0;
            void Reduce(in CityIncomeContext request, ref long total)
            {
                if (total != 0 || request.SessionId != session || request.CityId != 37 ||
                    request.Kind != IncomeKind.Grain || request.Amount != 80)
                    throw new InvalidOperationException("수입 요청별 초기값 오류");
                total -= 12;
            }

            void Refund(in CityIncomeContext request, ref long total)
            {
                if (total != -12)
                    throw new InvalidOperationException("수입 보정 순서 오류");
                if (!request.Settling)
                    ++valueForecasts;
                total += request.Settling ? 2 : 12;
            }

            world.CityIncomeAdjusting += Reduce;
            world.CityIncomeAdjusting += Refund;
            Check(!world.CanSkipIncome, "값 방식만 구독해도 수입 사건을 전달");
            world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80);

            long valueStart = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
                world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast, 80);
            long valueBytes = GC.GetAllocatedBytesForCurrentThread() - valueStart;
            Console.WriteLine($"도시 수입 구독 1만 회 기존 {legacyBytes}바이트, 값 방식 {valueBytes}바이트");
            Check(valueForecasts == 10001 && legacyForecasts == valueForecasts && valueBytes == 0 && incomeCalls == 1,
                "예상 수입 상쇄와 무할당 확인");
            world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast | 0x10000, 80);
            Check(incomeCalls == 2 && incomeDelta == -10, "정산 보정액 일치");
            world.CityIncomeRequested += Adjust;
            world.DispatchActivity(ScriptEvent.CityIncomeRequested, forecast | 0x10000, 80);
            Check(incomeCalls == 3 && incomeDelta == -22 && first?.Delta == 0,
                "혼합 구독은 이전 요청을 보존하고 합계를 한 번만 전달");
            world.CityIncomeRequested -= Adjust;
            world.CityIncomeAdjusting -= Refund;
            world.CityIncomeAdjusting -= Reduce;

            battleReads = 0;
            int attacks = 0, received = 0;
            void Attack(BattleStatRequest request) => ++attacks;
            void Receive(BattleStatRequest request) => ++received;
            world.BattleStatRequested += Attack;
            Check(world.DispatchActivity(ScriptEvent.TacticReceiveRequested, (int)BattleStatKind.TacticReceive, 5)
                && battleReads == 0, "전투 능력치만 구독한 모드는 전법 수신 부대 조회 생략");
            world.TacticReceiveRequested += Receive;
            world.DispatchActivity(ScriptEvent.BattleStatRequested, (int)BattleStatKind.Attack, 5);
            world.DispatchActivity(ScriptEvent.TacticReceiveRequested, (int)BattleStatKind.TacticReceive, 5);
            Check(attacks == 1 && received == 1 && battleReads == 2, "전투와 전법 구독을 분리해 한 번씩 전달");
            world.TacticReceiveRequested -= Receive;
            world.BattleStatRequested -= Attack;

            long requestBytes = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
            {
                world.DispatchActivity(ScriptEvent.BattleStatRequested, (int)BattleStatKind.Attack, 5);
                world.DispatchActivity(ScriptEvent.SchemeRequested, 0, 5);
                world.DispatchActivity(ScriptEvent.InspectionCostRequested, 0, 5);
                world.DispatchActivity(ScriptEvent.BackgroundRequested, 0, 5);
            }

            requestBytes = GC.GetAllocatedBytesForCurrentThread() - requestBytes;
            Check(requestBytes == 0 && battleReads == 2, "구독 해제 후 계산 요청은 할당과 부대 조회 생략");

            var officer = world.GetOfficer(565);
            var identity = officer.GetComponent<OfficerComponent>()!;
            var originalIds = identity.PersonalityIds;
            personality = 37;
            Check(world.GetOfficer(565) == officer && identity.PersonalityIds[0] == 37 && originalIds[0] == 0,
                "개성 변경과 앞선 조회 결과 보존");
            personality = 0;
            world.GetOfficer(565);
            Check(identity.PersonalityIds[0] == 0, "개성 해제");
            emptyAffiliation = true;
            Check(officer.GetComponent<OfficerAffiliationComponent>()!.Read().ForceId is null, "소속 해제");
            emptyAffiliation = false;

            int ReadOfficer()
            {
                var current = world.GetOfficer(565);
                return current.GetComponent<OfficerStatsComponent>()!.Get(OfficerStat.Intelligence)
                    + (int)current.GetComponent<OfficerTrainingComponent>()!.GetSkill(1)
                    + current.GetComponent<OfficerAffiliationComponent>()!.Read().ForceId.GetValueOrDefault()
                    + current.GetComponent<OfficerComponent>()!.PersonalityIds[0];
            }

            int expected = ReadOfficer();
            int sum = 0;
            long officerStart = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; i++) sum += ReadOfficer();

            long officerBytes = GC.GetAllocatedBytesForCurrentThread() - officerStart;
            Console.WriteLine($"장수 능력치·특기·소속·개성 1만 회 할당 {officerBytes}바이트");
            Check(sum == expected * 10000 && expected >= 12, "소속 복귀와 장수 반복 조회");
            var wineKinds = new HashSet<ushort> { 23 };
            hasWine = true;
            Check(OfficerItems.List(565).SequenceEqual(new OwnedItem[] { new(7, 10, "서적"), new(8, 23, "술") }),
                "명품 번호·종류·이름 보존");

            bool HasWine() => measurePrevious
                ? OfficerItems.List(565).Any(item => wineKinds.Contains(item.Kind))
                : CheckWine(wineKinds);
            Check(HasWine(), "두 번째 명품으로 술 보유");
            long itemStart = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; i++)
                if (!HasWine()) throw new InvalidOperationException();

            long itemBytes = GC.GetAllocatedBytesForCurrentThread() - itemStart;
            Console.WriteLine($"장수 명품 보유 판정 1만 회 할당 {itemBytes}바이트");
            hasWine = false;
            Check(!HasWine(), "명품 처분 즉시 반영");
            if (measurePrevious) return checks;

            Check(officerBytes == 0 && itemBytes == 0, "장수 반복 조회 추가 할당 없음");
            var stats = officer.GetComponent<OfficerStatsComponent>()!;
            Check(stats.Set(OfficerStat.Intelligence, 95) == 95 && lastTarget == 565 && last.Index == 3,
                "Officer stat uses its native ID and the owning officer");
            Check(officer.GetComponent<OfficerFameComponent>()!.Set(OfficerFame.Civil, 1000) == 987,
                "Fame setter returns the native applied value instead of echoing the request");

            var training = officer.GetComponent<OfficerTrainingComponent>()!;
            Check(training.SetTactic(35, TrainingLevel.Three) == TrainingLevel.Three && last.Kind == 4,
                "Tactics use the tactic service");
            Check(training.SetSkill(24, TrainingLevel.Two) == TrainingLevel.Two && last.Kind == 5,
                "Skills use the distinct skill service");
            var traits = officer.GetComponent<OfficerTraitsComponent>()!;
            Check(traits.SetSlot(2, 254) == 254 && officer.GetComponent<OfficerComponent>()!.PersonalityIds[2] == 254,
                "Native trait assignment updates the officer snapshot");

            var city = world.GetCity(1).GetComponent<CityAdministrationComponent>()!;
            city.Set(CityValue.Gold, 100);
            Check(city.Add(CityValue.Gold, -30) == 70 && lastTarget == 1 && last.Kind == 7,
                "City resource deltas preserve their sign and entity kind");

            var affiliation = officer.GetComponent<OfficerAffiliationComponent>()!.Read();
            Check(affiliation.RoleId == 5 && affiliation.RankId == 7 && affiliation.ForceId == 12
                && affiliation.LordId == 100 && affiliation.CityId == 1,
                "Officer affiliation preserves native data IDs without address-byte decoding");
            var cityAffiliation = world.GetCity(1).GetComponent<CityAffiliationComponent>()!;
            var ownership = cityAffiliation.Read();
            var income = new CityIncomeRequest(session, IncomeKind.Gold, 1, 500);
            cityResolutions = affiliationReads = 0;
            Check(income.ReadAffiliation() == ownership && lastTarget == 1 &&
                affiliationReads == 1 && cityResolutions == 0,
                "Income reads ownership directly in the request session");
            Check(ownership.GovernorId == 565 && ownership.LordId == 100 && ownership.DistrictNumber == 3,
                "City ownership decodes distinct governor, ruler and district links");
            emptyAffiliation = true;
            ownership = cityAffiliation.Read();
            Check(income.ReadAffiliation() == ownership && ownership.ForceId == null,
                "Income reads ownership changes without retaining the previous force");
            Check(ownership.ForceId == null && ownership.GovernorId == null && ownership.LordId == null,
                "An unoccupied city exposes absent links as nullable IDs");
            emptyAffiliation = false;
            failAffiliation = true;

            bool affiliationError = false;
            try { cityAffiliation.Read(); }
            catch (EngineCallException) { affiliationError = true; }
            failAffiliation = false;
            Check(affiliationError, "An unreadable ownership link is not reported as an unoccupied city");

            var definition = catalog.Get(2);
            var player = world.GetPlayer();
            Check(player == world.GetPlayer() && player.Character == officer,
                "Player identity and character use the session registry");
            var resources = player.Resources;
            Check(resources.AddMoney(1000) == 1000 && lastTarget == 565,
                "Player money uses the current officer's existing balance");

            var jewels = player.Jewels;
            Check(definition.RawId == 66 && jewels.IsOpened(2), "Jewel catalog separates UI IDs from unlock bits");
            jewels.Disable(2);
            Check(submittedRaw == 66 && (submittedMask & (1UL << 2)) == 0,
                "Closing a jewel submits its raw ID and clears its forced flag");
            jewels.ForceApply(2);
            Check(submittedRaw == 66 && (submittedMask & (1UL << 2)) != 0,
                "ForceApply opens and forces the jewel in one native request");

            int changes = 0;
            world.ProtagonistChanged += _ => changes++;
            world.ObserveProtagonist(565);
            long allocated = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; i++)
                world.ObserveProtagonist(565);
            allocated = GC.GetAllocatedBytesForCurrentThread() - allocated;
            Console.WriteLine($"동일 주인공 확인 1만 회 할당 {allocated}바이트");
            Check(allocated == 0 && changes == 0 && player.Jewels == jewels,
                "동일 주인공 확인은 할당이나 변경 알림 없이 기존 구성 요소를 유지");

            world.ObserveProtagonist(100);
            world.ObserveProtagonist(100);
            Check(changes == 1, "주인공이 바뀔 때만 변경을 알림");
            Check(player.Character == world.FindOfficer(100), "The existing Player follows protagonist changes");
            resources.AddMoney(100);
            Check(lastTarget == 100, "A cached resource service follows the new protagonist");
            resources.AddFriendshipTokens(3);
            Check(lastTarget == 100 && tokenDelta == 3, "Friendship tokens use the current protagonist context");

            bool previousJewelsRejected = false;
            try { jewels.Read(); }
            catch (InvalidOperationException) { previousJewelsRejected = true; }
            world.ObserveProtagonist(565);
            Check(changes == 2 && world.Protagonist == officer, "이전 주인공으로 복귀할 때도 한 번만 알림");
            Check(previousJewelsRejected && player.Jewels != jewels,
                "Changing away and back cannot reactivate an old jewel component");

            var me = world.PlayerOfficer;
            me.Gold = 50;
            me.Gold += 25;
            Check(me.Gold == 75 && lastTarget == 565 && last.Kind == 1,
                "Officer handle reads and writes gold by property");
            me.Intelligence = 90;
            Check(me.Intelligence == 90 && last.Index == 3, "Officer handle stat uses the native stat ID");
            me.Strength = 250;
            me.Strength += 10;
            Check(me.Strength == 255, "A stat pushed past 255 clamps instead of wrapping");
            me.Gold -= 100;
            Check(me.Gold == 0, "Gold taken below zero clamps instead of wrapping");
            me.ActionPoints = 300;
            Check(me.ActionPoints == byte.MaxValue, "Action points clamp to the byte field");
            Check(me == world.Officer(565), "Handles from the same session compare equal");

            var town = world.City(1);
            town.Grain = 400;
            Check(town.Grain == 400 && lastTarget == 1 && last.Kind == 7 && last.Index == (uint)CityValue.Grain,
                "City handle writes its own field");
            town.Grain -= 1000;
            Check(town.Grain == 0, "City value taken below zero clamps instead of wrapping");
            Check(typeof(City).GetProperty(nameof(City.TechnologyLimit))!.CanWrite == false,
                "A read-only city field has no setter");

            ++session;
            world.BeginSession(session, 565);
            Check(world.Protagonist != officer && world.Protagonist == world.FindOfficer(565) &&
                world.Protagonist != null, "새 회차의 같은 장수 번호는 새 객체를 사용");
            bool staleHandleRejected = false;
            try { _ = me.Gold; }
            catch (EngineCallException) { staleHandleRejected = true; }
            Check(staleHandleRejected, "A handle from an earlier session is rejected");

            bool oldOfficerRejected = false, oldJewelsRejected = false, oldPlayerRejected = false,
                oldResourcesRejected = false;
            try { stats.Get(OfficerStat.Intelligence); }
            catch (EngineCallException) { oldOfficerRejected = true; }
            try { jewels.Read(); }
            catch (InvalidOperationException) { oldJewelsRejected = true; }
            try { _ = player.Character; }
            catch (InvalidOperationException) { oldPlayerRejected = true; }
            try { resources.AddMoney(1); }
            catch (InvalidOperationException) { oldResourcesRejected = true; }
            Check(oldOfficerRejected && oldJewelsRejected && oldPlayerRejected && oldResourcesRejected,
                "Old session components cannot edit the replacement session");

            publishedProtagonist = 565;
            world.RefreshSession();
            Check(world.CanSkipIncome, "동일 세션에서 미구독 수입 요청 생략");
            world.CityIncomeRequested += Adjust;
            Check(!world.CanSkipIncome, "수입 처리기 등록 즉시 전달 재개");
            world.CityIncomeRequested -= Adjust;

            int previousChanges = changes;
            contextReads = 0;
            long sessionBytes = GC.GetAllocatedBytesForCurrentThread();
            for (int i = 0; i < 10000; ++i)
                world.RefreshSession();
            sessionBytes = GC.GetAllocatedBytesForCurrentThread() - sessionBytes;
            Console.WriteLine($"동일 세션 확인 1만 회 할당 {sessionBytes}바이트");
            Check(sessionBytes == 0 && changes == previousChanges && contextReads == 10000,
                "매번 최신 세션을 확인하면서 같은 주인공을 유지");

            if (Environment.GetEnvironmentVariable("S8_MEASURE_SESSION") == "1")
            {
                for (int round = 0; round < 6; ++round)
                {
                    long start = System.Diagnostics.Stopwatch.GetTimestamp();
                    for (int i = 0; i < 1000000; ++i)
                        world.RefreshSession();
                    var elapsed = System.Diagnostics.Stopwatch.GetElapsedTime(start);
                    Console.WriteLine($"세션 확인 100만 회 {elapsed.TotalMilliseconds:F3}밀리초");
                }
            }

            publishedProtagonist = 100;
            Check(!world.CanSkipIncome, "후계자 변경 시 사건 전달 유지");
            world.RefreshSession();
            Check(changes == previousChanges + 1 && world.Protagonist == world.FindOfficer(100),
                "같은 세션의 후계자 변경을 즉시 반영");

            var heir = world.Protagonist;
            ++saveGeneration;
            Check(!world.CanSkipIncome, "저장 교체 시 사건 전달 유지");
            world.RefreshSession();
            Check(world.SaveGeneration == saveGeneration && world.Protagonist != heir &&
                world.Protagonist != null, "같은 세션과 주인공이라도 저장 교체 시 다시 연결");
            world.EndSession();
            world.RefreshSession();
            Check(world.Protagonist != null && world.Protagonist == world.FindOfficer(100),
                "세션 종료 후 같은 주인공을 다시 연결");
            publishedProtagonist = ushort.MaxValue;
            saveGeneration = 0;
        }
        finally
        {
            Native.Leave(previous);
        }

        return checks;
    }
}
