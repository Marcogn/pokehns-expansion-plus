#include "global.h"
#include "dynamic_weather.h"
#include "option_menu.h"
#include "overworld.h"
#include "test/test.h"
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
