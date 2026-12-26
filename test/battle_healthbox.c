#include "global.h"
#include "battle.h"
#include "battle_healthbox.h"
#include "battle_interface.h"
#include "caps.h"
#include "event_data.h"
#include "item.h"
#include "pokedex.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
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
