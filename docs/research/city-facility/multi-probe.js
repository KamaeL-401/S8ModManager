"use strict";
// 시설 판을 모드가 직접 더 만들어 보는 시험. 빈 판(시설 1) + 새로 만든 판 둘.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const at = rva => base.add(rva);
const uiSystem = new NativeFunction(at(0x14ED0), "pointer", []);
const layoutCtor = new NativeFunction(at(0x1EDE250), "pointer", ["pointer"]);
const panelInit = new NativeFunction(at(0x1601600), "void", ["pointer", "pointer", "pointer", "pointer"]);
const copyCallback = new NativeFunction(at(0x10830), "void", ["pointer", "pointer"]);
const panelSetup = new NativeFunction(at(0x15FF630), "void", ["pointer", "pointer", "uint8"]);
const setupButton = new NativeFunction(at(0x1603870), "void", ["pointer", "pointer", "uint8"]);
const fillCommands = new NativeFunction(at(0x1609ED0), "void", ["pointer", "pointer", "uint8"]);
const ACTIVE = 9, IDLE = 8;
const DRIVE = false; // 새 판을 손으로 갱신할지(게임이 등록하면 필요 없음)
// 판마다: 빌릴 그림(시설 번호), 빌릴 명령(시설 번호), 자리(두 위치점의 가운데).
const looks = [
    { picture: 10, commands: 4, pair: [0, 6], borrow: 0 },  // 빈 판: 사당 그림, 시장 명령
    // 새 판은 위치 칸 8 에 실제 건물(borrow)의 위치점을 잠깐 빌려 보이기를 정하고, 화면에서는 두 실제 판(between, 주인 칸 번호) 가운데로 옮긴다.
    { picture: 6, commands: 3, pair: [1, 5], borrow: 1, between: [3, 5] },   // 새 판 1: 공방 그림, 농촌 명령, 시장·공방 사이
    { picture: 7, commands: 8, pair: [3, 4], borrow: 5, between: [5, 7] },   // 새 판 2: 성문 그림, 주점 명령, 공방·주점 사이
];
const spares = [];          // { panel, look }
let owner = NULL, active = NULL, current = NULL, driving = false, driven = 0, stage = NULL;
const seen = {};

function vcall(object, offset, flag) {
    new NativeFunction(object.readPointer().add(offset).readPointer(), "void", ["pointer", "uint8"])(object, flag);
}

function makePanel(ownerObject) {
    const allocator = uiSystem().add(0x118).readPointer();
    const tag = Memory.alloc(0x10); tag.writeU32(0x35);
    const p = new NativeFunction(allocator.readPointer().add(0x28).readPointer(), "pointer", ["pointer", "uint64", "pointer"])(allocator, 0x2B0, tag);
    layoutCtor(p);
    // 1611780 의 생성 순서 그대로.
    p.add(0x1A0).writeU8(0);
    for (const o of [0x1A8, 0x1B0, 0x1B8, 0x1C0, 0x1D8, 0x1E0, 0x270, 0x278, 0x280, 0x1E8, 0x1F0, 0x1F8, 0x200, 0x208]) p.add(o).writePointer(NULL);
    p.add(0x1C8).writeU16(0);
    p.writePointer(at(0x25E5250));
    p.add(0x1D0).writePointer(ownerObject.add(0x200).readPointer());
    p.add(0x288).writeU32(4);
    p.add(0x28C).writeU64(uint64("0xffffffffffffffff"));
    p.add(0x294).writeU8(0);
    p.add(0x298).writeU32(0);
    const parent = ownerObject.add(0x200).readPointer().readPointer().add(0x10).readPointer();
    panelInit(p, NULL, NULL, parent);
    // 주인 쪽 눌림 콜백(함수표 25DD100, 주인 포인터 하나를 품음).
    const fn = Memory.alloc(0x40);
    fn.writePointer(at(0x25DD100)); fn.add(8).writePointer(ownerObject); fn.add(0x38).writePointer(fn);
    copyCallback(p.add(0x238), fn);
    return p;
}

