import sys
sys.path.insert(0, r"C:\Users\lance\source\S8ModManager\tools\scheme-title")
from build_titles import g1t
from PIL import Image, ImageFilter, ImageEnhance, ImageOps
import numpy as np
tpl=open(r"C:\Users\lance\source\S8ModManager\src\scripting\managed\S8.Titles\assets\lineage-ceremony-rim.g1t","rb").read()
base=Image.open("mk-base.png").convert("RGBA"); text=Image.open("mk-text.png").convert("RGBA")
def gray(im,k):
    g=ImageOps.grayscale(im).point(lambda v:int(v*k)); out=Image.merge("RGBA",(g,g,g,im.getchannel("A"))); return out
def warm(im):
    b=ImageEnhance.Brightness(im).enhance(1.12)
    tint=Image.new("RGBA",im.size,(255,150,60,255))
    m=Image.blend(b,tint,0.18); m.putalpha(im.getchannel("A")); return m
def glow(im):
    a=im.getchannel("A").filter(ImageFilter.MaxFilter(5)).filter(ImageFilter.GaussianBlur(4))
    g=Image.new("RGBA",im.size,(255,140,40,0)); g.putalpha(a.point(lambda v:min(255,int(v*1.6))))
    fill=Image.blend(im,Image.new("RGBA",im.size,(255,170,90,255)),0.45); fill.putalpha(im.getchannel("A"))
    g.alpha_composite(fill); return g
out={"base-normal":base,"base-hi":warm(base),"base-dim":gray(base,0.75),
     "text-normal":text,"text-hi":glow(text),"text-dim":gray(text,0.8)}
prev=Image.new("RGBA",(768,256),(60,80,50,255))
for i,s in enumerate(("normal","hi","dim")):
    c=out["base-"+s].copy(); c.alpha_composite(out["text-"+s]); prev.alpha_composite(c,(i*256,0))
prev.save("mk-states.png")
for k,v in out.items(): open(f"../fac/mk-{k}.g1t","wb").write(g1t(v,tpl))
print("ok")
