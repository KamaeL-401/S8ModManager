# 시설별 원판·글자 그림(256, 칸 가득)을 원본 칸 자리에 맞추고, 먹 테두리 빛 그림을 만들어 G1T 로 쓴다.
import sys, os
sys.path.insert(0, r"C:\Users\lance\source\S8ModManager\tools\scheme-title")
from build_titles import g1t
from PIL import Image, ImageFilter, ImageChops
import numpy as np
TPL = open(r"C:\Users\lance\source\S8ModManager\src\scripting\managed\S8.Titles\assets\lineage-ceremony-rim.g1t", "rb").read()
K = 256 / 120
BASE_BOX, TEXT_BOX = (17, 12, 102, 97), (34, 78, 83, 103)
MARKET_TEXT = (72, 189, 176, 245)  # 시장 글자 범위(원본 시험 그림)
def bbox(im, thr):
    a = np.array(im.getchannel("A")); ys, xs = np.where(a > thr); return xs.min(), ys.min(), xs.max(), ys.max()
def mover(box, target):
    x0, y0, x1, y1 = box
    tx0, ty0, tx1, ty1 = [v * K for v in target]
    s = min((tx1 - tx0) / (x1 - x0 + 1), (ty1 - ty0) / (y1 - y0 + 1))
    def move(src):
        # 잘라 내지 않고 그림 전체를 줄여 옮긴다(범위 밖 빛번짐도 살림). 빈 바탕이라 그대로 붙인다.
        whole = src.resize((round(src.width * s), round(src.height * s)), Image.LANCZOS)
        cx, cy = (x0 + x1 + 1) / 2 * s, (y0 + y1 + 1) / 2 * s
        canvas = Image.new("RGBA", src.size, (0, 0, 0, 0))
        canvas.paste(whole, (round((tx0 + tx1) / 2 - cx), round((ty0 + ty1) / 2 - cy)))
        return canvas
    return move
def frames(base):
    shape = base.getchannel("A").point(lambda v: 255 if v > 90 else 0)
    inner = shape.filter(ImageFilter.MinFilter(3))
    line = ImageChops.subtract(shape.filter(ImageFilter.MaxFilter(5)), inner).filter(ImageFilter.GaussianBlur(0.8))
    halo = ImageChops.subtract(shape.filter(ImageFilter.MaxFilter(11)).filter(ImageFilter.GaussianBlur(5)), inner)
    a = ImageChops.lighter(halo.point(lambda v: int(v * 0.75)), line)
    out = {}
    for key, color in (("frame-gold", (255, 205, 110)), ("frame-white", (245, 240, 225))):
        f = Image.new("RGBA", shape.size, color + (0,)); f.putalpha(a); out[key] = f
    return out
def build(name, src, dst):
    os.makedirs(dst, exist_ok=True)
    load = lambda k: Image.open(src(k)).convert("RGBA")
    mb = mover(bbox(load("base-normal"), 20), BASE_BOX)
    mt = mover(MARKET_TEXT, TEXT_BOX)  # 모든 시설 글자는 같은 자리·글꼴로 만들어져 같은 변환을 쓴다
    pics = {}
    for st in ("normal", "hi", "dim"):
        pics["base-" + st] = mb(load("base-" + st)); pics["text-" + st] = mt(load("text-" + st))
    pics.update(frames(pics["base-normal"]))
    for k, im in pics.items():
        open(os.path.join(dst, f"{k}.g1t"), "wb").write(g1t(im, TPL))
    c = pics["base-normal"].copy(); c.alpha_composite(pics["text-normal"]); return c
NINE = "../nine"; OUT = "../fac/sets"
previews = []
for name in ("palace", "farm", "camp", "workshop", "gate", "tavern", "residence", "inn", "shrine"):
    previews.append(build(name, lambda k, n=name: f"{NINE}/{n}/{n}-{k}.png", f"{OUT}/{name}"))
sheet = Image.new("RGBA", (256 * len(previews), 256), (60, 80, 50, 255))
for i, c in enumerate(previews): sheet.alpha_composite(c, (i * 256, 0))
sheet.resize((128 * len(previews), 128), Image.LANCZOS).save("nine-fit.png")
