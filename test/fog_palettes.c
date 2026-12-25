#include "global.h"
#include "event_data.h"
#include "field_effect.h"
#include "field_weather.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "sprite.h"
#include "surfable.h"
#include "test/test.h"
#include "constants/rgb.h"
#include "constants/rtc.h"
#include "constants/weather.h"

// The palettes loaded while the fog is up (#299).

u32 CreateSurfablePokemonSprite(void);

static void SetFog(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    gWeatherPtr->palProcessingState = WEATHER_PAL_STATE_IDLE;
}

static void ExpectNotLightened(u32 spriteId)
{
    u32 offset = OBJ_PLTT_ID(gSprites[spriteId].oam.paletteNum);

    for (u32 i = 1; i < 16; i++)
        EXPECT_EQ(gPlttBufferFaded[offset + i], gPlttBufferUnfaded[offset + i]); // no map here, so no time of day either
}

TEST("Fog: a wild Pokémon in the water is not lightened")
{
    u32 spriteId, isShiny;

    PARAMETRIZE { isShiny = FALSE; }
    PARAMETRIZE { isShiny = TRUE; }

    SetFog();
    spriteId = CreateSurfablePokemonSpriteForOWE(SPECIES_TENTACOOL, isShiny, SpriteCallbackDummy);
    ASSUME(spriteId != MAX_SPRITES);
    ExpectNotLightened(spriteId);
}

TEST("Fog: the surfed Pokémon is not lightened")
{
    u32 spriteId;

    ZeroPlayerPartyMons();
    CreateRandomMon(&gPlayerParty[0], SPECIES_LAPRAS, 40);
    VarSet(VAR_SURF_MON_SLOT, 0);
    SetFog();
    spriteId = CreateSurfablePokemonSprite();
    ASSUME(spriteId != MAX_SPRITES);
    ExpectNotLightened(spriteId);
}

TEST("Fog: what is lightened, is less at night than by day")
{
    static const u16 sBlack[16] = {0};
    static const struct SpritePalette sPalette = { sBlack, 0x5EED };
    u32 slot, red, timeOfDay, expected;

    PARAMETRIZE { timeOfDay = TIME_DAY; expected = 14; }   // half of RGB(28, 31, 28)
    PARAMETRIZE { timeOfDay = TIME_NIGHT; expected = 7; }  // a quarter

    SetFog();
    gTimeOfDay = timeOfDay;
    slot = LoadSpritePalette(&sPalette);
    UpdateSpritePaletteWithWeather(slot, TRUE);
    red = GET_R(gPlttBufferFaded[OBJ_PLTT_ID(slot) + 1]);
    EXPECT_EQ(red, expected);
}
