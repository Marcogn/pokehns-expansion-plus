#include "global.h"
#include "battle.h"
#include "battle_healthbox.h"
#include "battle_interface.h"
#include "caps.h"
#include "event_data.h"
#include "decompress.h"
#include "item.h"
#include "item_icon.h"
#include "malloc.h"
#include "pokedex.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "type_icons.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/species.h"
#include "contrast.h"

static void SetTheme(u32 theme, bool32 dark)
{
    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
}

TEST("Battle HP boxes: the widest nickname and Lv100 don't touch")
{
    // As UpdateNickInHealthbox writes them.
    static const u8 sNames[][32] =
    {
        _("WWWWWWWWWWWW{COLOR DYNAMIC_COLOR1}♀"),
        _("MMMMMMMMMMMM{COLOR DYNAMIC_COLOR2}♂"),
        _("Typhlosion-H{COLOR DYNAMIC_COLOR1}♀"),
    };
    u32 level = GetStringWidth(FONT_SMALL, COMPOUND_STRING("{LV}100"), 0);

    EXPECT_LT(level, HEALTHBOX_LEVEL_WIDTH);
    for (u32 kind = 0; kind < HEALTHBOX_KIND_SAFARI; kind++)
    {
        const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];

        for (u32 i = 0; i < ARRAY_COUNT(sNames); i++)
        {
            u32 end = layout->nameX + GetStringWidth(Healthbox_GetNameFont(kind, sNames[i]), sNames[i], 0);

            EXPECT_LE(end, layout->levelRight - HEALTHBOX_LEVEL_WIDTH);
        }
    }
}

TEST("Battle HP boxes: every species' name fits before the level")
{
    u8 name[32];

    for (u32 species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        StringCopy(StringCopy(name, GetSpeciesName(species)), COMPOUND_STRING("♀"));
        EXPECT_LE(GetStringWidth(Healthbox_GetNameFont(HEALTHBOX_KIND_PLAYER_RIGHT, name), name, 0), Healthbox_GetNameWidth(HEALTHBOX_KIND_PLAYER_RIGHT));
    }
}

TEST("Battle HP boxes: the pages stay on their sprites and off each other")
{
    for (u32 kind = 0; kind < HEALTHBOX_KIND_COUNT; kind++)
    {
        const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
        s32 height = layout->tiles;
        s32 top = layout->y - height / 2 + HEALTHBOX_PAGE_TOP;

        EXPECT_LE(HEALTHBOX_PAGE_TOP + layout->rows + 1, height);
        EXPECT_GE(top, 1);
        // The panel begins at row 112.
        EXPECT_LE(top + layout->rows + 1, 112);
        EXPECT_LE(layout->edge + 2, HEALTHBOX_WIDTH - 1);
        // The level stays inside the oblique edge too.
        if (!layout->ownSide)
            EXPECT_LE(layout->levelRight, layout->edge - layout->rows / 2);
    }
    EXPECT_LT(gHealthboxLayouts[HEALTHBOX_KIND_PLAYER_LEFT].y + gHealthboxLayouts[HEALTHBOX_KIND_PLAYER_LEFT].rows + 1, gHealthboxLayouts[HEALTHBOX_KIND_PLAYER_RIGHT].y);
    EXPECT_LT(gHealthboxLayouts[HEALTHBOX_KIND_OPPONENT_LEFT].y + gHealthboxLayouts[HEALTHBOX_KIND_OPPONENT_LEFT].rows + 1, gHealthboxLayouts[HEALTHBOX_KIND_OPPONENT_RIGHT].y);
}

TEST("Battle HP boxes: no longer than they were before the new look, with room for the bar beside every sign")
{
    // The sheets of the old skins were opaque on 100 to 103 columns, tail included.
    for (u32 kind = 0; kind < HEALTHBOX_KIND_COUNT; kind++)
    {
        const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
        u32 middle = layout->edge - layout->rows / 4;
        u32 width = (layout->ownSide ? HEALTHBOX_WIDTH - middle : middle + 1) + HEALTHBOX_OUTLINE;

        EXPECT_LE(width, 105);
        // Ball, star and status: 41 pixels (Healthbox_DrawMarks).
        if (!layout->ownSide)
            EXPECT_GE(layout->levelRight - layout->nameX - 41, 40);
    }
    EXPECT_LE(GetStringWidth(FONT_SMALL, gText_SafariBalls, 0), gHealthboxLayouts[HEALTHBOX_KIND_SAFARI].levelRight - gHealthboxLayouts[HEALTHBOX_KIND_SAFARI].nameX);
}

