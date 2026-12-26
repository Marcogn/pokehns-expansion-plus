#include "global.h"
#include "battle_main.h"
#include "data.h"
#include "event_data.h"
#include "graphics.h"
#include "gym_leader_rematch.h"
#include "malloc.h"
#include "palette.h"
#include "match_call.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "match_call_page.h"
#include "pokenav.h"
#include "pokenav_mon_page.h"
#include "region_map.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "ui_kit.h"
#include "test/test.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/species.h"
#include "constants/trainers.h"

extern struct PokenavResources *gPokenavResources;

// Of the numbers of HnS, the ones that are not a Trainer's.
static const u8 sContacts[] = {MC_HEADER_MOM, MC_HEADER_PROF_BIRCH, MC_HEADER_BAOBA, MC_HEADER_CENSUS_AIDE, MC_HEADER_ACE_TRAINER, MC_HEADER_ACE_TRAINER_CARA};

static void ExpectFits(const u8 *text, u32 font, u32 width)
{
    EXPECT_NE(*text, EOS);
    EXPECT_LE(GetStringWidth(GetFontIdToFit(text, font, 0, width), text, 0), width);
}

TEST("Pokégear: every option has a name and a description that fit")
{
    for (u32 item = 0; item <= POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL; item++)
    {
        const u8 *description = GetPokenavMenuItemDescription(item);

        EXPECT_NE(*gPokenavMenuItemNames[item], EOS);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, gPokenavMenuItemNames[item], 0), POKENAV_MENU_ITEM_WIDTH);
        EXPECT_NE(*description, EOS);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, description, 0), POKENAV_MENU_DESCRIPTION_WIDTH);
    }
}

TEST("Pokégear: the map's description names Kanto once it has been visited")
{
    const u8 *johto, *both;

    FlagClear(FLAG_VISITED_KANTO);
    johto = GetPokenavMenuItemDescription(POKENAV_MENUITEM_MAP);
    FlagSet(FLAG_VISITED_KANTO);
    both = GetPokenavMenuItemDescription(POKENAV_MENUITEM_MAP);
    EXPECT_NE(StringCompare(johto, both), 0);
    EXPECT_LE(GetStringWidth(FONT_NORMAL, johto, 0), POKENAV_MENU_DESCRIPTION_WIDTH);
    EXPECT_LE(GetStringWidth(FONT_NORMAL, both, 0), POKENAV_MENU_DESCRIPTION_WIDTH);
}

// The names of the Trainers are not here: the runner has a table of its own.
TEST("Pokégear: every class, and the names of the contacts who are not Trainers, fit in their columns")
{
    const u8 *className, *name;

    for (u32 i = 0; i < TRAINER_CLASS_COUNT; i++)
        EXPECT_LE(GetStringWidth(GetFontIdToFit(gTrainerClasses[i].name, FONT_NARROW, 0, CALL_CLASS_WIDTH), gTrainerClasses[i].name, 0), CALL_CLASS_WIDTH);

    for (u32 i = 0; i < ARRAY_COUNT(sContacts); i++)
    {
        struct PokenavMatchCallEntry entry = {.headerId = sContacts[i], .isSpecialTrainer = TRUE};

        GetMatchCallEntryNames(&entry, &className, &name);
        ExpectFits(className, FONT_NARROW, CALL_CLASS_WIDTH);
        ExpectFits(name, FONT_NARROW, CALL_NAME_WIDTH);
    }
}

TEST("Pokégear: every place fits in the panel of the calls")
{
    u8 text[32];

    for (u32 mapSec = 0; mapSec < MAPSEC_COUNT; mapSec++)
    {
        const u8 *place = GetMatchCallPlaceName(mapSec, text);

        EXPECT_LE(GetStringWidth(GetFontIdToFit(place, FONT_NARROW, 0, CALL_PANEL_TEXT_WIDTH), place, 0), CALL_PANEL_TEXT_WIDTH);
    }
}

