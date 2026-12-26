"""The old signs whole, 96x40: the 10x3 tiles inside plus their frame."""
import os
import struct
from PIL import Image
G=os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../..", "")+"graphics/map_popup/"
def pal(p):
    d=open(p,"rb").read();return [tuple((v>>s&31)*255//31 for s in(0,5,10)) for v in struct.unpack("<16H",d[:32])]
def tile(d,n):
    b=d[n*32:n*32+32];return [[(b[y*4+x//2]>>(4*(x&1)))&15 for x in range(8)] for y in range(8)]
def full(n):
    p=pal(G+(n+"_hns.gbapal" if n=="woods" else n+"_outline_hns.gbapal"))
    a=open(G+n+"_hns.4bpp","rb").read();o=open(G+n+"_outline_hns.4bpp","rb").read()
    im=Image.new("RGBA",(96,40),(0,0,0,0))
    def put(d,t,cx,cy):
        for y,r in enumerate(tile(d,t)):
            for x,v in enumerate(r):
                if v: im.putpixel((cx*8+x,cy*8+y),p[v]+(255,))
    for i in range(12): put(o,i,i,0);put(o,18+i,i,4)
    for r in range(3):
        put(o,12+2*r,0,1+r);put(o,13+2*r,11,1+r)
        for c in range(10): put(a,r*10+c,1+c,1+r)
    return im