TEST("Battle HP boxes: texts, signs and statuses are readable with every theme")
{
    u32 theme, shiny;
    u16 palette[HEALTHBOX_COLOR_COUNT];

    PARAMETRIZE { theme = 0; shiny = FALSE; }
    PARAMETRIZE { theme = 1; shiny = FALSE; }
    PARAMETRIZE { theme = 2; shiny = FALSE; }
    PARAMETRIZE { theme = 3; shiny = FALSE; }
    PARAMETRIZE { theme = 0; shiny = TRUE; }
    PARAMETRIZE { theme = 1; shiny = TRUE; }
    PARAMETRIZE { theme = 2; shiny = TRUE; }
    PARAMETRIZE { theme = 3; shiny = TRUE; }

    for (u32 dark = FALSE; dark <= TRUE; dark++)
    {
        SetTheme(theme, dark);
        Healthbox_GetPalette(palette, shiny);
        EXPECT_GE(Contrast(palette[HEALTHBOX_TEXT], palette[HEALTHBOX_PAGE]), 45);
        EXPECT_GE(Contrast(palette[HEALTHBOX_FEMALE], palette[HEALTHBOX_PAGE]), 30);
        EXPECT_GE(Contrast(palette[HEALTHBOX_BLUE], palette[HEALTHBOX_PAGE]), 30);
        // The bars on their track.
        EXPECT_GE(Contrast(palette[HEALTHBOX_GREEN], palette[HEALTHBOX_BASE]), 30);
        EXPECT_GE(Contrast(palette[HEALTHBOX_YELLOW], palette[HEALTHBOX_BASE]), 30);
        EXPECT_GE(Contrast(palette[HEALTHBOX_RED], palette[HEALTHBOX_BASE]), 20);
    }
    for (u32 status = 0; status < HEALTHBOX_STATUS_NONE; status++)
        EXPECT_GE(Contrast(Healthbox_GetStatusColor(status), RGB_WHITE), 30);
}

TEST("Battle HP boxes: a shiny's box is another color with every theme")
{
    u16 normal[HEALTHBOX_COLOR_COUNT], shiny[HEALTHBOX_COLOR_COUNT];

    for (u32 i = 0; i < 8; i++)
    {
        u32 distance = 0;

        SetTheme(i / 2, i % 2);
        Healthbox_GetPalette(normal, FALSE);
        Healthbox_GetPalette(shiny, TRUE);
        for (u32 shift = 0; shift < 15; shift += 5)
            distance += abs(((normal[HEALTHBOX_PAGE] >> shift) & 31) - ((shiny[HEALTHBOX_PAGE] >> shift) & 31));
        // The gold on a white page is 24 away, the ruby on Gold's dark one 15.
        EXPECT_GE(distance, 12);
    }
}

TEST("Battle HP boxes: whoever has HP left shows it, and only a full bar is full")
{
    EXPECT_EQ(Healthbox_GetBarPixels(0, 714, 80), 0);
    EXPECT_EQ(Healthbox_GetBarPixels(1, 714, 80), 1);
    EXPECT_EQ(Healthbox_GetBarPixels(357, 714, 80), 40);
    EXPECT_EQ(Healthbox_GetBarPixels(713, 714, 80), 79);
    EXPECT_EQ(Healthbox_GetBarPixels(714, 714, 80), 80);
    EXPECT_EQ(Healthbox_GetBarPixels(3, 0, 80), 0);
    // The fractions CalcNewBarValue counts the small bars in.
    EXPECT_EQ(Healthbox_GetBarPixels(Q_24_8(5) + 128, Q_24_8(11), 80), 40);
}

TEST("Battle HP boxes: every status has its plate")
{
    EXPECT_EQ(Healthbox_GetStatus(0), HEALTHBOX_STATUS_NONE);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_SLEEP_TURN(2)), HEALTHBOX_STATUS_SLP);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_POISON), HEALTHBOX_STATUS_PSN);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_TOXIC_POISON), HEALTHBOX_STATUS_PSN);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_BURN), HEALTHBOX_STATUS_BRN);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_FREEZE), HEALTHBOX_STATUS_FRZ);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_FROSTBITE), HEALTHBOX_STATUS_FRB);
    EXPECT_EQ(Healthbox_GetStatus(STATUS1_PARALYSIS), HEALTHBOX_STATUS_PAR);
}