TEST("Pokégear: only who has something to read offers CHECK")
{
    ASSUME(IS_HNS);
    ASSUME(MatchCall_HasCheckPage(MC_HEADER_STEVEN));

    // The Trainer with the same number as Steven's contact.
    struct PokenavMatchCallEntry entry = {.headerId = MC_HEADER_STEVEN};
    EXPECT(!MatchCallEntryHasCheckPage(&entry));
    entry.isSpecialTrainer = TRUE;
    EXPECT(MatchCallEntryHasCheckPage(&entry));
}

TEST("Pokégear: the contacts who never battle have a picture of their own")
{
    for (u32 i = 0; i < ARRAY_COUNT(sContacts); i++)
    {
        struct PokenavMatchCallEntry entry = {.headerId = sContacts[i], .isSpecialTrainer = TRUE};
        enum TrainerPicID pic = GetMatchCallEntryPic(&entry);

        EXPECT_LT(pic, TRAINER_PIC_FRONT_COUNT);
        EXPECT(gTrainerSprites[pic].frontPic.data != NULL);
        for (u32 j = 0; j < i; j++)
        {
            entry.headerId = sContacts[j];
            EXPECT_NE(pic, GetMatchCallEntryPic(&entry));
        }
    }
}

TEST("Pokégear: a contact with neither a battle nor a picture is not read out of the table")
{
    struct PokenavMatchCallEntry entry = {.headerId = MC_HEADER_SCOTT, .isSpecialTrainer = TRUE};

    EXPECT_EQ(GetMatchCallEntryPic(&entry), TRAINER_PIC_COUNT);
}

// Beside the icon of the Pokégear, both on the field and in its own screen.
static void ExpectLinesFit(u8 *text)
{
    u8 *line = text;

    for (u8 *c = text; ; c++)
    {
        u32 end = *c;

        if (end == EXT_CTRL_CODE_BEGIN)
        {
            c += GetExtCtrlCodeLength(c[1]);
            continue;
        }
        if (end != CHAR_NEWLINE && end != CHAR_PROMPT_CLEAR && end != CHAR_PROMPT_SCROLL && end != EOS)
            continue;
        *c = EOS;
        EXPECT_LE(GetStringWidth(FONT_NORMAL, line, 0), MATCH_CALL_TEXT_WIDTH);
        if (end == EOS)
            break;
        line = c + 1;
    }
}

TEST("Pokégear: what a Trainer says in a call fits beside the icon")
{
    const u8 *text;
    u32 count = 0;

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("WWWWWWW"));
    StringCopy(gStringVar3, COMPOUND_STRING("Crabominable"));
    for (u32 trainer = 0; GetMatchCallTrainerText(trainer, 0) != NULL; trainer++)
    {
        for (u32 i = 0; (text = GetMatchCallTrainerText(trainer, i)) != NULL; i++, count++)
        {
            StringExpandPlaceholders(gStringVar4, text);
            ExpectLinesFit(gStringVar4);
        }
    }
    EXPECT_GT(count, 100);
}

// The Pokégear turns, with the clock of the header, before the menu is ready.
TEST("Pokégear: a screen starts from a clean struct, whatever the heap held")
{
    const u32 size = 64;
    u8 *used, *substruct;

    gPokenavResources = AllocZeroed(256); // the struct is private to pokenav.c
    used = Alloc(size);
    memset(used, 0xC8, size);
    Free(used);
    substruct = AllocSubstruct(POKENAV_SUBSTRUCT_MAIN_MENU, size);
    EXPECT_EQ(substruct, used);
    for (u32 i = 0; i < size; i++)
        EXPECT_EQ(substruct[i], 0);
    Free(substruct);
    Free(gPokenavResources);
    gPokenavResources = NULL;
}

TEST("Pokégear: every station's name fits on the tab of the radio")
{
    for (u32 station = 0; station < NUM_RADIO_STATIONS; station++)
        ExpectFits(GetRadioStationName(station), FONT_NORMAL, RADIO_STATION_NAME_WIDTH);
}

TEST("Pokégear: every species' name fits in the lists of Pokémon")
{
    for (u32 species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (IsSpeciesEnabled(species))
            ExpectFits(GetSpeciesName(species), FONT_NARROW, MON_PAGE_NAME_WIDTH);
    }
}

