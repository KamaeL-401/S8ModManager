"use strict";
// 도시 화면의 빈 시설 판(시설 1, 주인 +0x210)을 살려 보는 시험. 원본 코드는 고치지 않고 가로채기만 한다.
const base = Process.getModuleByName("SAN8RPK.exe").base;
const at = rva => base.add(rva);
const setupButton = new NativeFunction(at(0x1603870), "void", ["pointer", "pointer", "uint8"]);
const fillCommands = new NativeFunction(at(0x1609ED0), "void", ["pointer", "pointer", "uint8"]);
const setText = new NativeFunction(at(0x1D17190), "void", ["pointer", "int", "pointer", "uint8"]);
const decide = new NativeFunction(at(0x15FF210), "void", ["pointer"]);
const MARK = 9;               // 살린 판의 위치 칸(+0x290). 진짜 판은 0~7 만 쓴다.
const LABEL = Memory.allocUtf16String("구주관");
let owner = NULL, spare = NULL, city = NULL;
let frames = 0, clicked = false;
let pair = [0, 6];
let adoptFill = 0;
const seen = {};

function vcall(object, offset, ...args) {
    const fn = object.readPointer().add(offset).readPointer();
    return new NativeFunction(fn, "void", ["pointer", ...args.map(() => "uint8")])(object, ...args);
}

function dump(tag) {
    const rows = [];
    for (let i = 0; i < 10; ++i) {
        const p = owner.add(0x210 + i * 8).readPointer();
        if (p.isNull()) { rows.push(null); continue; }
        rows.push({ i, facility: p.add(0x294).readU8(), slot: p.add(0x290).readS32(), x: p.add(0x28).readFloat(), y: p.add(0x2C).readFloat(),
                    flags: "0x" + p.add(0x40).readU32().toString(16) });
    }
    send({ event: tag, rows });
}

// 도시 화면이 판 열 개를 채우는 곳. 끝나면 시설 1 판을 살린다.
Interceptor.attach(at(0x15FF630), {
    onEnter(args) { this.panel = args[0]; this.city = args[1]; this.facility = args[2].toInt32() & 0xFF; },
    onLeave() {
        if (this.facility !== 1)
            return;
        spare = this.panel; city = this.city;
        const button = spare.add(0x1E0).readPointer();
        const menu = spare.add(0x1D8).readPointer();
        // 그림은 사당(10)의 것을 빌린다. 이름 글자만 바꾼다.
        if (!button.isNull()) {
            setupButton(button, city, 10);
            setText(button.add(0x140), 0x29, LABEL, 1);
        }
        if (!menu.isNull())
            fillCommands(menu, city, 4); // 시험: 시장 명령을 빌린다
        spare.add(0x294).writeU8(1);
        spare.add(0x290).writeS32(MARK);
        send({ event: "spare-enabled", panel: spare.toString(), button: button.toString(), menu: menu.toString() });
    },
});

Interceptor.attach(at(0x1611150), {
    onEnter(args) { owner = args[0]; },
    onLeave() { dump("panels-built"); },
});

// 판의 매 프레임 자리 계산이 3D 위치점을 묻는 곳. 살린 판이면 농촌(0)과 궁성(6) 위치점의 가운데를 준다.
const fromUpdate = at(0x160106E);
Interceptor.attach(at(0x16B04B0), {
    onEnter(args) {
        this.update = this.returnAddress.equals(fromUpdate);
        this.index = args[1].toInt32();
        this.out = args[2];
        if (this.index === MARK) { this.spare = true; args[1] = ptr(pair[0]); }
        this.mine = this.update || this.spare;
        if (this.spare && !this.update) send({ event: "spare-locator-other", from: this.returnAddress.sub(base).toString(16) });
        if (!this.mine) return;
    },
    onLeave(result) {
        if (!this.mine) return;
        const v = [0, 1, 2, 3].map(k => this.out.add(k * 4).readFloat());
        if (!this.spare) {
            if (!this.update) return;
            if (!seen[this.index]) send({ event: "locator", index: this.index, pos: v });
            seen[this.index] = v;
            return;
        }
        const a = seen[0], b = seen[6];
        if (a && b)
            for (let k = 0; k < 3; ++k) this.out.add(k * 4).writeFloat((a[k] + b[k]) / 2);
        result.replace(ptr(1));
        if (++frames === 1 || frames === 300)
            send({ event: "spare-frame", frames, pos: [0, 1, 2].map(k => this.out.add(k * 4).readFloat()) });
        if (frames === 300) dump("panels-after-300");
    },
});

// 눌림 흉내: 준비 신호(recv "click")가 오면 다음 프레임에 결정 콜백을 부른다(게임 화면 스레드).
recv("click", function onClick() {
    clicked = true;
    recv("click", onClick);
});
Interceptor.attach(at(0x16B04B0), {
    onEnter() {
        if (!clicked || spare.isNull() || !this.returnAddress.equals(fromUpdate)) return;
        clicked = false;
        try { decide(spare); send({ event: "spare-decided" }); }
        catch (e) { send({ event: "spare-decide-error", message: String(e) }); }
        dump("panels-after-click");
    },
});
// 위치 칸 번호(18219E0): 시설 1 은 10(무효)이라 카메라가 가지 못하고 메뉴가 안 열린다. 9 를 준다.
Interceptor.attach(at(0x18219E0), {
    onEnter(args) { this.one = (args[0].toInt32() & 0xFF) === 1; },
    onLeave(r) { if (this.one) r.replace(ptr(MARK)); },
});
// 이미 살린 판에 다시 붙을 때: 판 주소를 받아 두고, 다음 갱신 때 명령 목록을 채운다.
recv("adopt", function (m) { spare = ptr(m.panel); city = spare.add(0x280).readPointer(); adoptFill = m.fill || 0; send({ event: "adopted", panel: m.panel, fill: adoptFill }); });
Interceptor.attach(at(0x16B04B0), {
    onEnter() {
        if (!adoptFill || spare.isNull()) return;
        const f = adoptFill; adoptFill = 0;
        const menu = spare.add(0x1D8).readPointer();
        fillCommands(menu, city, f);
        const ids = []; for (let i = 0; i < 8; i++) { const b = menu.add(0x1A0 + i * 8).readPointer(); ids.push(b.isNull() ? null : b.add(0x288).readU16().toString(16)); }
        send({ event: "spare-filled", facility: f, ids });
    },
});
send({ event: "facility-probe-loaded" });
