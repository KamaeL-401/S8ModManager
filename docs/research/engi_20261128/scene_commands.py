"""Read C31S command boundaries from the PK game files without running the game."""
import argparse
import csv
import struct
from pathlib import Path

from scene_messages import decompress, load_members, parts


# Words consumed by each PK dispatcher case (1B97BC0, including its small wrappers).
# The two exceptional end-of-block layouts are handled separately below.
OPCODES_BY_WORDS = {
    1: (0, 5, 7, 260, 270, 280, 283, 288, 290, 293, 295, 300, 899, 1191, 1260, 1261,
        1600, 1730, 1735, 1737, 1745, 2000, 2020, 2220, 2600, 3000, 3010, 3120, 99997,),
    2: (10, 273, 275, 277, 285, 560, 610, 770, 820, 850, 855, 860, 865, 880, 905, 906,
        907, 1000, 1255, 1330, 1335, 1337, 1700, 1713, 1718, 1719, 1720, 1750, 1990, 2010, 2030, 2052,
        2053, 2058,),
    3: (160, 220, 240, 250, 255, 278, 615, 652, 655, 683, 900, 910, 920, 950, 970, 990,
        1060, 1070, 1180, 1185, 1253, 1257, 1290, 1303, 1332, 1338, 1345, 1350, 1355, 1398, 1409, 1900,
        2050, 2105, 2110, 2200, 2210, 3050, 3080, 3090, 3100, 3400,),
    4: (20, 26, 30, 165, 210, 230, 620, 630, 680, 682, 705, 720, 740, 745, 830, 870,
        915, 940, 965, 980, 1010, 1020, 1050, 1080, 1210, 1215, 1270, 1272, 1274, 1276, 1278, 1280,
        1282, 1284, 1286, 1300, 1305, 1320, 1324, 1325, 1339, 1340, 1415, 1435, 1475, 1495, 1515, 1525,
        1535, 1545, 2100, 3040, 3070,),
    5: (25, 45, 50, 75, 170, 640, 688, 700, 710, 735, 743, 747, 750, 840, 960, 1015,
        1030, 1201, 1310, 1360, 1380, 1390, 1410, 1430, 1450, 1455, 1470, 1490, 1510, 1520, 1530, 1540,
        1800, 2090, 3030, 3060, 3110,),
    6: (27, 40, 60, 621, 625, 645, 650, 651, 670, 675, 685, 686, 730, 748, 805, 1200,
        1321, 1440, 1445, 1715, 3020,),
    7: (56, 70, 100, 155, 190, 600, 605, 660, 661, 690, 800,),
    8: (28, 180,),
    9: (55, 662, 1710, 2040,),
    10: (29,),
    11: (755, 1322, 1323, 2070,),
    12: (695, 698, 725, 1400, 2060,),
    13: (1395, 1405,),
    15: (1250,),
    16: (1408,),
}
WIDTH = {op: width for width, group in OPCODES_BY_WORDS.items() for op in group}
COLUMNS = ("archive", "scene", "block", "command", "word_in_block",
           "opcode", "operands", "evidence", "trailing_words")


def scene_commands(members):
    """Yield positions and operands. All indices and offsets below are zero-based."""
    for archive in (0, 4, 6):
        for scene, record in enumerate(parts(decompress(members[archive]), 4)):
            if record[:4] != b"C31S" or len(record) % 4:
                raise ValueError(f"Invalid scene header at {archive}/{scene}")
            words = struct.unpack(f"<{len(record) // 4}i", record)
            count = words[3]
            first = 4 + count
            offsets = words[4:first]
            if count < 0 or len(offsets) != count or any(i < 0 or i % 4 for i in offsets):
                raise ValueError(f"Invalid scene offsets at {archive}/{scene}")
            starts = [first + i // 4 for i in offsets] + [len(words)]
            if sorted(set(starts)) != starts or starts[0] != first:
                raise ValueError(f"Overlapping scene blocks at {archive}/{scene}")
            for block, (a, b) in enumerate(zip(starts, starts[1:])):
                total = words[a]
                pos = a + 1
                for index in range(total):
                    loc = (archive, scene, block, index)
                    if pos >= b or words[pos] not in WIDTH:
                        raise ValueError(f"Missing or unknown opcode at {loc}")
                    op = words[pos]
                    width = WIDTH[op]
                    status = "dispatcher-and-block"
                    trailing = ()
                    if index + 1 == total:
                        if op == 28 and b - pos == 4 and width == 8:
                            width, status = 4, "short-final-28"
                        if op == 1710 and b - pos == width + 2:
                            trailing = words[pos + width:b]
                            status = "two-extra-words-after-final-1710"
                    end = pos + width
                    if end > b:
                        raise ValueError(f"Opcode crosses its block at {loc}")
                    yield (*loc, pos - a - 1, op, words[pos + 1:end], status, trailing)
                    pos = end + len(trailing)
                if pos != b:
                    raise ValueError(f"Block size mismatch at {archive}/{scene}/{block}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("out", type=Path, help="CSV file")
    args = parser.parse_args()
    members = load_members(args.game / "RES_PK/res_0004.bin")
    with args.out.open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file, lineterminator="\n")
        writer.writerow(COLUMNS)
        for ar, sc, bl, i, word, op, operands, note, trailing in scene_commands(members):
            writer.writerow((ar, sc, bl, i, word, op, " ".join(map(str, operands)),
                             note, " ".join(map(str, trailing))))


if __name__ == "__main__":
    main()

