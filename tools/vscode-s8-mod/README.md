# S8 Mod Tools

삼국지 8 REMAKE with 파워업키트의 S8ModManager API 21용 모드 제작 도구입니다.

1. VS Code 명령 팔레트에서 **Install from VSIX...**를 실행해 패키지를 설치합니다.
2. 명령 팔레트에서 **S8: 새 모드 만들기**를 실행합니다.
3. 모드 매니저가 설치된 게임 폴더를 선택하고 모드 이름과 ID를 입력한 뒤, 모드 종류(Lua 또는 C#)를 고릅니다.
4. C# 모드는 실행 중인 게임에서 **시작 화면 → 편집**을 열고 입력한 이름의 메뉴를 누릅니다. 편집 화면이 이미 열려 있다면 닫았다가 다시 엽니다.

모드는 `scripts/mods/<id>`에 만들어집니다. `source/Mod.cs`에서 인사 문구를 바꿔 동작을 확인할 수 있습니다. 게임의 JIT 로더가 소스를 컴파일합니다. 함께 생성되는 프로젝트는 VS Code에서 C# 자동완성 및 오류 표시를 사용하기 위한 것입니다.

Lua 모드는 `scripts/mods/<id>`에 `main.lua`와 Lua 실행 파일(`S8.LuaHost.dll`, `S8.LuaHost.deps.json`, `MoonSharp.Interpreter.dll`)이 만들어집니다. 처음 만든 `main.lua`는 게임 안 편집 메뉴에 금 1000을 주는 항목을 넣습니다. `main.lua`를 고친 뒤에는 게임을 다시 켭니다.

## 포장

`pack.ps1`을 실행하면 `S8.LuaHost`를 Release로 빌드해 `lua/`에 넣고 `out/`에 VSIX를 만듭니다.
