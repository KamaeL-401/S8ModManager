"use strict";
// 시설 아이콘 열 벌 바꾸기 시험: 시설 번호마다 원판·글자·빛 테두리 조각을 모드 G1T 로 바꾼다.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const at = rva => base.add(rva);
const loadPicture = new NativeFunction(at(0x78E8D0), "pointer", ["pointer", "pointer", "int", "int"]);
const setResource = new NativeFunction(at(0xAADB20), "void", ["pointer", "pointer", "pointer", "uint8"]);
const isOwnHome = new NativeFunction(at(0x17ABB60), "uint8", ["pointer"]); // 참이면 자택, 거짓이면 여관(0x1603870 과 같음)
const setPartText = new NativeFunction(at(0x1D17190), "void", ["pointer", "int", "pointer", "int"]);
const EMPTY = Memory.alloc(4); // 빈 UTF-16 글자열
const FORCE_LETTER_PART = 0x29; // 궁성(2) 아이콘에만 세력 앞글자를 적는 글자 부품
const [S00, S02, S03] = [0x219EDA0, 0x219EDA8, 0x219EDB0].map(a => at(a).readPointer());
const str = s => Memory.allocUtf8String(s);
const SLOTS = [
    [S00, "text-normal"], [S02, "text-hi"], [S03, "text-dim"],
    [str("030_btn_shisetsu_base_0"), "base-normal"],
    [str("030_btn_shisetsu_base_1"), "base-hi"], [str("030_btn_shisetsu_base_2"), "base-hi"],
    [str("030_btn_shisetsu_base_4"), "base-hi"],
    [str("030_btn_shisetsu_base_3"), "base-dim"], [str("030_btn_shisetsu_base_5"), "base-dim"],
    [str("030_btn_shisetsu_base_1_frame"), "frame-gold"], [str("030_btn_shisetsu_base_4_frame"), "frame-gold"],
    [str("030_btn_shisetsu_base_5_frame"), "frame-white"],
];
const SET_OF = { 2: "palace", 3: "farm", 4: "market", 5: "camp", 6: "workshop", 7: "gate", 8: "tavern", 10: "shrine" };
const pictures = {}, atlases = {}, done = new Set();
let ready = false, applied = 0;

function setFor(facility, city) {
    if (facility === 9) return isOwnHome(city) ? "residence" : "inn";
    return SET_OF[facility];
}
function atlas(key) {
    if (atlases[key]) return atlases[key];
    const p = pictures[key];
    if (!p) return null;
    const s = Memory.alloc(0x20);
    s.writePointer(at(0x271FA68)); s.add(8).writePointer(p[0]);
    s.add(0x10).writeU64(p[1]); s.add(0x18).writeU64(0);
    return (atlases[key] = loadPicture(at(0x2EA6880).readPointer(), s, 0, 0x7fffffff));
}
function apply(icon, facility, city, why) {
    const set = setFor(facility, city);
    if (!set || icon.isNull()) return;
    const ctxFn = new NativeFunction(icon.readPointer().add(0x190).readPointer(), "pointer", ["pointer"]);
    const ctx = ctxFn(icon).add(0x10).readPointer();
    let n = 0;
    for (const [name, key] of SLOTS) {
        const a = atlas(set + "/" + key);
        if (a) { setResource(ctx, name, a.add(0x28), 1); n++; }
    }
    if (facility === 2) setPartText(icon.add(0x140), FORCE_LETTER_PART, EMPTY, 1);
    done.add(icon.toString());
    if (++applied <= 30) send({ event: "icon-applied", why, facility, set, slots: n, icon: icon.toString() });
}
Interceptor.attach(at(0x1603870), {
    onEnter(a) { this.icon = a[0]; this.city = a[1]; this.f = a[2].toInt32() & 0xFF; },
    onLeave() {
        if (!ready) return;
        try { apply(this.icon, this.f, this.city, "rebuild"); } catch (e) { send({ event: "apply-error", message: String(e) }); }
    },
});
// 붙자마자 보이는 판마다 한 번(게임 화면 스레드에서).
Interceptor.attach(at(0x1600E60), {
    onEnter(a) {
        if (!ready) return;
        const p = a[0], icon = p.add(0x1E0).readPointer();
        if (icon.isNull() || done.has(icon.toString())) return;
        try { apply(icon, p.add(0x294).readU8(), p.add(0x280).readPointer(), "now"); } catch (e) { send({ event: "apply-error", message: String(e) }); }
    },
});
function onPicture(m, data) {
    const bytes = Memory.alloc(data.byteLength); bytes.writeByteArray(data);
    pictures[m.key] = [bytes, data.byteLength];
    if (m.last) { ready = true; send({ event: "pictures-ready", count: Object.keys(pictures).length }); }
    recv("picture", onPicture);
}
recv("picture", onPicture);
send({ event: "icon-sets-loaded" });