TEST("Pokégear: what every ribbon says fits under the ribbons")
{
    for (u32 gift = FALSE; gift <= TRUE; gift++)
    {
        for (u32 ribbon = 0; ribbon < 64; ribbon++)
        {
            for (u32 line = 0; line < 2; line++)
            {
                const u8 *text = GetRibbonDescriptionLine(gift, ribbon, line);

                if (text != NULL && *text != EOS)
                    ExpectFits(text, FONT_NORMAL, RIBBON_SUMMARY_TEXT_WIDTH);
            }
        }
    }
}

TEST("Maps: every place's name fits in the header of the map")
{
    u8 name[32];

    for (u32 mapSec = 0; mapSec < MAPSEC_COUNT; mapSec++)
    {
        GetMapName(name, mapSec, 0);
        if (*name != EOS)
            EXPECT_LE(GetStringWidth(FONT_SMALL, name, 0), REGION_MAP_PLACE_WIDTH);
    }
}

TEST("Maps: leaving a map frees its own player icon, not the sprite of tag 0")
{
    static const u16 colors[16] = {0};
    static const struct SpritePalette other = {colors, 0};
    struct RegionMap *map = AllocZeroed(sizeof(*map));

    ResetSpriteData();
    FreeAllSpritePalettes();
    LoadSpritePalette(&other);
    gMapHeader.regionMapSectionId = MAPSEC_VIOLET_CITY;
    InitRegionMapData(map, NULL, FALSE);
    CreateRegionMapPlayerIcon(4, 9);
    EXPECT(map->playerIconSprite != NULL);
    EXPECT_NE(IndexOfSpritePaletteTag(9), 0xFF);
    FreeRegionMapIconResources();

    EXPECT_NE(IndexOfSpritePaletteTag(0), 0xFF);
    EXPECT_EQ(IndexOfSpritePaletteTag(9), 0xFF);
    Free(map);
}

TEST("Pokégear: the party's Balls on the Condition page are between the two bars")
{
    EXPECT_GE(CONDITION_PARTY_ICON_Y(0) - 8, UI_KIT_HEADER_HEIGHT);
    EXPECT_LE(CONDITION_PARTY_ICON_Y(PARTY_SIZE) + 8, 144); // the key bar
    EXPECT_GE(CONDITION_PARTY_ICON_Y(1) - CONDITION_PARTY_ICON_Y(0), 16);
}

TEST("Pokégear: the lists' icon has its own palette, black until the page is shown")
{
    struct PokenavMonListItem item = {.boxId = TOTAL_BOXES_COUNT, .monId = 0};
    struct PokenavMonPage *page = AllocZeroed(sizeof(*page));
    u32 gender = 0, palette;
    u32 personality = 0;

    PARAMETRIZE { gender = MON_MALE; }
    PARAMETRIZE { gender = MON_FEMALE; }
    while (GetGenderFromSpeciesAndPersonality(SPECIES_FRILLISH, personality) != gender)
        personality += 0x10;
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_FRILLISH, 20, personality, OTID_STRUCT_PLAYER_ID);
    ResetSpriteData();
    FreeAllSpritePalettes();

    for (u32 shown = FALSE; shown <= TRUE; shown++)
    {
        PokenavMonPage_ShowIcon(page, &item);
        EXPECT(page->icon != NULL);
        palette = OBJ_PLTT_ID(page->icon->oam.paletteNum);
        EXPECT_NE((u32)page->icon->oam.paletteNum, 0xF);
        EXPECT_EQ(memcmp(&gPlttBufferUnfaded[palette], gMonIconPalettes[gender == MON_FEMALE ? 1 : 0], PLTT_SIZE_4BPP), 0);
        for (u32 i = 0; i < 16; i++)
            EXPECT_EQ(gPlttBufferFaded[palette + i], shown ? gPlttBufferUnfaded[palette + i] : RGB_BLACK);
    }
    // One palette at a time: the one before was freed.
    EXPECT_EQ((u32)page->icon->oam.paletteNum, 0);

    FreeAndDestroyMonIconSprite(page->icon);
    FreeAllSpritePalettes();
    ZeroPlayerPartyMons();
    Free(page);
}
