# Issue #163, throwaway instrumentation: applies to a tree with
# reachability-wip.patch. Logs each forced alpha roll (tile, reachable,
# scanlines, player) in gTestAlphaLog and counts late frames after a search
# in gTestLag (src/overworld.c). Never commit the result.
# Usage: python3 instr_lag.py <repo>; addresses with nm on pokehns.elf.
import sys
R=sys.argv[1]
p=R+'/src/wild_encounter_ow.c'; s=open(p).read()
old="""    if (!IsOWEAlphaTileReachable(x, y, water))
        return; // issue #163: a normal Pokémon there, the visit's alpha comes later
"""
new="""    {
        extern u16 gTestAlphaN, gTestAlphaMaxLines;
        extern u8 gTestBfsFlag;
        extern s16 gTestAlphaLog[128][5];
        u32 v0 = REG_VCOUNT;
        bool32 ok = IsOWEAlphaTileReachable(x, y, water);
        u32 v1 = REG_VCOUNT;
        u32 lines = (v1 + 228 - v0) % 228;
        if (lines > gTestAlphaMaxLines) gTestAlphaMaxLines = lines;
        u32 n = gTestAlphaN % 128;
        gTestAlphaLog[n][0] = x; gTestAlphaLog[n][1] = y; gTestAlphaLog[n][2] = ok | (lines << 1);
        gTestAlphaLog[n][3] = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x;
        gTestAlphaLog[n][4] = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y;
        gTestAlphaN++;
        gTestBfsFlag = 1;
        return;
    }
"""
assert old in s; s=s.replace(old,new)
s=s.replace("EWRAM_DATA bool8 gOWEDebugForceAlpha = FALSE;","EWRAM_DATA bool8 gOWEDebugForceAlpha = FALSE;\nEWRAM_DATA u16 gTestAlphaN = 0;\nEWRAM_DATA u16 gTestAlphaMaxLines = 0;\nEWRAM_DATA s16 gTestAlphaLog[128][5] = {0};\nEWRAM_DATA u8 gTestBfsFlag = 0;\nEWRAM_DATA u32 gTestLag[4] = {0};")
open(p,'w').write(s)
p=R+'/src/overworld.c'; s=open(p).read()
old="""static void OverworldBasic(void)
{
"""
new="""static void OverworldBasic(void)
{
    {
        // gTestLag: [0] frames, [1] late frames, [2] frames after a search, [3] late ones of those
        extern u8 gTestBfsFlag; extern u32 gTestLag[4];
        static EWRAM_DATA u32 sLast = 0; static EWRAM_DATA u8 sPending = 0;
        u32 d = gMain.vblankCounter1 - sLast;
        sLast = gMain.vblankCounter1;
        gTestLag[0]++;
        if (d >= 2) gTestLag[1]++;
        if (sPending) { gTestLag[2]++; if (d >= 2) gTestLag[3]++; }
        sPending = gTestBfsFlag; gTestBfsFlag = 0;
    }
"""
assert old in s; s=s.replace(old,new); open(p,'w').write(s)
