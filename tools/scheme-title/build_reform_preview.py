"""추출한 개혁 배치와 그림에서 시험판 전용 개화 연속 그림을 만든다."""
from functools import lru_cache
from math import sin
from pathlib import Path
import json
import gzip
import re
import xml.etree.ElementTree as ET

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageEnhance, ImageFont
from build_titles import g1t

root = Path(__file__).resolve().parents[2]
source = root / "out/reform-original"
output = source / "reform-bloom"
output.mkdir(exist_ok=True)
layout = ET.parse(source / "ui/tech_trees/tech_tree.twui.xml")
parts = {n.get("this"): n for n in layout.find("components")}
templates = {n.tag: n for n in ET.parse(source / "template.xml").find("components")}
header = (root / "src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t").read_bytes()
(output / "detail-flow.g1t").write_bytes(g1t(Image.open(source / "ui/ink/3k_info_panel_bottom.dds").convert("RGBA").resize((256, 512), Image.Resampling.LANCZOS), header))
(output / "heading-flow.g1t").write_bytes(g1t(Image.open(source / "ui/ink/3k_campaign_context_list_flow.dds").convert("RGBA").resize((256, 128), Image.Resampling.LANCZOS), header))
(output / "tree-flow.g1t").write_bytes(g1t(Image.open(source / "ui/ink/3k_campaign_techtree_base_flow.dds").convert("RGBA").resize((1024, 512), Image.Resampling.LANCZOS), header))
ink = Image.open(source / "ui/ink/3k_campaign_techtree_base.dds")

# 먹의 농담은 녹색 통로에, 처음부터 보이는 줄기는 투명도 통로에 담겨 있다.
density = (255 - np.asarray(ink.getchannel("G")).astype(float)) / 255
# 원본 영상의 굵은 줄기는 먹 농도 0.55에서 밝기 27, 0.95에서 17이다.
# 가지의 개방 마스크를 적용하기 전에 먹 자체의 농담을 맞춘다.
density = 1 - (1 - density) ** 3.5

# 원본 먹 그림의 한 화소 테두리가 종이 위에 선으로 드러나지 않게 한다.
density[[0,-1],:] = density[[1,-2],:]
density[:,[0,-1]] = density[:,[1,-2]]

# 원본 영상의 정렬된 장면을 12×8칸으로 나눠 각 칸의 밝기 80백분위를 측정했다.
# 먹선과 꽃이 있는 칸에서도 바탕의 밝기를 따라가되 글자나 표식은 옮기지 않는다.
paper_light = np.array([
    [211,213,208,211,215,216,216,215,214,216,214,208],
    [211,212,210,211,215,216,216,215,211,210,213,211],
    [200,206,209,213,216,216,216,216,214,213,209,209],
    [192,202,209,214,216,216,216,216,214,213,207,202],
    [188,199,209,214,216,216,216,216,215,212,207,201],
    [188,203,207,215,216,216,216,216,215,213,209,209],
    [199,208,211,215,216,216,216,216,215,217,214,215],
    [195,195,206,211,215,216,216,216,216,215,220,217],
], dtype="uint8")
paper = np.asarray(Image.fromarray(paper_light).resize(ink.size, Image.Resampling.BICUBIC), dtype=float)[...,None]

atlases = {key: Image.open(source / f"ui/3dui/textures/techtree_{key}.dds").convert("RGBA")
           for key in ("flowers", "branch_with_buds")}

# 같은 다섯 기법에서 측정한 원본/시험판 꽃잎의 채널별 중앙값 비율.
r, g, b, alpha = atlases["flowers"].split()
atlases["flowers"] = Image.merge("RGBA", (
    r.point(lambda v: round(v * 198 / 218)),
    g.point(lambda v: round(v * 67 / 77)),
    b.point(lambda v: round(v * 112 / 114)),
    alpha,
))


def pair(node, key):
    return tuple(round(float(x)) for x in node.get(key, "0,0").split(","))


def blossom(tag):
    """원본 꽃 재질 값: 시작 크기, 시작 시각, 중심점, 사인 상한, 나타나기(앞 송이 하나만 투명에서 시작)."""
    props = {p.get("name"): (float(p.get("x")), float(p.get("y")))
             for p in templates[tag].findall(".//material_m_parameter_overrides/property")}
    hide = templates[tag].find("animations/hide/frames/frame")
    fade = int(hide.get("interpolationpropertymask")) & 64 and hide.get("targetmetrics_m_colour", "").endswith("00")

    return (props["start_scale"][0], props["time"][0], props["pivot_offset"],
            props["sinewave_value_cap"][0], 1.0 if fade else 0.0)


GROW = 4  # 원본 꽃 재질의 grow_speed. 모든 송이가 같다.


def final_shrink(scale, cap):
    """재질 시각 1 에서의 축소 배율. 셰이더의 마지막 장면과 정지 그림이 같아야 한다."""
    return 1 / scale + (1 - 1 / scale) * sin(min(GROW / 3, cap))


