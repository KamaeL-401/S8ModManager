# C#으로 연의전 작성하기

한국어 PK v1.1.3, 모드매니저 v1.0.0, C# SDK 규약 23을 기준으로 한다. 이 안내에서는 문관이 보고를 제안하는 교류 사건을 만든다. 플레이어가 「나중에」를 고르면 나중에 다시 들을 수 있고, 「듣는다」를 확정하면 그 세이브에 보고를 들은 사실이 남는다.

## 예제에서 시작하기

저장소의 [예제 프로젝트](../samples/chronicle-script/ChronicleSample.csproj), [매니페스트](../samples/chronicle-script/mod.json), [각본](../samples/chronicle-script/CourtyardVisit.cs)을 같은 폴더에 둔다. 별도 저작 패키지를 사용한다면 `authoring/sample/`에 같은 예제가 있고, 프로젝트는 이웃 폴더인 `authoring/sdk/`에서 DLL을 읽는다. 매니저 배포 ZIP을 사용해 직접 프로젝트를 만들 때는 게임의 `scripts/S8.Scripting.dll`을 참조한다. [C# 프로젝트 설정](Mod_Authoring.md)

매니페스트의 `entry`는 `ChronicleSample.dll`, `type`은 `ChronicleSample.SampleMod`다. 같은 어셈블리의 공개 `WorldSetup` 클래스가 세이브를 불러올 때마다 새 각본을 붙인다. 아래는 예제의 등록 코드다.

```csharp
public sealed class SampleSetup : WorldSetup
{
    public override void Configure(GameWorld world) =>
        world.Events.Attach(new CourtyardVisit());
}
```

## 목록과 결과

| 메서드 | 작성할 내용 |
|---|---|
| `Describe(world)` | 종류, 묶음명, 사건명, 설명용 GameMsg 키, 대표무장(최대 세 명), 기한, 결과 미리보기, 조건별 문구와 현재 충족 여부 |
| `IsComplete(world)` | 저장된 결과로 사건의 완료를 판정한다. 창설 사건은 보유 전투단, 예제는 저장된 보고 수령 여부를 읽는다. |
| `Run(world)` | 장면과 선택을 `yield return`으로 순서대로 제시한다. 선택 결과는 일반 C# 분기로 처리한다. |

기한은 지정한 연월까지 유효하다. 설명을 생략하면 설명 칸이 비어 있다. 새 설명 문구는 매니페스트의 `gameFiles` 배열에 `messages` 항목으로 등록한 뒤 그 GameMsg 키를 `Description`에 지정한다. 실행 전 보여 주는 결과 문구는 `ResultPreview`로 지정한다. 실제 보상과 완료 판정은 같은 저장 상태를 사용한다. 선택을 확정한 뒤 현재 자격을 다시 확인하고, 지급 상태를 저장한 다음 결말을 재생한다. 보상을 저장하기 전에 `yield break`하면 다음에 다시 실행할 수 있다.

풍운의 기본 묶음 0~16은 전투단 창설, 퇴청 후의 주점, 혼인 연의전 15편에 배정한다. 기존 예제의 묶음 1은 주점과 충돌하므로 풍운과 함께 켜지 않는다. 묶음 17~56은 [풍운 에디터](../src/PungunEditor/README.md)의 사용자 각본 01~40에 대응한다. 묶음마다 단계 0~3을 쓸 수 있다.

스크립트의 논리 번호는 `ChronicleEvents.Unit(slot, stage)`, 게임의 사건 번호는 `ChronicleEvents.EventId(unit)`으로 구한다. 기존 사건 1100~1167은 유지한다. 사용자 묶음은 1096~1099에서 시작해 네 칸씩 역순으로 배정하며 마지막 묶음은 940~943이다. 한 묶음 안의 단계는 오름차순이다. 같은 JIT SDK에서 중복 등록하면 두 번째 등록이 실패한다. 저수준 API 또는 별도 SDK를 포함한 모드와는 사용 칸을 조정한다.

### 목록에 표시할 값

| 항목 | 입력 규칙 |
|---|---|
| `Kind` | 역사(`History`), 교류(`Exchange`), 의뢰(`Request`), 목표(`Goal`), 고유(`Unique`), 지도(`Guidance`), 종극(`Ending`) 중 하나 |
| `GroupTitle`, `Title` | 묶음 이름과 그 안의 사건 이름. 각각 1~64 UTF-16 코드 단위 |
| `Description` | GameMsg 키인 `그룹 번호 × 20000 + 칸 번호`. 기본값 0은 빈 설명 |
| `Representatives` | 표시 순서대로 서로 다른 무장 번호를 최대 3개 지정. SDK가 받는 범위는 1~5200 |
| `Deadline` | 마지막으로 실행할 수 있는 연월. 연도는 1 이상, 월은 1~12. 생략하면 무기한 |
| `Conditions` | 최대 32개. 각 문구는 공백만으로 작성할 수 없고 제어 문자 없이 279 UTF-16 코드 단위까지. 각 행의 `Met`가 모두 참이어야 실행 가능 |
| `ResultPreview` | 실행 전 상세 화면에 보일 문자열. 150 UTF-16 코드 단위까지, 줄바꿈은 `\n` 사용 |

예제의 `Describe`는 「교류 → 서재 방문 → 문관의 보고」를 만들고, `IsComplete`와 같은 저장 키를 읽어 「보고를 아직 듣지 않았다」 조건을 표시한다. 초기 등록이나 갱신에서 `Invalid chronicle definition`이 발생하면 먼저 위 표와 실제 값을 대조한다.

## 배경과 배우 선택

SDK에는 장면 배경 65종과 배경음 8종이 있다. 에셋 갤러리에서 배경 그림과 음원을 확인하고 각본에 쓸 이름을 고른다. 갤러리의 이름은 C# 자동 완성과 같다. 배경의 한국어 이름은 원화를 보고 붙인 저작용 별칭이다. 음악 별칭은 해당 큐가 나오는 원작 사건을 가리킨다. 기본 음원 미리듣기는 곡마다 처음 8초다. 갤러리는 저작 패키지의 `authoring/assets.html`을 브라우저에서 열면 된다.

```csharp
var stage = new ChronicleStage(ChronicleBackground.Study, ChronicleMusic.WaterMirror,
    SceneActor.Protagonist, SceneActor.CivilOfficer);

yield return stage.Play(
    stage.Right("장터에서 전할 소식이 있습니다."),
    stage.Left("들려주게."));
```

한 번의 `Play`가 한 장면이다. 같은 호출에 넣은 대사는 같은 배경에서 화자만 전환한다. 왼쪽·오른쪽 배우를 배치할 수 있으며, 원작 기본 표정을 사용한다. `SceneActor.FromOfficer(officer)`로 게임에서 찾은 무장도 배치할 수 있다. 현재 네이티브 재생 한도는 한 장면에 대사 10줄, 각 줄은 UTF-16 코드 단위 150개다. 장면이 닫히면 같은 게임 콜백 안에서 다음 줄의 C#을 재개한다. `scene.AllLinesShown`은 게임이 모든 대사 텍스트를 요청했는지 나타낸다. 선택 취소 여부는 `choice.TryGetSelection`으로 읽는다.

## 확정한 선택 저장하고 결과창 열기

예제의 `CourtyardVisit.Run`을 아래 메서드로 교체하면 보고를 들었을 때 결과창까지 뜬다. `ReportKey`와 `IsComplete`는 예제 클래스에 정의되어 있다.

```csharp
protected override IEnumerable<ChronicleStep> Run(GameWorld world)
{
    var stage = new ChronicleStage(ChronicleBackground.Study, ChronicleMusic.WaterMirror,
        SceneActor.Protagonist, SceneActor.CivilOfficer);
    yield return stage.Play(stage.Right("장터에서 돌아왔습니다. 보고를 들으시겠습니까?"));

    var choice = new ChronicleChoice<bool>("문관의 보고",
        [new(true, "듣는다", "지금 보고를 듣는다."), new(false, "나중에", "다음에 다시 듣는다.")],
        "어떻게 하시겠습니까?");
    yield return choice;
    if (!choice.TryGetSelection(out bool listen) || !listen || IsComplete(world))
        yield break;

    world.SaveData.Set(ReportKey, true);
    yield return stage.Play(stage.Left("들려주게."), stage.Right("남문에 새 장이 섰습니다."));
    yield return new ChronicleResult(ChronicleText.Format("<keyword>장터의 보고</keyword>를 들었다."));
}
```

행을 고른 뒤 「결정」을 눌러야 `TryGetSelection`이 참을 돌려준다. 창을 취소하면 거짓이고, 「나중에」를 확정하면 선택 자체는 성공하지만 `listen`이 거짓이다. 위 두 경우 모두 저장 전에 끝나므로 각본이 슬롯을 다시 실행할 수 있게 한다. 비용이나 소속 조건이 있는 사건에서는 이 지점에서 현재 자격을 다시 확인한 뒤 보상을 적용한다.

결과창에는 1~16줄을 넣을 수 있다. 한 줄은 제어 문자 없이 UTF-16 코드 단위 279개까지다. 각 줄을 `ChronicleResult`의 개별 인자로 넘기면 플레이어가 「다음」으로 읽는다. 선택 일람과 결과창 뒤에는 매니저의 `scripts/chronicle-backdrop.g1t`가 깔린다. 다른 그림은 `Backdrop`을 재정의해 1920×1080 G1T 바이트로 반환한다. 빈 값을 반환하면 도시 화면이 보인다.

월·평정·주인공이 바뀌면 SDK가 조건을 갱신한다. 모드 내부 상태가 바뀐 시점에 갱신하려면 등록된 사건의 `Refresh()`를 호출한다. 세션 종료 시 진행 중인 각본은 폐기된다. 다시 시작해야 하는 사건의 일시적 진행은 각본 지역 변수에 두고, 이어져야 하는 결과는 `world.SaveData`에 둔다.

## 대사와 선택지의 글자색

`ChronicleText.Format("「<force>무난영</force>」을 창설했다.")`처럼 표시할 구절만 감싼다. 조사와 문장부호는 태그 밖에 두면 원래 색으로 돌아온다. 같은 메서드를 대사, 선택지 이름과 안내, 조건, 결과 미리보기에 사용할 수 있다. 1100번의 대사 JSON에는 이 태그를 그대로 쓴다. 태그는 한 줄 안에서 열고 닫으며 서로 중첩하지 않는다.

| 표기 | 사용처 | 한국어 PK 원작의 근거 |
|---|---|---|
| `<force>무난영</force>` | 세력·전투단 이름 | GameMsg 23/3413의 ‘황건적’ |
| `<keyword>군기</keyword>` | 이야기의 단서나 결과의 핵심어 | 23/5789의 ‘강동의 호랑이’ |
| `<warning>바꿀 수 없습니다</warning>` | 선택 확정 전 경고 | 10/349의 ‘주인공무장이 사망’ |

## 빌드와 시험

1. 예제 프로젝트 폴더에서 `dotnet build ChronicleSample.csproj -c Release`를 실행한다. 게임을 종료하고 `bin/Release/net10.0/`의 `ChronicleSample.dll`과 `mod.json`을 게임의 `scripts/mods/sample.courtyard/`에 넣는다.
2. 게임에서 예제 모드를 켜고 세이브를 불러온다. 「교류 → 서재 방문 → 문관의 보고」에서 조건과 결과 미리보기를 확인한다. 항목이 없으면 모드의 활성 상태와 등록 슬롯을 확인한다. `Chronicle slot 1 is already claimed`는 다른 각본이 같은 칸을 사용한다는 뜻이다.
3. 사건을 실행해 「나중에」를 확정한 뒤 목록으로 돌아간다. 다시 실행해 선택 창을 취소해도 보고를 들을 기회가 남아 있어야 한다.
4. 이번에는 「듣는다」를 확정한다. 원본 예제는 문관의 마지막 대사로 끝난다. 위의 `Run`으로 교체했다면 결과창까지 확인한다. 게임을 저장한 뒤 그 세이브를 다시 불러와 같은 보고가 두 번 지급되지 않는지 확인한다.

대사·선택·결과창의 전체 호출 형식은 [API 23 사양](Mod_API_23.md)에서 찾을 수 있다.

다른 설치본에서 갤러리를 다시 만들려면 저장소에서 `python tools/chronicle_gallery.py <게임폴더> assets.html`을 실행한다. Python 패키지 Pillow와 lz4, PATH의 ffmpeg를 사용한다. 설치본의 EventBG 목록과 SDK 항목이 다르면 생성기가 오류를 보고한다.
