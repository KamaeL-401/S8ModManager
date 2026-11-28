"""Verify PK event resources, the Release proxy and native slot isolation offline."""
import argparse
import hashlib
import json
import re
import struct
import subprocess
from pathlib import Path

import pefile

from event_programs import action_widths, archives, split_actions, subprograms
from extract_catalog import extract
from scene_messages import find_scene_dialogue, load_members, load_messages, message_key, resolver, tokens, xl_rows


HERE = Path(__file__).resolve().parent
RETAIL = {
    501: ("수경의 가르침", 0, {14: (560001, (560130,)), 15: (560010, (560157,))}),
    546: ("형초 제패", 45, {137: (520060, (520741, 520742)), 138: (520065, (520769,))}),
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def asset_keys(game):
    events, empty, _, catalog = extract(game, "PK")
    expected = json.loads((HERE / "data/catalog-evidence.json").read_text(encoding="utf-8"))["PK"]
    require(catalog["source_sha256"] == expected["source_sha256"], "Unexpected Korean PK catalog or message build")
    require(any(r["사건_ID"] == 1100 and not r["사건_유형값"] and not r["사건명"] for r in empty),
            "Retail slot 1100 must be an unnamed, unlinked event of type zero")
    by_event = {r["사건_ID"]: r for r in events}

    archive = game / "RES_PK/res_0004.bin"
    evidence = json.loads((HERE / "data/program-evidence.json").read_text(encoding="utf-8"))["pk"]
    require(hashlib.sha256(archive.read_bytes()).hexdigest() == evidence["sha256"], "Unexpected PK event archive")
    programs = list(subprograms(archives(archive)))
    require(all(r[0] != 1100 for r in programs), "Retail slot 1100 has its own S13 program")
    widths = action_widths(programs)
    members = load_members(archive)
    commands = list(find_scene_dialogue(members))
    messages = load_messages(game / "0001_PK_KR/GameMsg.bin")
    resolve = resolver(messages)
    first = {xl: row[9] for xl, ordinal, row in xl_rows(members[2]) if ordinal == 1}
    dialogue_keys, description_keys = [], []
    for event, (name, scene, expected_talks) in RETAIL.items():
        entry = by_event[event]
        require(entry["사건명"] == name and entry["설명문"], f"Event {event} title/description changed")
        description_keys.append(entry["설명_키"])
        scenes = [action for source, *_, streams in programs if source == event for count, words in streams
                  for action in split_actions(count, words, widths) if action[0] in (100, 110)]
        require(scenes == [(100, scene)], f"Event {event} no longer calls scene {scene}")
        talks = [r[4] for r in commands if r[:2] == (0, scene)]
        require(talks == list(expected_talks), f"Event {event} scene dialogue changed: {talks}")
        for xl in talks:
            key = message_key(first[xl])
            leaves = tuple(resolve(key))
            require((key, leaves) == expected_talks[xl], f"Event {event} XL {xl} first Korean line changed")
            for leaf in leaves:
                group, index = divmod(leaf, 20000)
                require(tokens(messages[group][index])[0], f"Korean message {leaf} has no literal text")
            dialogue_keys.append(key)
        print(f"PK {event} {name}: C31S 0/{scene}, XL {talks}, description {entry['설명_키']}")
    return dialogue_keys + description_keys


def verify_proxy(path):
    """MSVC x64 Release constructs consecutive three-pointer hook records on the stack."""
    with pefile.PE(str(path), fast_load=True) as pe:
        require(pe.FILE_HEADER.Machine == 0x8664, "Expected an x64 proxy DLL")
        code = next(s for s in pe.sections if s.Name.rstrip(b'\0') == b'.text').get_data()
        timestamp = pe.FILE_HEADER.TimeDateStamp
    # mov qword ptr [rbp+disp32], imm32. Match both the adjacent instructions
    # and their 24-byte destination stride to distinguish registration from an RVA reference.
    prefix = b'\x48\xc7\x85'
    anchor = re.compile(re.escape(prefix) + b'.{4}' + re.escape(struct.pack('<I', 0x755F70)), re.DOTALL)
    required = (0x755F70, 0x1B16A30, 0x1B8E720, 0x1E1C610, 0x1D85AC0)
    schedules = []
    for match in anchor.finditer(code):
        at = match.start()
        offset, = struct.unpack_from('<i', code, at + 3)
        schedule = []
        while code[at:at+3] == prefix:
            slot, target = struct.unpack_from('<iI', code, at + 3)
            if slot != offset + 24 * len(schedule):
                break
            schedule.append(target)
            at += 11
        if schedule[:3] == list(required[:3]):
            schedules.append(schedule)
    require(len(schedules) == 1, "Cannot identify a unique supported MSVC Release hook registration array")
    for target in (0x17DAD60, 0x1B83040):
        require(struct.pack('<I', target) not in code, f"Release proxy still references shared lookup 0x{target:X}")
    require(schedules[0][:len(required)] == list(required), "Unexpected hook registration neighbors")
    print(f"Proxy PE {timestamp:#x}: verified registration neighbors, shared lookups absent from .text", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Unmodified Korean PK resource directory")
    parser.add_argument("proxy", type=Path, help="Built MSVC x64 Release xinput1_4.dll")
    parser.add_argument("native_check", type=Path, help="Built tests/scripting/ChronicleLifecycleChecks.cpp")
    args = parser.parse_args()
    keys = asset_keys(args.game)
    verify_proxy(args.proxy)
    subprocess.run([str(args.native_check.resolve()), *map(str, keys)], check=True)
    print(f"Offline native 501/546 before and after 1100: PASS, Korean keys {keys}")


if __name__ == "__main__":
    main()
