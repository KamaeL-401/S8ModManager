from PIL import Image, ImageFilter
import numpy as np, cv2
im=np.array(Image.open("../fac/market.png").convert("RGBA"))
rgb=im[...,:3].astype(int); a=im[...,3]
v=rgb.max(2); s=v-rgb.min(2)
H,W=a.shape
box=np.zeros((H,W),bool); box[172:245,60:200]=True
fill=((v>195)&(s<70)&box&(a>200)).astype(np.uint8)
n,lab,st,_=cv2.connectedComponentsWithStats(fill)
keep=np.zeros_like(fill)
for i in range(1,n):
    x,y,w,h,area=st[i]
    if area>25 and h>6 and y>=188: keep[lab==i]=1; print('keep',x,y,w,h,area)
near=cv2.dilate(keep,np.ones((7,7),np.uint8))
dark=(v<110)&(a>150)
glyph=(keep|(near&dark)).astype(np.uint8)
glyph=cv2.morphologyEx(glyph,cv2.MORPH_CLOSE,np.ones((3,3),np.uint8))
hole=cv2.dilate(glyph,np.ones((5,5),np.uint8))
base=im.copy()
base[...,:3]=cv2.inpaint(np.ascontiguousarray(im[...,:3]),hole*255,7,cv2.INPAINT_TELEA)
Image.fromarray(base).save("mk-base.png")
alpha=np.array(Image.fromarray(glyph*255).filter(ImageFilter.GaussianBlur(0.8)))
txt=im.copy(); txt[...,3]=np.minimum(a,alpha)
Image.fromarray(txt).save("mk-text.png")
prev=Image.new("RGBA",(768,256),(60,80,50,255))
prev.alpha_composite(Image.fromarray(base),(0,0)); prev.alpha_composite(Image.fromarray(txt),(256,0))
c=Image.fromarray(base); c.alpha_composite(Image.fromarray(txt)); prev.alpha_composite(c,(512,0))
prev.save("mk-split.png")
