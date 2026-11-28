"use strict";
// 시설 아이콘 두 겹 바꾸기 시험: 시장(시설 4) 아이콘의 원판 조각과 상징·글자 조각을 상태별 모드 G1T 로 바꾼다.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const at = rva => base.add(rva);
const loadPicture = new NativeFunction(at(0x78E8D0), "pointer", ["pointer", "pointer", "int", "int"]);
const setResource = new NativeFunction(at(0xAADB20), "void", ["pointer", "pointer", "pointer", "uint8"]);
const [S00, S02, S03] = [0x219EDA0, 0x219EDA8, 0x219EDB0].map(a => at(a).readPointer());
const str = s => Memory.allocUtf8String(s);
// 조각 이름 → 그림 열쇠. 원판 상태 짝은 원본 색으로 짐작(갈색=보통, 주황=강조, 회색=흐림).
const SLOTS = [
    [S00, "text-normal"], [S02, "text-hi"], [S03, "text-dim"],
    [str("030_btn_shisetsu_base_0"), "base-normal"],
    [str("030_btn_shisetsu_base_1"), "base-hi"], [str("030_btn_shisetsu_base_2"), "base-hi"],
    [str("030_btn_shisetsu_base_4"), "base-hi"],
    [str("030_btn_shisetsu_base_3"), "base-dim"], [str("030_btn_shisetsu_base_5"), "base-dim"],
];
const ONLY = (globalThis.ONLY_TEXT === true);
const TARGET = 4;
const pictures = {}, atlases = {};
let pending = false, applied = 0, slotsInUse = SLOTS;

function stream(bytes, length) {
    const s = Memory.alloc(0x20);
    s.writePointer(at(0x271FA68)); s.add(8).writePointer(bytes);
    s.add(0x10).writeU64(length); s.add(0x18).writeU64(0);
    return s;
}
function loadAll() {
    for (const k in pictures) {
        if (atlases[k]) continue;
        const [bytes, length] = pictures[k];
        atlases[k] = loadPicture(at(0x2EA6880).readPointer(), stream(bytes, length), 0, 0x7fffffff);
    }
}
function apply(icon, why) {
    if (icon.isNull()) return;
    const ctxFn = new NativeFunction(icon.readPointer().add(0x190).readPointer(), "pointer", ["pointer"]);
    const ctx = ctxFn(icon).add(0x10).readPointer();
    const done = [];
    for (const [name, key] of slotsInUse) {
        if (!atlases[key]) continue;
        setResource(ctx, name, atlases[key].add(0x28), 1);
        done.push(name.readCString());
    }
    if (++applied <= 10) send({ event: "icon-applied", why, icon: icon.toString(), names: done });
}
Interceptor.attach(at(0x1603870), {
    onEnter(a) { this.icon = a[0]; this.f = a[2].toInt32() & 0xFF; },
    onLeave() { if (this.f === TARGET) { try { loadAll(); apply(this.icon, "rebuild"); } catch (e) { send({ event: "apply-error", message: String(e) }); } } },
});
Interceptor.attach(at(0x1600E60), {
    onEnter(a) {
        if (!pending) return;
        const p = a[0];
        if (p.add(0x294).readU8() !== TARGET) return;
        pending = false;
        try { loadAll(); apply(p.add(0x1E0).readPointer(), "now"); } catch (e) { send({ event: "apply-error", message: String(e) }); }
    },
});
function onPicture(m, data) {
    const bytes = Memory.alloc(data.byteLength); bytes.writeByteArray(data);
    pictures[m.key] = [bytes, data.byteLength];
    send({ event: "picture-received", key: m.key, size: data.byteLength });
    if (m.last) pending = true;
    recv("picture", onPicture);
}
recv("slots", function onSlots(m) {
    slotsInUse = SLOTS.concat(m.list.map(([n, k]) => [str(n), k]));
    send({ event: "slots", extra: m.list });
});
recv("picture", onPicture);
send({ event: "icon-layers-loaded" });
