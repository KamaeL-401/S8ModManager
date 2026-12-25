"""xperf 기록(.etl)에서 게임 프로세스 표본을 「누가 불렀나」 기준으로 묶어 JSON 으로 낸다.

사용: python tools/perf/extract_timeline.py <etl> <json>

표본마다 스택을 잎에서 뿌리 쪽으로 훑어, 커널·ntdll·KernelBase 같은 시스템 모듈을 건너뛴
첫 모듈을 「호출자」로 본다. 그래서 커널에서 잡힌 표본도 그 커널 진입을 부른 모듈 몫이 된다.
호출자 바로 아래 시스템 함수(내보낸 이름)도 같이 세어, 무엇을 불러 커널에 들어갔는지 남긴다.
"""
import bisect
import json
import subprocess
import sys
from collections import Counter, defaultdict

import pefile

XPERF = r"C:\Program Files (x86)\Windows Kits\10\Windows Performance Toolkit\xperf.exe"
GAME = "SAN8RPK.exe"
BIN_US = 250_000  # 0.25초 묶음

SYSTEM = {"ntoskrnl.exe", "ntkrnlmp.exe", "hal.dll", "ntdll.dll", "kernelbase.dll", "kernel32.dll",
          "win32u.dll", "ucrtbase.dll", "msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll"}
CALLER_GROUPS = ["게임 본체", "통합 치트", "우리 네이티브", "우리 관리형", "그래픽 드라이버", "스팀", "소리", "기타",
    "시스템 스레드"]
GRAPHICS = ("nvwgf2um", "nvldumd", "d3d11.dll", "dxgi.dll", "d3d12", "nvlddmkm.sys", "dxgkrnl.sys", "dxgmms2.sys")


class Modules:
    """게임 프로세스에 적재된 모듈 주소 범위와 내보낸 함수 이름."""

    def __init__(self) -> None:
        self.bases: list[int] = []
        self.items: list[tuple[int, int, str, str]] = []  # base, end, 이름(소문자), 경로
        self.exports: dict[str, list[tuple[int, str]]] = {}

    def add(self, base: int, end: int, path: str) -> None:
        name = path.replace("/", "\\").rsplit("\\", 1)[-1].lower()
        i = bisect.bisect_left(self.bases, base)
        if i < len(self.bases) and self.bases[i] == base:
            return
        self.bases.insert(i, base)
        self.items.insert(i, (base, end, name, path))

    def find(self, addr: int):
        i = bisect.bisect_right(self.bases, addr) - 1
        if i >= 0 and addr < self.items[i][1]:
            return self.items[i]
        return None

    def export_name(self, item, addr: int) -> str:
        base, _, name, path = item
        if path not in self.exports:
            try:
                pe = pefile.PE(path, fast_load=True)
                pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"]])
                table = sorted((s.address, s.name.decode()) for s in pe.DIRECTORY_ENTRY_EXPORT.symbols if s.name)
            except Exception:
                table = []

            self.exports[path] = table

        table = self.exports[path]
        rva = addr - base
        i = bisect.bisect_right(table, (rva, "\uffff")) - 1

        return f"{name}!{table[i][1]}" if i >= 0 else f"{name}+0x{rva:x}"


def caller_group(item) -> str:
    _, _, name, path = item
    in_windows = "\\windows\\" in path.lower()
    if name == "hid.dll" and not in_windows:
        return "통합 치트"
    if name == "xinput1_4.dll" and not in_windows:
        return "우리 네이티브"
    if name == "san8rpk.exe":
        return "게임 본체"

    if name in ("coreclr.dll", "clrjit.dll", "hostfxr.dll", "hostpolicy.dll",
        "system.private.corelib.dll") or name.startswith("s8."):
        return "우리 관리형"

    if name.startswith(GRAPHICS):
        return "그래픽 드라이버"
    if name.startswith(("steam", "gameoverlay")):
        return "스팀"
    if name.startswith(("xaudio", "audioses", "mmdevapi")):
        return "소리"

    return "기타"


