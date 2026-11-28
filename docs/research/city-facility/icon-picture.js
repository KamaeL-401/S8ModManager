"use strict";
// 시설 아이콘 그림 바꾸기 시험: 시장(시설 4) 아이콘의 그림 칸 셋을 모드 G1T 로 바꾼다.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const at = rva => base.add(rva);
const loadPicture = new NativeFunction(at(0x78E8D0), "pointer", ["pointer", "pointer", "int", "int"]);
const setResource = new NativeFunction(at(0xAADB20), "void", ["pointer", "pointer", "pointer", "uint8"]);
const SLOT_NAMES = [0x219EDA0, 0x219EDA8, 0x219EDB0].map(a => at(a).readPointer());
const TARGET = 4;           // 시장
let bytes = NULL, length = 0, atlas = NULL, pending = false, applied = 0;

function load() {
    if (!atlas.isNull() || bytes.isNull()) return;
    const stream = Memory.alloc(0x20);
    stream.writePointer(at(0x271FA68)); stream.add(8).writePointer(bytes);
    stream.add(0x10).writeU64(length); stream.add(0x18).writeU64(0);
    atlas = loadPicture(at(0x2EA6880).readPointer(), stream, 0, 0x7fffffff);
    send({ event: "picture-loaded", atlas: atlas.toString() });
}

function apply(icon, why) {
    if (atlas.isNull() || icon.isNull()) return;
    const ctxFn = new NativeFunction(icon.readPointer().add(0x190).readPointer(), "pointer", ["pointer"]);
    const ctx = ctxFn(icon).add(0x10).readPointer();
    for (const name of SLOT_NAMES) setResource(ctx, name, atlas.add(0x28), 1);
    if (++applied <= 10) send({ event: "icon-applied", why, icon: icon.toString(), names: SLOT_NAMES.map(n => n.readCString()) });
}

// 게임이 아이콘 그림을 다시 정할 때마다 뒤에서 덮는다.
Interceptor.attach(at(0x1603870), {
    onEnter(a) { this.icon = a[0]; this.f = a[2].toInt32() & 0xFF; },
    onLeave() { if (this.f === TARGET) { try { load(); apply(this.icon, "rebuild"); } catch (e) { send({ event: "apply-error", message: String(e) }); } } },
});
// 붙자마자 지금 시장 판에 한 번(게임 화면 스레드에서).
Interceptor.attach(at(0x1600E60), {
    onEnter(a) {
        if (!pending) return;
        const p = a[0];
        if (p.add(0x294).readU8() !== TARGET) return;
        pending = false;
        try { load(); apply(p.add(0x1E0).readPointer(), "now"); } catch (e) { send({ event: "apply-error", message: String(e) }); }
    },
});
recv("picture", function (m, data) {
    bytes = Memory.alloc(data.byteLength); length = data.byteLength;
    bytes.writeByteArray(data);
    pending = true;
    send({ event: "picture-received", size: data.byteLength });
});
send({ event: "icon-picture-loaded" });