TEST("Battle HP boxes: caught, shiny and what the TcloneR can take")
{
    bool32 isShiny = TRUE;
    u32 savedFlags = gBattleTypeFlags;

    gBattleTypeFlags = 0;
    gBattlersCount = 2;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    gBattlerPartyIndexes[1] = 0;
    CreateMon(&gEnemyParty[0], SPECIES_PIDGEY, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gEnemyParty[0], MON_DATA_IS_SHINY, &isShiny);
    EXPECT_EQ(GetHealthboxMarks(1), HEALTHBOX_MARK_SHINY);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_PIDGEY), FLAG_SET_CAUGHT);
    EXPECT_EQ(GetHealthboxMarks(1), HEALTHBOX_MARK_SHINY | HEALTHBOX_MARK_CAUGHT);
    EXPECT_EQ(GetHealthboxMarks(0), 0);
    // A Trainer's: nothing, unless the TcloneR can take it.
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT_EQ(GetHealthboxMarks(1), 0);
    AddBagItem(ITEM_TCLONER, 1);
    EXPECT_EQ(GetHealthboxMarks(1), HEALTHBOX_MARK_CAUGHT_DIM);
    RemoveBagItem(ITEM_TCLONER, 1);
    gBattleTypeFlags = savedFlags;
}

TEST("Battle HP boxes: the bit of BATTLE UI stays where old saves have it")
{
    struct ChallengeSettings settings = {0};
    const u8 *bytes = (const u8 *)&settings;
    u32 before = 0, at = 0, after = 0;

    settings.newBackgrounds = 1;
    for (u32 i = 0; i < sizeof(settings) * 8; i++)
        if (bytes[i / 8] & (1 << (i % 8)))
            before = i;
    settings.newBackgrounds = 0;
    settings.unusedBattleUI = 1;
    for (u32 i = 0; i < sizeof(settings) * 8; i++)
        if (bytes[i / 8] & (1 << (i % 8)))
            at = i;
    settings.unusedBattleUI = 0;
    settings.genOneRecharge = 1;
    for (u32 i = 0; i < sizeof(settings) * 8; i++)
        if (bytes[i / 8] & (1 << (i % 8)))
            after = i;
    EXPECT_EQ(before + 1, at);
    EXPECT_EQ(at + 1, after);
}

TEST("Battle HP boxes: every ability fits in its pop-up, and the widest owner too")
{
    static const u8 sOwners[][32] = { _("WWWWWWWWWWWW's"), _("MMMMMMMMMMMM's"), _("Typhlosion-H's") };

    for (enum Ability ability = ABILITY_NONE + 1; ability < ABILITIES_COUNT; ability++)
    {
        const u8 *name = gAbilitiesInfo[ability].name;

        EXPECT_LE(GetStringWidth(Healthbox_GetPopUpFont(name), name, 0), HEALTHBOX_POP_UP_TEXT_WIDTH);
    }
    for (u32 i = 0; i < ARRAY_COUNT(sOwners); i++)
        EXPECT_LE(GetStringWidth(Healthbox_GetPopUpFont(sOwners[i]), sOwners[i], 0), HEALTHBOX_POP_UP_TEXT_WIDTH);
}

TEST("Battle HP boxes: a pop-up's new ability leaves nothing of the old one, and its owner stays")
{
    u32 side = 0;
    u32 first, second;
    u8 *left, *right, *once;
    u32 size = 32 * TILE_SIZE_4BPP;

    PARAMETRIZE { side = B_SIDE_PLAYER; }
    PARAMETRIZE { side = B_SIDE_OPPONENT; }

    once = Alloc(2 * size);
    ResetSpriteData();
    first = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    second = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    // The text printer clips on the sprite's size.
    gSprites[first].oam.shape = gSprites[second].oam.shape = SPRITE_SHAPE(64x32);
    gSprites[first].oam.size = gSprites[second].oam.size = SPRITE_SIZE(64x32);
    gSprites[first].oam.affineParam = second;
    gSprites[first].oam.tileNum = 64;
    gSprites[second].oam.tileNum = 96;
    left = (u8 *)OBJ_VRAM0 + 64 * TILE_SIZE_4BPP;
    right = left + size;

    Healthbox_DrawPopUp(first, side == B_SIDE_PLAYER);
    Healthbox_DrawPopUpOwner(first, side == B_SIDE_PLAYER, COMPOUND_STRING("PIDGEY's"));
    Healthbox_DrawPopUpAbility(first, side == B_SIDE_PLAYER, COMPOUND_STRING("Run Away"));
    CpuCopy32(left, once, size);
    CpuCopy32(right, once + size, size);
    Healthbox_DrawPopUpAbility(first, side == B_SIDE_PLAYER, COMPOUND_STRING("Well-Baked Body"));
    EXPECT_NE(memcmp(left, once, size), 0);
    Healthbox_DrawPopUpAbility(first, side == B_SIDE_PLAYER, COMPOUND_STRING("Run Away"));
    EXPECT_EQ(memcmp(left, once, size), 0);
    EXPECT_EQ(memcmp(right, once + size, size), 0);
    Free(once);
}

