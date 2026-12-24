# 통합치트 1.17 기본판과 모드매니저 기능 대응표

**독립 사용을 판단할 때는 자체·부분 판정을 먼저 본다.** 명령 팔레트의 설정 100개와 편집창 19개는 통합치트가 설치된 상태에서 쓰는 연결 경로다. 자체 기능이 따로 있는 행도 있다.

[필터용 전체 표](hid117-features.csv) · [동봉 설정 409개 대조](hid117-settings.csv) · [기재 202개 자료 대조](hid117-traits.csv)

## 사용 방식에 영향을 주는 차이

- **전략 인공지능**은 1~19번 모두 대응 경로가 있다. 1번과 5번은 우리 쪽에서 함께 동작한다. 8·9번 공동 집중은 별도 선택이다. 중복 방지는 설정값을 기준으로 하며 실제 작동 성공을 판정하지 않는다. [현재 중복 방지](../../src/scripting/managed/S8.AiMod/HidAi.cs)와 [판단식 비교 기록](battle-ai/33_hid117.md)을 함께 참고한다. 19번은 현재 주둔 방랑군 토벌을 켰을 때 중복 방지 대상이다.
- **기재·보주**는 자체 편집을 지원한다. 통합치트와 함께 쓰면 기재 편집기가 공유 파일을 쓰고 통합치트에서 다시 불러온다. 202개 자료를 읽는 것과 각 효과의 독립 실행은 별도 판단이다.
- **병종**은 1~16번 공격·방어·편제금을 자체 조정한다. 17~20번의 생성은 통합치트가 맡는다. 21~29번은 풍운 병종이다. 1~20번의 이름·설명은 읽기 전용이다.
- **매월 평정·방문 도시·내정 음악**은 풍운의 호환 처리만으로 해당 선택 기능을 대체할 수 없다.

## 판정과 범위

| 판정 | 행 수 | 의미 |
|---|---:|---|
| 자체 | 18 | 통합치트 없이 핵심 동작을 수행하는 자체 코드 확인 |
| 부분 | 32 | 독립 구현 범위나 선택 단위가 달라 일부만 대응 |
| 유사 | 21 | 관련 기능은 있지만 같은 조작이나 결과를 제공하지 않음 |
| 연동 | 13 | 공유 파일·설정 참조 또는 호환 처리만 확인 |
| 미확인 | 340 | 동일 기능의 자체 구현 근거 미확인. 미구현으로 확정할 수 없음 |

총 424행은 편집창과 하위 기능, 수치 설정을 포함한다. 기능 완성률로 환산하지 않는다. 내부 기록 2개는 별도다. 팔레트의 줄표는 개별 등록을 확인하지 못한 경우이며 상위 창을 통해 접근할 수도 있다.

기준은 작업 트리의 현재 소스다. 기준 커밋 `0e08da5` 이후 미커밋 변경을 포함하며 배포판과 다를 수 있다. `S8R_PK_CT_1.17`의 `hid.dll`, `사용법.txt`, `S8RPK_cheat_config.json`, `S8RPK_traits_default.json`을 사용했다. 확장판은 제외했다.

기본판 `hid.dll`의 `SHA256` 값은 `25738708cd9d6c7aa145722666b431987925f5890db458dff73dee258941d5b2`이다. 기본 설정의 409개 최상위 키는 각각 한 행에 연결했다. 도시 상한 36칸과 지형 보너스 176칸은 본표에서 각각 한 줄로 묶었다. 키와 한글 기능의 연결은 이름·배치·내장 문구를 대조한 해석이며 실제 저장 전후 비교는 하지 않았다.

설정에 없는 기능은 내장 한글 문구, 동봉 사용법, [팔레트 등록표](../../src/scripting/palette_cheat.inl)에서 보완했다. 진단 도구는 일반 메뉴에서 노출되는지 미확인이다. 게임 실행·화면 전수 조작·기재 효과별 동작 비교를 하지 않았으므로 조건부 메뉴나 저장되지 않는 단추까지 전부 수록했는지는 확정할 수 없다. 미확인 판정은 `src`의 모드·편집기·실행 코드와 `samples`의 등록 모드를 기준으로 한다.

## 분야별 찾기

