"""ETW 기록(.etl)에서 게임 프로세스의 시간별 CPU 사용과 틀 시간을 뽑아 JSON 으로 쓴다.

    python extract_timeline.py <기록.etl> <결과.json>

xperf -a dumper 출력을 한 줄씩 읽는다. 시각 단위는 마이크로초이고 기록 시작 기준이다.
"""
import json
import subprocess
import sys
from collections import defaultdict

XPERF = r"C:\Program Files (x86)\Windows Kits\10\Windows Performance Toolkit\xperf.exe"
GAME = "SAN8RPK.exe"
BIN_US = 250_000  # CPU 사용 묶음 간격 0.25초

# 모듈 이름 → 그래프에서 쓰는 묶음.
GROUPS = {
    "ntoskrnl.exe": "커널", "ntkrnlmp.exe": "커널",
    "ntdll.dll": "ntdll",
    "san8rpk.exe": "게임 본체",
    "nvwgf2umx.dll": "그래픽 드라이버", "nvwgf2um.dll": "그래픽 드라이버", "nvlddmkm.sys": "그래픽 드라이버",
    "d3d11.dll": "그래픽 드라이버", "dxgkrnl.sys": "그래픽 드라이버", "dxgmms2.sys": "그래픽 드라이버",
    "hid.dll": "통합 치트",
    "xinput1_4.dll": "우리 네이티브",
    "coreclr.dll": "우리 관리형", "clrjit.dll": "우리 관리형", "unknown": "우리 관리형",
}


def group_of(image_function: str) -> str:
    # 덤프는 XInput1_4.dll 처럼 대소문자를 섞어 쓰므로 소문자로 맞춰 찾는다.
    module = image_function.split("!", 1)[0].strip().strip('"').lower()
    if module.startswith("s8."):  # AOT 로 낸 우리 모드 dll(S8.SortiePreview.dll 등)
        return "우리 관리형"
    return GROUPS.get(module, "기타")


def main(etl: str, output: str) -> None:
    pid = None
    bins: dict[int, dict[str, int]] = defaultdict(lambda: defaultdict(int))
    presents: list[int] = []
    first = last = None
    proc = subprocess.Popen([XPERF, "-i", etl, "-a", "dumper"], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                            text=True, encoding="utf-8", errors="replace", bufsize=1 << 20)
    for line in proc.stdout:
        head = line[:48].lstrip()
        is_sample = head.startswith("SampledProfile,")
        is_present = head.startswith("Microsoft-Windows-DXGI/Present/win:Start,")
        if not (is_sample or is_present):
            continue
        parts = [p.strip() for p in line.split(",")]
        if not parts[1].isdigit():
            continue  # 머리줄
        stamp = int(parts[1])
        process = parts[2]
        if GAME not in process:
            continue
        if pid is None:
            pid = process
        if process != pid:
            continue
        first = stamp if first is None else first
        last = stamp
        if is_sample:
            bins[stamp // BIN_US][group_of(parts[7])] += 1
        else:
            presents.append(stamp)
    proc.wait()

    frames = [b - a for a, b in zip(presents, presents[1:])]
    result = {
        "file": etl,
        "process": pid,
        "bin_us": BIN_US,
        "start_us": first,
        "end_us": last,
        # 표본은 1ms 마다 한 번이라 개수 = CPU 밀리초. 묶음 하나가 0.25초이니 코어 수 = 개수 / 250.
        "cpu_bins": {str(k): dict(v) for k, v in sorted(bins.items())},
        "presents_us": presents,
        "frame_us": frames,
    }
    with open(output, "w", encoding="utf-8") as f:
        json.dump(result, f, ensure_ascii=False)
    print(f"{etl}: 표본 묶음 {len(bins)}, 화면 갱신 {len(presents)}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