TEST("Battle HP boxes: the last Ball's tab has its arrows only while R is held")
{
    u32 spriteId;
    u16 plain, arrows;

    ResetSpriteData();
    gBattleStruct = AllocZeroed(sizeof(*gBattleStruct));
    spriteId = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    gBattleStruct->ballSpriteIds[1] = spriteId;
    ShowLastBallArrows(FALSE);
    plain = gSprites[spriteId].oam.tileNum;
    ShowLastBallArrows(TRUE);
    arrows = gSprites[spriteId].oam.tileNum;
    EXPECT_EQ((arrows - plain) & 0x3FF, 32); // a 32x64 picture
    ShowLastBallArrows(FALSE);
    EXPECT_EQ(gSprites[spriteId].oam.tileNum + 0, plain);
    // Gone with the tab.
    gBattleStruct->ballSpriteIds[1] = MAX_SPRITES;
    ShowLastBallArrows(TRUE);
    EXPECT_EQ(gSprites[spriteId].oam.tileNum + 0, plain);
    FREE_AND_SET_NULL(gBattleStruct);
}

static u32 GetPixel(const u8 *tiles, u32 tilesWide, u32 x, u32 y)
{
    u32 pair = tiles[(y / 8 * tilesWide + x / 8) * TILE_SIZE_4BPP + (y % 8) * 4 + (x % 8) / 2];

    return (x & 1) ? pair >> 4 : pair & 0xF;
}

TEST("Battle HP boxes: the mark of a caught species stands halfway between the band and the bar")
{
    u32 kind = 0;
    u32 first, second, bar, y, x = 0, before = 0, after = 0;
    const u8 *box = (u8 *)OBJ_VRAM0 + 64 * TILE_SIZE_4BPP;

    PARAMETRIZE { kind = HEALTHBOX_KIND_OPPONENT; }
    PARAMETRIZE { kind = HEALTHBOX_KIND_OPPONENT_LEFT; }
    PARAMETRIZE { kind = HEALTHBOX_KIND_OPPONENT_RIGHT; }

    ResetSpriteData();
    first = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    second = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    gSprites[first].oam.affineParam = second;
    gSprites[first].oam.tileNum = 64;
    gSprites[second].oam.tileNum = 96;
    Healthbox_DrawPage(first, kind);
    bar = Healthbox_DrawMarks(first, kind, HEALTHBOX_MARK_CAUGHT, HEALTHBOX_STATUS_NONE, 0);
    Healthbox_DrawHpBar(first, kind, bar, 10, HEALTHBOX_GREEN);

    // The middle row of the bar and of the Ball.
    y = HEALTHBOX_PAGE_TOP + 16;
    while (GetPixel(box, 8, x, y) != HEALTHBOX_PAGE)
        x++;
    for (; GetPixel(box, 8, x, y) == HEALTHBOX_PAGE; x++)
        before++;
    for (x = bar - 1; GetPixel(box, 8, x, y) == HEALTHBOX_PAGE; x--)
        after++;
    EXPECT_GT(before, 1);
    EXPECT_EQ(before, after);
}

