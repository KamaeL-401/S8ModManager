# C#으로 연의전 작성하기

한국어 PK 1.1.3에서 사용자 정의 연의전 하나는 `ChronicleScript` 클래스 하나로 작성한다. SDK를 참조한 JIT 모드의 공개 `WorldSetup.Configure`에서 `world.Events.Attach(new CourtyardVisit())`처럼 등록하면 세이브를 불러올 때마다 목록에 올라간다. 전체 예제는 저장소의 `samples/chronicle-script/CourtyardVisit.cs`, 저작 패키지의 `authoring/sample/CourtyardVisit.cs`에 있다.

## 목록과 결과

| 메서드 | 작성할 내용 |
|---|---|
| `Describe(world)` | 종류, 묶음명, 사건명, 설명용 GameMsg 키, 대표무장(최대 세 명), 기한, 결과 미리보기, 조건별 문구와 현재 충족 여부 |
| `IsComplete(world)` | 저장된 결과로 사건의 완료를 판정한다. 창설 사건은 보유 전투단, 예제는 저장된 보고 수령 여부를 읽는다. |
| `Run(world)` | 장면과 선택을 `yield return`으로 순서대로 제시한다. 선택 결과는 일반 C# 분기로 처리한다. |

기한은 지정한 연월까지 유효하다. 설명을 생략하면 설명 칸이 비어 있다. 새 설명 문구는 모드의 `gameFiles.messages`로 등록한 뒤 그 GameMsg 키를 `Description`에 지정한다. 실행 전 보여 주는 결과 문구는 `ResultPreview`로 지정한다. 실제 보상과 완료 판정은 같은 저장 상태를 사용한다. 선택을 확정한 뒤 현재 자격을 다시 확인하고, 지급 상태를 저장한 다음 결말을 재생한다. 보상을 저장하기 전에 `yield break`하면 다음에 다시 실행할 수 있다.

게임이 제공하는 모드 슬롯은 다섯 칸이다. 사건 ID는 1100 + 슬롯이다. 풍운 전투단은 슬롯 0, 예제는 슬롯 1을 쓴다. 사건의 문자열 ID와 슬롯을 출시 후에도 유지한다. 같은 JIT SDK에서 두 스크립트가 같은 슬롯을 요청하면 두 번째 등록은 실패한다. 저수준 API를 직접 쓰거나 SDK를 따로 포함하는 NativeAOT 모드와는 슬롯을 조정해야 한다.

## 배경과 배우 선택

에셋 갤러리에서 그림을 보고 배경 이름을 고르고, 음악은 실제 음원을 들어 본 뒤 고른다. 갤러리의 이름은 C# 자동 완성과 같다. 배경의 한국어 이름은 원화를 보고 붙인 저작용 별칭이다. 음악 별칭은 해당 큐가 나오는 원작 사건을 가리킨다. 기본 음원 미리듣기는 곡마다 처음 8초다. 갤러리는 저작 패키지의 `authoring/assets.html`을 브라우저에서 열면 된다.

```csharp
var stage = new ChronicleStage(ChronicleBackground.Study, ChronicleMusic.WaterMirror,
    SceneActor.Protagonist, SceneActor.CivilOfficer);

yield return stage.Play(
    stage.Right("장터에서 전할 소식이 있습니다."),
    stage.Left("들려주게."));
```

한 번의 `Play`가 한 장면이다. 같은 호출에 넣은 대사는 같은 배경에서 화자만 전환한다. 왼쪽·오른쪽 배우를 배치할 수 있으며, 원작 기본 표정을 사용한다. `SceneActor.FromOfficer(officer)`로 게임에서 찾은 무장도 배치할 수 있다. 현재 네이티브 재생 한도는 한 장면에 대사 10줄, 각 줄은 UTF-16 코드 단위 150개다. 장면이 닫히면 같은 게임 콜백 안에서 다음 줄의 C#을 재개한다. `scene.AllLinesShown`은 게임이 모든 대사 텍스트를 요청했는지 나타낸다. 선택 취소 여부는 `choice.TryGetSelection`으로 읽는다. 원작처럼 사건 끝에 결과창을 띄우려면 보상을 저장한 뒤 `yield return new ChronicleResult("결과 한 줄", …)`을 쓴다(1~16줄). 선택 일람과 결과창 뒤에는 기본으로 건설 화면 바탕 그림(`scripts\chronicle-backdrop.g1t`)이 깔린다. 다른 그림을 깔려면 `Backdrop`을 재정의해 1920x1080 g1t 바이트를 돌려주고, 빈 값을 돌려주면 도시 화면이 그대로 보인다.

월·평정·주인공이 바뀌면 SDK가 조건을 갱신한다. 모드 내부 상태가 바뀐 시점에 갱신하려면 등록된 사건의 `Refresh()`를 호출한다. 세션 종료 시 진행 중인 각본은 폐기된다. 다시 시작해야 하는 사건의 일시적 진행은 각본 지역 변수에 두고, 이어져야 하는 결과는 `world.SaveData`에 둔다.

## 대사와 선택지의 글자색

`ChronicleText.Format("「<force>무난영</force>」을 창설했다.")`처럼 표시할 구절만 감싼다. 조사와 문장부호는 태그 밖에 두면 원래 색으로 돌아온다. 같은 메서드를 대사, 선택지 이름과 안내, 조건, 결과 미리보기에 사용할 수 있다. 1100번의 대사 JSON에는 이 태그를 그대로 쓴다. 태그는 한 줄 안에서 열고 닫으며 서로 중첩하지 않는다.

| 표기 | 사용처 | 한국어 PK 원작의 근거 |
|---|---|---|
| `<force>무난영</force>` | 세력·전투단 이름 | GameMsg 23/3413의 ‘황건적’ |
| `<keyword>군기</keyword>` | 이야기의 단서나 결과의 핵심어 | 23/5789의 ‘강동의 호랑이’ |
| `<warning>바꿀 수 없습니다</warning>` | 선택 확정 전 경고 | 10/349의 ‘주인공무장이 사망’ |

## 빌드와 시험

`dotnet build ChronicleSample.csproj -c Release`로 예제 모드를 빌드한다. 저작 패키지는 `authoring/sdk/S8.Scripting.dll`을 참조한다. 게임용 `scripts/S8.Scripting.dll`에도 같은 버전이 필요하다. 설치돼 있는 모드 매니저의 모드 폴더에 예제 DLL과 `mod.json`을 함께 두고 `sample.courtyard`를 활성화하면 연의전 목록에 교류 사건 ‘서재 방문’이 생긴다. ‘나중에’는 재실행, ‘듣는다’는 완료와 결과 저장을 확인할 수 있다.

다른 설치본에서 갤러리를 다시 만들려면 저장소에서 `python tools/chronicle_gallery.py <게임폴더> assets.html`을 실행한다. Python 패키지 Pillow와 lz4, PATH의 ffmpeg를 사용한다. 설치본의 EventBG 목록과 SDK 항목이 다르면 생성기가 오류를 보고한다.
