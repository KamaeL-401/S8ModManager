# 03. 「AI 전투 빈도 개선」은 전략 AI 다

## 결론

hid.dll 의 「AI 전투 빈도 개선」(`ai_combat_*`, 18항목)은 **지도 위의 전략 AI** 를 고친다. 컴퓨터 세력이
어느 도시를 칠지, 얼마나 자주 출진할지, 군량과 무장을 어디로 보낼지를 바꾼다. 전장 안에서 부대를 움직이는
논리(04 문서의 `unit_ai`)에는 패치가 하나도 없다.

hid.dll 의 설명 글이 스스로 그렇게 밝힌다: "전투 화면 안에서 부대를 이동시키는 기능은 아닙니다",
"전투 중 부대의 행동순서나 행동 횟수는 바꾸지 않습니다".

## 패치 자리

hid.dll 함수 `+0x5EF0` 이 이름·주소·원본 바이트 122쌍의 표를 만든다. 전체는 `data/ai_sites.txt` 에 있다.
자리는 세 구역에 몰려 있다.

| 구역 | 내용(이름으로 본 것) |
|---|---|
| `0x144xxxx`~`0x146xxxx` | 출진 판단: 후보 고르기, 점수, 확률, 유예, 편제 예산, 전략 분배 |
| `0x17A5xxx`~`0x17AFxxx` | 세력 행동 선택, 권고, 수송 |
| `0x194xxxx` | 전투 처리 시작·끝(결과 기록) |

눈에 띄는 자리:

| 이름 | 자리 | 하는 일 |
|---|---|---|
| `CandidateFilter` / `CandidateScore` | `144D248` / `144D263` | 공격 후보 도시를 거르고 점수를 매김 |
| `Chance` | `145B250` | 출진 확률 |
| `AttackGrace` | `145BE6B` | 출진 유예 |
| `BonusExtreme` | `144BB60` | 출진 판단 보정 |
| `StrategyDispatcher` | `145C052` | 세력의 전략 행동 분배 |
| `FormationBudget` | `14633C6` | 군량·병기에 맞춘 편제 |
| `Behavior` | `17A5814` | 세력 행동 선택 |
| `Aggression` | `17EA634` | `movzx eax,[rcx+0x28]; and eax,3` → `mov eax,2`. 무장의 전략 성향을 늘 '적극' 으로 읽음 |
| `BattleProcessBegin` / `End` | `194A16C` / `194CCAE` | 전투 처리 구간 표시 |
| `ManualWinnerCapture` / `AutoWinnerCapture` | `1E64CDB` / `13A19E4` | 승자를 기록(정체·반복 패배 대응에 씀) |
| `InitiativeOrder410` | `1BD3C6D` | 세력 처리 순서 돌리기 |
| `LoadInvalidation436` | `173E730` | 불러오기 때 hid.dll 의 기억을 비움 |

`Aggression` 은 조사 시점에 실제로 적용되어 있었다.

## 18개 항목

hid.dll 설명 글에서 뽑은 이름이다(`data/aicombat_ui.txt`).

| # | 항목 | 설정 키 꼬리 |
|---:|---|---|
| 01 | 공격 대상 확대 | `attack_candidates` |
| 02 | 출진 판단 | `attack_thresholds` |
| 03 | 플레이어 특례·출진 유예 조정 | `player_exceptions` |
| 04 | 군주별 공백도시 출진 제한 해제 | `vacant_ruler_restriction` |
| 05 | 권고 실패 대응 | `refusal_response` |
| 06 | 의리 높은 군주의 권고 수락 억제 | `honor_surrender` |
| 07 | 군량·병기 기반 편제 | `formation_budget` |
| 08 | 전후방 무장 배정 | `officer_placement` |
| 09 | 군량·금 수송 | `resource_transport` |
| 10 | 수송 담당자 부족 시 태수 후보 검토 | `governor_transport_fallback` |
| 11 | 원군 판단 개선 | `support_assessment` |
| 12 | 정체·반복 패배 대응 | `stagnation_response` |
| 13 | 전선 보강 계획·교전 후 재보급 (08·09·12 필요) | `coordinated_planning` |
| 14 | AI 전략 처리 순서 순환 | `initiative_rotation` |
| 15 | 전기 중 출진 보정 | `event_attack_adjustment` |
| 16 | 이호경식 출진 판단 보완 | `rivalry_safety` |
| 17 | 방랑군의 출진·전지 판단 개선 | `free_force_routes` |
| 18 | 플레이어 관할 수입 판정 조정 | `income_jurisdiction` |

따로 `governor_employ`·`governor_schemes`(태수의 등용·계략 허용), `concentration`(공동 전후방 집중)이 있다.

**확인하지 못한 것**: 122개 자리가 각각 18개 항목 중 어느 것에 속하는지. 표의 이름으로 짐작은 되지만
항목별 켜고 끔과 자리를 일대일로 맞춰 보지는 않았다.

## 우리 작업과의 관계

- **겹치지 않는다.** 우리가 고치려는 것은 전장 안 부대 AI 이고, 이 기능은 전장 밖이다.
- **피할 주소**: 위 세 구역. 특히 `194A16C`/`194CCAE`(전투 처리 시작·끝)와 `1E64CDB`/`13A19E4`(승자 기록)는
  전투와 닿아 있으므로 같은 자리에 훅을 걸지 않는다.
- **같이 켜면**: 이 기능은 컴퓨터가 더 자주, 더 넓게 쳐들어오게 한다. 전장 안 AI 가 그대로면 싸움의 횟수만
  늘고 질은 같다. 전장 안 AI 개선이 이 기능과 짝이 맞는다.