function dress(entry, city) {
    const { panel, look } = entry;
    const button = panel.add(0x1E0).readPointer();
    if (!button.isNull()) setupButton(button, city, look.picture);
    const menu = panel.add(0x1D8).readPointer();
    if (!menu.isNull()) fillCommands(menu, city, look.commands);
    panel.add(0x294).writeU8(1);
    panel.add(0x290).writeS32(IDLE);
}

// 새 판은 1611780 의 열 번 반복이 끝난 직후(배치 불러오기 +0x228 전)에 만든다. 게임이 뒤이어 하는 등록을 같이 받게.
let making = NULL, made = 0;
Interceptor.attach(at(0x1611780), { onEnter(args) { making = args[0]; made = 0; }, onLeave() { making = NULL; } });
Interceptor.attach(at(0x1601600), {
    onLeave() {
        if (making.isNull() || !this.returnAddress.equals(at(0x16118EC)) || ++made !== 10) return;
        owner = making;
        spares.length = 0;
        spares.push({ panel: owner.add(0x210).readPointer(), look: looks[0] });
        try {
            for (let i = 1; i < looks.length; ++i) spares.push({ panel: makePanel(owner), look: looks[i] });
            send({ event: "panels-made", panels: spares.map(s => s.panel.toString()) });
        } catch (e) { send({ event: "make-error", message: String(e), stack: e.stack }); }
    },
});

// 도시 화면 채우기(1611150) 뒤: 빈 판과 새 판 모두 꾸미고 보이게 한다.
Interceptor.attach(at(0x1611150), {
    onEnter(args) { this.owner = args[0]; },
    onLeave() {
        owner = this.owner;
        const city = owner.isNull() ? NULL : owner.add(0x210 + 8).readPointer().add(0x280).readPointer(); // 궁성 판의 도시
        if (city.isNull()) return;
        for (const s of spares) {
            if (s.panel.equals(owner.add(0x210).readPointer())) { dress(s, city); vcall(s.panel, 0x108, 1); continue; }
            panelSetup(s.panel, city, 1);
            dress(s, city);
            vcall(s.panel, 0x108, 1);
        }
        send({ event: "panels-dressed", rows: spares.map(s => ({ p: s.panel.toString(), f: s.panel.add(0x294).readU8(), slot: s.panel.add(0x290).readS32() })) });
    },
});

// 판 매 프레임 갱신: 지금 판을 기억하고, 누른 판만 9, 나머지 살린 판은 8 로 둔다(메뉴가 함께 열리지 않게).
Interceptor.attach(at(0x1600E60), {
    onEnter(args) {
        this.delta = args[1];
        current = args[0];
        try { steerFocus(current); }
        catch (e) { if (!steerErrors++) send({ event: "steer-error", message: String(e) }); }
    },
    onLeave() {
        const was = current; current = NULL;
        // 게임이 갱신 목록에 넣지 않은 새 판은, 빈 판(주인 첫 칸)이 갱신된 직후 같은 인자로 대신 갱신한다.
        if (!DRIVE || driving || spares.length < 2 || !was.equals(spares[0].panel)) return;
        driving = true;
        try {
            const base0 = spares[0].panel.sub(0x210);   // 빈 판은 주인 +0x210 첫 칸
            for (let i = 1; i < spares.length; ++i) {
                const p = spares[i].panel, look = spares[i].look;
                current = p;
                p.add(0x290).writeS32(p.equals(active) ? ACTIVE : IDLE);
                const slot8 = stage.isNull() ? NULL : stage.add(8 * 8);
                const saved = slot8.isNull() ? NULL : slot8.readPointer();
                if (!slot8.isNull()) slot8.writePointer(stage.add(look.borrow * 8).readPointer());
                new NativeFunction(p.readPointer().add(0x20).readPointer(), "void", ["pointer", "pointer"])(p, this.delta);
                if (!slot8.isNull()) slot8.writePointer(saved);
                const a = base0.add(0x210 + look.between[0] * 8).readPointer(), c = base0.add(0x210 + look.between[1] * 8).readPointer();
                if (!p.equals(active) && p.add(0x104).readU32() !== 0) {
                    const x = (a.add(0x20).readFloat() + c.add(0x20).readFloat()) / 2, y = (a.add(0x24).readFloat() + c.add(0x24).readFloat()) / 2;
                    new NativeFunction(p.readPointer().add(0x88).readPointer(), "void", ["pointer", "float", "float"])(p, x, y);
                }
            }
        } catch (e) { send({ event: "drive-error", message: String(e) }); }
        current = NULL; driving = false;
        if (++driven === 1) send({ event: "driven-first" });
    },
});