def leaf_group(name: str) -> str:
    if name in ("ntoskrnl.exe", "ntkrnlmp.exe", "hal.dll") or name.endswith(".sys") and not name.startswith(GRAPHICS):
        return "커널"
    if name in ("ntdll.dll", "kernelbase.dll", "kernel32.dll", "win32u.dll"):
        return "시스템 dll"
    return "사용자 코드"


def main(etl: str, output: str) -> None:
    mods = Modules()
    pid = None
    presents: list[int] = []
    main_tid = None
    pending: dict[tuple[int, str], list] = {}  # (시각, 스레드) → [잎 묶음, 마지막 시스템 틀 주소, 시스템 틀 모듈]
    records: list[tuple[int, str, str, str]] = []  # 시각, 스레드, 호출자 묶음, 잎 묶음
    orphan_threads: Counter = Counter()
    orphan_start: dict = {}
    unresolved: Counter = Counter()  # 스택 호출자를 못 찾아 스레드 시작 모듈로 돌린 표본 수
    entries: Counter = Counter()  # (호출자 묶음, 호출자 위치, 불린 시스템 함수) → 커널·시스템 dll 표본 수
    first = last = None

    def finish(key, state, cgroup: str, where: str = "") -> None:
        stamp, tid = key
        records.append((stamp, tid, cgroup, state[0]))
        if state[0] != "사용자 코드":
            api = mods.export_name(state[2], state[1]) if state[1] is not None else "(커널 스택만)"
            entries[(tid, cgroup, where, api)] += 1

    proc = subprocess.Popen([XPERF, "-i", etl, "-a", "dumper"], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                            text=True, encoding="utf-8", errors="replace", bufsize=1 << 20)
    for line in proc.stdout:
        head = line[:48].lstrip()
        if head.startswith("Stack,"):
            if not pending:
                continue
            parts = line.split(",")
            key = (int(parts[1]), parts[2].strip())
            state = pending.get(key)
            if state is None:
                continue
            addr = int(parts[4], 16)
            item = mods.find(addr)

            if item is None or item[2] in SYSTEM or item[2].endswith(".sys") and not item[2].startswith(GRAPHICS):
                if item is not None and not item[2].endswith((".sys", ".exe")) and item[2] != "hal.dll":
                    state[1], state[2] = addr, item  # 사용자 영역 시스템 dll 틀: 호출자가 부른 함수 후보
                continue

            finish(key, state, caller_group(item), f"{item[2]}+0x{addr - item[0]:x}")
            del pending[key]
            continue

        is_sample = head.startswith("SampledProfile,")
        is_present = head.startswith("Microsoft-Windows-DXGI/Present/win:Start,")
        is_image = head.startswith(("I-DCStart,", "I-Start,"))
        if not (is_sample or is_present or is_image):
            continue
        parts = [p.strip() for p in line.split(",")]
        if not parts[1].isdigit() or GAME not in parts[2]:
            continue
        pid = pid or parts[2]
        if parts[2] != pid:
            continue
        stamp = int(parts[1])

        if is_image:
            mods.add(int(parts[3], 16), int(parts[4], 16), parts[8].strip('"') if len(parts) > 8 else "")
            continue

        first = stamp if first is None else first
        last = stamp
        if is_present:
            main_tid = main_tid or parts[3]
            if parts[3] == main_tid:
                presents.append(stamp)
            continue

        item = mods.find(int(parts[4], 16))
        name = item[2] if item else "ntoskrnl.exe"
        start = parts[6].rsplit("!", 1)[-1]
        pending[(stamp, parts[3])] = [leaf_group(name), None, None, int(start, 16) if start.startswith("0x") else 0]

    proc.wait()
    for key, state in pending.items():
        # 스택에 사용자 영역 호출자가 없는 표본(커널 스택만 남은 것): 그 스레드를 시작한 모듈 몫으로 돌린다.
        owner = mods.find(state[3])
        if owner is not None and owner[2] not in SYSTEM:
            finish(key, state, caller_group(owner), f"스레드 시작 {owner[2]}+0x{state[3] - owner[0]:x}")
            unresolved[caller_group(owner)] += 1
        else:
            finish(key, state, "시스템 스레드")
            unresolved["시스템 스레드"] += 1
            orphan_threads[key[1]] += 1
            orphan_start[key[1]] = mods.export_name(owner, state[3]) if owner else f"0x{state[3]:x}"

    # 커널 스택만 남은 표본은 같은 스레드의 나머지 표본이 90% 넘게 한 무리면 그 무리 몫으로 돌린다.
    # (치트 스레드는 VirtualQuery 안에서 잡힌 표본 대부분이 사용자 스택 없이 남는다.)
    per_thread: dict[str, Counter] = defaultdict(Counter)
    for _, tid, cgroup, _ in records:
        if cgroup != "시스템 스레드":
            per_thread[tid][cgroup] += 1

    owner_of = {}
    for tid in orphan_threads:
        if per_thread[tid]:
            group, n = per_thread[tid].most_common(1)[0]
            if n >= 0.9 * sum(per_thread[tid].values()):
                owner_of[tid] = group

    records = [(s, tid, owner_of.get(tid, c) if c == "시스템 스레드" else c, leaf) for s, tid, c, leaf in records]

    # 0.25초 묶음: 모든 스레드, 호출자 기준
    bins: dict[int, Counter] = defaultdict(Counter)
    leaf_bins: dict[int, Counter] = defaultdict(Counter)
    for stamp, _, cgroup, leaf in records:
        bins[stamp // BIN_US][cgroup] += 1
        leaf_bins[stamp // BIN_US][leaf] += 1

    # 틀마다(화면 갱신 사이): 주 스레드와 모든 스레드의 호출자별 표본 수
    frame_main = [Counter() for _ in presents[1:]]
    frame_all = [Counter() for _ in presents[1:]]
    for stamp, tid, cgroup, _ in records:
        i = bisect.bisect_right(presents, stamp) - 1
        if 0 <= i < len(frame_all):
            frame_all[i][cgroup] += 1
            if tid == main_tid:
                frame_main[i][cgroup] += 1

    merged: Counter = Counter()
    for (tid, c, w, a), n in entries.items():
        if c == "시스템 스레드" and tid in owner_of:
            c, w = owner_of[tid], f"스레드 {tid} (사용자 스택 없음)"
        merged[(c, w, a)] += n

    top = [{"caller": c, "where": w, "api": a, "samples": n} for (c, w, a), n in merged.most_common(40)]
    result = {
        "file": etl, "process": pid, "main_tid": main_tid, "bin_us": BIN_US,
        "start_us": first, "end_us": last, "caller_groups": CALLER_GROUPS,
        "cpu_bins": {str(k): dict(v) for k, v in sorted(bins.items())},
        "leaf_bins": {str(k): dict(v) for k, v in sorted(leaf_bins.items())},
        "presents_us": presents,
        "frame_us": [b - a for a, b in zip(presents, presents[1:])],
        "frame_main": [dict(c) for c in frame_main],
        "frame_all": [dict(c) for c in frame_all],
        "kernel_entries": top,
        "by_thread_start": dict(unresolved),
        # 호출자를 끝내 못 찾은 표본이 몰린 스레드: 그 스레드의 다른 표본은 누가 불렀는지 같이 남긴다.
        "orphan_threads": [{"tid": tid, "samples": n, "start": orphan_start[tid], "assigned_to": owner_of.get(tid),
                            "same_thread_callers": dict(per_thread[tid])}
                           for tid, n in orphan_threads.most_common(5)],
    }
    with open(output, "w", encoding="utf-8") as f:
        json.dump(result, f, ensure_ascii=False)
    print(f"{etl}: 표본 {len(records)}, 화면 갱신 {len(presents)}, 모듈 {len(mods.items)}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
