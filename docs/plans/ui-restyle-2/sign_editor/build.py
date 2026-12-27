"""The editor the zone signs were arranged with (ui-restyle-2, phase 9): one
self-contained page. usage: build.py OUT.html [--kanto]

--kanto is the page of issue #318: only the places of Kanto, each with a
stand-in of its own (kanto_art.py) and the old pictures to choose from.

It was opened as a claude.ai artifact, with its database holding a document
per place in "places": they are places.json, what map_name_popup.c has.
"""
import sys,os,io,json,base64,re,glob,warnings
warnings.simplefilter("ignore")
HERE=os.path.dirname(os.path.abspath(__file__))
R=os.path.join(HERE,"../../../..","")
sys.path.insert(0,R+"docs/plans/ui-restyle-2");sys.dont_write_bytecode=True
import mockup,places,full
from PIL import Image
kit=mockup.kit
def uri(im):
    b=io.BytesIO();im.save(b,"PNG");return "data:image/png;base64,"+base64.b64encode(b.getvalue()).decode()
def text(t,color,font,dy):
    w=kit.width(t,font);im=Image.new("RGBA",(w,16),(0,0,0,0));sheet,ws=kit.FONTS[font];x=0
    for c in t:
        g=kit.CHARS[c]
        for j in range(16):
            for i in range(ws[g]):
                v=sheet.getpixel(((g%16)*16+i,(g//16)*16+j))
                if v in(1,2) and j+dy>=0: im.putpixel((x+i,j+dy),tuple(color if v==1 else kit.GREY)+(255,))
        x+=ws[g]
    return im
hx=lambda c:"#%02x%02x%02x"%tuple(c)
A={ # art: Italian name, start position in the whole 96x40 sign
"town":("Prato",-4,-3,0),"city":("Città",-3,-8,0),"cherry":("Ciliegi",-3,-6,0),"historic":("Città storica",-3,-8,0),
"johto":("Percorso di Johto",-26,-8,0),"kanto":("Percorso di Kanto",-45,-8,0),"fall":("Autunno",-14,-6,0),"cliff":("Scogliera",-3,-7,0),
"woods":("Bosco",-3,-3,1),"cave_brown":("Grotta marrone",-44,-8,0),"cave_grey":("Grotta grigia",-44,-5,0),"ocean":("Mare",-3,-6,1),
"wood":("Legno (Smeraldo)",-3,-6,0),"marble":("Marmo (Smeraldo)",-3,-6,0)}
key=lambda t:{"JOHTO_ROUTE_HNS":"johto","KANTO_ROUTE_HNS":"kanto"}.get(t,t.replace("_HNS","").lower())
# sections in the order of the HnS enum
h=open(R+"include/constants/region_map_sections.h").read()
h=h[:h.index("#define KANTO_MAPSEC_START")]
order=[m for m in re.findall(r"^\s*(MAPSEC_\w+)",h[h.rindex("enum"):],re.M)]
H=open(R+"include/constants/region_map_sections.h").read()
def rng(r):return [order.index(re.search(rf"#define {r}_MAPSEC_{e}\s+(MAPSEC_\w+)",H)[1]) for e in("START","END")]
rg={r:rng(r) for r in("HISUI","JOHTO","KANTO","ALOLA")}
def region(m):
    i=order.index(m)
    for r in("HISUI","JOHTO","KANTO","ALOLA"):
        if rg[r][0]<=i<=rg[r][1]:return r.title()
    return "Altro"
nm=dict(re.findall(r'\[(MAPSEC_\w+)\] = \{.*?COMPOUND_STRING\("([^"]+)"\)',open(R+"src/data/region_map/region_map_entries.h").read(),re.S))
used=set()
for f in glob.glob(R+"data/maps/*/map.json"):
    j=json.load(open(f))
    if j.get("show_map_name") and "hns" in f.split("/")[-2].lower(): used.add(j["region_map_section"])
themes=[kit.make_theme("DEFAULT",d) for d in(False,True)]
nf="narrow" if "narrow" in kit.FONTS else "small"
rows=[];imgs={}
for m in sorted(places.theme,key=lambda m:(["Johto","Kanto","Hisui","Alola","Altro"].index(region(m)),order.index(m))):
    if m not in used: continue
    n=nm[m]; a=key(places.theme[m]); i=m[7:].lower()
    rows.append(dict(id=i,name=n,region=region(m),art=a,w=kit.width(n,nf))); imgs["n"+i]=uri(text(n,kit.WHITE,"small",-1))
print(len(rows),"missing theme:",[m for m in used if m not in places.theme]);print({r:sum(x["region"]==r for x in rows) for r in("Johto","Kanto","Hisui","Alola","Altro")});print(max(rows,key=lambda r:r["w"]))
def art(a):
    if a in("wood","marble"):
        # Emerald's own pictures: same tiles, names without _hns
        im=Image.new("RGBA",(96,40));p=full.pal(full.G+("wood.gbapal" if a=="wood" else a+"_outline.gbapal"));d=open(full.G+a+".4bpp","rb").read();o=open(full.G+a+"_outline.4bpp","rb").read()
        def put(d,t,cx,cy):
            for y,r in enumerate(full.tile(d,t)):
                for x,v in enumerate(r):
                    if v:im.putpixel((cx*8+x,cy*8+y),p[v]+(255,))
        for i in range(12):put(o,i,i,0);put(o,18+i,i,4)
        for r in range(3):
            put(o,12+2*r,0,1+r);put(o,13+2*r,11,1+r)
            for c in range(10):put(d,r*10+c,1+c,1+r)
        return im
    return full.full(a)
arts={a:dict(name=v[0],x=v[1],y=v[2],flip=bool(v[3])) for a,v in A.items() if any(r["art"]==a for r in rows)}
for a in arts:imgs["a"+a]=uri(art(a))
for k,t in zip("ld",themes):
    for r in("Johto","Kanto"):imgs[k+r]=uri(text(r,t["rim"],"snarrow",0))
imgs["field"]=uri(Image.open(R+"docs/screenshots/overworld.png").convert("RGB").resize((240,160),0).crop((0,0,240,40)))
data=dict(signs=rows,arts=arts,images=imgs,themes=[dict(base=hx(t["base"]),tab=hx(t["tab"]),lit=hx(t["lit"]),dark=t["dark"]) for t in themes])
if "--kanto" in sys.argv:
    import kanto_art
    done=json.load(open(os.path.join(HERE,"places.json")))
    rows=[r for r in rows if r["id"] in kanto_art.P];assert len(rows)==len(kanto_art.P)
    for r in rows:
        r["old"]=dict(art=r.pop("art"),**{k:done[r["id"]][k] for k in("x","y","flip")})
        imgs["a"+r["id"]]=uri(kanto_art.make(r["id"])[0])
    data["signs"]=rows
    data["arts"]={**{r["id"]:dict(name=r["name"].title().replace("'S","'s")+", "+kanto_art.P[r["id"]][3].title(),x=-4,y=max(-8,kanto_art.make(r["id"])[1][1]-30),flip=False,new=True) for r in rows},**arts}
page="kanto_page.html" if "--kanto" in sys.argv else "page.html"
open(sys.argv[1],"w").write(open(os.path.join(HERE,page)).read().replace("/*DATA*/",json.dumps(data)))
