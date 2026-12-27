#include "global.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/species.h"
#include "event_data.h"
#include "field_specials.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "ui_theme.h"
#include "test/test.h"
#include "contrast.h"

TEST("PC boxes: the modes fit in the header")
{
    for (u32 i = 0; i < STORAGE_MODES_COUNT; i++)
    {
        if (gStorageModeNames[i] == NULL) // SEE YA! and the count
            continue;
        EXPECT_LE(GetStringWidth(FONT_SMALL, gStorageModeNames[i], 0), STORAGE_HEADER_NAME_WIDTH);
    }
    // What is left of it holds the count.
    EXPECT_LE(STORAGE_HEADER_NAME_WIDTH + GetStringWidth(FONT_SMALL, COMPOUND_STRING("30/30"), 0), STORAGE_PANEL_WIDTH);
}

TEST("PC boxes: the names of every item and species and the widest nickname fit in the panel")
{
    const u8 *nickname = COMPOUND_STRING("MMMMMMMMMMMM");

    // MOVE ITEMS has the item on the band, the others under the level.
    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        const u8 *name = GetItemName(item);

        EXPECT_LE(GetStringWidth(GetFontIdToFit(name, FONT_NORMAL, 0, STORAGE_BAND_TEXT_WIDTH), name, 0), STORAGE_TEXT_WIDTH);
        EXPECT_LE(GetStringWidth(GetFontIdToFit(name, FONT_SMALL, 0, STORAGE_TEXT_WIDTH), name, 0), STORAGE_TEXT_WIDTH);
    }
    for (u32 species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        u8 text[POKEMON_NAME_LENGTH + 2] = {CHAR_SLASH};

        if (!IsSpeciesEnabled(species))
            continue;
        StringCopy(&text[1], GetSpeciesName(species));
        EXPECT_LE(GetStringWidth(GetFontIdToFit(text, FONT_SHORT, 0, STORAGE_TEXT_WIDTH), text, 0), STORAGE_TEXT_WIDTH);
    }
    EXPECT_LE(GetStringWidth(GetFontIdToFit(nickname, FONT_NORMAL, 0, STORAGE_BAND_TEXT_WIDTH), nickname, 0), STORAGE_BAND_TEXT_WIDTH);
}

TEST("PC boxes: in every color and mode the panel can be read")
{
    u32 theme = 0, dark = 0;
    u16 info[UI_KIT_COLOR_COUNT];

    for (u32 i = 0; i < UI_THEME_COUNT * 2; i++)
        PARAMETRIZE { theme = i / 2; dark = i % 2; }

    gSaveBlock3Ptr->extraOptions.uiTheme = theme;
    gSaveBlock3Ptr->challengeSettings.darkUi = dark;
    GetStorageInfoPalette(info);
    EXPECT_GE(Contrast(info[TEXT_COLOR_DARK_GRAY], info[TEXT_COLOR_WHITE]), 45);
    EXPECT_GE(Contrast(info[TEXT_COLOR_RED], info[TEXT_COLOR_WHITE]), 45);
    EXPECT_GE(Contrast(info[TEXT_COLOR_GREEN], info[TEXT_COLOR_WHITE]), 45);
    EXPECT_GE(Contrast(info[TEXT_COLOR_DARK_GRAY], info[UI_KIT_BAND_LOW]), 30); // as the bands of the kit
    EXPECT_GE(Contrast(info[TEXT_COLOR_DARK_GRAY], info[UI_KIT_BAND_LIT]), 30);
}

static void FillBox(u32 box, u32 count)
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < count; i++)
        *GetBoxedMonPtr(box, i) = mon.box;
}

TEST("PC boxes: a full box is told once, by the catch that finds it full, and never as the destination")
{
    struct Pokemon mon;

    ResetPokemonStorageSystem();
    gPokemonStoragePtr->currentBox = 8;
    VarSet(VAR_PC_BOX_TO_SEND_MON, 8);
    FlagClear(FLAG_SHOWN_BOX_WAS_FULL_MESSAGE);
    CreateMon(&mon, SPECIES_WYNAUT, 5, 0, OTID_STRUCT_PLAYER_ID);
    FillBox(8, IN_BOX_COUNT - 1);

    EXPECT_EQ(CopyMonToPC(&mon), MON_GIVEN_TO_PC); // the last place of the current box
    EXPECT(!ShouldShowBoxWasFullMessage());
    EXPECT_EQ(CopyMonToPC(&mon), MON_GIVEN_TO_PC); // in a battle: the message says it
    EXPECT(ShouldShowBoxWasFullMessage());
    EXPECT_EQ(GetPCBoxToSendMon(), 8);
    EXPECT_EQ(VarGet(VAR_PC_BOX_TO_SEND_MON), 9);
    EXPECT_EQ(CopyMonToPC(&mon), MON_GIVEN_TO_PC);
    EXPECT(!ShouldShowBoxWasFullMessage());

    // #333: the next box fills up, a catch on the map (no message) goes past it,
    // and the catch in a battle after that has nothing to say.
    FillBox(9, IN_BOX_COUNT);
    EXPECT_EQ(CopyMonToPC(&mon), MON_GIVEN_TO_PC);
    EXPECT_EQ(VarGet(VAR_PC_BOX_TO_SEND_MON), 10);
    EXPECT_EQ(CopyMonToPC(&mon), MON_GIVEN_TO_PC);
    EXPECT(!ShouldShowBoxWasFullMessage());
    ResetPokemonStorageSystem();
}
