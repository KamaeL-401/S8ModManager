import { access, readFile } from "node:fs/promises";
import { createRequire } from "node:module";
import { homedir } from "node:os";
import { join } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

const root = fileURLToPath(new URL("../../", import.meta.url));
const gameDir = join(root, "out", "scheme-battle-test", "game");
const exe = join(gameDir, "SAN8RPK.exe");
const verify = process.argv.includes("--verify");
const missions = process.argv.includes("--missions");
const cityEntry = missions || process.argv.includes("--city-entry");
const selectPlayer = missions || process.argv.includes("--select-player");
if (selectPlayer && !cityEntry) throw new Error("--select-player는 --city-entry와 함께 사용하세요.");
if (verify && cityEntry)
    throw new Error("--city-entry는 플레이어가 직접 시작하는 도시 시험입니다. 두 모드 중 하나를 선택하세요.");
const resolveModule = createRequire(join(process.env.REA_DIRECTORY || join(homedir(), "Downloads", "rea"), "package.json"));
const { getLocalDevice } = await import(pathToFileURL(resolveModule.resolve("frida")));
await Promise.all([exe, join(root, "out/city52/middle-map-runtime-test.js"),
    join(root, "out/city52/city52-art/game/road52.g1t")].map(path => access(path)));
const device = await getLocalDevice();
if ((await device.enumerateProcesses()).some(p => /^SAN8R(PK)?\.exe$/i.test(p.name)))
    throw new Error("실행 중인 삼국지 8을 종료한 뒤 테스트 게임을 열 수 있습니다.");
const source = await readFile(new URL("start-game.js", import.meta.url), "utf8");
const pid = await device.spawn(exe, {cwd: gameDir, env: {SteamAppId: "2288150", SteamGameId: "2288150"}});
let resumed = false;
try {
    const session = await device.attach(pid);
    const detached = new Promise(resolve => session.detached.connect(resolve));
    const script = await session.createScript(
        "globalThis.s8InteractiveTest = " + !verify + ";\n" +
        "globalThis.s8ObserveCityEntry = " + cityEntry + ";\n" +
        "globalThis.s8CityMissions = " + missions + ";\n" +
        "globalThis.s8SelectPlayer = " + selectPlayer + ";\n" + source);
    script.message.connect(message => {
        if (message.type === "send") console.log(JSON.stringify(message.payload));
        else console.error(JSON.stringify(message));
    });
    await script.load();
    await device.resume(pid);
    resumed = true;
    await detached;
} finally {
    if (!resumed) await device.kill(pid);
}