TEST("Battle HP boxes: every Ball stands in the middle of the last Ball's tab, on the page alone")
{
    static const u8 sTab[] = INCBIN_U8("graphics/battle_interface/kit/last_ball_tab.4bpp");
    // From the icon's corner to the tab's.
    s32 dx = LAST_USED_BALL_X_F - 32 / 2 - (LAST_BALL_WIN_X_F - 32 / 2);
    s32 dy = LAST_USED_BALL_Y - 32 / 2 - (LAST_USED_WIN_Y - 64 / 2);
    u8 *icon = Alloc(0x400);
    u32 outside = 0, arrows = 0, uneven = 0;

    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (GetItemPocket(item) != POCKET_POKE_BALLS)
            continue;
        DecompressDataWithHeaderWram(GetItemIconPic(item), icon);
        for (u32 y = 0; y < 24; y++)
        {
            u32 left = 24, right = 0;

            for (u32 x = 0; x < 24; x++)
            {
                if (GetPixel(icon, 3, x, y) == 0)
                    continue;
                left = min(left, x);
                right = x;
                outside += GetPixel(sTab, 4, x + dx, y + dy) != HEALTHBOX_PAGE;
                // Among the arrows only the Beast Ball's wings reach one, by a few pixels.
                arrows += GetPixel(sTab, 4, x + dx, y + dy + 64) != HEALTHBOX_PAGE && item != ITEM_BEAST_BALL;
            }
            if (y == 12) // the widest row
            {
                u32 before = 0, after = 0;

                while (GetPixel(sTab, 4, left + dx - before - 1, y + dy) == HEALTHBOX_PAGE)
                    before++;
                while (GetPixel(sTab, 4, right + dx + after + 1, y + dy) == HEALTHBOX_PAGE)
                    after++;
                uneven += before != after;
            }
        }
    }
    Free(icon);
    EXPECT_EQ(outside, 0);
    EXPECT_EQ(arrows, 0);
    EXPECT_EQ(uneven, 0);
}

TEST("Battle HP boxes: the types' tags touch the oblique edge on every row")
{
    // In the pictures the outline is entry 15 and the first column that is not
    // under the box is TYPE_TAG_FIRST, a pixel to the left every two rows.
    static const u8 sKinds[] = {HEALTHBOX_KIND_OPPONENT, HEALTHBOX_KIND_OPPONENT_LEFT, HEALTHBOX_KIND_OPPONENT_RIGHT};

    for (u32 i = 0; i < ARRAY_COUNT(sKinds); i++)
    {
        const struct HealthboxLayout *layout = &gHealthboxLayouts[sKinds[i]];
        s32 boxLeft = layout->x - HEALTHBOX_SPRITE_WIDTH / 2, boxTop = layout->y - layout->tiles / 2;

        for (u32 typeNum = 0; typeNum < 2; typeNum++)
        {
            s32 x, y;

            GetTypeTagRest(sKinds[i], typeNum, &x, &y);
            for (u32 row = 1; row <= TYPE_TAG_ROWS; row++)
            {
                u32 pageRow = row - 1 + typeNum * TYPE_TAG_ROWS;
                s32 boxEnd = boxLeft + layout->edge - (s32)pageRow / 2 + HEALTHBOX_OUTLINE;
                s32 first = x - 16 + TYPE_TAG_FIRST - ((s32)pageRow / 2 - (s32)(typeNum * TYPE_TAG_ROWS) / 2);

                EXPECT_EQ(y - 8 + row, boxTop + HEALTHBOX_PAGE_TOP + pageRow);
                EXPECT_EQ(first, boxEnd + 1);
            }
        }
        // The two reach the last row of the page.
        EXPECT_EQ(layout->rows, 2 * TYPE_TAG_ROWS);
    }
}

TEST("Battle HP boxes: every box starts from blank tiles, not from what is left on the heap")
{
    u32 kind = 0, size, start, dirty = 0;
    u8 *heap;

    for (u32 i = 0; i < ARRAY_COUNT(gHealthboxLayouts); i++)
        PARAMETRIZE { kind = i; }
    heap = Alloc(0x4000);
    memset(heap, 0xAA, 0x4000);
    Free(heap);
    ResetSpriteData();
    FreeSpriteTileRanges();

    size = gHealthboxLayouts[kind].tiles * 2;
    CpuFill32(0x55555555, (void *)OBJ_VRAM0, size * TILE_SIZE_4BPP);
    Healthbox_LoadBlankTiles(TAG_HEALTHBOX_PLAYER1_TILE, size);
    start = GetSpriteTileStartByTag(TAG_HEALTHBOX_PLAYER1_TILE);
    EXPECT_NE(start, 0xFFFF);
    for (u32 i = 0; i < size * TILE_SIZE_4BPP / 4; i++)
        dirty += ((u32 *)(OBJ_VRAM0 + start * TILE_SIZE_4BPP))[i] != 0;
    EXPECT_EQ(dirty, 0);
    FreeSpriteTilesByTag(TAG_HEALTHBOX_PLAYER1_TILE);
}
