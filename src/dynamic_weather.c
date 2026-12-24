#include "global.h"
#include "dynamic_weather.h"
#include "option_menu.h"
#include "overworld.h"
#include "random.h"
#include "rtc.h"
#include "constants/region_map_sections.h"
#include "constants/weather.h"

// The weather of a zone is never saved as a plan: it is worked out from the
// Trainer ID, the day and the slot, so asking twice gives the same answer. It is
// only asked when a map loads (SetSavedWeatherFromCurrMapHeader).
// The idea of a weather that map headers leave to the game is jtebbe's
// (pokeemerald-expansion #9877), climates and lasting weather are Kurrokin's
// (Perfect Emerald). The code here is ours.

STATIC_ASSERT(MORNING_HOUR_BEGIN + DYNAMIC_WEATHER_SLOT_HOURS == DAY_HOUR_BEGIN, DynamicWeatherDayStartsWithSlot1);
STATIC_ASSERT(DAY_HOUR_BEGIN + 2 * DYNAMIC_WEATHER_SLOT_HOURS == DAY_HOUR_END, DynamicWeatherDayEndsWithSlot2);
STATIC_ASSERT(CLIMATE_COUNT <= 16 && WEATHER_FRONT_COUNT <= 16, ClimateZoneFieldsTooSmall);

static const u8 sWeatherByKind[DYNAMIC_WEATHER_KIND_COUNT] =
{
    [DYNAMIC_WEATHER_HARSH_SUN] = WEATHER_DROUGHT,
    [DYNAMIC_WEATHER_CLEAR]     = WEATHER_NONE, // what these maps have without the option
    [DYNAMIC_WEATHER_CLOUDS]    = WEATHER_SUNNY_CLOUDS,
    [DYNAMIC_WEATHER_OVERCAST]  = WEATHER_SHADE,
    [DYNAMIC_WEATHER_FOG]       = WEATHER_FOG_HORIZONTAL,
    [DYNAMIC_WEATHER_RAIN]      = WEATHER_RAIN,
    [DYNAMIC_WEATHER_STORM]     = WEATHER_RAIN_THUNDERSTORM,
    [DYNAMIC_WEATHER_SNOW]      = WEATHER_SNOW,
};

// Percentages: every row has to add up to 100 (test/dynamic_weather.c).
const u8 gClimateWeights[CLIMATE_COUNT][DYNAMIC_WEATHER_KIND_COUNT] =
{
    [CLIMATE_TEMPERATE] =
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 4,
        [DYNAMIC_WEATHER_CLEAR]     = 46,
        [DYNAMIC_WEATHER_CLOUDS]    = 14,
        [DYNAMIC_WEATHER_OVERCAST]  = 10,
        [DYNAMIC_WEATHER_FOG]       = 4,
        [DYNAMIC_WEATHER_RAIN]      = 16,
        [DYNAMIC_WEATHER_STORM]     = 6,
    },
};

// By region map section, for the outdoor maps whose header has no weather.
// A zone that is not here is left alone.
const struct ClimateZone gClimateZones[MAPSEC_COUNT] =
{
#if IS_HNS
    // A first climate to try the engine on; the others come with the next phase.
    [MAPSEC_NEW_BARK_TOWN]    = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_29]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_CHERRYGROVE_CITY] = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_30]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_31]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_VIOLET_CITY]      = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
#endif
};

// 0-99 on the dry to wet scale. The draw is the one of the last slot that
// brought a change: every slot has its own answer whichever is asked first, and
// nothing has to be remembered. How long a draw lasts does not depend on what
// was drawn, so the weights of a climate stay the real percentages.
static u32 GetFrontDraw(u32 front, u32 seed, u32 slot)
{
    u32 carried;

    for (carried = 0; ; carried++)
    {
        rng_value_t rng = LocalRandomSeed(seed ^ ((slot - carried) * 16 + front) * 2654435761u);
        bool32 changes = LocalRandom(&rng) % 100 < DYNAMIC_WEATHER_CHANGE_CHANCE;

        if (changes || carried == DYNAMIC_WEATHER_MAX_CARRY)
            return LocalRandom(&rng) % 100;
    }
}

// hours: 0-23, the apparent hour of the day.
u32 GetDynamicWeatherAt(u32 mapSec, u32 seed, s32 days, u32 hours)
{
    const u8 *weights;
    u32 climate, hoursFromFirstSlot, slotOfDay, draw, kind;

    if (mapSec >= MAPSEC_COUNT)
        return WEATHER_NONE;
    climate = gClimateZones[mapSec].climate;
    if (climate == CLIMATE_NONE)
        return WEATHER_NONE;

    // Before the first slot it is still the night of the day before: the slot
    // across midnight is one.
    // days can be thousands below zero (CLOCK TYPE switched in a game that began
    // on the other clock), so the slot of the day comes from the hours alone and
    // only the number of the slot wraps, by whole slots.
    hoursFromFirstSlot = hours + HOURS_PER_DAY - MORNING_HOUR_BEGIN;
    slotOfDay = hoursFromFirstSlot % HOURS_PER_DAY / DYNAMIC_WEATHER_SLOT_HOURS;
    draw = GetFrontDraw(gClimateZones[mapSec].front, seed, days * DYNAMIC_WEATHER_SLOTS + hoursFromFirstSlot / DYNAMIC_WEATHER_SLOT_HOURS);

    weights = gClimateWeights[climate];
    for (kind = 0; kind < DYNAMIC_WEATHER_KIND_COUNT - 1; kind++)
    {
        if (draw < weights[kind])
            break;
        draw -= weights[kind];
    }

    if (kind == DYNAMIC_WEATHER_HARSH_SUN && slotOfDay != 1 && slotOfDay != 2)
        kind = DYNAMIC_WEATHER_CLEAR;
    return sWeatherByKind[kind];
}

// What WEATHER_DYNAMIC stands for on this map, now.
u32 GetDynamicWeather(void)
{
    u32 hours;

    if (!IsDynamicWeatherEnabled() || !IsMapTypeOutdoors(gMapHeader.mapType))
        return WEATHER_NONE;

    hours = GetTimeOfDayHours(); // updates gLocalTime
    return GetDynamicWeatherAt(gMapHeader.regionMapSectionId, READ_OTID_FROM_SAVE, gLocalTime.days, hours);
}