@lru_cache(None)
def sprite(tag, width, height, step):
    props = {p.get("name"): p.get("x") for p in templates[tag].findall(".//material_m_parameter_overrides/property")}
    sheet = atlases["flowers" if tag.startswith("flower") else "branch_with_buds"]
    row = int(props["row"])-1
    h = sheet.height // int(props["row_count"])
    w = sheet.width / int(props["frame_count"])

    return sheet.crop((round(step*w), row*h, round((step+1)*w), (row+1)*h)).resize((width,height),
        Image.Resampling.LANCZOS)


# 참고 영상에서 이미 꽃이 핀 군사 계통 다섯 자리. 시험 장면의 초기 개방 상태다.
opened = {"3k_main_tech_fire_" + key for key in (
    "tier0_regional_commissioners", "tier1_garrison_conscripts", "tier1_military_markets",
    "tier2_convict_drafts", "tier2_retainer_armies")}
placements = []
for item in layout.find("hierarchy").iter():
    node = parts[item.get("this")] if item.get("this") in parts else None
    if node is None or node.get("template_id") != "tech_template":
        continue
    x,y = pair(node,"offset")

    for child in item.iter():
        if not child.tag.startswith(("flower_back","flower_front","tech_branch_with_buds")):
            continue
        part = parts[child.get("this")]
        dx,dy = pair(part,"offset")
        placements.append((x+dx,y+dy,child.tag,*pair(part,"dimensions"),node.attrib["id"]))

