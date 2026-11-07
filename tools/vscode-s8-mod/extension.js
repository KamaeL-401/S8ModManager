const fs = require('node:fs/promises');
const path = require('node:path');
const vscode = require('vscode');

function activate(context) {
    context.subscriptions.push(vscode.commands.registerCommand('s8ModTools.createMod', async () => {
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
                    throw new Error(`게임 폴더에 ${file} 파일이 없습니다.`);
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
            const author = authorInput.trim();

            const kind = await vscode.window.showQuickPick([
                { label: 'Lua', description: '값 바꾸기와 기재 효과. main.lua 하나로 만듭니다.', lua: true },
                { label: 'C#', description: '창 띄우기와 큰 게임 자료 다루기.', lua: false },
            ], { title: '모드 종류' });
            if (!kind)
                return;

            const modDirectory = path.join(gameDirectory, 'scripts', 'mods', id);
            if (kind.lua) {
                await createLuaMod(modDirectory, id, name, author);
                return;
            }
            const manifest = {
                id, name, ...(author && { author }), version: '0.1.0', apiVersion: 21,
                runtime: 'jit', entry: `${id}.dll`, type: 'S8.Generated.Mod',
            };
            const project = `<Project Sdk="Microsoft.NET.Sdk">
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

public sealed class Mod : ScriptMod
{
    private UiScene? scene;

    protected override void OnLoad() =>
        AddMenu(MenuSurface.TitleEdit, ${JSON.stringify(name)}, Open);

    private void Open()
    {
        scene = new UiScene();
        scene.Create("Hello").Show(DialogKind.Message, ${JSON.stringify(name)},
            [new UiRow(0, "확인", "안녕하세요.")]);
    }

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
            await writeManifest(modDirectory, manifest);
            await finish(modDirectory, sourcePath,
                '모드를 만들었습니다. 게임의 시작 화면에서 편집 메뉴를 다시 열면 사용할 수 있습니다.');
        } catch (error) {
            await vscode.window.showErrorMessage(`S8 모드 만들기 실패 — ${error.message}`);
        }
    }));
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
-- 쓸 수 있는 것은 저장소의 docs/Mod_Authoring.md 1장을 보세요. 고친 뒤에는 게임을 다시 켭니다.

menu.add("in_game_edit", ${JSON.stringify(name)}, function()
  local me = game.player
  me.gold = me.gold + 1000
  log("지금 금: " .. me.gold)
end)

-- 기재 효과. 게임 안 기재 편집기의 효과 칸에서 골라 값과 함께 넣습니다.
-- effect "부상병 회복" {
--   description = "턴이 끝날 때 부상병의 {value}%를 회복한다, 단 최대 3000",
--   turn_end = function(unit, value)
--     if unit:heal(unit.wounded * value / 100, 3000) > 0 then
--       return "부상병을 치료하라!"
--     end
--   end,
-- }
`;
    await makeModDirectory(modDirectory, id);
    const scriptPath = path.join(modDirectory, 'main.lua');
    await Promise.all([
        fs.writeFile(scriptPath, script),
        ...luaRuntime.map(file => fs.copyFile(path.join(runtimeDirectory, file), path.join(modDirectory, file))),
    ]);
    await writeManifest(modDirectory, {
        id, name, ...(author && { author }), version: '0.1.0', apiVersion: 21,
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
