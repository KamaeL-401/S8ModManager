# S8ModManager

**삼국지 8 리메이크 파워업키트**의 윈도우용 비공식 모드매니저입니다. 게임 실행 창에서 모드를 설치하거나 갱신하고, 사용할 모드를 선택할 수 있습니다.

[최신 배포판 받기](https://github.com/KamaeL-401/S8ModManager/releases/latest) · [풍운 편집기 안내](src/PungunEditor/README.md) · [문제 신고](https://github.com/KamaeL-401/S8ModManager/issues) · [법적 고지](#법적-고지)

## 처음 설치하기

1. 게임과 실행 창을 닫습니다. 이어서 플레이할 저장 자료가 있다면 [저장 파일과 모드 자료](#저장-파일과-모드-자료)를 함께 백업합니다.
2. [마이크로소프트 다운로드](https://dotnet.microsoft.com/ko-kr/download/dotnet/10.0)에서 **.NET 10 Desktop Runtime**의 윈도우 64비트판(`x64`)을 설치합니다. 이미 설치했다면 건너뜁니다.
3. 최신 배포판의 첨부 파일에서 버전 번호가 가장 높은 `S8ModManager-버전.msi`를 실행합니다. 설치 위치는 `SAN8RPK.exe`와 `S8R_Launcher.exe`가 있는 게임 폴더입니다.
4. 게임 실행 창 왼쪽 아래에서 **모드 매니저**를 누릅니다. 원하는 모드를 설치하고 사용 여부를 확인한 뒤 게임을 시작합니다.

## 풍운 설치와 갱신

풍운을 처음 설치할 때는 **풍운**과 **풍운 자료**가 모두 설치되어 있는지 확인하세요. 두 항목은 버전 번호가 다릅니다.

| [배포판](https://github.com/KamaeL-401/S8ModManager/releases/tag/release-20261228) 구성 | 버전 | 역할 |
| --- | --- | --- |
| 모드매니저 | 1.2.69 | 모드 설치·갱신·제거와 게임 연동 |
| 풍운 (`s8.pungun`) | 1.1.56 | 위명·군령·전술, 추가 도시와 야간 평정 등 |
| 기재·보주 편집 (`s8.editors`) | 0.0.8 | 기재와 보주 편집, 사용자 제작 효과 연결 |
| 풍운 자료 (`s8.pungun-data`) | 1.0.3 | 풍운에서 사용하는 그림·모형 등 별도 자료 |
| 대도시 지역 풍경 (`finridori.bigcity`) | 0.1.2 | 지역별 궁성과 하늘, 북평 성벽, 건업·장안·성도의 새 풍경 (원작 핀리도리) |

게임을 종료하고 실행 창을 열면 모드매니저가 새 버전을 자동으로 받습니다. 모드매니저가 먼저 갱신되면 실행 창을 다시 열고 **모드 매니저**에서 풍운과 풍운 자료의 갱신 여부를 확인하세요.

풍운 1.1.50은 게임을 끄지 않고 새 판을 시작할 때 추가 도시에 지난 판의 주인과 자원이 남던 문제를 고쳤습니다. 이미 잘못된 상태로 저장한 판의 소유권과 자원은 복구되지 않습니다.

게임 안에서는 **사당 → 위명**에서 위명을 고르고 **무장정보 → 위명**에서 적용 중인 효과와 군령·전술을 확인합니다. 구버전 폴더 `scripts\mods\s8.titles`가 남아 있다면 모드 폴더 밖으로 옮겨 중복 실행을 피하세요.

## 저장 파일과 모드 자료

모드매니저는 게임 진행에 연결된 모드 상태를 원본 저장 파일과 같은 위치에 압축해 기록합니다. **저장할 때마다 같은 회차의 두 파일을 한 쌍으로 보관하세요.**

- 원본 이름이 `예시.bin`이면 모드 파일은 `예시.bin.s8mods.bin`입니다. 다른 컴퓨터로 옮기거나 복원할 때 두 파일을 함께 옮깁니다.
- 새 형식이 없으면 이전 형식인 `.s8mods`를 읽고 다음 저장부터 `.s8mods.bin`으로 기록합니다.
- 스팀 클라우드의 동기화 용량이 부족하면 일부 저장 자료가 빠질 수 있습니다. 중요한 회차는 따로 백업하세요.

모드매니저를 제거해도 별도로 설치한 모드는 `scripts\mods`에 남습니다.

## 오류 신고와 개인정보

**신고 글과 실행 기록 요약은 [깃허브 이슈](https://github.com/KamaeL-401/S8ModManager/issues)에 공개됩니다.** 이름, 연락처, 계정 정보는 적지 마세요.

신고 창에서 **보내기**를 누르면 오류 분석을 위해 신고 글, 모드 목록, 실행 기록, 스팀 번호로 만든 신고자 구분 값을 전송합니다. 글과 기록 요약은 미국의 클라우드플레어 서버를 거쳐 게시되며 삭제할 때까지 공개됩니다. 삭제를 요청할 때는 이슈 번호를 적어 카페 쪽지로 알려 주세요.

원본 덤프와 저장 파일·등록 무장 자료는 전송을 선택하면 클라우드플레어 비공개 저장소에 보관됩니다. 원본 덤프에는 오류가 발생한 시점의 게임 메모리 내용이 포함됩니다.

## 모드 제작

모드 폴더는 `scripts\mods\<폴더>`이며, `mod.json`에 모드 식별자와 버전, 실행 방식, 의존 관계를 선언합니다. `scripts\mods.json`은 모드 사용 여부와 불러오는 순서를 관리합니다.

- [모드 제작 안내](docs/Mod_Authoring.md)에서 루아와 C# 예제, 모드 등록 방법을 확인할 수 있습니다.
- [루아 함수 목록](docs/Lua_API.md) · [기재 효과 예제](docs/Lua_Trait_Examples.md) · [연의전 작성 안내](docs/Chronicle_Authoring.md)
- 풍운 위명 표는 [개방 조건](src/scripting/managed/S8.Titles/assets/title-conditions.csv), [보주 강화](src/scripting/managed/S8.Titles/assets/title-jewel-effects.csv), [전법 강화](src/scripting/managed/S8.Titles/assets/title-tactic-effects.csv)로 나뉩니다.

## 개발용 빌드와 시험

저장소에 코드를 올리는 협업자는 먼저 [협업자 수칙](CONTRIBUTING.md)을 읽어 주세요.

Visual Studio 2026, `MSVC v145`, `Windows SDK 10.0.26100.0`, `.NET 10 SDK`를 사용합니다. 개발자용 파워셸에서 다음 명령으로 게임 연동 모듈을 빌드합니다.

```powershell
git clone --recurse-submodules https://github.com/KamaeL-401/S8ModManager.git
Set-Location S8ModManager
msbuild src/scripting/S8.Scripting.Native.vcxproj /m /p:Configuration=Release /p:Platform=x64
```

시험은 Debug 구성으로 실행합니다.

```powershell
msbuild src/scripting/S8.Scripting.Native.vcxproj /m /p:Configuration=Debug /p:Platform=x64
msbuild tests/S8.ModManager.Tests.vcxproj /p:Configuration=Debug /p:Platform=x64
.\out\x64\Debug\S8.ModManager.Tests.exe
dotnet run --project tests/scripting/S8.Scripting.Smoke.csproj -- out\x64\Debug
```

게임 연동 실패 기록은 `scripts\mod_manager.log`에, 불러온 모듈 목록과 게임 코드 변경 내역은 `scripts\module_watch.txt`에 남습니다. 직전 실행 기록은 `scripts\module_watch-prev.txt`에서 확인할 수 있습니다.

## 법적 고지

**원작과의 관계**

S8ModManager와 풍운은 코에이 테크모 게임즈가 제작하거나 공식 지원하는 제품이 아닙니다. [삼국지 8 리메이크 파워업키트](https://www.gamecity.ne.jp/game/25650.html)의 저작권은 코에이 테크모 게임즈에 있으며, 상표와 개별 자료의 권리는 각 권리자에게 있습니다. 게임은 별도로 준비해야 하며, 이 저장소는 원작 자료의 복제·재배포 권한을 부여하지 않습니다.

**저장소의 이용 조건**

[설치 프로그램의 안내문](installer/License.rtf)은 설치·제거와 사용 시 주의사항을 설명합니다. 이 저장소 전체에 적용되는 별도의 이용 허락은 명시되어 있지 않습니다. 소스 코드나 자료를 수정해 배포하려면 해당 파일의 이용 조건과 권리자의 허락 범위를 확인하세요. [깃허브의 저장소 이용 허락 안내](https://docs.github.com/ko/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)

**외부 코드와 자료**

외부 구성 요소에는 각각의 저작권 표시와 이용 조건이 적용됩니다.

- [MinHook](https://github.com/KamaeL-401/minhook/blob/9fbd087432700d73fc571118d6a9697a36443d88/LICENSE.txt) · [nlohmann/json](https://github.com/nlohmann/json/blob/55f93686c01528224f448c19128836e7df245f72/LICENSE.MIT) · [ownership_cpp](https://github.com/29thnight/ownership_cpp/blob/3574d238d8000fb21825e5391047da7337ac7529/LICENSE) · [MoonSharp](https://github.com/moonsharp-devs/moonsharp/blob/7b2e3e4b981ebae1e78a1c3c2e936d461d1ef105/LICENSE)
- [Dear ImGui](third_party/imgui/LICENSE.txt) · [meshoptimizer](third_party/meshoptimizer/LICENSE.md) · [AMD FidelityFX Super Resolution](third_party/fsr1/license.txt)
