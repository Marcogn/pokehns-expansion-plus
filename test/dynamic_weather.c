#include "global.h"
#include "dynamic_weather.h"
#include "field_weather.h"
#include "option_menu.h"
#include "overworld.h"
#include "rtc.h"
#include "sprite.h"
#include "test/test.h"
#include "constants/field_weather.h"
#include "constants/map_types.h"
#include "constants/region_map_sections.h"
#include "constants/rtc.h"
#include "constants/weather.h"

#define TEST_SEED 0x5EED1234

TEST("(Dynamic weather) The weights of every climate add up to 100")
{
    u32 climate, kind, total;

    for (climate = CLIMATE_NONE + 1; climate < CLIMATE_COUNT; climate++)
    {
        total = 0;
        for (kind = 0; kind < DYNAMIC_WEATHER_KIND_COUNT; kind++)
            total += gClimateWeights[climate][kind];
        EXPECT_EQ(total, 100);
    }
}

TEST("(Dynamic weather) The weather is the same for the whole slot, midnight included")
{
    s32 day;
    u32 hour, slotWeather = 0;

    for (day = 0; day < 60; day++)
    {
        for (hour = 0; hour < HOURS_PER_DAY; hour++)
        {
            u32 weather = GetDynamicWeatherAt(MAPSEC_ROUTE_29, TEST_SEED, day, hour);

            if (hour % DYNAMIC_WEATHER_SLOT_HOURS == MORNING_HOUR_BEGIN % DYNAMIC_WEATHER_SLOT_HOURS)
                slotWeather = weather;
            else if (day != 0 || hour > DYNAMIC_WEATHER_SLOT_HOURS)
                EXPECT_EQ(weather, slotWeather);
        }
    }
}

TEST("(Dynamic weather) Harsh sun comes only by day, and the weather does change")
{
    s32 day, firstDay = 0;
    u32 hour, suns = 0, changes = 0, previous = WEATHER_NONE;

    // Below zero too: the fake clock in a game that began on the real one.
    PARAMETRIZE { firstDay = 0; }
    PARAMETRIZE { firstDay = -9600; }

    for (day = firstDay; day < firstDay + 365; day++)
    {
        for (hour = 0; hour < HOURS_PER_DAY; hour++)
        {
            u32 weather = GetDynamicWeatherAt(MAPSEC_ROUTE_29, TEST_SEED, day, hour);

            if (weather == WEATHER_DROUGHT)
            {
                suns++;
                EXPECT(hour >= DAY_HOUR_BEGIN && hour < DAY_HOUR_END);
            }
            if (weather != previous)
                changes++;
            previous = weather;
        }
    }
    EXPECT_GT(suns, 0);
    EXPECT_GT(changes, 365);
}

TEST("(Dynamic weather) Zones without a climate keep the weather of their map")
{
    EXPECT_EQ(GetDynamicWeatherAt(MAPSEC_NONE, TEST_SEED, 10, 12), WEATHER_NONE);
    EXPECT_EQ(GetDynamicWeatherAt(MAPSEC_COUNT + 5, TEST_SEED, 10, 12), WEATHER_NONE);
}

#if IS_HNS
TEST("(Dynamic weather) No fog on Route 25, snow only on the mountains")
{
    u32 mapSec, climate = gClimateZones[MAPSEC_ROUTE_25].climate;

    // The fog on the cape has to mean A Shadow in the Fog (fog_shadow.inc).
    EXPECT_NE(climate, CLIMATE_NONE);
    EXPECT_EQ(gClimateWeights[climate][DYNAMIC_WEATHER_FOG], 0);

    for (mapSec = 0; mapSec < MAPSEC_COUNT; mapSec++)
    {
        climate = gClimateZones[mapSec].climate;
        if (gClimateWeights[climate][DYNAMIC_WEATHER_SNOW] != 0)
            EXPECT(mapSec == MAPSEC_ROUTE_44 || mapSec == MAPSEC_BLACKTHORN_CITY
                || mapSec == MAPSEC_ROUTE_28 || mapSec == MAPSEC_MT_SILVER);
    }
}
#endif

static void SetMap(u32 mapType, u32 mapSec, u32 weather)
{
    gMapHeader.mapType = mapType;
    gMapHeader.regionMapSectionId = mapSec;
    gMapHeader.weather = weather;
}

