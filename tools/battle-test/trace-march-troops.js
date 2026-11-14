"use strict";

const game = Process.getModuleByName("SAN8RPK.exe");
const soldiers = new NativeFunction(game.base.add(0x1e3a8d0), "uint", ["pointer"]);
const capacity = new NativeFunction(game.base.add(0x1e3a860), "uint", ["pointer"]);
const cityTroops = new NativeFunction(game.base.add(0x17122f0), "uint", ["pointer"]);
let marchSequence = 0;
let pendingMarch = 0;
let activeMarch = 0;
Interceptor.attach(game.base.add(0x194a050), {
    onEnter(args) {
        this.march = ++marchSequence;
        activeMarch = 0;
        pendingMarch = this.march;
        const units = [];
        for (let index = 0; index < 10; ++index) {
            const unit = args[0].add(0x48 + index * 0x48);
            const leader = unit.readPointer();
            if (!leader.isNull())
                units.push({ index, officer: leader.add(8).readU16(), soldiers: unit.add(0x28).readU32() });
        }
        send({ event: "march-packet", march: this.march, caller: this.returnAddress.sub(game.base).toUInt32(), units });
    },
    onLeave(result) {
        if ((result.toUInt32() & 0xff) === 0 && pendingMarch === this.march) {
            pendingMarch = 0;
            send({ event: "march-rejected", march: this.march });
        }
    },
});

Interceptor.attach(game.base.add(0x1d7a180), {
    onEnter(args) {
        this.march = pendingMarch;
        if (this.march)
            this.root = args[0].add(0x18).readPointer().readPointer();
    },
    onLeave() {
        if (!this.root || pendingMarch !== this.march)
            return;
        pendingMarch = 0;
        activeMarch = this.march;
        const collection = this.root.add(0x50).readPointer().add(0x108).readPointer();
        const end = collection.add(0x28).readPointer();
        for (let entry = collection.add(0x20).readPointer(); entry.compare(end) < 0;
            entry = entry.add(Process.pointerSize)) {
            const unit = entry.readPointer();
            if (unit.isNull() || !unit.readPointer().equals(game.base.add(0x2718188)))
                continue;
            const leader = unit.add(8).readPointer().add(0x60).readPointer();
            if (!leader.isNull())
                send({ event: "battle-initial-unit", march: this.march, officer: leader.add(8).readU16(),
                    soldiers: soldiers(unit), capacity: capacity(unit) });
        }
    },
});

for (const site of [0x194c60c, 0x194c8bf]) {
    Interceptor.attach(game.base.add(site), function () {
        const officer = this.context.rdi.readPointer();
        if (!officer.isNull())
            send({ event: "march-unit-troops", march: pendingMarch, site, officer: officer.add(8).readU16(),
                officerRecord: officer.toString(), formationRecord: this.context.rsi.toString(),
                soldiers: this.context.rax.toUInt32() });
    });
}

Interceptor.attach(game.base.add(0x1d5e3f0), {
    onEnter(args) {
        const caller = this.returnAddress.sub(game.base).toUInt32();
        if (!pendingMarch || (caller !== 0x194c616 && caller !== 0x194c8c9))
            return;
        const formation = args[0];
        const leader = formation.add(8).readPointer();
        if (!leader.isNull())
            send({ event: "battle-formation-troops", march: pendingMarch, caller,
                side: caller === 0x194c616 ? "attacker" : "defender",
                formationRecord: formation.toString(), formationIndex: formation.add(0x68).readU32(),
                officer: leader.add(8).readU16(),
                soldiers: args[1].toUInt32() });
    },
});

Interceptor.attach(game.base.add(0x17b0170), {
    onEnter(args) {
        const caller = this.returnAddress.sub(game.base).toUInt32();
        send({ event: "march-city-resource-wrapper", march: pendingMarch, caller,
            city: args[0].toString(), delta: args[1].toInt32() });
    },
});

Interceptor.attach(game.base.add(0x1785b60), {
    onEnter(args) {
        const caller = this.returnAddress.sub(game.base).toUInt32();
        const delta = args[1].readS32();
        if (delta !== 0 && caller !== 0x17b019d) {
            const resultAdjustment = caller === 0x18fc35c || caller === 0x18fc3ee;
            send({ event: "march-city-resource-adjustment",
                march: pendingMarch || (resultAdjustment ? activeMarch : 0), caller,
                city: args[0].toString(), delta });
        }
    },
});

for (const [address, operation] of [[0x17b01f0, "adjust"], [0x1710fc0, "add"], [0x1712740, "set"]]) {
    Interceptor.attach(game.base.add(address), {
        onEnter(args) {
            if (args[0].isNull())
                return;
            this.march = pendingMarch || activeMarch;
            this.city = args[0];
            this.before = cityTroops(this.city);
            this.requested = args[1].toInt32();
            this.caller = this.returnAddress.sub(game.base).toUInt32();
        },
        onLeave() {
            if (!this.city)
                return;
            const after = cityTroops(this.city);
            if (after !== this.before)
                send({ event: "march-city-troops", operation, march: this.march, caller: this.caller,
                    city: this.city.toString(), before: this.before, after, delta: after - this.before,
                    requested: this.requested });
        },
    });
}

for (const [address, route] of [[0x1d5bb40, "city"], [0x1d5ba80, "special"]]) {
    Interceptor.attach(game.base.add(address), {
        onEnter(args) {
            this.settlement = {
                route,
                march: activeMarch || pendingMarch,
                caller: this.returnAddress.sub(game.base).toUInt32(),
                record: args[0].toString(),
                city: args[1].toString(),
                deployed: args[2].toInt32(),
                surviving: args[0].add(8).readU32(),
                survivorRate: args[3].toInt32(),
                lossRecoveryRate: args[4].toInt32(),
            };
            if (this.settlement.caller === 0x1e4e6a7 || this.settlement.caller === 0x1e4e695) {
                const result = this.context.r12;
                this.settlement.unitResult = result.toString();
                const owner = result.add(8).readPointer();
                this.settlement.resultOwner = owner.toString();
                if (!owner.isNull()) {
                    const formation = owner.add(0x18).readPointer();
                    this.settlement.formationRecord = formation.toString();
                    this.settlement.formationIndex = formation.add(0x68).readU32();
                    if (!formation.isNull()) {
                        const officer = formation.add(8).readPointer();
                        if (!officer.isNull())
                            this.settlement.officer = officer.add(8).readU16();
                    }
                }
            }
        },
        onLeave(result) {
            send({ event: "march-unit-settlement", ...this.settlement,
                applied: (result.toUInt32() & 0xff) !== 0 });
        },
    });
}
