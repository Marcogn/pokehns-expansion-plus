"""The picture of each place, from map_name_popup.c."""
import os
import re
R=os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../..", "")
src=open(R+"src/map_name_popup.c").read()
b=src[src.index("sMapSectionToThemeId[MAPSEC_COUNT - 1]"):];b=b[:b.index("};")]
theme={}
for l in b.split("\n"):
    if m:=re.search(r"\[(MAPSEC_\w+)\] = MAPPOPUP_THEME_(\w+)",l): theme[m[1]]=m[2]
