"""설치본의 개혁 식별자에 원본 한국어 이름과 배치 좌표를 연결한다."""
from pathlib import Path
import json
import re
import struct
import sys
import xml.etree.ElementTree as ET


def entries(file):
    magic, flags, _, dependencies, count, length, _ = struct.unpack("<4s6I", file.read(28))
    if magic != b"PFH5":
        raise ValueError(magic)
    file.seek(dependencies, 1)
    index = file.read(length)
    offset = file.tell()
    cursor = 0

    for _ in range(count):
        size, = struct.unpack_from("<I", index, cursor)
        cursor += 4 + 4 * bool(flags & 64)
        compressed = index[cursor]
        cursor += 1
        end = index.index(0, cursor)
        name = index[cursor:end].decode().replace(chr(92), "/")
        yield name, offset, size, compressed
        offset += size
        cursor = end + 1


if __name__ == "__main__":
    source = Path(sys.argv[1])
    output = Path(sys.argv[2])
    layout = ET.parse(output / "ui/tech_trees/tech_tree.twui.xml")
    nodes = {}

    for node in layout.find("components"):
        if node.get("template_id") == "tech_template":
            nodes[node.attrib["id"]] = {"position": [int(float(v)) for v in node.attrib["offset"].split(",")]}

    translations = {}
    effect_names = {}
    building_names = {}
    unit_names = {}

    with (source / "local_kr.pack").open("rb") as file:
        for path, offset, size, compressed in entries(file):
            if not path.endswith(".loc"):
                continue
            file.seek(offset)
            data = file.read(size)
            if compressed or data[:6] != b"\xff\xfeLOC\0":
                raise ValueError(path)
            count, = struct.unpack_from("<I", data, 10)
            cursor = 14

            for _ in range(count):
                fields = []
                for field in range(2):
                    length, = struct.unpack_from("<H", data, cursor)
                    cursor += 2
                    fields.append(data[cursor:cursor+2*length].decode("utf-16le"))
                    cursor += 2*length

                cursor += 1
                key, text = fields
                if key.startswith("land_units_onscreen_name_"):
                    unit_names[key.removeprefix("land_units_onscreen_name_")] = text
                if key.startswith("building_culture_variants_name_"):
                    building_names[key.removeprefix("building_culture_variants_name_")] = text
                if key.startswith("effects_description_"):
                    effect_names[key.removeprefix("effects_description_")] = text
                if key.startswith("ui_text_replacements_localised_text_"):
                    translations[key.removeprefix("ui_text_replacements_localised_text_")] = text

                for prefix, target in (("technologies_onscreen_name_", "name"),
                    ("technologies_short_description_", "description")):
                    if key.startswith(prefix) and key[len(prefix):] in nodes:
                        nodes[key[len(prefix):]][target] = text

    missing = [key for key, node in nodes.items() if not node.get("name")]
    if missing:
        raise ValueError(missing)
    for node in nodes.values():
        for field in ("name", "description"):
            node[field] = re.sub(r"\{\{tr:([^}]+)\}\}", lambda m: translations[m[1]], node[field])
        node["requires"] = []

    required_tech = {}
    permitted_units = []
    with (source / "database.pack").open("rb") as file:
        for path, offset, size, compressed in entries(file):
            if path in ("db/campaign_unit_requirements_tables/data__",
                "db/campaign_unit_permission_requirements_tables/data__"):
                file.seek(offset)
                data = file.read(size)
                requirement = None

                for match in re.finditer(rb"3k_[a-z0-9_]+", data):
                    if struct.unpack_from("<H", data, match.start()-2)[0] != len(match[0]):
                        continue
                    field = match[0].decode()
                    if "_unit_requirement_" in field:
                        requirement = field
                    elif requirement and path == "db/campaign_unit_requirements_tables/data__" and field in nodes:
                        required_tech[requirement] = field
                    elif requirement and path == "db/campaign_unit_permission_requirements_tables/data__" and field in unit_names:
                        permitted_units.append((requirement, field))
                        requirement = None

            if path == "db/technology_effects_junction_tables/data__":
                file.seek(offset)
                data = file.read(size)
                count, = struct.unpack_from("<I", data, 79)
                cursor = 83

                for _ in range(count):
                    fields = []
                    for _ in range(3):
                        length, = struct.unpack_from("<H", data, cursor)
                        cursor += 2
                        fields.append(data[cursor:cursor + length].decode())
                        cursor += length

                    value, = struct.unpack_from("<f", data, cursor)
                    cursor += 4
                    key, effect, scope = fields

                    if key in nodes:
                        nodes[key].setdefault("originalEffects", []).append({
                            "effect": effect, "scope": scope, "value": value,
                            "description": re.sub(r"\{\{tr:([^}]+)\}\}", lambda m: translations[m[1]],
                                effect_names.get(effect, ""))
                        })

                assert cursor == size

            if path in ("db/technology_required_building_levels_junctions_tables/data__",
                        "db/building_level_required_technology_junctions_tables/data__"):
                file.seek(offset)
                data = file.read(size)
                count, = struct.unpack_from("<I", data, 79)
                cursor = 83

                for _ in range(count):
                    fields = []
                    for _ in range(2):
                        length, = struct.unpack_from("<H", data, cursor)
                        cursor += 2
                        fields.append(data[cursor:cursor+length].decode())
                        cursor += length

                    if path.startswith("db/building_level_required_"):
                        building, key = fields
                        if key in nodes:
                            nodes[key].setdefault("unlockedBuildings", []).append({
                                "key": building, "name": building_names.get(building, "")
                            })
                    else:
                        key, building = fields
                        if key in nodes:
                            nodes[key].setdefault("originalBuildings", []).append(building)

                assert cursor == size

            if path == "db/technologies_tables/data__":
                file.seek(offset)
                table = file.read(size)
                for key, node in nodes.items():
                    field = struct.pack("<H", len(key)) + key.encode()
                    row = table.index(field) + len(field)
                    category_length, = struct.unpack_from("<H", table, row)
                    row += 2 + category_length + 4
                    icon_length, = struct.unpack_from("<H", table, row)
                    node["icon"] = table[row+2:row+2+icon_length].decode()

            if path != "db/technology_node_links_tables/data__":
                continue
            file.seek(offset)
            data = file.read(size)
            version, count = struct.unpack_from("<I x I", data, 82)
            if compressed or version != 2:
                raise ValueError(path)
            cursor = 91

            for _ in range(count):
                keys = []
                for padding in (4, 16):
                    length, = struct.unpack_from("<H", data, cursor)
                    cursor += 2
                    keys.append(data[cursor:cursor+length].decode())
                    cursor += length + padding

                child, parent = keys
                if child in nodes and parent in nodes:
                    nodes[child]["requires"].append(parent)

            assert cursor == size

    for requirement, unit in dict.fromkeys(permitted_units):
        if requirement in required_tech:
            unlocked = nodes[required_tech[requirement]].setdefault("unlockedUnits", [])
            if unit_names[unit] not in unlocked:
                unlocked.append(unit_names[unit])

    icons = {"ui/campaign ui/technologies/" + node["icon"] + ".png" for node in nodes.values()}
    with (source / "data.pack").open("rb") as file:
        for path, offset, size, compressed in entries(file):
            if path in icons:
                file.seek(offset)
                picture = file.read(size)
                if compressed or not picture.startswith(b"\x89PNG"):
                    raise ValueError(path)
                destination = output / path
                destination.parent.mkdir(exist_ok=True, parents=True)
                destination.write_bytes(picture)
                icons.remove(path)

    if icons:
        raise ValueError(sorted(icons))
    (output / "reform-nodes.ko.json").write_text(json.dumps(nodes, ensure_ascii=False, indent=2), encoding="utf8")
    print(len(nodes))
