const fs = require('node:fs/promises');
const path = require('node:path');
const vscode = require('vscode');

function activate(context) {
    context.subscriptions.push(
        vscode.commands.registerCommand('s8ModTools.createLuaMod', () => createMod(createLuaMod)),
        vscode.commands.registerCommand('s8ModTools.createCSharpMod', () => createMod(createCSharpMod)));
}

// The steps both commands share: game folder, name, ID and author, then the kind's own files.
async function createMod(create) {
    try {
        const folders = await vscode.window.showOpenDialog({
            canSelectFiles: false,
            canSelectFolders: true,
            openLabel: '게임 폴더 선택',
            title: 'SAN8RPK.exe가 있는 폴더를 선택하세요',
        });
        if (!folders)
            return;

        const gameDirectory = folders[0].fsPath;
        const requiredFiles = ['SAN8RPK.exe', 'scripts/S8.Scripting.dll', 'scripts/S8.Scripting.Host.dll'];

        for (const file of requiredFiles) {
            const stat = await fs.stat(path.join(gameDirectory, file), { throwIfNoEntry: false });
            if (!stat?.isFile())
                throw new Error(`게임 폴더에 ${file} 파일이 없습니다. 모드 매니저를 먼저 설치하세요.`);
        }

        const name = (await vscode.window.showInputBox({
            title: '게임에 표시할 모드 이름',
            validateInput: value => value.trim().length > 0 && value.trim().length <= 64
                ? undefined : '1~64자로 입력하세요.',
        }))?.trim();
        if (!name)
            return;

        const id = await vscode.window.showInputBox({
            title: '모드 ID',
            placeHolder: 'my.hello',
            validateInput: value => /^[a-z][a-z0-9-]*(\.[a-z0-9-]+)+$/.test(value) && value.length <= 64
                ? undefined : 'my.hello처럼 소문자로 시작하고 점으로 구분하세요.',
        });
        if (!id)
            return;

        // Optional: shown in the in-game mod list. Cancel (undefined) stops; empty skips.
        const authorInput = await vscode.window.showInputBox({
            title: '작성자 (비워 두어도 됩니다)',
            validateInput: value => value.trim().length <= 64 ? undefined : '64자 이하로 입력하세요.',
        });
        if (authorInput === undefined)
            return;

        await create(path.join(gameDirectory, 'scripts', 'mods', id), id, name, authorInput.trim());
    } catch (error) {
        await vscode.window.showErrorMessage(`S8 모드 만들기 실패 — ${error.message}`);
    }
}

async function createCSharpMod(modDirectory, id, name, author) {
    const project = `<Project Sdk="Microsoft.NET.Sdk">
  <!-- 게임이 source 폴더를 직접 빌드합니다. 이 파일은 편집기의 자동 완성용입니다. -->
  <PropertyGroup>
    <TargetFramework>net10.0</TargetFramework>
    <Nullable>enable</Nullable>
    <ImplicitUsings>enable</ImplicitUsings>
  </PropertyGroup>
  <ItemGroup>
    <Reference Include="S8.Scripting">
      <HintPath>../../S8.Scripting.dll</HintPath>
      <Private>false</Private>
    </Reference>
  </ItemGroup>
</Project>
`;
    const source = `using S8.Scripting;

namespace S8.Generated;

// ${name}
// 고친 뒤 저장하고 게임의 편집 메뉴를 다시 열면 바로 반영됩니다.
// 쓸 수 있는 것: 저장소의 docs/Mod_Authoring.md 2장과 7장.
public sealed class Mod : ScriptMod
{
    private UiScene? scene;

    protected override void OnLoad()
    {
        // 시작 화면 편집 메뉴: 창 띄우기
        AddMenu(MenuSurface.TitleEdit, ${JSON.stringify(name)}, ShowGreeting);

        // 게임 안 편집 메뉴: 주인공에게 금 1000
        AddMenu(MenuSurface.InGameEdit, ${JSON.stringify(name + ' — 금 1000')}, () => World.PlayerOfficer.Gold += 1000);

        // 달이 바뀔 때마다 불립니다.
        World.MonthChanged += month => { /* month.Current.Year, month.Current.Month */ };
    }

    private void ShowGreeting()
    {
        scene = new UiScene();
        scene.Create("Greeting").Show(DialogKind.Message, ${JSON.stringify(name)},
            [new UiRow(0, "확인", "모드가 동작합니다.")]);
    }

    // 게임 창이 모두 닫히면 창 자원을 정리합니다.
    protected override void OnUiClosed()
    {
        scene?.Dispose();
        scene = null;
    }
}
`;
    await makeModDirectory(modDirectory, id);
    const sourceDirectory = path.join(modDirectory, 'source');
    await fs.mkdir(sourceDirectory);

    const sourcePath = path.join(sourceDirectory, 'Mod.cs');
    await Promise.all([
        fs.writeFile(sourcePath, source),
        fs.writeFile(path.join(modDirectory, `${id}.csproj`), project),
    ]);
    await writeManifest(modDirectory, {
        id, name, ...(author && { author }), version: '0.1.0', apiVersion: 23,
        runtime: 'jit', entry: `${id}.dll`, type: 'S8.Generated.Mod',
    });
    await finish(modDirectory, sourcePath,
        '모드를 만들었습니다. 게임의 시작 화면에서 편집 메뉴를 다시 열면 사용할 수 있습니다. (.NET 10 x64 Runtime 필요)');
}