# 선택한 한 기법의 꽃만 독립된 투명 그림으로 재생한다.
left, top, side = 1110, 208, 192
paper_tile = Image.open(source / "ui/skins/default/panel_background_paper_tile_small.png").convert("RGB")
grain = np.asarray(paper_tile.convert("L"), dtype=float)
grain -= grain.mean()
grain = np.tile(grain, (1080//grain.shape[0]+1,1920//grain.shape[1]+1))[:1080,:1920]
nodes = json.loads((source / "reform-nodes.ko.json").read_text(encoding="utf8"))
records = [
    {"Key": key, "Position": node["position"], "Name": node["name"], "Requires": node["requires"]}
    for key, node in nodes.items()
]
(output / "hit.g1t").write_bytes(g1t(Image.new("RGBA",(4,4)),header))

# research_glow uses tile 3 of an 8x8 atlas, then tile 3 of its 2x2 subdivision.
glow = Image.open(source / "vfx/textures/3k_base_set_a_diffuse.dds").crop((448,64,512,128))
glow_xml = (source / "vfx/3k_main_lib_ui.xml").read_text(encoding="utf-16")
library = ET.fromstring("<library>" + glow_xml.split("?>",1)[1] + "</library>")
curve = library.find(".//behaviour_chain[@id='research_glow']//property[@name='curve_alpha']").text
keys = sorted(tuple(map(float, entry.split(",")[:2])) for entry in curve.split("|")[0].split(";")[1:])

for tick in range(40):
    opacity = np.interp(tick / 40, *zip(*keys)) * .8
    frame = glow.copy()
    frame.putalpha(glow.getchannel("A").point(lambda a: round(a * opacity)))
    (output / f"hover-{tick:02}.g1t").write_bytes(g1t(frame,header))

panel = Image.open(source / "ui/skins/default/ink_background_tile.png").convert("RGBA").resize((320,420))
# 원본 녹화의 설명창 윤곽. 글자와 기호가 있는 안쪽은 불투명 먹으로 채운다.
detail_edge = Image.open(source / "reference-hover-label.jpg").crop((876,60,1024,220)).convert("L")
detail_alpha = detail_edge.point(lambda v: round(255 * max(0,min(1,(202-v)/190))))
ImageDraw.Draw(detail_alpha).polygon([(19,50),(118,39),(147,36),(147,132),(122,137),(20,137)], fill=255)
detail_ink = Image.new("RGBA",detail_edge.size,(10,7,9,0))
detail_ink.putalpha(detail_alpha)

# 원본 녹화에서 먹칠의 바깥선을 얻고, 글자와 숫자가 있던 안쪽은 먹으로 채운다.
plate = Image.open(source / "title-source-frame.jpg").crop((457,24,581,72)).convert("L")
alpha = plate.point(lambda light: min(255, max(0, round((207-light)*255/207))))
ImageDraw.Draw(alpha).rectangle((14,12,90,34), fill=255)
ink_plate = Image.new("RGBA", plate.size)
ink_plate.putalpha(alpha)
(output / "heading-ink.g1t").write_bytes(g1t(ink_plate.resize((256,128),Image.Resampling.LANCZOS),header))
timer = Image.open(source / "ui/skins/default/large/tech_timer.png").convert("RGBA")
(output / "book-seal.g1t").write_bytes(g1t(timer.resize((128,128), Image.Resampling.LANCZOS),header))

# 원본 창 테두리 안의 공통 메뉴 먹칠. 세 기호 자리는 별도 단추가 덮는다.
menu_ink = Image.open(source / "title-source-frame.jpg").crop((943,25,1023,54)).convert("L")
menu_alpha = menu_ink.point(lambda light: min(255, max(0, round((206-light)*255/206))))
brush = ImageDraw.Draw(menu_alpha)
for center in (35,52,69):
    brush.ellipse((center-5,5,center+5,16),fill=235)
menu_plate = Image.new("RGBA", menu_ink.size)
menu_plate.putalpha(menu_alpha)
(output / "menu-ink.g1t").write_bytes(g1t(menu_plate.resize((256,64),Image.Resampling.LANCZOS),header))
menu = ET.parse(source / "ui/common ui/menu_bar.twui.xml").find("components")

for name in ("button_help", "button_main_nemu", "button_academy"):
    button = menu.find(name)
    template = ET.parse(source / f"ui/templates/{button.get('template_id')}.twui.xml")
    control = next(n for n in template.find("components") if n.find("states/active/imagemetrics") is not None)
    textures = {item.get("this"): source / override.get("value").replace(chr(92), "/")
                for item, override in zip(control.find("componentimages"), button.find("override_images"), strict=True)}
    states = ("active", "hover", "selected", "selected_hover") if name == "button_help" else ("active", "hover")

    for state in states:
        surface = control.find(f"states/{state}")
        size = int(surface.get("width")), int(surface.get("height"))
        drawing = Image.new("RGBA", size)

        for layer in surface.find("imagemetrics"):
            extent = int(layer.get("width")), int(layer.get("height"))
            part = Image.open(textures[layer.get("componentimage")]).convert("RGBA").resize(extent,
                Image.Resampling.LANCZOS)
            if layer.get("shader_name") == "overlay_t0" and drawing.size == extent:
                overlay = ImageChops.overlay(drawing.convert("RGB"), part.convert("RGB")).convert("RGBA")
                overlay.putalpha(part.getchannel("A"))
                part = overlay

            offset = tuple(round(float(v)) for v in layer.get("offset","0,0").split(","))
            drawing.alpha_composite(part,offset)

        (output / f"{name}-{state}.g1t").write_bytes(g1t(drawing.resize((64,64),Image.Resampling.LANCZOS),header))

research_button = ET.parse(source / "template.xml").find("components/button_research")
textures = {i.get("this"): source / i.get("imagepath") for i in research_button.find("componentimages")}
for state in ("active", "hover", "down"):
    surface = research_button.find(f"states/{state}")
    size = int(surface.get("width")), int(surface.get("height"))
    button = Image.new("RGBA", size)

    for layer in surface.find("imagemetrics"):
        part = Image.open(textures[layer.get("componentimage")]).convert("RGBA")
        width, height = int(layer.get("width")), int(layer.get("height"))
        if layer.get("margin"):
            l,t,r,b = (int(float(v)) for v in layer.get("margin").split(","))
            patch = Image.new("RGBA",(width,height))
            sx,sy = (0,l,part.width-r,part.width),(0,t,part.height-b,part.height)
            dx,dy = (0,l,width-r,width),(0,t,height-b,height)

            for j in range(3):
                for i in range(3):
                    tile = part.crop((sx[i],sy[j],sx[i+1],sy[j+1]))
                    patch.paste(tile.resize((dx[i+1]-dx[i],dy[j+1]-dy[j]),Image.Resampling.LANCZOS),(dx[i],dy[j]))

            part = patch
        else:
            part = part.resize((width,height),Image.Resampling.LANCZOS)

        opacity = int(layer.get("colour","#FFFFFFFF")[-2:],16)
        part.putalpha(part.getchannel("A").point(lambda a: round(a*opacity/255)))
        button.alpha_composite(part,((size[0]-width)//2,(size[1]-height)//2))

    for role, caption in (("ruler","개방"),("governor","건의")):
        face = button.copy()
        ImageDraw.Draw(face).text((65,20),caption,anchor="mm",
            font=ImageFont.truetype("C:/Windows/Fonts/malgunbd.ttf",18),fill="white")
        (output / f"unlock-{role}-{state}.g1t").write_bytes(g1t(face.resize((256,64),Image.Resampling.LANCZOS),header))

guide = panel.copy()
pen = ImageDraw.Draw(guide)
guide_title = ImageFont.truetype("C:/Windows/Fonts/malgunbd.ttf", 25)
guide_body = ImageFont.truetype("C:/Windows/Fonts/malgun.ttf", 18)
pen.text((16,18), "기법 개방", font=guide_title, fill="#fff4cf")
pen.line((16,60,304,60), fill="#9b8968")
pen.multiline_text((16,72),
    '공방 연구 1000점마다 기법\n개방서 한 권을 얻습니다.\n\n기법을 누르면 설명이 고정되고,\n다시 누르면 고정이 풀립니다.\n\n선행 기법을 모두 열었으면\n군주는 「개방」을, 태수와 도독은\n「건의」를 누르십시오. 군주는\n건의를 받아들입니다.\n\n확정하면 개방서 한 권을 씁니다.', font=guide_body, spacing=3, fill="white")
(output / "reform-guide.g1t").write_bytes(g1t(guide.resize((512,512), Image.Resampling.LANCZOS),header))

# 정보(≡) 창: 제목만 그림에 두고, 세력마다 다른 현황 글자는 화면이 얹는다.
info = panel.copy()
pen = ImageDraw.Draw(info)
pen.text((16,18), "기법 정보", font=guide_title, fill="#fff4cf")
pen.line((16,60,304,60), fill="#9b8968")
(output / "reform-info.g1t").write_bytes(g1t(info.resize((512,512), Image.Resampling.LANCZOS),header))
heading = Image.new("RGBA", (256,128))
pen = ImageDraw.Draw(heading)
pen.rectangle((108,24,245,101), outline="black", width=5)
pen.text((177,62), "기법", font=ImageFont.truetype("C:/Windows/Fonts/malgunbd.ttf",48), anchor="mm", fill="black")
pen.text((34,62), "닫기", font=ImageFont.truetype("C:/Windows/Fonts/malgun.ttf",27), anchor="mm", fill="black")
(output / "tree-heading.g1t").write_bytes(g1t(heading,header))
title_font = ImageFont.truetype("C:/Windows/Fonts/malgunbd.ttf",24)
body_font = ImageFont.truetype("C:/Windows/Fonts/malgun.ttf",20)

# The original building marker is bottom-centred and tinted black.
building_lock = Image.new("RGBA", (16,16))
building_lock.putalpha(Image.open(source / "ui/skins/default/icon_lock_spacebar.png").convert("RGBA").getchannel("A"))
hidden = np.zeros_like(density)
visible = np.zeros_like(density)
masks = {}
unavailable = np.zeros_like(density)
initial = np.zeros_like(density)

for path in (source / "ui/campaign ui/technology_masks").glob("*.png"):
    if path.stem not in nodes:
        continue
    mask = Image.open(path)
    x,y,*_ = map(float,mask.info["Comment"].removeprefix("margin:").rstrip(";").split(","))
    x,y = round(x),round(y)
    alpha = np.asarray(mask.getchannel("A"))/255
    masks[path.stem] = (x,y,alpha)
    initial_field = unavailable if nodes[path.stem]["requires"] else initial
    area = initial_field[y:y+mask.height,x:x+mask.width]
    np.maximum(area,alpha,out=area)
    field = visible if opened.issuperset(nodes[path.stem]["requires"]) else hidden
    region = field[y:y+mask.height,x:x+mask.width]
    np.maximum(region,np.asarray(mask.getchannel("A"))/255,out=region)

blend = float(layout.find(".//callback_with_context[@callback_id='CampaignTechTreeMask']//property[@name='mask_blend']").get("value"))


def ink_tree(strength):
    layer = Image.new("RGBA", ink.size, (18, 16, 21, 0))
    layer.putalpha(Image.fromarray(np.rint(np.clip(strength, 0, 1) * 255).astype("uint8")))
    return layer


ink_rgba = np.asarray(ink.convert("RGBA"), dtype=float) / 255
order_map, grain_map, ink_shape = ink_rgba[...,0], ink_rgba[...,1], ink_rgba[...,2]
noise_tile = Image.open(source / "commontextures/fractal_noise_grey.dds").convert("RGBA")

# 나무: 잠긴 가지는 원본의 mask_blend 만큼 옅다. 열린 가지는 가지 그림이 그만큼을 다시 채운다.
base_shape = ink_shape * (1 - blend * unavailable * (1 - initial))


def resize_channels(picture, size):
    """채널마다 따로 크기를 바꾼다. 먹 재료의 알파는 순서 값이라 투명도가 아니다: PIL 은 RGBA 를
    알파를 곱해 줄이므로, 순서가 0 인 곳(밑동 한가운데)의 모양·결 값이 지워져 구멍이 뚫린다."""
    return Image.merge(picture.mode, [band.resize(size, Image.Resampling.LANCZOS) for band in picture.split()])


def raw_g1t(picture, size=None):
    """압축 없는 g1t(형식 1, 화소는 BGRA 순). 먹 재료는 순서·모양 값을 그대로 지켜야 한다:
    DXT5 는 4x4 덩어리마다 값을 몇 단계로 뭉개서, 먹 앞선이 그 경계를 따라 격자로 드러난다."""
    if size:
        picture = resize_channels(picture, size)
    width, height = picture.size
    pixels = np.asarray(picture.convert("RGBA"))[..., [2, 1, 0, 3]].tobytes()
    raw = bytearray(header[:56])
    raw[37] = 0x01
    raw[38] = (height.bit_length() - 1) * 16 + (width.bit_length() - 1)
    raw[8:12] = (56 + len(pixels)).to_bytes(4, "little")

    return bytes(raw) + pixels


def ink_kit(order, grain, shape):
    channels = [np.zeros_like(order), grain, shape, order]
    return Image.fromarray(np.rint(np.dstack(channels) * 255).astype("uint8"), "RGBA")


def flow_kit(flow_picture, size, mirror=False):
    rg = resize_channels(flow_picture.convert("RGBA"), size)
    if mirror:
        # 좌우로 뒤집은 먹은 흐름의 가로 방향도 뒤집힌다.
        rg = rg.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        rg = Image.merge("RGBA", (rg.getchannel("R").point(lambda v: 255 - v), *rg.split()[1:]))

    noise = noise_tile.resize(size, Image.Resampling.LANCZOS)
    r, g, _, _ = rg.split()
    return Image.merge("RGBA", (r, g, noise.getchannel("B"), noise.getchannel("R")))


paper_surface = Image.fromarray(np.clip(paper[...,0] + grain * .35, 0, 255).astype("uint8")).convert("RGBA")
(output / "paper.g1t").write_bytes(g1t(paper_surface.resize((2048,1024), Image.Resampling.LANCZOS), header))
base = ink_tree(density * (1 - blend * hidden * (1-visible)))
selected = []
bare = ink_tree(density * (1 - blend * unavailable * (1-initial)))

# 화면에 들어올 때 이미 핀 꽃과 표식은 완성 그림 위의 먹 배경을 걷어 드러낸다.
entry_size = (1024, 512)
trunk = ink_tree(density * (np.asarray(ink.getchannel("A")) / 255)).resize(entry_size, Image.Resampling.LANCZOS)
(output / "entry-00.g1t").write_bytes(g1t(trunk,header))

full_ink = ink_tree(density)
for x,y,tag,w,h,origin in placements:
    if origin == "3k_main_tech_earth_tier1_civil_service_recommendations":
        selected.append((x-left,y-top,tag,w,h))
    elif origin in opened:
        base.alpha_composite(sprite(tag,w,h,4),(x,y))

plate = Image.open(source / "ui/skins/default/button_round_white_backplate.png").convert("RGBA").resize((44,44),
    Image.Resampling.LANCZOS)
unavailable_base = Image.new("RGBA", (48,48))
for filename, shade, opacity in (
    ("circle_white", 247, 255),
    ("button_round_white_backplate", 255, 80),
    ("button_round_frame", 255, 10),
):
    part = Image.open(source / f"ui/skins/default/{filename}.png").convert("RGBA").resize((48,48),
        Image.Resampling.LANCZOS)
    unavailable_base.alpha_composite(part.point([round(i*shade/255) for i in range(256)]*3
                                                + [round(i*opacity/255) for i in range(256)]))

icon_component = ET.parse(source / "template.xml").find("components/icon")
icon_images = {item.get("this"): item.get("imagepath") for item in icon_component.find("componentimages")}
icon_layers = {}

for state in ("researched","available_locked","available","hover"):
    icon_layers[state] = []
    for item in icon_component.find(f"states/{state}/imagemetrics"):
        path = icon_images[item.get("componentimage")]
        size = int(item.get("width")), int(item.get("height"))
        texture = None if path.endswith("/placeholder.png") else Image.open(source / path).convert("RGBA").resize(size,
            Image.Resampling.LANCZOS)
        offset = tuple(int(float(v))+24 for v in item.get("offset","0,0").split(","))
        tint = bytes.fromhex(item.get("colour","#FFFFFFFF")[1:7])
        if texture is not None and tint != bytes([255,255,255]):
            texture = texture.point([round(i*c/255) for c in tint for i in range(256)] + list(range(256)))
        icon_layers[state].append((texture, offset, int(item.get("colour","#FFFFFFFF")[-2:],16),
            item.get("shader_name")))

for index, (key, node) in enumerate(nodes.items()):
    x,y = node["position"]
    element = key.split("_")[3]
    rim = Image.open(source / f"ui/skins/default/3k_tech_{element}_frame.png").convert("RGBA").resize((48,48),
        Image.Resampling.LANCZOS)
    symbol = Image.open(source / f"ui/campaign ui/technologies/{node['icon']}.png").convert("RGBA")
    rim.alpha_composite(symbol.resize((34,34), Image.Resampling.LANCZOS),(7,7))
    pictures = {}

    for state,layers in icon_layers.items():
        picture = Image.new("RGBA",(96,96))
        for texture, offset, opacity, shader in layers:
            part = texture.copy() if texture is not None else symbol.resize((48,48), Image.Resampling.LANCZOS)
            if shader == "overlay_t0":
                left,top = offset
                under = picture.crop((left,top,left+part.width,top+part.height))
                blended = ImageChops.overlay(under.convert("RGB"),part.convert("RGB")).convert("RGBA")
                blended.putalpha(part.getchannel("A"))
                part = blended

            part.putalpha(part.getchannel("A").point(lambda a: round(a*opacity/255)))
            picture.alpha_composite(part,offset)

        pictures[state] = picture

    (output / f"focus-{index:02}.g1t").write_bytes(g1t(pictures["hover"].resize((128,128), Image.Resampling.LANCZOS),
        header))
    # 선행 갈래를 가리키면 표식 왼쪽에 붙는 원본의 작은 이름표.
    label = Image.new("RGBA", (64,48))
    words = node["name"].strip().split()
    font = title_font.font_variant(size=13)
    split = min(range(1,len(words)),
        key=lambda i: max(font.getlength(" ".join(words[:i])),
            font.getlength(" ".join(words[i:])))) if len(words)>1 else 1
    lines = [" ".join(words[:split]),
        " ".join(words[split:])] if font.getlength(" ".join(words))>52 else [" ".join(words)]
    lines = [line for line in lines if line]
    while max(map(font.getlength,lines))>58:
        font = font.font_variant(size=font.size-1)
    pen = ImageDraw.Draw(label)
    w = round(max(map(font.getlength,lines)))+6
    h = 17*len(lines)+4

    # 기본 왼쪽 자리가 이웃 표식을 가리면 같은 표식의 오른쪽에 붙인다.
    left_edge, right_edge = x-8-w, x-7

    def covered(shift):
        return sum(max(0,min(right_edge+shift,nx+41)-max(left_edge+shift,nx-7))
                   * max(0,min(y+17+h/2,ny+41)-max(y+17-h/2,ny-7))
                   for other in records if other["Key"] != key for nx,ny in [other["Position"]])

    right_shift = w+50
    records[index]["LabelShift"] = right_shift if covered(right_shift)<covered(0) else 0
    for prefix, paper, border, text in (
        ("label", "#dedbd5", "#191715", "#000000"),
        ("label-inactive", "#6d6b68c8", "#282624b0", "#c0c0c0"),
    ):
        pen.rectangle((63-w,(48-h)//2,63,(48+h)//2), fill=paper, outline=border,width=2)
        for row,line in enumerate(lines):
            pen.text((63-w/2,24+(row-(len(lines)-1)/2)*17),line,anchor="mm",font=font,fill=text)
        (output / f"{prefix}-{index:02}.g1t").write_bytes(g1t(label.resize((64,64), Image.Resampling.LANCZOS),header))

    acquired = pictures["researched"]
    (output / f"available-{index:02}.g1t").write_bytes(g1t(pictures["available"].resize((128,128),
        Image.Resampling.LANCZOS),header))
    available = pictures["available_locked"].crop((24,24,72,72))
    card = detail_ink.resize((364,532),Image.Resampling.LANCZOS)
    content = Image.new("RGBA",(320,770))
    pen = ImageDraw.Draw(content)
    content.alpha_composite(plate,(14,10))
    content.alpha_composite(rim,(12,8))
    heading_font = title_font
    while pen.textlength(node["name"],font=heading_font) > 240:
        heading_font = heading_font.font_variant(size=heading_font.size - 1)
    categories = {"wood":"농업 개혁", "metal":"기반시설과 경제", "earth":"행정 개혁", "fire":"군사 정책",
        "water":"철학과 교역"}
    pen.text((70,17), categories[element], anchor="lm", font=body_font.font_variant(size=14), fill="#c5beb3")
    pen.text((70,41), node["name"], anchor="lm", font=heading_font, fill="white")
    pen.line((16,60,304,60), fill="#9b8968")
    paragraphs = [(node["description"], "#c5ab82")]
    effects = []

    for effect in node.get("originalEffects", []):
        desc = effect["description"]
        if desc.startswith("[[col:scope_description]]"):
            continue
        desc = re.sub(r"\[\[.*?\]\]", "", desc)
        effects.append(desc.replace("%+n", f"{effect['value']:+g}").replace("%n", f"{effect['value']:g}"))

    if effects:
        paragraphs.append(("원작 효과  " + " · ".join(effects), "white"))
    if node.get("unlockedUnits"):
        paragraphs.append(("원작 모집 병종  " + " · ".join(node["unlockedUnits"]), "white"))
    buildings = [b["name"] for b in node.get("unlockedBuildings", [])]
    if buildings:
        paragraphs.append(("원작 개방 건물  " + " · ".join(buildings), "white"))
    paragraphs.append(("선행 기법  " + (" · ".join(nodes[k]["name"] for k in node["requires"]) or "없음"), "white"))
    size = body_font.size
    font = body_font
    lines = []
    y_text = 77

    for paragraph, color in paragraphs:
        line = ""
        for word in paragraph.split():
            candidate = (line + " " + word).strip()
            if line and font.getlength(candidate) > 286:
                lines.append((y_text, line, color))
                y_text += size + 3
                line = word
            else:
                line = candidate

        lines.append((y_text, line, color))
        y_text += size + 10

    extra = max(0, y_text - 278)
    records[index]["DetailExtra"] = round(extra * 296 / 364)
    if extra:
        extended = Image.new("RGBA", (364, 532 + extra))
        extended.paste(card.crop((0,0,364,260)), (0,0))
        extended.paste(card.crop((0,260,364,261)).resize((364,extra)), (0,260))
        extended.paste(card.crop((0,260,364,532)), (0,260 + extra))
        card = extended

    assert card.height <= 900, node["name"]
    for y_text, line, color in lines:
        pen.text((16,y_text),line,font=font,fill=color)

    # 먹 바탕은 화면에서 셰이더가 그린다(설명창 몸통·윗머리). 여기서는 글자와 표식만 남긴다.
    # 몸통 높이는 예전 먹 카드의 아랫단(화면 64 + 카드 높이 × 296/364)까지다.
    records[index]["PanelHeight"] = round(64 + card.height * 296 / 364) - 225
    detail_texture = Image.new("RGBA", (364,900))
    detail_texture.alpha_composite(content,(44,130))
    detail_texture = detail_texture.resize((512,1024),Image.Resampling.LANCZOS)
    (output / f"detail-{index:02}.g1t").write_bytes(g1t(detail_texture,header))
    parts_here = [(a,b,t,w,h) for a,b,t,w,h,origin in placements if origin == key]
    x0 = max(0, min([x-31] + [a for a,b,t,w,h in parts_here]))
    y0 = max(0, min([y-31] + [b for a,b,t,w,h in parts_here]))
    x1 = min(1920, max([x+65] + [a+w for a,b,t,w,h in parts_here]))
    y1 = min(1080, max([y+65] + [b+h for a,b,t,w,h in parts_here]))
    records[index]["Bloom"] = [x0,y0,x1-x0,y1-y0]

    # 셰이더가 송이마다 크기와 그림 단계를 계산한다. 모음에는 송이마다 다섯 단계를 가로로 붙인다.
    # 그리는 순서: 뒤 송이와 봉오리 가지, 획득 표식, 앞 송이.
    ordered = [part for part in parts_here if not part[2].startswith("flower_front")]
    ordered += [None]
    ordered += [part for part in parts_here if part[2].startswith("flower_front")]
    strips, shelf_x, shelf_y, shelf_h = [], 0, 0, 0

    for part in ordered:
        w, h = (96, 96) if part is None else part[3:5]
        if shelf_x + 5 * w > 1024:
            shelf_x, shelf_y, shelf_h = 0, shelf_y + shelf_h, 0
        strips.append((shelf_x, shelf_y))
        shelf_x += 5 * w
        shelf_h = max(shelf_h, h)

    kit_size = (1024, 1 << (shelf_y + shelf_h - 1).bit_length())
    kit = Image.new("RGBA", kit_size)
    final = Image.new("RGBA", (x1 - x0, y1 - y0))
    table = []

    for part, (sx, sy) in zip(ordered, strips):
        if part is None:
            for step in range(5):
                kit.alpha_composite(acquired, (sx + step * 96, sy))
            final.alpha_composite(acquired, (x - 31 - x0, y - 31 - y0))
            table.append([x - 31 - x0, y - 31 - y0, 96, 96, sx, sy, 1, 1, 0.5, 0.5, 0, 2])
            continue

        a, b, t, w, h = part
        scale, start, pivot, cap, fade = blossom(t)
        for step in range(5):
            kit.alpha_composite(sprite(t, w, h, step), (sx + step * w, sy))
        shrink = final_shrink(scale, cap)
        size = (max(1, round(w / shrink)), max(1, round(h / shrink)))
        spot = (round(a - x0 + pivot[0] * w * (1 - 1 / shrink)), round(b - y0 + pivot[1] * h * (1 - 1 / shrink)))
        final.alpha_composite(sprite(t, w, h, 4).resize(size, Image.Resampling.LANCZOS), spot)
        table.append([a - x0, b - y0, w, h, sx, sy, scale, start, pivot[0], pivot[1], fade, cap])

    assert len(table) <= 40, key
    records[index]["Parts"] = table
    records[index]["Kit"] = list(kit_size)
    records[index]["Order"] = round(float(order_map[min(1079, y + 17), min(1919, x + 17)]), 4)
    (output / f"bloom-{index:02}.g1t").write_bytes(g1t(kit, header))
    size = tuple(1 << (n-1).bit_length() for n in final.size)
    (output / f"flower-{index:02}.rgba.gz").write_bytes(gzip.compress(final.tobytes(),mtime=0))
    (output / f"open-{index:02}.g1t").write_bytes(g1t(final.resize(size, Image.Resampling.LANCZOS), header))

    if node["requires"]:
        if key in masks:
            mx,my,alpha = masks[key]
            # 조각 칸 가장자리에 덧칠이 걸리면 칸 경계가 선(격자)으로 드러난다. 사방을 비워 둔다.
            pad = 24
            left_pad, top_pad = min(pad, mx), min(pad, my)
            right_pad = min(pad, 1920 - mx - alpha.shape[1])
            bottom_pad = min(pad, 1080 - my - alpha.shape[0])
            alpha = np.pad(alpha, ((top_pad, bottom_pad), (left_pad, right_pad)))
            mx, my = mx - left_pad, my - top_pad
            mh,mw = alpha.shape
            records[index]["Branch"] = [mx,my,mw,mh]
            full = ink_shape[my:my+mh,mx:mx+mw]
            dimmed = base_shape[my:my+mh,mx:mx+mw]
            lift = np.clip((full - dimmed) / np.maximum(1 - dimmed, 1e-3), 0, 1) * alpha
            orders = order_map[my:my+mh,mx:mx+mw][alpha * full > 0.1]
            records[index]["BranchOrder"] = ([round(float(orders.min()), 4), round(float(orders.max()), 4)]
                                             if orders.size else [0, 1])
            branch = ink_kit(order_map[my:my+mh,mx:mx+mw], grain_map[my:my+mh,mx:mx+mw], lift)
            size = tuple(1 << (n-1).bit_length() for n in branch.size)
            (output / f"branch-{index:02}.g1t").write_bytes(raw_g1t(branch, size))

        ready = available.copy()
        muted = unavailable_base.copy()
        ink = Image.new("RGBA", (48,48))
        ink.putalpha(Image.open(source / f"ui/campaign ui/technologies/{node['icon']}.png").convert("RGBA")
                     .resize((48,48), Image.Resampling.LANCZOS).getchannel("A").point(lambda a: round(a*40/255)))
        muted.alpha_composite(ink)
        bare.alpha_composite(muted,(x-7,y-7))
    else:
        ready = available.copy()
        muted = available.copy()
        bare.alpha_composite(available,(x-7,y-7))

    # 표식 그림은 64 화소 칸: 표식(48)을 (8,0)에, 원본처럼 아래로 걸치는 건물 표시를 (31,43)에 둔다.
    for prefix, marker in (("ready", ready), ("muted", muted)):
        cell = Image.new("RGBA", (64,64))
        cell.alpha_composite(marker, (8,0))
        if node.get("originalBuildings"):
            cell.alpha_composite(building_lock, (31,43))
        (output / f"{prefix}-{index:02}.g1t").write_bytes(g1t(cell, header))

    locked = not opened.issuperset(node["requires"])
    if locked:
        base.alpha_composite(muted,(x-7,y-7))
    else:
        base.alpha_composite(available,(x-7,y-7))

for node in nodes.values():
    if node.get("originalBuildings"):
        x,y = node["position"]
        for tree in (bare, base):
            tree.alpha_composite(building_lock,(x+16,y+36))

(output / "tree-ink.g1t").write_bytes(raw_g1t(ink_kit(order_map, grain_map, base_shape), (2048,1024)))
(output / "tree-flow.g1t").write_bytes(raw_g1t(flow_kit(Image.open(source / "ui/ink/3k_campaign_techtree_base_flow.dds"), (1024,512))))

# 설명창 몸통(3K_info_panel_bottom 이 먹 그림이자 흐름 지도)과 윗머리(3K_info_panel_unit_top + 목록 흐름).
panel = np.asarray(Image.open(source / "ui/ink/3k_info_panel_bottom.dds").convert("RGBA"), dtype=float) / 255
(output / "panel-ink.g1t").write_bytes(raw_g1t(ink_kit(panel[...,0], panel[...,1], panel[...,2]), (512,1024)))
(output / "panel-flow.g1t").write_bytes(raw_g1t(flow_kit(Image.open(source / "ui/ink/3k_info_panel_bottom.dds"),
    (512,1024))))
smoke = np.asarray(Image.open(source / "ui/ink/3k_info_panel_unit_top.dds").convert("RGBA"), dtype=float) / 255

# 원작은 윗머리를 좌우로 뒤집어 둔다: 칼로 자른 듯한 곧은 끝이 화면 오른쪽 밖(1935)으로 나가고,
# 연기처럼 흩어지는 끝이 왼쪽에 온다. 뒤집지 않으면 곧은 끝이 몸통 왼쪽에 계단처럼 드러난다.
smoke = smoke[:, ::-1]
(output / "top-ink.g1t").write_bytes(raw_g1t(ink_kit(smoke[...,0], smoke[...,1], smoke[...,2]), (512,256)))
list_flow = Image.open(source / "ui/ink/3k_campaign_context_list_flow.dds")
(output / "top-flow.g1t").write_bytes(raw_g1t(flow_kit(list_flow, (256,256), mirror=True)))

# 위쪽 개방서 먹판과 오른쪽 위 메뉴 먹판: 원본 먹 그림이 없어 잘라 둔 모양에 왼쪽부터 번지는 순서를 준다.
for name, plate_picture in (("heading", ink_plate), ("menu", menu_plate)):
    shape = np.asarray(plate_picture.getchannel("A"), dtype=float) / 255
    rows, cols = shape.shape
    spread = np.tile(np.linspace(0, 1, cols), (rows, 1))
    wobble = np.asarray(noise_tile.getchannel("R").resize((cols, rows)), dtype=float) / 255 - 0.5
    order = np.clip(spread * 0.85 + wobble * 0.3 + 0.05, 0, 1)
    plate_kit = ink_kit(order, np.full_like(shape, 0.5), shape)
    (output / f"{name}-ink.g1t").write_bytes(raw_g1t(plate_kit, (256, 64 if name == "menu" else 128)))

(output / "nodes.json").write_text(json.dumps(records,ensure_ascii=False),encoding="utf8")
(output / "council-tree.g1t").write_bytes(g1t(bare.resize((2048,1024),Image.Resampling.LANCZOS),header))
(output / "council-tree.rgba.gz").write_bytes(gzip.compress(bare.tobytes(),mtime=0))
(output / "tree.g1t").write_bytes(g1t(base.resize((2048,1024),Image.Resampling.LANCZOS),header))
stages = []

for step in range(5):
    layer=Image.new("RGBA",(side,side))
    for x,y,tag,w,h in selected:
        layer.alpha_composite(sprite(tag,w,h,step),(x,y))
    patch = base.crop((left, top, left+side, top+side))
    patch.alpha_composite(layer)
    stages.append(patch.resize((256,256),Image.Resampling.LANCZOS))

for tick in range(25):
    a = min(tick//6, 3)
    weight = (tick-a*6)/6
    weight = weight*weight*(3-2*weight)
    (output / f"preview-bloom-{tick:02}.g1t").write_bytes(g1t(Image.blend(stages[a], stages[a+1], weight), header))

assert selected
print(len(selected))
