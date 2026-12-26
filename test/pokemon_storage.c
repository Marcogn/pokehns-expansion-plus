#include "global.h"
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