// The Lua runtime (S8.LuaHost and MoonSharp) ships inside this extension and is
// copied next to main.lua: every Lua mod loads its own copy.
const luaRuntime = ['S8.LuaHost.dll', 'S8.LuaHost.deps.json', 'MoonSharp.Interpreter.dll'];

async function createLuaMod(modDirectory, id, name, author) {
    const runtimeDirectory = path.join(__dirname, 'lua');
    for (const file of luaRuntime) {
        const stat = await fs.stat(path.join(runtimeDirectory, file), { throwIfNoEntry: false });
        if (!stat?.isFile())
            throw new Error(`확장에 Lua 실행 파일 ${file} 이 없습니다. 확장을 다시 설치하세요.`);
    }

    const script = `-- ${name}
-- 쓸 수 있는 것: 저장소의 docs/Mod_Authoring.md 1장. 고친 뒤에는 게임을 다시 켭니다.
-- 오류와 log() 는 이 폴더의 lua.log 에 남습니다.

-- 게임 안 편집 메뉴에 항목을 더합니다. 누르면 주인공에게 금 1000.
menu.add("in_game_edit", ${JSON.stringify(name)}, function()
  local me = game.player
  me.gold = me.gold + 1000
  log("지금 금: " .. me.gold)
end)

-- 달이 바뀔 때마다 불립니다.
events.on("month_changed", function(date)
  log(date.year .. "년 " .. date.month .. "월")
end)

-- 기재 효과: 쓰려면 주석을 풉니다. 어느 기재의 어느 칸에 얼마의 값으로 넣을지는
-- 게임 안 기재 편집기에서 고릅니다. id 를 고정해 두면 이름을 바꿔도 연결이 유지됩니다.
-- effect "부상병 회복" {
--   id = "${id}.heal",
--   description = "턴이 끝날 때 부상병의 {value}%를 회복한다, 단 최대 3000",
--   turn_end = function(unit, value)
--     if unit:heal(unit.wounded * value / 100, 3000) > 0 then
--       return "부상병을 치료하라!"
--     end
--   end,
-- }

-- 배경 바꾸기: 쓰려면 주석을 풉니다. 번호를 돌려주면 그 배경, nil 이면 원래 배경.
-- events.on("background", function(e)
--   if e.scene == "talk" and e.month >= 10 then
--     return nil
--   end
-- end)
`;
    await makeModDirectory(modDirectory, id);
    const scriptPath = path.join(modDirectory, 'main.lua');
    await Promise.all([
        fs.writeFile(scriptPath, script),
        ...luaRuntime.map(file => fs.copyFile(path.join(runtimeDirectory, file), path.join(modDirectory, file))),
    ]);
    await writeManifest(modDirectory, {
        id, name, ...(author && { author }), version: '0.1.0', apiVersion: 23,
        runtime: 'jit', entry: 'S8.LuaHost.dll', type: 'S8.LuaHost.LuaMod',
    });
    await finish(modDirectory, scriptPath,
        '모드를 만들었습니다. 게임을 다시 켜고 게임 안 편집 메뉴에서 확인하세요.');
}

async function makeModDirectory(modDirectory, id) {
    await fs.mkdir(path.dirname(modDirectory), { recursive: true });
    try {
        await fs.mkdir(modDirectory);
    } catch (error) {
        if (error.code === 'EEXIST')
            throw new Error(`이미 있는 모드 폴더입니다. 다른 ID를 사용하세요. (${id})`);
        throw error;
    }
}

// The game discovers the mod as soon as its manifest exists, so it is written last.
async function writeManifest(modDirectory, manifest) {
    const pendingManifest = path.join(modDirectory, 'mod.json.tmp');
    await fs.writeFile(pendingManifest, JSON.stringify(manifest, null, 2) + '\n');
    await fs.rename(pendingManifest, path.join(modDirectory, 'mod.json'));
}

async function finish(modDirectory, mainFile, message) {
    const open = await vscode.window.showInformationMessage(message, '모드 폴더 열기');
    if (open)
        await vscode.commands.executeCommand('vscode.openFolder', vscode.Uri.file(modDirectory), true);
    else
        await vscode.window.showTextDocument(vscode.Uri.file(mainFile));
}

module.exports = { activate };
