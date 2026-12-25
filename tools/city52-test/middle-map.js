// Experimental 52-city fixture, SAN8RPK v1.1.3. Loaded by the city test after its layout extension.
(function installMiddleMap(base, assetDirectory, guardBad) {
    const NF = (rva, ret, args) => new NativeFunction(base.add(rva), ret, args);
    const ANCHOR = 0x108, AREA_PANE = 0x109, AREA = 0x10A, CURSOR_PANE = 0x10B, CURSOR = 0x10C, NEWCOUNT = 0x10D;
    const SPRITE_SOURCE = 8;
    const dir = assetDirectory.replace(/\/$/, "");
    const layout = JSON.parse(File.readAllText(dir + "/game/place.json"));
    const { seed52 } = JSON.parse(File.readAllText(dir + "/pieces.json"));
    if (!Array.isArray(seed52) || seed52.length !== 2 || !seed52.every(Number.isInteger))
        throw new Error("Invalid city 52 flag centre");

    const RECT = layout["52"];
    const flagRect = [seed52[0] - 14, seed52[1] - 18, 28, 36];
    const uvs = new Map();

    for (const key of ["8", "13", "52", "edge", "road52"]) {
        const rect = layout[key];
        if (!Array.isArray(rect) || rect.length !== 4 || !rect.every(Number.isInteger) ||
            rect[2] <= 0 || rect[3] <= 0 || rect[2] > 4096 || rect[3] > 4096)
            throw new Error("Invalid city map rectangle: " + key);

        const [, , width, height] = rect;
        const u = width / (2 ** Math.ceil(Math.log2(width)));
        const v = height / (2 ** Math.ceil(Math.log2(height)));
        const uv = Memory.alloc(32);
        [0, 0, u, 0, 0, v, u, v].forEach((value, i) => uv.add(i * 4).writeFloat(value));
        uvs.set(key, uv);
    }

    // The war animation interpolates between flag centres. Its two positioning routines
    // read these rectangles directly, independently of the map's pane collection.
    const areaTable = base.add(0x2C11870);
    const warTable = base.add(0x2C11860);

    function withCity52(original, prefix, rect) {
        const offset = prefix + 52 * 16;
        const table = Memory.alloc(offset + 16);
        Memory.copy(table, original, offset);
        rect.forEach((v, i) => table.add(offset + i * 4).writeS32(v));

        return table;
    }

    const areaRects = withCity52(areaTable, 0, RECT);
    const warRects = withCity52(warTable, 0x360, flagRect);

    // Only these lookup sites see the extended copies. The following edge, road
    // and layout records retain their original indices everywhere else.
    const lookups = [
        [0x16479FD, "r10", warTable, warRects], [0x1647C75, "r8", warTable, warRects],
        [0x1653C2F, "rax", areaTable, areaRects], [0x1655CFA, "rax", areaTable, areaRects]
    ];
    for (const [rva, reg, original] of lookups) {
        const op = Instruction.parse(base.add(rva));
        if (op.mnemonic !== "lea" || op.operands[0].value !== reg ||
            op.operands[1].value.base !== "rip" || !op.next.add(op.operands[1].value.disp).equals(original))
            throw new Error("Unexpected middle map layout lookup at " + rva.toString(16));
    }

    for (const [rva, reg, original, extended] of lookups) {
        const next = Instruction.parse(base.add(rva)).next;
        Interceptor.attach(next, function () {
            if (this.context[reg].equals(original)) this.context[reg] = extended;
        });
    }

    // The game advances the phase as soon as the next time exceeds 1.
    // Give a march involving the new city one final native draw at exactly 1.
    Interceptor.attach(base.add(0x16479F0), {
        onEnter(args) {
            const war = args[0], route = war.add(0x368).readPointer();
            if (route.isNull() || war.add(0x370).readFloat() >= 1) return;

            const linked = [8, 0x20].some(offset => {
                const city = route.add(offset).readPointer();
                return !city.isNull() && city.add(8).readU8() === 52;
            });
            if (linked) {
                this.war = war;
                this.phase = war.add(0x364).readU32();
            }
        },
        onLeave() {
            if (this.war && this.war.add(0x370).readFloat() > 1 &&
                this.war.add(0x364).readU32() === 4 && this.phase !== 4) {
                this.war.add(0x370).writeFloat(1);
                this.war.add(0x364).writeU32(this.phase);
            }
        }
    });
    Interceptor.attach(base.add(0x1654320), { onEnter(a) {
        this.id = a[1].toInt32() & 0xFF;
    }, onLeave(r) { if (this.id === 52) r.replace(ptr(AREA)); } });
    Interceptor.attach(base.add(0x16541F0), { onEnter(a) {
        this.id = a[1].toInt32() & 0xFF;
    }, onLeave(r) { if (this.id === 52) r.replace(ptr(CURSOR)); } });
    const uiRoot = NF(0x14ED0, "pointer", []);
    const keep = [];

    const uiAlloc = size => {
        const a = uiRoot().add(0x118).readPointer();
        const f = new NativeFunction(a.readPointer().add(0x28).readPointer(), "pointer",
            ["pointer", "uint64", "pointer"]);
        const tag = Memory.alloc(16);
        tag.writeU32(0x35);
        tag.add(8).writePointer(NULL);

        const p = f(a, size, tag);
        if (p.isNull()) throw new Error("UI 할당 실패");

        for (let i = 0; i < size; i += 8) p.add(i).writeU64(0);
        return p;
    };

    // +0x140 칸 배열은 게임이 root+0x28 할당기로 푼다(1D0E7F0). 같은 할당기로 받고 푼다.
    const layoutHeap = () => uiRoot().add(0x28).readPointer();
    const layoutAlloc = size => {
        const a = layoutHeap();
        const tag = Memory.alloc(16);
        tag.writeU32(0x37);
        tag.add(8).writePointer(NULL);

        const p = new NativeFunction(a.readPointer().add(0x28).readPointer(), "pointer",
            ["pointer", "uint64", "pointer"])(a, size, tag);
        if (p.isNull()) throw new Error("칸 배열 할당 실패");

        for (let i = 0; i < size; i += 8) p.add(i).writeU64(0);
        return p;
    };

    const layoutFree = p => {
        const a = layoutHeap();
        new NativeFunction(a.readPointer().add(0x58).readPointer(), "void", ["pointer", "pointer"])(a, p);
    };

    // 52번 전용 그림: G1T 바이트 → 아틀라스(78E8D0) → 창 자원(AADB20) → 칸의 그리기 객체에 끼움(battle_group_services.inl 과 같은 길).
    const ART = dir + "/game/";
    const atlases = {};
    const labels = new Map();

    const atlasOf = name => {
        if (atlases[name]) return atlases[name];

        const bytes = File.readAllBytes(ART + name + ".g1t");
        const data = Memory.alloc(bytes.byteLength);
        data.writeByteArray(bytes);
        keep.push(data);

        const stream = Memory.alloc(32);
        keep.push(stream);
        stream.writePointer(base.add(0x271FA68));
        stream.add(8).writePointer(data);
        stream.add(16).writeU64(bytes.byteLength);
        stream.add(24).writeU64(0);

        const atlas =
            NF(0x78E8D0, "pointer", ["pointer", "pointer", "int", "int"])(base.add(0x2EA6880).readPointer(), stream, 0,
                0x7fffffff);
        if (atlas.isNull()) throw new Error("아틀라스 실패 " + name);

        return atlases[name] = atlas;
    };

    function setLayer0UV(pane, key) {
        const setUV = new NativeFunction(pane.readPointer().add(0x50).readPointer(),
            "void", ["pointer", "uint", "uint", "pointer"]);
        const uv = uvs.get(key);
        for (let vertex = 0; vertex < 4; ++vertex)
            setUV(pane, 0, vertex, uv.add(vertex * 8));
    }

    let painted = 0;
    const paint = (dlg, pane, name, key) => {
        const context = dlg.add(0x98).readPointer().add(0x10).readPointer();
        if (!labels.has(name)) labels.set(name, Memory.allocUtf8String("s8_city52_" + name));
        const label = labels.get(name);
        const list = context.add(0xB8), lvt = list.readPointer();
        const have = new NativeFunction(lvt.add(3 * 8).readPointer(), "uint64", ["pointer"])(list);
        new NativeFunction(lvt.add(12 * 8).readPointer(), "void", ["pointer", "uint64"])(list, Number(have) + 1);

        const picture =
            NF(0xAADB20, "pointer", ["pointer", "pointer", "pointer", "int"])(context, label,
                atlasOf(name).add(0x28), 1);
        if (picture.isNull()) throw new Error("자원 등록 실패 " + name);

        const drawable =
            new NativeFunction(pane.readPointer().add(0x88).readPointer(), "pointer",
                ["pointer", "int", "int"])(pane, 0, 0);
        if (drawable.isNull()) throw new Error("그리기 객체 없음 " + name);

        new NativeFunction(drawable.readPointer().add(0x20).readPointer(), "void",
            ["pointer", "pointer"])(drawable, picture);
        // Layer 0 has four UV pairs in TL, TR, BL, BR order (image pane vtable +0x50).
        setLayer0UV(pane, key);
        ++painted;
    };

    // The capture layout may reuse cached native resources. Bind each actual
    // drawable after lookup so the cache and the scrolling layer stay independent.
    const occupationCities = new Map();
    Interceptor.attach(base.add(0x1DEAC29), function () {
        const effect = this.context.rbx, city = this.context.r14.toUInt32() & 255;
        if (effect.add(0x1D9).readU8() && [8, 13, 52].includes(city))
            occupationCities.set(effect.toString(), city);
    });
    Interceptor.attach(base.add(0x1DEAC9B), function () {
        const effect = this.context.rbx, city = occupationCities.get(effect.toString());
        if (city === undefined) return;

        occupationCities.delete(effect.toString());
        const panes = effect.add(0x148).readPointer();

        for (const i of [2, 3, 4, 5]) {
            const pane = panes.add(i * Process.pointerSize).readPointer();
            paint(effect, pane, (i === 5 ? "outline" : "area") + city, String(city));
        }

        send({event: "map52-occupation", city, slots: [2, 3, 4, 5]});
    });

    // The war overview builds its display list from the scenario's original
    // city registry. Extend a complete stock list before both native consumers
    // apply its visibility and enabled state. Filtered lists keep their meaning.
    const listPool = base.add(0x34c8620);
    const appendCity = NF(0x11050, "pointer", ["pointer", "uint", "uint8"]);
    Interceptor.attach(base.add(0x164F990), {onEnter(args) {
        if (!this.returnAddress.equals(base.add(0x1BD94F1))) return;

        const handle = args[1].add(8).readPointer();
        if (handle.isNull()) return;

        const id = handle.readU32();
        const pool = listPool.add(0x10).readPointer();
        if (pool.isNull() || id >= listPool.add(0x40).readU32()) return;

        const seen = new Set();
        let node = pool.add(id * 8).readPointer();

        while (!node.isNull() && seen.size < 53) {
            const city = node.readPointer();
            if (city.isNull()) return;

            const n = city.add(8).readU8();
            if (seen.has(n)) return;

            seen.add(n);
            node = node.add(8).readPointer();
        }

        if (seen.size !== 51 || Array.from({length: 51}, (_, i) => i + 1).some(n => !seen.has(n))) return;

        const city = globalThis.s8CityTable.add(52 * 8).readPointer();
        if (city.isNull()) return;

        const shouldLock = base.add(0x2e9a6ec).readU32() !== 0;
        const mutex = base.add(0x2e9a720);
        const lock = new NativeFunction(base.add(0x1fc2610).readPointer(), "void", ["pointer"]);
        const unlock = new NativeFunction(base.add(0x1fc2618).readPointer(), "void", ["pointer"]);
        if (shouldLock) lock(mutex);

        try {
            const entry = appendCity(listPool, id, 1);
            if (!entry.isNull()) entry.writePointer(city);
        } finally { if (shouldLock) unlock(mutex); }

        const flag = args[0].add(0x500 + 52 * 8).readPointer();
        if (!flag.isNull()) flag.add(0x40).writeU32(flag.add(0x40).readU32() | 8);
    }});
    const createImage = NF(0x1ED5570, "pointer", ["pointer", "int", "int", "int", "int", "int"]);
    const setVisible = NF(0x1D15BC0, "void", ["pointer", "int"]);

    const reserve = (dlg, more = 4) => {
        const nodes = dlg.add(0x98).readPointer().add(0x10).readPointer().add(0x18), vt = nodes.readPointer();
        const count = new NativeFunction(vt.add(3 * 8).readPointer(), "uint64", ["pointer"])(nodes);
        new NativeFunction(vt.add(12 * 8).readPointer(), "void", ["pointer", "uint64"])(nodes, Number(count) + more);
    };

    // 바깥 지도 창(MiddleMapWarLayout, 1648B50)이 52번째 깃발 부품을 만들기 전에 칸 목록 여유를 늘린다.
    let warCalls = 0;
    Interceptor.attach(base.add(0x1648B50), { onEnter() { warCalls = 0; } });
    Interceptor.attach(base.add(0x1538690), { onEnter(a) {
        if (!this.returnAddress.equals(base.add(0x1648CEE))) return;
        if (++warCalls === 52) {
            try {
                reserve(a[3], 64);
            } catch (e) { send({ event: "map52-error", where: "war reserve", message: String(e) }); }
        }
    } });
    const createPane = NF(0x1ED8200, "pointer", ["pointer", "int", "int", "int", "int"]);
    const reparent = NF(0xAA9690, "void", ["pointer", "pointer", "uint8"]);
    const position = NF(0x1D12640, "void", ["pointer", "float", "float"]);
    const setProperty = NF(0xAAB2E0, "void", ["pointer", "int", "double"]);

    function attachMapPane(parent, pane, peer, x, y) {
        // The factory first attached this pane to the window root. Keeping that
        // world transform would bake the old parent's scale into the new child.
        reparent(parent, pane, 0);
        pane.add(0x10C).writeU8(peer.add(0x10C).readU8()); // image pivot
        pane.add(0x10D).writeU8(peer.add(0x10D).readU8()); // attachment to parent
        setProperty(pane, 6, peer.add(0xF4).readFloat());
        setProperty(pane, 7, peer.add(0xF8).readFloat());
        position(pane, x, y);
    }

    function worldMatrix(pane) {
        new NativeFunction(pane.readPointer().add(0x198).readPointer(),
            "void", ["pointer", "int", "int"])(pane, 0, 0);
        return pane.add(0xE0).readPointer();
    }

    function mapPivot(rect, anchor) {
        return [rect[0] + rect[2] * (anchor >> 4) / 2,
                rect[1] + rect[3] * (anchor & 15) / 2];
    }

    function projectOrigin(matrix, from, to) {
        const dx = to[0] - from[0], dy = from[1] - to[1];
        return [0, 1, 2].map(i => matrix[12 + i] + dx * matrix[i] + dy * matrix[4 + i]);
    }

    // The occupation renderer takes a world-space vector at this call site.
    // Calibrate against two stock cities in the very same map instance so the
    // origin follows the map's current zoom, scroll and resolution.
    Interceptor.attach(base.add(0x1646FB9), function () {
        const war = this.context.rbx, effect = this.context.rcx;
        const map = war.add(0x1A8).readPointer();
        if (map.add(0x150).readS32() !== NEWCOUNT) return;

        const slots = map.add(0x148).readPointer();
        const slot = i => slots.add(i * Process.pointerSize).readPointer();
        const target = effect.add(0x1D0).readPointer();
        if (!target.equals(slot(AREA)) || target.isNull()) return;

        const source = slot(20), control = slot(30);
        const matrix = worldMatrix(source), check = worldMatrix(control);
        const values = Array.from({length: 16}, (_, i) => matrix.add(4 * i).readFloat());
        const pivot = (pane, key) => mapPivot(layout[key], pane.add(0x10C).readU8());
        const from = pivot(source, "8");
        const projected = projectOrigin(values, from, pivot(control, "13"));
        const residual = projected.map((v, i) => v - check.add(0x30 + 4 * i).readFloat());
        const wanted = projectOrigin(values, from, pivot(target, "52"));
        const vector = this.context.rdx;
        const measured = [0, 1, 2].map(i => vector.add(4 * i).readFloat());
        const calibrated = residual.every(v => Math.abs(v) <= 0.5) && wanted.every(Number.isFinite);
        if (calibrated) wanted.forEach((v, i) => vector.add(4 * i).writeFloat(v));

        const report = { event: "map52-occupation-position", measured, wanted, residual, calibrated };
        send(report);
        try { File.writeAllText(dir + "/../occupation52-position.json", JSON.stringify(report)); }
        catch (e) { send({ event: "map52-error", where: "position log", message: String(e) }); }
    });
    const building = new Map();

    // Native tint also turns the area on. Remember the final visibility separately,
    // so an unoccupied city or a later hide survives construction.
    for (const [site, isTint] of [[0x164FCA0, true], [0x164FC60, false]]) {
        Interceptor.attach(base.add(site), { onEnter(args) {
            if ((args[1].toInt32() & 255) !== 52) return;

            const state = building.get(args[0].toString());
            if (!state) return;

            if (isTint) state.color = args[2].toUInt32();
            state.visible = isTint || (args[2].toUInt32() & 255) !== 0;
        } });
    }

    function makeLayer(dlg, peerGroup, peerImage, sprite, name) {
        reserve(dlg);
        const group = createPane(dlg, ...RECT);
        if (group.isNull()) throw new Error("Could not create " + name + " group");

        attachMapPane(peerGroup.add(0xD0).readPointer(), group, peerGroup, RECT[0], RECT[1]);
        const image = createImage(dlg, 0, 0, RECT[2], RECT[3], sprite);
        if (image.isNull()) throw new Error("Could not create " + name);

        attachMapPane(group, image, peerImage, 0, 0);
        setVisible(image, 0);
        paint(dlg, image, name, "52");

        return [group, image];
    }

    const makeFlag = (dlg, city) => {
        const w = uiAlloc(0x208);
        NF(0x1539110, "pointer", ["pointer"])(w);
        dlg.add(0x500 + 52 * 8).writePointer(w);
        reserve(dlg, 64);
        NF(0x1538690, "void", ["pointer", "int", "int", "pointer"])(w, flagRect[0], flagRect[1], dlg);
        NF(0x1538610, "void", ["pointer", "pointer"])(w, city);
        NF(0x1D16AA0, "void", ["pointer", "int", "pointer", "int", "int"])(dlg.add(0x140), 52 + 0xD4, w, 0x14, 1);

        const handlers =
            [[0x25F3740, 0x7ffffffb], [0x25F3708, 0x7ffffffc], [0x25F32A8, 0x7ffffffd], [0x25F3270, 0x7ffffffe]];
        for (const [vt, key] of handlers) {
            const fn = Memory.alloc(0x40);
            keep.push(fn);
            fn.writePointer(base.add(vt));
            fn.add(8).writePointer(dlg);
            fn.add(0x38).writePointer(fn);
            NF(0x1EDDC90, "void", ["pointer", "int", "pointer"])(w.add(0x78), key, fn);
        }

        w.add(0x8C).writeU32(1);
        w.add(0x88).writeU32(51);
        return w;
    };

    Interceptor.attach(base.add(0x1656160), {
        onEnter(a) {
            this.dlg = a[0];
            this.self = a[4].isNull() ? 0 : a[4].add(6).readU8();
            this.pending = {};
            building.set(this.dlg.toString(), this.pending);
        },
        onLeave() {
            const dlg = this.dlg, c = dlg.add(0x140);
            try {
                const rec = c.readPointer(), arr = c.add(8).readPointer(), count = c.add(0x10).readS32();
                if (count !== 0x108) {
                    send({ event: "map52-skip", count });
                    return;
                }

                const slot = i => arr.add(i * Process.pointerSize).readPointer();
                for (const i of [19, 20, 30, 122, 123, 133, 210, 211, 212])
                    if (slot(i).isNull()) throw new Error("Missing middle map pane " + i);
                for (const name of ["area52", "cursor52", "area8", "cursor8", "area13", "cursor13", "edge", "road52"])
                    atlasOf(name);
                const [areaGroup, area] = makeLayer(dlg, slot(19), slot(20),
                    0xD97 + SPRITE_SOURCE, "area52");
                const [cursorGroup, cursor] = makeLayer(dlg, slot(122), slot(123),
                    0xDCC + SPRITE_SOURCE, "cursor52");
                reserve(dlg);

                const anchor = createPane(dlg, ...flagRect);
                if (anchor.isNull()) throw new Error("Could not create city 52 flag anchor");

                const flagGroup = slot(212);
                reparent(flagGroup, anchor, 1);
                position(anchor, flagRect[0], flagRect[1]);
                for (const [i, name, key] of [[20, "area8", "8"], [123, "cursor8", "8"],
                    [30, "area13", "13"], [133, "cursor13", "13"], [210, "edge", "edge"]])
                    paint(dlg, slot(i), name, key);

                // Draw the two new branches just below the flag overlay. The war
                // view composites a city's tint above the roads baked into its map.
                // A child at the flag layer keeps the road visible in either state.
                reserve(dlg);
                const roadRect = layout.road52;
                const road = createImage(dlg, ...roadRect, 0xD97 + SPRITE_SOURCE);
                if (road.isNull()) throw new Error("Could not create city 52 roads");

                attachMapPane(flagGroup, road, slot(211), roadRect[0], roadRect[1]);
                paint(dlg, road, "road52", "road52");

                // The stock flag anchors and interactive flag widgets must draw above the junction.
                const countChildren = flagGroup.add(0x38).readU32();
                const children = flagGroup.add(0x48).readPointer();
                if (!countChildren || !children.add((countChildren - 1) * 8).readPointer().equals(road))
                    throw new Error("Unexpected flag-layer order");

                for (let j = countChildren - 1; j > 0; --j)
                    children.add(j * 8).writePointer(children.add((j - 1) * 8).readPointer());
                children.writePointer(road);
                const newRec = layoutAlloc(NEWCOUNT * 0x60);
                let newArr;

                try { newArr = layoutAlloc(NEWCOUNT * Process.pointerSize); }
                catch (e) {
                    layoutFree(newRec);
                    throw e;
                }

                Memory.copy(newRec, rec, count * 0x60);
                Memory.copy(newArr, arr, count * Process.pointerSize);

                for (const [index, node] of [[ANCHOR, anchor], [AREA_PANE, areaGroup], [AREA, area],
                    [CURSOR_PANE, cursorGroup], [CURSOR, cursor]]) {
                    newRec.add(index * 0x60).writeU32(2);
                    newArr.add(index * Process.pointerSize).writePointer(node);
                }

                c.writePointer(newRec);
                c.add(8).writePointer(newArr);
                c.add(0x10).writeS32(NEWCOUNT);
                layoutFree(rec);
                layoutFree(arr);
                building.delete(dlg.toString());

                if (this.pending.color !== undefined) {
                    const vertexColor = new NativeFunction(area.readPointer().add(0x20).readPointer(),
                        "void", ["pointer", "int", "uint"]);
                    for (let vertex = 0; vertex < 4; ++vertex)
                        vertexColor(area, vertex, this.pending.color);
                }

                if (this.pending.visible !== undefined) setVisible(area, Number(this.pending.visible));
                const city = globalThis.s8CityTable ? globalThis.s8CityTable.add(52 * 8).readPointer() : NULL;
                let flag = null;
                if (!dlg.add(0x500 + 51 * 8).readPointer().isNull() && !city.isNull() && !globalThis.s8NoFlag52)
                    flag = makeFlag(dlg, city);
                send({ event: "map52-built", dlg: dlg.toString(), self: this.self, area: area.toString(),
                    cursor: cursor.toString(), anchor: anchor.toString(), flag: flag && flag.toString(), painted,
                    flagRect, areaRect: RECT, replayedColor: this.pending.color, replayedVisible: this.pending.visible,
                    guardBad });
            } catch (e) { send({ event: "map52-error", message: String(e), stack: e.stack }); }
            finally { building.delete(dlg.toString()); }
        },
    });
    Interceptor.attach(base.add(0x1656D10), { onEnter(a) {
        a[0].add(0x500 + 52 * 8).writePointer(NULL);
    } });
})
