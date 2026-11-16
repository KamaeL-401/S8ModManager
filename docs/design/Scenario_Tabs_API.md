# 시나리오 탭 C# 구성 API

`ScenarioSelectionTab`은 시나리오 생성기 DLL에 전달할 탭 구성을 등록합니다. 모드 매니저가 10번째 탭을 자체 구현하거나 후킹하지 않습니다. 생성기 DLL이 이 bridge를 연동해야 실제 게임 탭에 반영됩니다. 현재 생성기 DLL 연동 및 인게임 검증은 미완료입니다.

## C# 사용

```csharp
using S8.Scripting;

public sealed class UserScenarioSetup : GameSetup
{
    private ScenarioSelectionTab? tab;

    public override void Configure(GameApplication application)
    {
        tab = ScenarioSelectionTab.Register(new ScenarioTabOptions(
            Label: "유저 시나리오", FirstFile: 300, LastFile: 470));
    }

    public override void Dispose() => tab?.Dispose();
}
```

`Register`, `Update`, `State`, `Dispose`는 기존 SDK와 같이 게임 콜백에서 호출합니다. 등록은 하나만 허용하며 다른 소유자의 등록·해제는 거부합니다. 스크립트는 이름, 파일 번호 범위, 위치, 크기, 간격, 이름 칸 높이를 지정합니다. 기본 배치는 `(28,124)`, `248×76`, 간격 `80`, 이름 높이 `46`입니다. 탭 번호·vtable·RVA는 스크립트 설정이 아닙니다.

`State`의 `Pending`은 요청만 저장되었다는 뜻입니다. 생성기 연결이나 UI 적용 성공을 뜻하지 않습니다. 생성기가 확인해 보고한 경우에만 `Applied`, `UnsupportedVersion`, `CodeMismatch`, `Conflict`로 바뀝니다. `Update`는 새 revision을 발행하며 상태를 `Pending`으로 돌립니다. 해제는 `enabled=0`인 새 revision을 발행합니다.

## 생성기 DLL 연동 계약

헤더: `src/scripting/scenario_tab_bridge.h`. 모드 매니저의 `xinput1_4.dll`에서 `GetProcAddress`로 다음 두 C export를 얻습니다. 모듈이 없거나 export가 없으면 연동을 비활성화합니다. 별도 모듈을 임의로 로드하지 않습니다.

- `S8ScenarioTabRead(ScenarioTabSnapshot*)`: `size`, `version=1`을 초기화한 호출자 버퍼에 복사. 성공 `0`, ABI 불일치 `-1`.
- `S8ScenarioTabReport(revision, state)`: 해당 revision 처리 결과 보고. 이전 revision은 `-8`로 거부.

`ScenarioTabConfig`는 164바이트, snapshot은 192바이트입니다. 문자열은 `char16_t[64]`에 복사되므로 관리 객체 포인터나 delegate를 보관하지 않습니다. 모드가 내려가도 읽어 둔 snapshot은 생성기 소유입니다.

생성기 쪽 책임:

1. 생성 전 안전한 지점에서 snapshot을 읽습니다. `enabled=0`이면 새 탭을 만들지 않습니다. 화면이 열린 동안에는 그 화면에서 사용한 snapshot을 유지하고, 변경된 구성은 다음 화면 생성에서 반영합니다. 화면 중간에 등록 변경만 보고 버튼을 파괴하거나 함수를 해제하지 않습니다.
2. `game_build=0x69A67ED1`은 대상 식별 정보일 뿐 검증 성공 표시가 아닙니다. SAN8RPK 1.1.3 식별과 변경 지점의 원본 바이트를 모두 확인합니다. 하나라도 다르면 아무 부분도 설치하지 말고 `UnsupportedVersion` 또는 `CodeMismatch`를 보고합니다.
3. 기존 탭 8 변경(`0x1C238D2`, `0x1C239C2`)이나 다른 탭 구현과 병용하지 않습니다. 소유권이 겹치면 `Conflict`를 보고합니다.
4. UI 생성·필터·입력 이벤트·말풍선·함수 객체 수명은 생성기가 소유합니다. `0x1D16AA0`은 탭 위젯 생성 중에만 개입합니다. 문서의 조각 범위는 **1~9 / 탭 0~8**입니다.
5. 등록 해제 시 이미 살아 있는 UI/콜백 메모리를 즉시 해제하지 않습니다. 기존 객체가 끝난 안전한 시점에 자신이 소유한 변경만 복원합니다. 실제 적용/해제 후 해당 revision으로 `Applied`/`Disabled`를 보고합니다. 중간에 새 revision이 생겨 보고가 거부되면 새 요청을 다음 안전한 지점에서 처리합니다.
6. 파일 범위와 이름 등 정책은 snapshot 값을 사용합니다. 시나리오 파일, `scenario000.bin`, `data_msg.bin`은 수정하지 않습니다.

이 bridge는 요청 전달과 결과 보고만 제공하며 게임 바이트를 읽거나 쓰지 않습니다. 원래 분석은 [Scenario_Tabs.md](Scenario_Tabs.md)를 참고합니다. 생성기 DLL의 실제 호출 ABI·원본 바이트·연동 소스를 확인하지 않고 게임 호출 구현을 추측해서 추가하지 않았습니다.

## 검증

- 네이티브 테스트: ABI 크기, 잘못된 요청, 소유권 충돌, snapshot 복사, revision 교체·해제, 오래된 결과 거부.
- 관리 테스트: UTF-16 payload, 범위·배치 검사, 등록·갱신·해제 호출, Dispose 후 호출 거부.
- 실행: `dotnet run --project tests/scenario-tabs/ScenarioTabs.csproj`.
- 네이티브 테스트는 기존 `S8.ModManager.Tests`에 포함합니다.
