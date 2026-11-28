# 먹 테두리 바깥선을 따라 도는 빛 테두리(마우스 올림 때 게임이 겹쳐 그리는 base_*_frame 대신).
import sys
sys.path.insert(0, r"C:\Users\lance\source\S8ModManager\tools\scheme-title")
from build_titles import g1t
from PIL import Image, ImageFilter, ImageChops
tpl = open(r"C:\Users\lance\source\S8ModManager\src\scripting\managed\S8.Titles\assets\lineage-ceremony-rim.g1t", "rb").read()
shape = Image.open("mk-base-fit.png").getchannel("A").point(lambda v: 255 if v > 90 else 0)
outer = shape.filter(ImageFilter.MaxFilter(5))
inner = shape.filter(ImageFilter.MinFilter(3))
line = ImageChops.subtract(outer, inner).filter(ImageFilter.GaussianBlur(0.8))
halo = ImageChops.subtract(shape.filter(ImageFilter.MaxFilter(11)).filter(ImageFilter.GaussianBlur(5)), inner)
def frame(color):
    a = ImageChops.lighter(halo.point(lambda v: int(v * 0.75)), line)
    out = Image.new("RGBA", shape.size, color + (0,)); out.putalpha(a); return out
gold, white = frame((255, 205, 110)), frame((245, 240, 225))
open("../fac/mk-frame-gold.g1t", "wb").write(g1t(gold, tpl))
open("../fac/mk-frame-white.g1t", "wb").write(g1t(white, tpl))
prev = Image.new("RGBA", (512, 256), (60, 80, 50, 255))
for i, f in enumerate((gold, white)):
    c = Image.open("mk-base-fit.png").copy(); c.alpha_composite(Image.open("mk-text-fit.png")); c.alpha_composite(f)
    prev.alpha_composite(c, (i * 256, 0))
prev.save("frame-preview.png")
