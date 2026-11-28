# 원본 칸(120) 안 원판·글자 자리에 맞춰 256 그림 안에서 줄이고 옮긴다.
from PIL import Image
K = 256 / 120
def place(src, box, target):
    x0, y0, x1, y1 = box
    tx0, ty0, tx1, ty1 = [v * K for v in target]
    s = min((tx1 - tx0) / (x1 - x0 + 1), (ty1 - ty0) / (y1 - y0 + 1))
    part = src.crop((x0, y0, x1 + 1, y1 + 1))
    part = part.resize((round(part.width * s), round(part.height * s)), Image.LANCZOS)
    out = Image.new("RGBA", src.size, (0, 0, 0, 0))
    cx, cy = (tx0 + tx1) / 2, (ty0 + ty1) / 2
    out.alpha_composite(part, (round(cx - part.width / 2), round(cy - part.height / 2)))
    return out
base = Image.open("mk-base.png").convert("RGBA"); text = Image.open("mk-text.png").convert("RGBA")
place(base, (13, 10, 242, 246), (17, 12, 102, 97)).save("mk-base-fit.png")
place(text, (72, 189, 176, 245), (34, 78, 83, 103)).save("mk-text-fit.png")