- [병종·전장](#group-1) · 57행
- [도시·내정](#group-2) · 54행
- [교류·인물](#group-3) · 47행
- [시나리오·평정](#group-4) · 62행
- [전략 인공지능](#group-5) · 23행
- [기재·보주](#group-6) · 41행
- [편집 세부 기능](#group-7) · 73행
- [창·정보·음악](#group-8) · 40행
- [진단 도구](#group-9) · 8행
- [내부 기록](#group-10) · 2행
- [편집창](#group-11) · 19행

<a id="group-1"></a>

## 병종·전장

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 1 | 병종 상성 | 미확인 | — | — | `unitMatchupEnabled` |
| 2 | 호표기 상성 계열 | 미확인 | — | — | `unitMatchupTiger` |
| 3 | 상성을 모든 전법에 적용 | 미확인 | — | — | `unitMatchupAllTactics` |
| 4 | 공격·수비 조합별 상성 배율 | 미확인 | — | — | `unitMatchupRates` |
| 5 | 성 주변 한 칸 여울 | 미확인 | — | — | `bSiegeWarfare` |
| 6 | 성 주변 두 칸 여울 | 미확인 | — | — | `bSiegeWarfare2` |
| 7 | 공성전 부대 회복 비율 | 미확인 | — | — | `iSiegeHealRate` |
| 8 | 여울 표시 | 미확인 | — | — | `bFordOverlayDisplay` |
| 9 | 수비 인공지능 여울 우선 | 유사 | 설정 | 거점 요격 판단은 있으나 여울 우선 조건은 확인되지 않음 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`battle_ai_services`](../../src/scripting/battle_ai_services.inl) | `bFordDefenseAi` |
| 10 | 수비 인공지능 수상 요격 | 유사 | 설정 | 거점 주변 병력과 사기로 판단하며 수상 전용 규칙은 미확인 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`battle_ai_services`](../../src/scripting/battle_ai_services.inl) | `bNavalInterceptAi` |
| 11 | 고수치 통솔 선공 밀림 수정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bInitiativeFullLeadership` |
| 12 | 포탑 공격 강화 | 미확인 | 설정 | 통합치트 설정을 연결 | `bFacilityAutoAttackCap` |
| 13 | 시설 자동공격 계산 병력 상한 방식 | 미확인 | — | — | `nFacilityAutoAttackCapMode` |
| 14 | 군략 지형 확장 | 미확인 | — | — | `bTacticsTerrainBasic` |
| 15 | 군략 날씨 확장 | 미확인 | — | — | `bTacticsWeatherOnly` |
| 16 | 군략 지형과 날씨 복합 확장 | 미확인 | — | — | `bTacticsTerrainWeather` |
| 17 | 전투 일자 15일 고정 | 미확인 | — | — | `bDateAlways15` |
| 18 | 전투 일자 유동 조절 | 미확인 | — | — | `bDateDynamic` |
| 19 | 시작 경과일 건너뛰기 | 미확인 | — | — | `bSkipDaysEnabled` |
| 20 | 건너뛸 일수 | 미확인 | — | — | `nSkipDays` |
| 21 | 병종·지형 공방 보정 | 미확인 | — | — | `bTerrainLeadershipCorrection` |
| 22 | 병종별 지형 보너스 176칸 | 미확인 | — | — | `TB_1_1 … TB_20_17` |
| 23 | 모든 무장 성향 적극 | 미확인 | — | — | `bAllAggressive` |
| 24 | 전투 부대 정보 갈무리 | 미확인 | — | — | `bBattleUnit` |
| 25 | 치료 1단계 자기 치료 | 미확인 | — | — | `bHealLv1_Self` |
| 26 | 치료 2단계 자기 치료 | 미확인 | — | — | `bHealLv2_Self` |
| 27 | 치료 3단계 자기 치료 | 미확인 | — | — | `bHealLv3_Self` |
| 28 | 신규 책략 허용 | 유사 | — | 풍운 자체 비책 체계이며 통합치트의 신규 책략과 호환 여부 미확인 [`TitleSchemeCards`](../../src/scripting/managed/S8.Titles/TitleSchemeCards.cs) | `bStratagem10Enabled` |
| 29 | 사용 책략 선택 | 유사 | — | 풍운의 비책 선택 대상이 다름 [`TitleSchemeCards`](../../src/scripting/managed/S8.Titles/TitleSchemeCards.cs) | `iStratagemAllowedMask` |
| 30 | 총대장 성격에 따른 책략 제안 | 미확인 | — | — | `bStratagemCommanderPersonality` |
| 31 | 관할 도시 원군 직접 편성 | 미확인 | 설정 | 통합치트 설정을 연결 | `bJurisdictionReinforcementFormation` |
| 32 | 결전 원군 자유 배치 | 미확인 | 설정 | 통합치트 설정을 연결 | `bDecisiveReinforcementDeployment` |
| 33 | 아군 전체 턴 종료 | 미확인 | 설정 | 통합치트 설정을 연결 | `bBattleWaitAll` |
| 34 | 주인공 출전 우대 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPlayerSortieByAbility` |
| 35 | 부장 공명 허용 | 미확인 | — | — | `bDeputySympathy` |
| 36 | 부장 공명 항상 발동 | 미확인 | — | — | `bDeputySympathyAlways` |
| 37 | 단기접전 대기일수 변경 | 미확인 | 설정 | 통합치트 설정을 연결 | `bShortBattleCooldownEnabled` |
| 38 | 단기접전 대기 일수 | 미확인 | — | — | `iShortBattleCooldownDays` |
| 39 | 공방 계산 오리지널화 | 미확인 | 설정 | 통합치트 설정을 연결 | `bTroopCountCombatScaling` |
| 40 | 인공지능 포로 처형 조건 변경 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPrisonerExecutionConditions` |
| 41 | 부장도 함께 포로 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPrisonerDeputyCapture` |
| 42 | 고립 도시 무조건 포로 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPrisonerIsolatedCityCapture` |
| 43 | 도독 포로 직접 처분 | 미확인 | 설정 | 통합치트 설정을 연결 | `bGovernorPrisonerDisposal` |
| 44 | 도독 포로 처분 특권 소비 | 미확인 | — | — | `bGovernorPrisonerConsumePrivilege` |
| 45 | 원군 도착 즉시 행동 | 자체 | 설정 | 양측 도착 부대의 행동 순서를 조정 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`battle_ai_services`](../../src/scripting/battle_ai_services.inl) | `bReinforcementArrivalAction` |
| 46 | 수비측 원군 위치 변경 | 부분 | 설정 | 컴퓨터 수비 원군을 지휘관 주변 1~5칸에 배치 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`battle_ai_services`](../../src/scripting/battle_ai_services.inl) | `bReinforcementDefenderPlacement` |
| 47 | 공격측 책략치 고정 | 미확인 | — | — | `bMaxAttackStratagemGauge` |
| 48 | 수비측 책략치 고정 | 미확인 | — | — | `bMaxDefenseStratagemGauge` |
| 49 | 공격측 책략치 고정 방식 | 미확인 | — | — | `iAttackStratagemGaugeMode` |
| 50 | 수비측 책략치 고정 방식 | 미확인 | — | — | `iDefenseStratagemGaugeMode` |
| 51 | 컴퓨터 전투 관전 | 미확인 | — | — | `bCpuBattleSpectator` |
| 52 | 관전 중 단기접전 처리 | 미확인 | — | — | `iCpuBattleSpectatorDuelMode` |
| 53 | 복병 공황 확률 오류 수정 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 54 | 공격측 무력 비교 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 55 | 방어측 최소 무력 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 56 | 단기접전 패배시 명마 보유자도 포박됨 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 57 | 직접 조작 부대의 신청·응전 선택 | 미확인 | 설정 | 통합치트 설정을 연결 | — |

<a id="group-2"></a>

## 도시·내정

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 58 | 대도시 상한 | 미확인 | — | — | `bBigCity` |
| 59 | 농경도시 상한 | 미확인 | — | — | `bNonggyeongCity` |
| 60 | 상업도시 상한 | 미확인 | — | — | `bSangeopCity` |
| 61 | 방목도시 상한 | 미확인 | — | — | `bBangmokCity` |
| 62 | 도시 상한 직접 편집 | 미확인 | — | — | `city_limits_direct_edit` |
| 63 | 도시 유형별 상한값 36칸 | 미확인 | — | — | `city_limit_0_0_0 … city_limit_3_2_2` |
| 64 | 도시명 변경 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCityNameOverride` |
| 65 | 건업·말릉 이름 선택 | 미확인 | — | — | `cityNameOverrideId` |
| 66 | 행동력 무제한 | 미확인 | 설정 | 통합치트 설정을 연결 | `bInfiniteAP` |
| 67 | 명품 자동 배분 (평정 끝날 때) | 미확인 | 설정 | 통합치트 설정을 연결 | `bAutoFillSpecialties` |
| 68 | 청부 무제한 (주점) | 유사 | 설정 | 풍운 의뢰 네 건을 추가하며 청부 횟수 제한은 별개 [`TitleRequests`](../../src/scripting/managed/S8.Titles/TitleRequests.cs) | `bInfiniteTavernRequests` |
| 69 | 견문 시 민심 최대 | 미확인 | 설정 | 통합치트 설정을 연결 | `bAttitudeHack` |
| 70 | 내정 배율 적용 | 유사 | 설정 | 기법별 도시 수입 가산과 임무 내정 배율은 별개 [`TitleTechniques`](../../src/scripting/managed/S8.Titles/TitleTechniques.cs) | `bDomestics` |
| 71 | 내정 주인공 배율 | 미확인 | — | — | `fDomesticsPlayer` |
| 72 | 내정 세력 배율 | 미확인 | — | — | `fDomesticsForce` |
| 73 | 자동 환전 군량 한도 | 미확인 | — | — | `g_cityMaxGrainLimit` |
| 74 | 환전 후 남길 군량 | 미확인 | — | — | `g_cityKeepGrain` |
| 75 | 군량 환전 비율 | 미확인 | — | — | `g_cityExchangeRate` |
| 76 | 군량 자동 환전 | 미확인 | — | — | `g_cityAutoExchangeEnabled` |
| 77 | 반란 수치 항상 영 | 미확인 | — | — | `g_cityRevoltAlwaysZero` |
| 78 | 군단 자동 배치 | 유사 | — | 전후방 무장 배정은 컴퓨터의 전략 판단용 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `bCorpsAutoDeployment` |
| 79 | 군단 배치 관계 조건 | 미확인 | — | — | `iCorpsDeploymentRelationshipMask` |
| 80 | 임무 미지원시 배정 제외 | 유사 | 설정 | 분기 임무 배분 규칙을 자체 처리 [`TitleWorkPlan`](../../src/scripting/managed/S8.Titles/TitleWorkPlan.cs) | `bMissionCpuHeroExclusion` |
| 81 | 게임 내 도시 편집기에 기술도시 표시 | 미확인 | — | — | `bTechCityEditorVisible` |
| 82 | 도시 이벤트 생략 | 미확인 | 설정 | 통합치트 설정을 연결 | `bMonthlyCityEventSkip` |
| 83 | 단련 연출 생략 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSkipCityTraining` |
| 84 | 연회 연출 생략 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSkipCityBanquet` |
| 85 | 낚시꾼 발언 생략 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSkipCityFisherman` |
| 86 | 도시 행사 4번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice4` |
| 87 | 도시 행사 5번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice5` |
| 88 | 도시 행사 7번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice7` |
| 89 | 도시 행사 10번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice10` |
| 90 | 도시 행사 11번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice11` |
| 91 | 도시 행사 12번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice12` |
| 92 | 도시 행사 13번 자동 선택지 | 미확인 | — | — | `iMonthlyCityEventChoice13` |
| 93 | 임무 총 임명 한도 | 연동 | — | 통합치트의 임명 한도를 참조하며 임의 수치 편집은 미확인 [`WorkResearch`](../../src/scripting/managed/S8.Scripting/WorkResearch.cs) | — |
| 94 | 명품 즉시 자동 배분 실행 | 미확인 | — | — | — |
| 95 | 모든 도시 병사 최대화 | 미확인 | — | — | — |
| 96 | 모든 도시 금 최대화 | 미확인 | — | — | — |
| 97 | 모든 도시 군량 최대화 | 미확인 | — | — | — |
| 98 | 도시 간 수송 | 유사 | — | 컴퓨터 수송 판단만 대응 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | — |
| 99 | 자동 후방지원 노선 관리 | 유사 | — | 수송 목표 자동 산정과 사용자가 지정하는 노선은 별개 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | — |
| 100 | 군단 간 전속 | 미확인 | — | — | — |
| 101 | 군단 배치 수동 추천 | 미확인 | — | — | — |
| 102 | 자동 배치 대상 군단 선택 | 미확인 | — | — | — |
| 103 | 이번 평정 배치 계획 고정 | 미확인 | — | — | — |
| 104 | 군단 배치 전체 원복 | 미확인 | — | — | — |
| 105 | 태수 교체 | 미확인 | — | — | — |
| 106 | 도독 교체 | 미확인 | — | — | — |
| 107 | 도시별 징병 명령 배율 | 미확인 | — | — | — |
| 108 | 도시별 병사 상한 배율 | 미확인 | — | — | — |
| 109 | 도시별 군량 수입 배율 | 유사 | — | 기법 효과로 변동 [`TitleTechniques`](../../src/scripting/managed/S8.Titles/TitleTechniques.cs) | — |
| 110 | 도시별 금 수입 배율 | 유사 | — | 기법 효과로 변동 [`TitleTechniques`](../../src/scripting/managed/S8.Titles/TitleTechniques.cs) | — |
| 111 | 도시별 병사 수입 배율 | 미확인 | — | — | — |

<a id="group-3"></a>

## 교류·인물

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 112 | 연회 무제한 | 미확인 | — | — | `bInfiniteBanquet` |
| 113 | 혐오/상극 무시 경애 | 미확인 | 설정 | 통합치트 설정을 연결 | `bHateCave` |
| 114 | 무장 충성도 100 | 미확인 | 설정 | 통합치트 설정을 연결 | `bLoyalty` |
| 115 | 무조건 공명 발생 | 미확인 | 설정 | 통합치트 설정을 연결 | `bResonance` |
| 116 | 선물 기증 무제한 | 미확인 | — | — | `bInfiniteGift` |
| 117 | 담화 실행 무제한 | 미확인 | — | — | `bInfiniteTalk` |
| 118 | 대련 실행 무제한 | 미확인 | — | — | `bInfiniteDuel` |
| 119 | 토론 실행 무제한 | 미확인 | — | — | `bInfiniteDebate` |
| 120 | 중개 무제한 | 미확인 | — | — | `bInfiniteMediation` |
| 121 | 즉시 경애 맺기 | 미확인 | 설정 | 통합치트 설정을 연결 | `bFastRelationship` |
| 122 | 결혼 무제한 | 유사 | — | 풍운의 중매 절차와 혼인 제한 제거는 별개 [`TitleMatchmaking`](../../src/scripting/managed/S8.Titles/TitleMatchmaking.cs) | `marriageApplied` |
| 123 | 능력치 한계돌파 | 부분 | 설정 | 관로의 축복으로 99에서 100 도달 시 개인 상한 120 [`TitleCentralDebater`](../../src/scripting/managed/S8.Titles/TitleCentralDebater.cs) | `bAutoStatUp99` |
| 124 | 악명 0 고정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bZeroInfamy` |
| 125 | 모든 미발견 무장 재야 전환 | 미확인 | — | — | `bUndiscoveredToRonin` |
| 126 | 모든 무장 사망 구분 변경 | 미확인 | — | — | `bAllOfficerDeathType` |
| 127 | 사망 유형 선택 | 미확인 | — | — | `nAllOfficerDeathType` |
| 128 | 인공지능 친밀도 상승 | 미확인 | 설정 | 통합치트 설정을 연결 | `bAutoAffinityGrowth` |
| 129 | 범용 무장 주인공 | 미확인 | 설정 | 통합치트 설정을 연결 | `bMarriageOfficerProtagonist` |
| 130 | 연의전 결혼 시 나이·수명 적용 | 미확인 | — | — | `bMarriageOfficerEventAges` |
| 131 | 결혼 무장 시작 나이 | 미확인 | — | — | `iMarriageOfficerStartAge` |
| 132 | 결혼 무장 수명 | 미확인 | — | — | `iMarriageOfficerLifespan` |
| 133 | 결혼 무장별 나이 지정 | 미확인 | — | — | `sMarriageOfficerAgeOverrides` |
| 134 | 주인공 방문 가능 도시 설정 | 연동 | — | 외출 지도와의 호환 처리만 확인 [`patches`](../../guide/pungun/patches.html) | `iPlayerVisitCityMode` |
| 135 | 주인공 상극 차단 | 미확인 | 설정 | 통합치트 설정을 연결 | `bBlockNewPlayerRivalry` |
| 136 | 행사 무장 동점자 무작위 추첨 | 미확인 | — | — | `bCeremonyTieDraw` |
| 137 | 상극 해소 시 등용 허용 | 미확인 | 설정 | 통합치트 설정을 연결 | `bClearRecruitBanOnRivalryEnd` |
| 138 | 군주 상성 등용 제한 | 미확인 | 설정 | 통합치트 설정을 연결 | `bRecruitAffinityLimit` |
| 139 | 상성 등용 제한 적용 범위 | 미확인 | — | — | `iRecruitAffinityScope` |
| 140 | 상성 등용 금지 거리 | 미확인 | — | — | `iRecruitAffinityThreshold` |
| 141 | 타세력 교류 제한 | 미확인 | 설정 | 통합치트 설정을 연결 | `bForeignVisitRestriction` |
| 142 | 일반 무장 방문 최소 우호도 | 미확인 | — | — | `iForeignVisitGeneralMinimum` |
| 143 | 호의 무장 방문 최소 우호도 | 미확인 | — | — | `iForeignVisitFavorMinimum` |
| 144 | 신뢰 무장 방문 최소 우호도 | 미확인 | — | — | `iForeignVisitTrustMinimum` |
| 145 | 경애 무장 방문 최소 우호도 | 미확인 | — | — | `iForeignVisitAdorationMinimum` |
| 146 | 인공지능 무장 자동성장 | 미확인 | 설정 | 통합치트 설정을 연결 | `bAIOfficerAutoGrowth` |
| 147 | 자동성장 속도 | 미확인 | — | — | `iAIOfficerGrowthSpeed` |
| 148 | 자동성장 해제 시 성장 없음 복구 | 미확인 | — | — | `bAIOfficerGrowthRestoreNone` |
| 149 | 무장 능력 제한 | 연동 | 설정 | 풍운이 전역 상한을 유지하며 자체 변경하지 않음 [`TitleCentralDebater`](../../src/scripting/managed/S8.Titles/TitleCentralDebater.cs) | — |
| 150 | 선택 도시로 무장 부활 | 미확인 | — | — | — |
| 151 | 선택 도시로 무장 이동 | 미확인 | — | — | — |
| 152 | 임관 예정일 변경 | 미확인 | — | — | — |
| 153 | 배우자 동행 설정 | 미확인 | — | — | — |
| 154 | 배우자 일괄 동행 | 미확인 | — | — | — |
| 155 | 배우자 일괄 해제 | 미확인 | — | — | — |
| 156 | 임신 상태와 출산 시점 조회 | 미확인 | — | — | — |
| 157 | 배우자 칸 교체 | 미확인 | — | — | — |
| 158 | 세력 색상 변경 | 미확인 | — | — | — |

<a id="group-4"></a>

## 시나리오·평정

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 159 | 교지 ↔ 건녕 도로 차단 | 미확인 | 설정 | 통합치트 설정을 연결 | `bRoadBlock` |
| 160 | 교지 ↔ 회계 도로 차단 | 미확인 | 설정 | 통합치트 설정을 연결 | `bRoadBlock2` |
| 161 | 시나리오 수정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bStartSetting` |
| 162 | 범장집결 전예 재야 선택 | 미확인 | — | — | — |
| 163 | 삼의 삼국지 환씨 이적 | 미확인 | — | — | — |
| 164 | 관우진군 관우·조홍 원수 수정 | 미확인 | — | — | — |
| 165 | 지장집결 제갈량 기술력 수정 | 미확인 | — | — | — |
| 166 | 네 군주 마지막 전쟁 연합 해산과 우호도 초기화 | 미확인 | — | — | — |
| 167 | 조조 하후돈 가문 통합 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 168 | 주인공 시작 교류치 수정 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 169 | 시나리오 연월 변경 | 미확인 | — | — | — |
| 170 | 데모플레이 중지 | 미확인 | — | — | — |
| 171 | 모든 세력 기술 초기화 | 미확인 | — | — | `bTechZero` |
| 172 | 만병 습득 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSkillCondition` |
| 173 | 유목기병 습득 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | `bYumokCondition` |
| 174 | 상병 습득 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSangbyeongCondition` |
| 175 | 군주 전용 관직 | 미확인 | 설정 | 통합치트 설정을 연결 | `bFactionLordBonus` |
| 176 | 게임 중 시나리오 설정 편집 | 미확인 | 설정 | 통합치트 설정을 연결 | `bInGameScenarioSettingEdit` |
| 177 | 중지성성, 주인공 성장 없음 설정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bScenarioNoneOptions` |
| 178 | 주인공 명령 제한 선택 | 미확인 | — | — | `iPlayerCommandRestrictionMask` |
| 179 | 단련 금지 | 미확인 | — | — | — |
| 180 | 습득 금지 | 미확인 | — | — | — |
| 181 | 수양 및 보주 금지 | 미확인 | — | — | — |
| 182 | 보주 완전 금지·예감만 허용 | 미확인 | — | — | `iPlayerJewelRestrictionMode` |
| 183 | 전기 발동 기간 | 미확인 | — | — | `iManualTengiDurationMonths` |
| 184 | 전기 즉시 발동 허용 | 미확인 | — | — | `bManualTengiTriggerAllowed` |
| 185 | 전기 강제 후보 선택 | 미확인 | — | — | `iTengiForcedCandidateMask` |
| 186 | 전기 기세 변경 | 미확인 | — | — | — |
| 187 | 선택 전기 즉시 발동 | 미확인 | — | — | — |
| 188 | 현재 전기 종료 | 미확인 | — | — | — |
| 189 | 군주 승진 제한 해제 | 미확인 | — | — | `bRemoveRulerPromotionLimits` |
| 190 | 컴퓨터 군주 승진 제한 해제 | 미확인 | — | — | `bRemoveCpuRulerPromotionLimits` |
| 191 | 특정 군주 관작 이벤트 막힘 조건 해제 | 미확인 | 설정 | 통합치트 설정을 연결 | `bRemoveCaoCaoXunYuDukeLimit` |
| 192 | 도시 이동 후 평정 지속 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCouncilContinueAfterMove` |
| 193 | 타 군단 도독 소속도시 편입 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPlayerDistrictAnnexation` |
| 194 | 배명·전속 희망 연의전 개방 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPlayerOfficeRomances` |
| 195 | 후계자 보정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCpuRulerSuccession` |
| 196 | 컴퓨터 도독 임명 조건 보정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCpuCommanderAppointment` |
| 197 | 컴퓨터 태수 조건 보정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCpuGovernorAppointment` |
| 198 | 컴퓨터 군사 임명 조건 보정 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCpuAdvisorAppointment` |
| 199 | 주인공 태수 직할 도시 보장 | 미확인 | 설정 | 통합치트 설정을 연결 | `bPlayerOfficeCityProtection` |
| 200 | 세력 도시 재야 무장 처단 | 미확인 | 설정 | 통합치트 설정을 연결 | `bCouncilExecuteFreeOfficers` |
| 201 | 단절 영토 무장 이동 제한 | 미확인 | 설정 | 통합치트 설정을 연결 | `bIsolatedTerritoryMovement` |
| 202 | 부하의 군주 이동 제안 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 203 | 방랑군 해산 시기 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 204 | 주인공 소속 방랑군도 해산 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 205 | 방랑군 동맹 기간 제한 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 206 | 매월 평정 실시 | 연동 | 설정 | 풍운의 야간 평정은 정규 평정을 열지 않으며 매월 평정과 중복을 피함 [`TitleNightCouncil`](../../src/scripting/managed/S8.Titles/TitleNightCouncil.cs) | — |
| 207 | 분기 내정 총합 평가 | 미확인 | — | — | — |
| 208 | 매월 내정 배분·평가 | 미확인 | — | — | — |
| 209 | 치안 목표 변경 | 미확인 | — | — | — |
| 210 | 매 계절 첫 달에만 충전 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 211 | 전략 점수 최대량 | 미확인 | — | — | — |
| 212 | 직위별 전략 점수 충전량 | 미확인 | — | — | — |
| 213 | 전략 점수 충전량 감소 | 미확인 | — | — | — |
| 214 | 전략 점수 기본값 복구 | 미확인 | — | — | — |
| 215 | 현재 전략 점수 변경 | 미확인 | — | — | — |
| 216 | 특권 수치 편집 | 미확인 | — | — | — |
| 217 | 공적 수치 편집 | 미확인 | — | — | — |
| 218 | 담력 수치 편집 | 미확인 | — | — | — |
| 219 | 행동력 수치 편집 | 미확인 | — | — | — |
| 220 | 우호의 증표 수치 편집 | 미확인 | — | — | — |

<a id="group-5"></a>

## 전략 인공지능

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 221 | 01 공격 대상 확대 | 부분 | — | 출진 판단과 권고 실패 대응에서 함께 처리 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_attack_candidates` |
| 222 | 02 출진 판단·전력 평가 기준 | 부분 | — | 주공 집중과 빈틈·출진 확률·성향·약한 세력 설정으로 나뉨 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_attack_thresholds` |
| 223 | 03 플레이어 특례·출진 유예 조정 | 부분 | — | 출진 판단과 초반 유예 단축 두 항목 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_player_exceptions` |
| 224 | 04 군주별 공백도시 출진 제한 해제 | 자체 | — | 평화 성향 군주 11명의 빈 도시 출진 제한 해제 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_vacant_ruler_restriction` |
| 225 | 05 권고 실패 대응 | 부분 | — | 출진 판단과 묶여 있어 따로 전환할 수 없음 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_refusal_response` |
| 226 | 06 의리가 높은 군주의 권고 수락 억제 | 자체 | — | 의리 높은 군주의 권고 수락 억제 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_honor_surrender` |
| 227 | 07 군량·병기 기반 편제 | 부분 | — | 군량·장비 예산 기반 편성으로 병기와 부장 선발을 재평가 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_formation_services`](../../src/scripting/ai_formation_services.inl) | `ai_combat_formation_budget` |
| 228 | 08 전후방 무장 배정 | 부분 | — | 전선 무장 집중과 주공 집중에서 처리하며 재배치 대기 규칙이 있음 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_officer_placement` |
| 229 | 09 군량·병사·금 수송 | 부분 | — | 후방 물자의 전선 수송 확대. 긴급 수송 후보와 잉여 병력 계산의 일치 미확인 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_transport_services`](../../src/scripting/ai_transport_services.inl) | `ai_combat_resource_transport` |
| 230 | 10 수송 담당자 부족 시 태수 후보 검토 | 자체 | — | 수송 담당자가 없을 때 태수를 검토 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_governor_transport_fallback` |
| 231 | 11 원군 판단 개선 | 부분 | — | 원군을 헤아린 출진과 별도 원군 범위·평가 옵션 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_support_assessment` |
| 232 | 12 정체·반복 패배 대응 | 부분 | — | 교착 완화와 반복 패배 회피를 별도로 선택 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_stagnation_response` |
| 233 | 13 전선 보강 계획·교전 후 재보급 | 부분 | — | 주공 집중과 싸운 도시 먼저 채우기를 조합 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_transport_services`](../../src/scripting/ai_transport_services.inl) | `ai_combat_coordinated_planning` |
| 234 | 14 전략 처리 순서 순환 | 자체 | — | 세력 처리 순서 돌리기. 역순은 자체 추가 선택 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_initiative_rotation` |
| 235 | 15 전기 중 출진 보정 | 부분 | — | 전기 중 출진 문턱 감면 축소. 전기 발생 제어와 별개 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_event_attack_adjustment` |
| 236 | 16 이호경식 출진 판단 보완 | 자체 | — | 이호경식 출진에도 전력 확인 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_rivalry_safety` |
| 237 | 17 방랑군 출진·전지 판단 개선 | 부분 | — | 본거 이동 적극화와 반복 패배 회피를 조합 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_free_force_routes` |
| 238 | 18 플레이어 관할 수입 판정 조정 | 자체 | — | 군주·도독·태수의 관할에 따라 수입과 징병 기준 분리 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_income_jurisdiction` |
| 239 | 19 방랑군 경계 및 공격 | 부분 | — | 주둔 방랑군 토벌과 전선 판단을 조합. 현재 중복 방지에 토벌 선택 반영 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_wandering_services`](../../src/scripting/ai_wandering_services.inl) | `ai_combat_wandering_reserve` |
| 240 | 공동 전후방 집중 | 부분 | — | 주공 집중이 대응하며 공동 집중 선택 자체는 중복 방지에서 유지. 통합치트는 8번과 9번을 함께 선택해야 작동 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `ai_combat_concentration` |
| 241 | 태수 등용 허용 | 자체 | — | 부하 후보가 없을 때 태수 등용 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_governor_services`](../../src/scripting/ai_governor_services.inl) | `ai_combat_governor_employ` |
| 242 | 태수 계략 허용 | 자체 | — | 부하 후보가 없을 때 태수 계략 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_governor_services`](../../src/scripting/ai_governor_services.inl) | `ai_combat_governor_schemes` |
| 243 | 인공지능 전투 빈도 개선 | 부분 | — | 호전성 단계 및 개별 출진 판단으로 조정. 구형 일괄 설정과 동일성 미확인 [`AiProfile`](../../src/scripting/managed/S8.AiMod/AiProfile.cs) [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) [`ai_services`](../../src/scripting/ai_services.inl) | `bAIWarImprove` |

<a id="group-6"></a>

## 기재·보주

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 244 | 보주 무제한 교체 | 미확인 | — | — | `bFastJewel` |
| 245 | 기재 3슬롯 활성화 | 자체 | 설정 | 기재 세 칸 전용 모드 [`TraitSlotsMod`](../../src/scripting/managed/S8.TraitSlots/TraitSlotsMod.cs) | `bTraitViewer` |
| 246 | 목록 기재 설명 표시 | 유사 | 설정 | 설명문 편집은 가능하나 원작 목록 표시 변경은 미확인 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | `bTraitListHelp` |
| 247 | 보주 필승 소양 획득 | 미확인 | 설정 | 통합치트 설정을 연결 | `bJewelThreeTurnWin` |
| 248 | 강행개문 확장 (면회·절연) | 미확인 | 설정 | 통합치트 설정을 연결 | `bJewelForcedVisit` |
| 249 | 화해 보주 확장 (원수 화해) | 미확인 | 설정 | 통합치트 설정을 연결 | `bJewelReconciliation` |
| 250 | 보조계통 보주 전체 강제 사용 | 부분 | — | 복수 선택으로 강제 적용 가능. 전체 일괄 단추 미확인 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | `bAllSecondaryJewels` |
| 251 | 보조계통 보주별 강제 선택 | 자체 | — | 선택 목록 저장과 반영 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | `secondaryJewelForceMask` |
| 252 | 보주 개별 개방·해제 | 자체 | — | 보주 그림에서 개방 상태 변경 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 253 | 계통 전체 개방 | 부분 | — | 개별 개방 가능 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 254 | 계통 전체 미개방 | 부분 | — | 개별 해제 가능 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 255 | 보주 전체 개방 | 부분 | — | 개별 개방 가능 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 256 | 보주 전체 미개방 | 부분 | — | 개별 해제 가능 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 257 | 계통 전체 강제 사용 | 부분 | — | 복수 선택으로 처리 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 258 | 계통 전체 강제 해제 | 부분 | — | 복수 선택 해제 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 259 | 보주 전체 강제 해제 | 부분 | — | 강제 목록에서 선택 해제 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 260 | 추가 기재 활성화 | 부분 | 설정 | 자체 기재 생성 지원. 통합치트 효과의 일괄 대체 여부는 별개 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 261 | 기재로 열린 전법을 ‘사용 가능’ 탭에 표시 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 262 | 기재 이름 편집 | 자체 | — | 이름 항목 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 263 | 기재 설명 편집 | 자체 | — | 설명 항목 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 264 | 추가 기재 설명 표시 | 미확인 | — | — | — |
| 265 | 기재 효과 편집 | 부분 | — | 자체 효과와 연동 효과의 지원 범위가 다름 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 266 | 기재 선택 복구 | 자체 | — | 기재 초기화 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 267 | 순정 기재 72개 전체 복구 | 부분 | — | 선택 초기화 지원 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) [`SharedTraits`](../../src/scripting/managed/S8.GameScripts/SharedTraits.cs) | — |
| 268 | 기재 묶음 불러오기 | 연동 | — | 연동 상태에서 202개 검토 후 저장 [`TraitPresets`](../../src/scripting/managed/S8.GameScripts/TraitPresets.cs) | — |
| 269 | 편집값 별도 파일 저장 | 미확인 | — | — | — |
| 270 | 기재 임시 저장 | 미확인 | — | — | — |
| 271 | 효과 색상 수정 | 미확인 | — | — | — |
| 272 | 무장별 기재 선택·변경 | 미확인 | — | — | — |
| 273 | 기재 무작위 배정 | 미확인 | — | — | — |
| 274 | 게임 편집 저장값 불러오기 | 미확인 | — | — | — |
| 275 | 북방마술 확장 | 미확인 | — | — | — |
| 276 | 악역무도 평정월마다 발동 | 미확인 | — | — | — |
| 277 | 수화폐월 무욕·신뢰 미만 적용 | 미확인 | — | — | — |
| 278 | 노당익장 나이 조건 해제 | 미확인 | — | — | — |
| 279 | 산도강습 삼림 이동 보정 | 미확인 | — | — | — |
| 280 | 잔병첩보 기간 지정 | 미확인 | — | — | — |
| 281 | 경성 무욕 무장 적용 | 미확인 | — | — | — |
| 282 | 성걸 상태이상 확률 고정 | 미확인 | — | — | — |
| 283 | 군규 군량 부족 예외 | 미확인 | — | — | — |
| 284 | 직정 함정 간파 조건 변경 | 미확인 | — | — | — |

<a id="group-7"></a>

## 편집 세부 기능

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 285 | 원작 편집기 확장 선택 | 미확인 | — | — | `iNativeEditorEnabledOptions` |
| 286 | 세력 외교 편집 | 미확인 | — | — | — |
| 287 | 무장 상성 편집 | 미확인 | — | — | — |
| 288 | 명품 옥새 편집 | 미확인 | — | — | — |
| 289 | 무장 관계 편집 | 유사 | — | 만남 주선으로 일부 관계 형성 가능. 직접 편집은 미확인 [`TitleMatchmaking`](../../src/scripting/managed/S8.Titles/TitleMatchmaking.cs) | — |
| 290 | 명품 전법 편집 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 291 | 무장 이름 편집 | 미확인 | — | — | — |
| 292 | 상한치 120 편집 | 미확인 | — | — | — |
| 293 | 무장 등급 편집 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 294 | 주인공 교체 | 미확인 | — | — | — |
| 295 | 범용 무장 편집 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 296 | 등록명품 상점 등장 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 297 | 명품 선택 장수에게 수여 | 미확인 | — | — | — |
| 298 | 명품 주인공에게 소유 | 미확인 | — | — | — |
| 299 | 순정 기재만 배정 | 미확인 | — | — | — |
| 300 | 기존 기재 유지 배정 | 미확인 | — | — | — |
| 301 | 기존 적색 기재 제거 후 배정 | 미확인 | — | — | — |
| 302 | 추가 기재 포함 배정 | 미확인 | — | — | — |
| 303 | 병종명 변경 | 유사 | — | 풍운 21~29번만 이름 편집 가능. 1~20번은 읽기 전용 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 304 | 병종 공격 변경 | 자체 | — | 기본 병종 독립 수정. 17~20번은 통합치트 필요 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 305 | 병종 방어 변경 | 자체 | — | 기본 병종 독립 수정. 17~20번은 통합치트 필요 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 306 | 병종 비용 변경 | 자체 | — | 기본 병종 편제금 변경 가능. 17~20번은 통합치트 필요 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 307 | 병종 선공 변경 | 미확인 | — | — | — |
| 308 | 병종 사정거리 변경 | 미확인 | — | — | — |
| 309 | 병종 통상공격 계수 변경 | 미확인 | — | — | — |
| 310 | 병종별 기본값 복구 | 부분 | — | 덮어쓴 수치를 해제하는 방식 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 311 | 근위병 추가 | 연동 | — | 17번은 통합치트가 생성 [`TechniqueEffects`](../../src/scripting/managed/S8.Titles/TechniqueEffects.cs) | — |
| 312 | 친위대 추가 | 연동 | — | 18번은 통합치트가 생성 [`TechniqueEffects`](../../src/scripting/managed/S8.Titles/TechniqueEffects.cs) | — |
| 313 | 금위궁 추가 | 연동 | — | 19번은 통합치트가 생성 [`TechniqueEffects`](../../src/scripting/managed/S8.Titles/TechniqueEffects.cs) | — |
| 314 | 호표기 추가 | 연동 | — | 20번은 통합치트가 생성 [`TechniqueEffects`](../../src/scripting/managed/S8.Titles/TechniqueEffects.cs) | — |
| 315 | 품관별 필요 공적 | 미확인 | — | — | — |
| 316 | 관직별 봉록 | 미확인 | — | — | — |
| 317 | 관직별 지휘·능력 보정 | 미확인 | — | — | — |
| 318 | 특기 효과량 조정 | 미확인 | — | — | — |
| 319 | 특기 피해 가산 계수 | 미확인 | — | — | — |
| 320 | 특기 이동력 증가량 | 미확인 | — | — | — |
| 321 | 특기 시야 증가량 | 미확인 | — | — | — |
| 322 | 특기 병사 수 증가량 | 미확인 | — | — | — |
| 323 | 특기 카드 합계 계수 | 미확인 | — | — | — |
| 324 | 책략 시전 대상 | 미확인 | — | — | — |
| 325 | 책략 첫 효과 종류·위력·기간 | 미확인 | — | — | — |
| 326 | 책략 둘째 효과 종류·위력·기간 | 미확인 | — | — | — |
| 327 | 책략 창작 효과 공격 증감 | 미확인 | — | — | — |
| 328 | 책략 창작 효과 방어 증감 | 미확인 | — | — | — |
| 329 | 책략 창작 효과 병력 회복 | 미확인 | — | — | — |
| 330 | 책략 창작 효과 이동력 증가 | 미확인 | — | — | — |
| 331 | 책략 창작 효과 해로운 효과 해제 | 미확인 | — | — | — |
| 332 | 병기 수치 편집 | 미확인 | — | — | — |
| 333 | 함선 수치 편집 | 미확인 | — | — | — |
| 334 | 전장 구조물 내구 편집 | 미확인 | — | — | — |
| 335 | 전장 구조물 시야 편집 | 미확인 | — | — | — |
| 336 | 전장 구조물 사거리 편집 | 미확인 | — | — | — |
| 337 | 전장 구조물 공격력 편집 | 미확인 | — | — | — |
| 338 | 전장 구조물 전법 지정 | 미확인 | — | — | — |
| 339 | 전법 범위 도형 편집 | 미확인 | — | — | — |
| 340 | 전법 대상 편집 | 미확인 | — | — | — |
| 341 | 전법 효과 유형 편집 | 미확인 | — | — | — |
| 342 | 전법 능력 보정 편집 | 미확인 | — | — | — |
| 343 | 전법 지속 기간 편집 | 미확인 | — | — | — |
| 344 | 전법 연타 수 편집 | 미확인 | — | — | — |
| 345 | 전법 효과값 편집 | 유사 | — | 위명별 전법 강화만 확인 [`TitleTacticBoost`](../../src/scripting/managed/S8.Titles/TitleTacticBoost.cs) | — |
| 346 | 전법 사기·공성 효과 편집 | 미확인 | — | — | — |
| 347 | 전법 기본 확률 편집 | 미확인 | — | — | — |
| 348 | 전법 확률 보정 편집 | 미확인 | — | — | — |
| 349 | 전투 지도별 경로 조회 | 미확인 | — | — | — |
| 350 | 전투 지도 미리보기 | 미확인 | — | — | — |
| 351 | 경로별 전투 지도 지정 | 미확인 | — | — | — |
| 352 | 경로별 지정 해제 | 미확인 | — | — | — |
| 353 | 순정 지도 배정 복구 | 미확인 | — | — | — |
| 354 | 평정마다 지도 자동 섞기 | 미확인 | — | — | — |
| 355 | 지도 배정 저장 | 미확인 | — | — | — |
| 356 | 지도 배정 불러오기 | 미확인 | — | — | — |
| 357 | 전투 지도 묶음 저장·적용 | 미확인 | — | — | — |

<a id="group-8"></a>

## 창·정보·음악

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 358 | 파일 로그 출력 | 미확인 | 설정 | 통합치트 설정을 연결 | `bFileLog` |
| 359 | 재야 장수 등장 알림 | 미확인 | 설정 | 통합치트 설정을 연결 | `bMonitorRonin` |
| 360 | 시작 시 치트창 표시 | 미확인 | 설정 | 통합치트 설정을 연결 | `bAutoLoadMenu` |
| 361 | 타이틀 창 접힘 유지 | 미확인 | — | — | `bKeepMainTitleCollapsed` |
| 362 | 알림확인 위젯 | 미확인 | 설정 | 통합치트 설정을 연결 | `bShowWidgetNotif` |
| 363 | 주인공 위젯 | 미확인 | 설정 | 통합치트 설정을 연결 | `bShowWidgetHero` |
| 364 | 모든무장 위젯 | 미확인 | 설정 | 통합치트 설정을 연결 | `bShowWidgetAllOfficers` |
| 365 | 게임 속도 배속 | 미확인 | 설정 | 통합치트 설정을 연결 | `bSpeedHack` |
| 366 | 게임 속도 배율 | 미확인 | — | — | `g_speedMultiplier` |
| 367 | 알림 속도 | 미확인 | — | — | `g_notificationSpeed` |
| 368 | 사망장수 및 등용장수 알림 | 미확인 | 설정 | 통합치트 설정을 연결 | `bOfficerChangeNotify` |
| 369 | 상성 인게임 표시 | 미확인 | 설정 | 통합치트 설정을 연결 | `bAffinityDisplay` |
| 370 | 무장 등급 표시 | 미확인 | 설정 | 통합치트 설정을 연결 | `bOfficerGradeDisplay` |
| 371 | 물결표로 열기·최소화 | 미확인 | — | — | — |
| 372 | 기능키 2번으로 열기·완전 숨김 | 미확인 | — | — | — |
| 373 | 알림 비우기 | 미확인 | — | — | — |
| 374 | 전투 음악 사용 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 375 | 전투 공통곡 | 미확인 | — | — | — |
| 376 | 수비 군주 개인 지정곡 | 미확인 | — | — | — |
| 377 | 수비 군주 가문 지정곡 | 미확인 | — | — | — |
| 378 | 단기접전 지정곡 | 미확인 | — | — | — |
| 379 | 공격측 총대장 지정곡 | 미확인 | — | — | — |
| 380 | 수비측 총대장 지정곡 | 미확인 | — | — | — |
| 381 | 공격측 총대장 우선 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 382 | 수비측 총대장 우선 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 383 | 내정 음악 사용 (타이틀·설전) | 연동 | 설정 | 기존 도시는 통합치트 선곡 유지. 풍운 추가 도시는 풍운 선곡 우선 [`patches`](../../guide/pungun/patches.html) | — |
| 384 | 타이틀·선택 화면 지정곡 | 유사 | — | 풍운 전용 음악 재생 경로 [`TitleMusic`](../../src/scripting/managed/S8.Titles/TitleMusic.cs) | — |
| 385 | 설전 지정곡 | 미확인 | — | — | — |
| 386 | 공통 계절별 내정 음악 | 미확인 | — | — | — |
| 387 | 계절 무관 내정 음악 | 미확인 | — | — | — |
| 388 | 세력 규모별 음악 | 미확인 | 설정 | 통합치트 설정을 연결 | — |
| 389 | 중세력 최소 도시 수 | 미확인 | — | — | — |
| 390 | 대세력 최소 도시 수 | 미확인 | — | — | — |
| 391 | 음악 묶음 저장 | 미확인 | — | — | — |
| 392 | 음악 묶음 불러오기 | 미확인 | — | — | — |
| 393 | 음악 지정 전체 해제 | 미확인 | — | — | — |
| 394 | 기본 설정 읽기·쓰기 | 미확인 | — | — | — |
| 395 | 추가 설정 읽기·쓰기 | 미확인 | — | — | — |
| 396 | 인공지능 설정 읽기·쓰기 | 연동 | — | 중복 기능의 선택값을 보관하고 복원 [`HidAi`](../../src/scripting/managed/S8.AiMod/HidAi.cs) | — |
| 397 | 설정 파일 읽기 전용 | 미확인 | — | — | — |

<a id="group-9"></a>

## 진단 도구

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 398 | 메모장 | 미확인 | — | — | — |
| 399 | 메모리 편집기 | 미확인 | — | — | — |
| 400 | 검색기 | 미확인 | — | — | — |
| 401 | 십육진수 보기 | 미확인 | — | — | — |
| 402 | 현재 상태 갈무리 | 미확인 | — | — | — |
| 403 | 기록 복사 | 미확인 | — | — | — |
| 404 | 기록 지우기 | 미확인 | — | — | — |
| 405 | 화면 누르기 차단 | 미확인 | — | — | — |

<a id="group-10"></a>

## 내부 기록

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 406 | 옛 인공지능 사용 기록 | 기록 | — | 기능 집계 제외 | `ai_combat_legacy_was_enabled` |
| 407 | 설정 끝 표시 | 기록 | — | 기능 집계 제외 | `config_end` |

<a id="group-11"></a>

## 편집창

| 번호 | 통합치트 기능 | 대응 | 팔레트 | 우리 쪽 구현 범위 | 설정 식별자 |
|---:|---|---|---|---|---|
| 408 | 도시 관리 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 409 | 명품 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 410 | 보주 목록 관리 | 부분 | 창 열기 | 개별 개방·강제 적용 지원 [`JewelEditor`](../../src/scripting/managed/S8.GameScripts/JewelEditor.cs) | — |
| 411 | 자녀 관리 · 배우자 동행 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 412 | 주인공 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 413 | 모든 무장 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 414 | 전법 및 특기 일괄 변경 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 415 | 무장 기재 배정기 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 416 | 기재 편집 | 부분 | 창 열기 | 독립 편집과 기본판 공유 파일 편집 지원 [`TraitEditor`](../../src/scripting/managed/S8.GameScripts/TraitEditor.cs) | — |
| 417 | 전투 환경·조건·책략 설정 | 유사 | 창 열기 | 풍운 비책은 별도 체계 [`TitleSchemeCards`](../../src/scripting/managed/S8.Titles/TitleSchemeCards.cs) | — |
| 418 | 전법 편집 | 유사 | 창 열기 | 위명에 따른 전법 강화 [`TitleTacticBoost`](../../src/scripting/managed/S8.Titles/TitleTacticBoost.cs) | — |
| 419 | 종합 편집 | 부분 | 창 열기 | 병종 일부 수치 대응 [`EditorSoldiers`](../../src/PungunEditor/EditorSoldiers.cs) | — |
| 420 | 군주 관직 편집 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 421 | 전투맵 편성기 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 422 | 전기 목록 관리 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 423 | 세력별 기술력 편집 및 초기화 | 미확인 | 창 열기 | 통합치트 창을 호출 | — |
| 424 | 평정 주기 설정 및 전략 점수 편집 | 연동 | 창 열기 | 매월 평정 감지 [`TitleNightCouncil`](../../src/scripting/managed/S8.Titles/TitleNightCouncil.cs) | — |
| 425 | 음악 설정 · 내정 음악 · 계절별 선곡 · 도시 수 | 연동 | 창 열기 | 추가 도시 음악 우선 처리 [`patches`](../../guide/pungun/patches.html) | — |
| 426 | 청부 목록 | 유사 | 창 열기 | 풍운 의뢰 추가 [`TitleRequests`](../../src/scripting/managed/S8.Titles/TitleRequests.cs) | — |
