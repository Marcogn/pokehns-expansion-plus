"""A map of the game drawn from its layout. usage: maps.py OUTDIR MAP..."""
import json,struct,re,glob,os,sys
from PIL import Image
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),"../../../..","")
L={l["id"]:l for l in json.load(open(R+"data/layouts/layouts.json"))["layouts"] if l.get("id")}
hd=open(R+"src/data/tilesets/headers.h").read();gr=open(R+"src/data/tilesets/graphics.h").read();mt=open(R+"src/data/tilesets/metatiles.h").read()
def tileset(n):
    b=re.search(r"const struct Tileset "+n+r"\s*=\s*\{(.*?)\};",hd,re.S)[1]
    f=lambda k:re.search(r"\."+k+r"\s*=\s*(?:\(.*?\))?(\w+)",b)[1]
    t=re.search(r"\b"+f("tiles")+r"\[\]\s*=\s*INCBIN_U\d+\(\"([^\"]+)\"",gr)[1]
    p=re.search(r"\b"+f("palettes")+r"\[\]\[16\]\s*=\s*\{?(.*?)\};",gr,re.S)[1]
    m=re.search(r"\b"+f("metatiles")+r"\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)\"",mt)[1]
    t=re.sub(r"\.4bpp.*",".4bpp",t)
    pals=[struct.unpack("<16H",open(R+q,"rb").read(32)) for q in re.findall(r'"([^"]+)"',p)]
    return open(R+t,"rb").read(),pals,struct.unpack("<%dH"%(os.path.getsize(R+m)//2),open(R+m,"rb").read())
cache={}
def ts(n):
    if n not in cache: cache[n]=tileset(n)
    return cache[n]
rgb=lambda v:tuple((v>>s&31)*255//31 for s in(0,5,10))
def render(name):
    j=json.load(open(R+f"data/maps/{name}/map.json"));l=L[j["layout"]]
    a,b=ts(l["primary_tileset"]),ts(l["secondary_tileset"])
    em=l.get("layout_version")=="emerald";NT,NM,NP=(512,512,6) if em else (640,640,7)
    d=open(R+l["blockdata_filepath"],"rb").read();w,h=l["width"],l["height"]
    im=Image.new("RGB",(w*16,h*16),rgb(a[1][0][0]));px=im.load();mc={}
    def meta(m):
        if m in mc:return mc[m]
        t=a[2][m*8:m*8+8] if m<NM else b[2][(m-NM)*8:(m-NM)*8+8];o={}
        for i,e in enumerate(t):
            n=e&1023;src,k=(a[0],n) if n<NT else (b[0],n-NT);p=e>>12
            pal=(a[1] if p<NP else b[1]);
            if p>=len(pal):continue
            pal=pal[p];c=src[k*32:k*32+32]
            if len(c)<32:continue
            for y in range(8):
                for x in range(8):
                    q=(7-x if e&1024 else x);r=(7-y if e&2048 else y);v=c[r*4+q//2]>>(4*(q&1))&15
                    if v:o[(i%2*8+x,i%4//2*8+y)]=rgb(pal[v])
        mc[m]=o;return o
    for i in range(w*h):
        m=struct.unpack_from("<H",d,i*2)[0]&1023
        for (x,y),c in meta(m).items(): px[i%w*16+x,i//w*16+y]=c
    return im
if __name__=="__main__":
    for n in sys.argv[2:]: render(n).save(os.path.join(sys.argv[1],n+".png"))
