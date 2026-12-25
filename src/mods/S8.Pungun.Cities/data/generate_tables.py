"""data/*.json 의 고칠 자리 목록을 C++ 상수 표(city_tables.inl)로 만든다.

사용: python generate_tables.py
목록 출처: Frida 시험 스크립트 reloc.js(도시 표 변위 347곳, 경계 537곳)와 c8.js(map-sites.json). 게임 판 1.0.1.17109.
"""

import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
OUTPUT = HERE.parent / "city_tables.inl"


def main() -> None:
    tables = json.loads((HERE / "table-sites.json").read_text(encoding="utf-8"))
    bounds = json.loads((HERE / "bound-sites.json").read_text(encoding="utf-8"))
    values = json.loads((HERE / "map-sites.json").read_text(encoding="utf-8"))
    lines = [
        "// generate_tables.py 가 만든 파일이다. 손으로 고치지 말 것.",
        "#pragma once",
        "",
        "// 도시 표(root+0x546808)를 가리키는 4바이트 변위. end 는 표 끝(다음 표 시작 0x5469A8)을 가리킨다.",
        f"inline constexpr TableSite TABLE_SITES[{len(tables)}]{{",
    ]

    for site in tables:
        kind = "TableKind::End" if site["kind"] == "end" else "TableKind::Slot"
        lines.append(f"    {{{site['rva']}, {site['original']}, {kind}}},")

    lines += [
        "};",
        "",
        "// 도시 번호 경계 비교의 1바이트 즉값(0x32: 번호-1 <= 50, 0x34: 번호 < 52).",
        f"inline constexpr BoundSite BOUND_SITES[{len(bounds)}]{{",
    ]
    for site in bounds:
        lines.append(f"    {{{site['rva']}, {site['original']}}},")
    lines += [
        "};",
        "",
        "// 지도 창·세력·작은 지도 즉값(extract_map_sites.py). to 는 도시를 하나 더할 때 값이고,",
        "// n 곳 더하면 to + step*(n-1) 을 쓴다.",
        f"inline constexpr ValueSite VALUE_SITES[{len(values)}]{{",
    ]
    groups = {"map": "SiteGroup::Map", "force": "SiteGroup::Force", "minimap": "SiteGroup::Minimap"}

    for site in values:
        group = groups[site["why"].split()[0]]
        lines.append(f"    {{{site['rva']:#x}, {site['size']}, {site['from']:#x}, {site['to']:#x}, {site['step']}, {group}}},")

    lines += ["};", ""]
    OUTPUT.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print(f"{OUTPUT}: 변위 {len(tables)}곳, 경계 {len(bounds)}곳, 즉값 {len(values)}곳")


if __name__ == "__main__":
    main()
