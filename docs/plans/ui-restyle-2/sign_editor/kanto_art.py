"""Kanto place pictures, 96x40: a crop of the place's own map with the overworld
sprite of a Pokemon on it, in nine colors (what the sign has free).
(#318). usage: kanto_art.py OUT.png, a sheet of all of them
       kanto_art.py --game, writes graphics/map_popup/places/: the 48x24 pixels
       of each that its sign can show, where the user put it (kanto_places.json)"""
import os,re,struct,sys,warnings
warnings.simplefilter("ignore")
import numpy as np
from PIL import Image,ImageDraw
import maps
R=maps.R
# place: map, column, row (in tiles) of the crop, Pokemon, frame, mirrored, feet x, feet y
P={
"pallet_town":("PalletTown",3.6,10.2,"bulbasaur",0,0),
"viridian_city":("ViridianCity",14.6,34.2,"poliwag",0,0),
"pewter_city":("PewterCity",14,6.7,"kabuto",0,0),
"cerulean_city":("CeruleanCity",10.4,12,"staryu",0,0),
"lavender_town":("LavenderTown",22.6,17.9,"cubone",0,0),
"vermilion_city":("VermilionCity",43,26.5,"raichu",0,0),
"celadon_city":("CeladonCity",12,20,"eevee",0,0),
"fuchsia_city":("FuchsiaCity",30.6,7,"kangaskhan",0,0),
"cinnabar_island":("CinnabarIsland",35,18,"magmar",0,0),
"indigo_plateau":("IndigoPlateau",8,9,"dragonite",0,0),
"saffron_city":("SaffronCity",21.4,29.4,"abra",0,0),
"route_1":("Route1",14.5,6,"pidgey",0,0),
"route_2":("Route2",5,56,"caterpie",0,0),
"route_3":("Route3",16,8,"jigglypuff",0,0),
"route_4":("Route4",4,6,"ekans",0,0),
"route_5":("Route5",15.2,12,"meowth",0,0),
"route_6":("Route6",27.6,20,"psyduck",0,0),
"route_7":("Route7",0.6,20.8,"growlithe",0,0),
"route_8":("Route8",14.4,10.4,"vulpix",0,0),
"route_9":("Route9",52,41,"spearow",0,0),
"route_10":("Route10",9,52.6,"voltorb",0,0),
"route_11":("Route11",16,10,"drowzee",0,0),
"route_12":("Route12",14,46,"snorlax",0,0),
"route_13":("Route13",59.6,21.4,"quagsire",0,0),
"route_14":("Route14",19.5,7.4,"hoppip",0,0,14,30),
"route_15":("Route15",28,8,"chansey",0,0),
"route_16":("Route16",31,30.6,"murkrow",0,0),
"route_17":("Route17",14,40,"grimer",0,0),
"route_18":("Route18",10,9.2,"doduo",0,0),
"route_19":("Route19",5.2,10.4,"tentacool",0,0),
"route_20":("Route20",0.4,7,"seel",0,0),
"route_21":("Route21",3,28.6,"tangela",0,0),
"route_22":("Route22",23.4,12,"ponyta",0,0),
"route_24":("Route24",14.8,5,"oddish",0,0),
"route_25":("Route25",102.8,15.2,"butterfree",0,0),
"viridian_forest":("ViridianForest",20,20,"pikachu",0,0),
"mt_moon":("MtMoon_Outside",7.2,14,"clefairy",0,0),
"digletts_cave":("DiglettsCave_Tunnel",37,31,"diglett",0,0),
"rock_tunnel":("RockTunnel_1F",14.4,19,"machop",0,0),
"seafoam_islands":("SeafoamIslands_B1F",26.6,17,"articuno",0,0),
"route_26":("Route26",12.4,12,"charmander",0,0),
"route_27":("Route27",88,19.8,"totodile",0,0),
"route_28":("Route28",39.6,17.8,"poliwhirl",0,0),
"victory_road_hns":("VictoryRoadKanto_1F",12.4,8.6,"onix",0,0),
"cerulean_cave":("CeruleanCave_1F",10,10,"mewtwo",0,0),
}
FEET=(25,30)
def pal(p):
    d=open(p,"rb").read(32);return [maps.rgb(v) for v in struct.unpack("<%dH"%(len(d)//2),d)]
def sprite(mon,frame,flip):
    d=R+f"graphics/pokemon/{mon}/";im=Image.open(d+"overworld.png");s=im.height
    f=im.crop((frame*s,0,frame*s+s,s));pl=pal(d+"overworld_normal.gbapal")
    o=Image.new("RGBA",(s,s));px=f.load()
    for y in range(s):
        for x in range(s):
            if px[x,y]&15:o.putpixel((x,y),pl[px[x,y]&15]+(255,))
    if flip:o=o.transpose(Image.FLIP_LEFT_RIGHT)
    return o.crop(o.getbbox())
def quant(rgb,mask,n=9):
    a=rgb.reshape(-1,3).astype(float);w=np.where(mask.reshape(-1),5.0,1.0)
    y,x=np.mgrid[0:40,0:96];w*=np.where(((x<50)&(y>2)&(y<36)).reshape(-1),4,1)
    u,inv=np.unique(a,axis=0,return_inverse=True);inv=inv.reshape(-1);uw=np.bincount(inv,w)
    if len(u)<=n:return rgb
    # start from the farthest colors, then weighted k-means
    c=[u[uw.argmax()]]
    while len(c)<n:
        d=np.min([((u-k)**2).sum(1) for k in c],0);c.append(u[(d*uw**.5).argmax()])
    c=np.array(c)
    for _ in range(30):
        l=((u[:,None]-c[None])**2).sum(2).argmin(1)
        for k in range(n):
            if (l==k).any():c[k]=np.average(u[l==k],axis=0,weights=uw[l==k])
    c=np.round(c/255*31)*255//31
    return c[((u[:,None]-c[None])**2).sum(2).argmin(1)][inv].reshape(rgb.shape).astype(np.uint8)
big={}
def make(k,raw=False):
    m,cx,cy,mon,fr,fl=P[k][:6];fx,fy=P[k][6:8] if len(P[k])>6 else FEET
    if m not in big:big[m]=maps.render(m+"_hns")
    x,y=int(cx*16),int(cy*16);bg=big[m].crop((x,y,x+96,y+40)).convert("RGBA");s=sprite(mon,fr,fl)
    at=(fx-s.width//2,fy-s.height+1);mask=Image.new("L",bg.size,0);mask.paste(255,at,s.getchannel("A"));bg.paste(s,at,s)
    a=np.array(bg.convert("RGB"));q=a if raw else quant(a,np.array(mask)>0)
    return Image.fromarray(q),s.size
def sheet(keys,out,cols=6,z=3):
    W=Image.new("RGB",(cols*100*z,(len(keys)+cols-1)//cols*58*z),(30,30,30));d=ImageDraw.Draw(W)
    for i,k in enumerate(keys):
        im,s=make(k);x,y=i%cols*100*z,i//cols*58*z
        W.paste(im.resize((96*z,40*z),0),(x,y+12*z));d.text((x,y+10),f"{k} {P[k][3]} {s}",fill=(255,255,0),font_size=15)
        # what the sign shows with the picture at -4,-8
        d.line([(x+(4+42)*z,y+(12+8)*z),(x+(4+31)*z,y+(12+32)*z),(x+4*z,y+(12+32)*z),(x+4*z,y+20*z),(x+46*z,y+20*z)],fill=(255,0,0))
    W.save(out)
def game():
    import json
    out=R+"graphics/map_popup/places/";os.makedirs(out,exist_ok=True)
    for k,p in json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),"kanto_places.json"))).items():
        im=make(k)[0].crop((-p["x"],-p["y"],48-p["x"],24-p["y"]))
        # color 0 is the hole that shows the tab: no pixel has it
        colors=[c for _,c in sorted(im.getcolors(),reverse=True)];assert len(colors)<=9
        o=Image.new("P",im.size);o.putpalette(sum(((0,0,0),*colors),())+(0,)*3*(15-len(colors)))
        o.putdata([colors.index(c)+1 for c in im.getdata()]);o.save(out+k.removesuffix("_hns")+".png",bits=4)
if __name__=="__main__": game() if sys.argv[1]=="--game" else sheet(list(P),sys.argv[1])