#if IS_HNS
TEST("(Dynamic weather) It comes in only with the option, outdoors, where the map has no weather")
{
    struct MapHeader header = gMapHeader;
    u32 id, expected = WEATHER_NONE;

    // A Trainer ID whose weather there and now is not a clear sky, or the test says nothing.
    gSaveBlock3Ptr->extraOptions.dynamicWeather = TRUE;
    SetMap(MAP_TYPE_ROUTE, MAPSEC_ROUTE_33, WEATHER_NONE);
    for (id = 0; id < 200 && expected == WEATHER_NONE; id++)
    {
        gSaveBlock2Ptr->playerTrainerId[0] = id;
        expected = GetDynamicWeather();
    }
    EXPECT_NE(expected, WEATHER_NONE);

    SetSavedWeatherFromCurrMapHeader();
    EXPECT_EQ(GetSavedWeather(), expected);

    // The weather of the map wins.
    SetMap(MAP_TYPE_ROUTE, MAPSEC_ROUTE_33, WEATHER_SANDSTORM);
    SetSavedWeatherFromCurrMapHeader();
    EXPECT_EQ(GetSavedWeather(), WEATHER_SANDSTORM);

    SetMap(MAP_TYPE_INDOOR, MAPSEC_ROUTE_33, WEATHER_NONE);
    SetSavedWeatherFromCurrMapHeader();
    EXPECT_EQ(GetSavedWeather(), WEATHER_NONE);

    // Off, a script that says WEATHER_DYNAMIC gets a clear sky.
    gSaveBlock3Ptr->extraOptions.dynamicWeather = FALSE;
    SetMap(MAP_TYPE_ROUTE, MAPSEC_ROUTE_33, WEATHER_NONE);
    SetSavedWeather(WEATHER_DYNAMIC);
    EXPECT_EQ(GetSavedWeather(), WEATHER_NONE);
    gMapHeader = header;
}

TEST("(Dynamic weather) Turning it off takes back its own weather, not that of a map or a script")
{
    struct MapHeader header = gMapHeader;
    u32 id;

    gSaveBlock3Ptr->extraOptions.dynamicWeather = TRUE;
    SetMap(MAP_TYPE_ROUTE, MAPSEC_ROUTE_33, WEATHER_NONE);
    for (id = 0; id < 200 && GetDynamicWeather() == WEATHER_NONE; id++)
        gSaveBlock2Ptr->playerTrainerId[0] = id;
    SetSavedWeatherFromCurrMapHeader();
    EXPECT_NE(GetSavedWeather(), WEATHER_NONE);
    ClearSavedDynamicWeather();
    EXPECT_EQ(GetSavedWeather(), WEATHER_NONE);

    SetSavedWeather(WEATHER_RAIN);
    ClearSavedDynamicWeather();
    EXPECT_EQ(GetSavedWeather(), WEATHER_RAIN);
    gMapHeader = header;
}
#endif

TEST("(Dynamic weather) Harsh sun draws the shadows of the characters as a clear sky does")
{
    Weather_SetBlendCoeffs(16, 0); // what a map starts from
    Drought_InitVars();
    EXPECT_EQ(gWeatherPtr->currBlendEVA, 8);
    EXPECT_EQ(gWeatherPtr->currBlendEVB, BASE_SHADOW_INTENSITY);
}

static u32 CountSprites(void)
{
    u32 count = 0;

    for (u32 i = 0; i < MAX_SPRITES; i++)
        count += gSprites[i].inUse;
    return count;
}

static void ResetForWeather(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    memset(gWeatherPtr, 0, sizeof(*gWeatherPtr));
    gWeatherPtr->weatherPicSpritePalIndex = 0xFF; // as in StartWeather
    gSaveBlock3Ptr->extraOptions.dynamicWeather = TRUE;
}

TEST("(Dynamic weather) No clouds without a palette or tiles for them")
{
    bool32 palettes = TRUE, tiles = TRUE;
    u32 tag, expected = 0;

    PARAMETRIZE { palettes = TRUE;  tiles = TRUE;  expected = NUM_CLOUD_SPRITES; }
    PARAMETRIZE { palettes = FALSE; tiles = TRUE;  expected = 0; }
    PARAMETRIZE { palettes = TRUE;  tiles = FALSE; expected = 0; }

    ResetForWeather();
    for (tag = 0x7000; !palettes && AllocSpritePalette(tag) != 0xFF; tag++)
        ;
    while (!tiles && AllocSpriteTiles(1) >= 0)
        ;
    Clouds_InitVars();
    Clouds_Main();
    EXPECT_EQ(CountSprites(), expected);
    ResetSpriteData();
    FreeAllSpritePalettes();
    memset(gWeatherPtr, 0, sizeof(*gWeatherPtr));
}

TEST("(Dynamic weather) Snow does not wait forever for sprites that do not fit")
{
    u32 frames;

    ResetForWeather();
    for (u32 i = 0; i < MAX_SPRITES; i++)
        gSprites[i].inUse = TRUE;
    Snow_InitVars();
    for (frames = 0; frames < 1000 && !gWeatherPtr->weatherGfxLoaded; frames++)
        Snow_Main();
    EXPECT(gWeatherPtr->weatherGfxLoaded);
    ResetSpriteData();
    FreeAllSpritePalettes();
    memset(gWeatherPtr, 0, sizeof(*gWeatherPtr));
}
