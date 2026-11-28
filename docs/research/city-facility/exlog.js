"use strict";
// 첫 단계 예외를 모두 적는다(게임 처리는 그대로 둔다).
const m = Process.getModuleByName("SAN8RPK.exe");
const nm = a => { try { if (m.base.compare(a) <= 0 && a.compare(m.base.add(m.size)) < 0) return "exe+" + a.sub(m.base).toString(16); const d = Process.findModuleByAddress(a); return d ? d.name + "+" + a.sub(d.base).toString(16) : a.toString(); } catch (e) { return "?"; } };
let n = 0;
Process.setExceptionHandler(d => {
    let bt = [];
    try { bt = Thread.backtrace(d.context, Backtracer.ACCURATE).slice(0, 12).map(nm); } catch (e) { bt = [String(e)]; }
    if (bt.some(x => x.startsWith("XINPUT")) || bt[0] === "exe+1122ed7") return false;   // 디버그 출력·스레드 이름 예외는 뺀다
    if (++n <= 40) {
        send({ event: "exception", n, type: d.type, at: nm(d.address), mem: d.memory ? { op: d.memory.operation, addr: d.memory.address.toString() } : null, tid: Process.getCurrentThreadId(), bt });
    }
    return false;
});
send({ event: "exlog-loaded" });
