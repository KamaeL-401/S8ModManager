# S8ModManager

삼국지 8 REMAKE with 파워업키트용 모드 매니저입니다. C# 모드를 JIT(라이브 코딩)나 NativeAOT로 불러와 게임 고유 UI에 붙입니다.

치트 오버레이([S8RPKCheats](https://github.com/29thnight/S8RPKCheats))와는 따로 설치하는 별도 제품입니다. 치트는 모드 매니저를 불러오지 않고, 모드 매니저도 치트 DLL에 기대지 않습니다.

## 설치 준비

[Microsoft 공식 다운로드](https://dotnet.microsoft.com/ko-kr/download/dotnet/10.0)에서 **.NET 10 Desktop Runtime (Windows x64)**을 설치하면 모드매니저와 풍운 에디터를 함께 사용할 수 있습니다. 이미 같은 데스크톱 런타임이 설치되어 있다면 다시 설치할 필요가 없습니다.

## 구조

- C++ 네이티브 DLL(`xinput1_4.dll`)은 게임 기능을 API로 노출하는 일만 맡습니다. 게임 논리는 C# 모드에 둡니다.
- `src/scripting`: 네이티브 DLL(대리 진입, 후킹, 엔진 API, 모드 적재기)과 C# SDK·호스트·모드.
- `src/game`, `src/domain`, `src/platform/windows`: S8RPKCheats에서 복사한 보주 후킹·메모리 접근 코드. 경로를 원래대로 두어 `#include`를 바꾸지 않았습니다.
- `third_party`: MinHook, nlohmann/json, ownership_cpp 하위 모듈.

## 설치

`out\x64\<구성>`의 `xinput1_4.dll`, `nethost.dll`, `scripts` 폴더를 게임 실행 파일과 같은 폴더에 복사합니다. 게임이 XInput을 서수 2·3번으로 불러오므로 대리 DLL은 시스템 DLL의 서수를 그대로 유지합니다.

## 모드

게임 진행에 연결된 모드 상태는 원본 저장 파일 옆의 `.s8mods.bin` 파일에 압축 저장합니다. 이 파일도 스팀 클라우드의 동기화 대상입니다. 기존 `.s8mods` 파일은 새 파일이 없을 때 읽으며, 다음 저장부터 새 형식으로 기록합니다. 저장 파일을 직접 옮길 때는 원본과 모드 파일을 함께 옮겨야 합니다. 스팀 클라우드는 게임 전체에 천만 바이트의 한도가 있어 오래된 저장 파일이 동기화 대상에서 제외될 수 있습니다.

평정실 진입, 월간 상신·결재, 도시 목표·AI 위임은 `s8.council-strategy`에서 제공합니다. 기재·보주 편집과 별도로 모드 관리에서 켜고 끌 수 있습니다. Debug 빌드는 이 모드를 `scripts/mods/s8.council-strategy`에 생성합니다. 진단 플래그와 로그도 이 모드 폴더를 사용합니다.

풍운(`s8.pungun`)은 이 모드 매니저로 만들 수 있는 기술을 모두 담은 대표 모드입니다. 13PK식 위명(칭호)을 중심으로 합니다. 사당의 위명 메뉴에서 계통별 위명을 고르고, 무장정보의 위명 탭에서 현재 위명·활성화 효과·군령·전술을 봅니다. 조정할 수 있는 표는 `scripts\mods\s8.pungun\assets\data`에 있습니다. 자산은 종류별로 `data`(표), `textures`(그림), `models`(모형·묶음), `shaders`, `sounds`에 나뉩니다. 이전 이름(`s8.titles`) 폴더가 남아 있으면 지워야 두 번 불러오지 않습니다.

- `title-conditions.csv`: 위명별 개방조건(명성 점수, 무명·문명·악명, 소지금, 특기, 보주 개수, 단기접전 승리, 필수보주). 빈칸과 0은 조건 없음입니다.
- `title-jewel-effects.csv`: 위명 효과가 키우는 보주(효과, 보주, 효과종류, 비율). 주인공 위명에 그 효과가 있으면 같은 보주 트리에서 지정한 종류의 수치형 보주를 키웁니다.
- `title-tactic-effects.csv`: 위명 효과가 키우는 전법(효과, 전법줄, 티어, 비율). 전법줄은 병종(네 병종 공통)·보병·기병·궁병·함선·군략·보조·둔갑, 티어는 무장정보 전법 표에서 왼쪽부터 1~5입니다.

모드를 만드는 방법과 쓸 수 있는 기능은 [모드 제작 안내](docs/Mod_Authoring.md)에 있습니다.

- 모드는 `scripts\mods\<폴더>\mod.json`으로 선언합니다. `runtime`은 `jit` 또는 `aot`입니다.
- 같은 `id`의 모드가 여러 개면 하나만 적용합니다. 버전이 높은 쪽, 버전이 같으면 JIT 쪽입니다.
- 선택 항목: `apiVersion`(요구 엔진 API 버전, 다르면 건너뜀), `dependencies`(`{"모드 id": "최소 버전"}`), `conflicts`(같이 켤 수 없는 모드 id 배열).
- `scripts\mods.json`이 켜기·끄기와 적재 순서를 정합니다. 없으면 만들고, 새 모드는 켜진 상태로 끝에 덧붙입니다. 형식이 틀리면 고치지 않고 모든 모드를 켜진 것으로 봅니다.
  ```json
  { "version": 1, "mods": [ { "id": "s8.editors", "enabled": true } ] }
  ```
- 적재 규칙: 꺼진 모드, API 버전이 다른 모드, 필요한 모드가 없거나 버전이 낮은 모드는 건너뜁니다(연쇄 적용). 충돌하면 순서가 앞선 쪽만 적용합니다. 의존 모드는 항상 먼저 불러오고, 의존이 순환하면 모두 건너뜁니다. 건너뛴 이유는 `scripts\mod_manager.log`가 아니라 디버그 출력에 남습니다.
- 모드는 기본적으로 자기 폴더에만 씁니다. 자산은 `assets\`에서 읽고, 저장 파일(예: `san8r_traits_config.json`, `S8.Editors.jewels.json`)은 모드 폴더에 씁니다. 예외는 하나입니다. 게임 폴더에 `hid.dll`(종합 치트 모드)이 있으면 기재 편집은 치트와 같은 `san8r_traits_config.json`을 게임 폴더에서 읽고 씁니다. 음성 설정은 치트가 모르는 값이라 모드 폴더의 `san8r_trait_voices.json`에 따로 씁니다.
- 0.0.1(`s8.editors`)은 기재 편집과 보주 편집만 포함합니다. 다른 기능은 Release 빌드에서 제외합니다.
- AOT판: `dotnet publish src/scripting/managed/S8.GameScripts -c Release -r win-x64 -p:PublishAot=true -o <게임>\scripts\mods\s8.editors.aot`

## 빌드

Visual Studio 2026, MSVC v145, Windows SDK 10.0.26100.0, .NET 10 SDK를 사용합니다.

```powershell
git clone --recurse-submodules <저장소>
msbuild src/scripting/S8.Scripting.Native.vcxproj /m /p:Configuration=Release /p:Platform=x64
```

시험:

```powershell
msbuild tests/S8.ModManager.Tests.vcxproj /p:Configuration=Debug /p:Platform=x64
out\x64\Debug\S8.ModManager.Tests.exe
dotnet run --project tests/scripting/S8.Scripting.Smoke.csproj -- out\x64\Debug
```

후킹에 실패하면 `scripts\mod_manager.log`에 실패한 주소와 상태값을 남깁니다.

게임에 올라온 DLL 목록과, 다른 DLL이 게임 코드·들여오기 표·Direct3D 함수표를 바꾼 자리는 `scripts\module_watch.txt`에 남깁니다(지난 실행은 `module_watch-prev.txt`). 기록만 하고 되돌리지 않으며, 버그 신고에 앞부분이 함께 갑니다.