// 「시설 안」 상태 만들기: 누른 새 판은 빌린 건물의 장면 번호로 들어가고, 그 동안만 그 건물 판 노릇을 한다.
const SCENE = { 2: 13, 3: 7, 4: 8, 5: 10, 6: 12, 7: 9, 8: 11, 9: 14, 10: 15 };
const FACILITY_OF_LOCATOR = { 0: 3, 1: 4, 2: 7, 3: 5, 4: 8, 5: 6, 6: 2, 7: 9 };
let entered = false, steerErrors = 0, lastFocus = -99;
function realPanelOf(L) { return owner.add(0x210 + (FACILITY_OF_LOCATOR[L] - 1) * 8).readPointer(); }
// 메뉴 닫기: 15FF210 의 닫는 갈래(아이콘 +0x1C8 이 0 이 아닐 때)를 그대로 한다. 눌림 콜백은 부르지 않는다.
const shutDone = new Set();
const closeList = new NativeFunction(at(0x1605C20), "void", ["pointer"]);
function shutMenu(p) {
    const icon = p.add(0x1E0).readPointer(), menu = p.add(0x1D8).readPointer();
    if (icon.isNull() || menu.isNull() || icon.add(0x1C8).readU32() === 0 || shutDone.has(p.toString())) return false;
    shutDone.add(p.toString());
    const before = menu.add(0x2B0).readU32();
    new NativeFunction(p.readPointer().add(0x240).readPointer(), "void", ["pointer"])(p);
    p.add(0x29C).writeU8(0);
    closeList(menu);
    new NativeFunction(icon.readPointer().add(0x110).readPointer(), "void", ["pointer", "uint8"])(icon, 0);
    icon.add(0x1C8).writeU32(0);   // 닫힌 판이 다음 눌림에 「열기」 갈래로 가도록
    send({ event: "menu-shut", panel: p.toString(), before, after: menu.add(0x2B0).readU32() });
    return true;
}
function steerFocus(p) {
    const s = spares.find(e => e.panel.equals(p));
    const focus = stage.isNull() ? -1 : stage.add(0x64).readS32();
    if (focus !== lastFocus) { send({ event: "focus", from: lastFocus, to: focus, stage: stage.toString() }); lastFocus = focus; }
    const a = spares.find(e => e.panel.equals(active));
    if (a) {
        const L = a.look.borrow, real = realPanelOf(L);
        if (focus === L) {
            if (!entered) send({ event: "entered-facility", index: spares.indexOf(a), locator: L });
            entered = true;
            a.panel.add(0x290).writeS32(L);
            real.add(0x290).writeS32(IDLE);
        } else if (entered && focus === -1) {
            real.add(0x290).writeS32(L);
            a.panel.add(0x290).writeS32(IDLE);
            send({ event: "left-facility", index: spares.indexOf(a) });
            active = NULL; entered = false;
        }
    }
    if (s && !s.panel.equals(active)) s.panel.add(0x290).writeS32(IDLE);
    if (s && focus === -1 && !s.panel.equals(active)) shutMenu(s.panel);
}
Interceptor.attach(at(0x16E400), {
    onEnter(args) { this.ownerCb = args[0]; },
    onLeave() {
        const a = spares.find(e => e.panel.equals(active));
        if (!a || entered) return;
        const own = this.ownerCb.add(8).readPointer();
        const scene = SCENE[FACILITY_OF_LOCATOR[a.look.borrow]];
        own.add(0x264).writeU32(scene);
        send({ event: "scene-requested", index: spares.indexOf(a), scene });
    },
});

// 누른 판 기억(15FF210 = 판 결정).
Interceptor.attach(at(0x15FF210), {
    onEnter(args) {
        const s = spares.find(e => e.panel.equals(args[0]));
        const prev = active;
        active = s ? args[0] : NULL;
        if (s) { entered = false; shutDone.delete(args[0].toString()); }
        if (s) send({ event: "spare-clicked", index: spares.indexOf(s) });
    },
});

// 시설 1 의 위치 칸 번호를 9 로(메뉴 여는 조건).
Interceptor.attach(at(0x18219E0), {
    onEnter(args) { this.one = (args[0].toInt32() & 0xFF) === 1; },
    onLeave(r) { if (this.one) r.replace(ptr(ACTIVE)); },
});

// 자리: 살린 판이 위치점을 물으면 그 판의 두 위치점 가운데를 준다.
const fromUpdate = at(0x160106E);
Interceptor.attach(at(0x16B04B0), {
    onEnter(args) {
        this.update = this.returnAddress.equals(fromUpdate);
        if (this.update) stage = args[0];
        this.index = args[1].toInt32();
        this.out = args[2];
        this.spare = this.update ? spares.find(e => e.panel.equals(current)) : null;
        if (this.spare) args[1] = ptr(this.spare.look.pair[0]);
    },
    onLeave(result) {
        if (!this.update) return;
        if (!this.spare) { seen[this.index] = [0, 1, 2].map(k => this.out.add(k * 4).readFloat()); return; }
        const [i, j] = this.spare.look.pair, a = seen[i], b = seen[j];
        if (a && b) for (let k = 0; k < 3; ++k) this.out.add(k * 4).writeFloat((a[k] + b[k]) / 2);
        result.replace(ptr(1));
    },
});
// 다시 붙을 때: 이미 만든 판 목록을 받는다(그림·명령은 이미 들어 있다).
recv("adopt", function (m) {
    spares.length = 0;
    m.panels.forEach((p, i) => spares.push({ panel: ptr(p), look: looks[i] }));
    owner = ptr(m.owner || 0);
    // 주인을 모르면 빈 판의 눌림 콜백(+0x238)에 든 주인을 꺼내 맞는지 본다.
    if (owner.isNull()) {
        for (const off of [0x240, 0x248, 0x250]) {
            const o = spares[0].panel.add(off).readPointer();
            try { if (o.add(0x210).readPointer().equals(spares[0].panel)) { owner = o; break; } } catch (e) {}
        }
    }
    send({ event: "adopted", count: spares.length, owner: owner.toString() });
});
// 메뉴 닫기: 게임의 1611040 은 주인 칸 열 개에만 닫기 처리를 한다. 같은 처리를 새 판에도 한다.
const sameState = new NativeFunction(at(0x1ED1040), "int", ["pointer", "pointer"]);
const markIcon = new NativeFunction(at(0x1603560), "void", ["pointer", "uint8"]);
const focusEnd = new NativeFunction(at(0x15FF430), "void", ["pointer"]);
function closePanel(p, flag) {
    if (p.add(0x290).readU32() > 9) return;
    if (p.add(0x29C).readU8() !== 0) {
        const menu = p.add(0x1D8).readPointer();
        const st = menu.add(0xA8);
        if (sameState(st, at(0x2115B10).readPointer()) !== 0 || sameState(st, at(0x2115B08).readPointer()) !== 0) return;
        new NativeFunction(p.readPointer().add(0x238).readPointer(), "void", ["pointer", "uint8"])(p, 1);
        p.add(0x29C).writeU8(0);
    }
    const icon = p.add(0x1E0).readPointer();
    if (icon.isNull()) return;
    markIcon(icon, flag);
    const mode = icon.add(0x1A0).readU32();
    if (mode === 3 || icon.add(0x2B0).readU8() !== 0 || mode === 1) return;
    focusEnd(p);
}
Interceptor.attach(at(0x1611040), {
    onEnter(args) { this.flag = args[1].toInt32() & 0xFF; },
    onLeave() {
        try { for (let i = 1; i < spares.length; ++i) closePanel(spares[i].panel, this.flag); }
        catch (e) { send({ event: "close-error", message: String(e) }); }
        if (!closeSeen++) send({ event: "close-all-seen", flag: this.flag });
    },
});
let closeSeen = 0;
send({ event: "multi-probe-loaded" });
