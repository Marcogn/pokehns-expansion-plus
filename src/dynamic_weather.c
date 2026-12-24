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
    [CLIMATE_MILD] = // the plains around Pallet Town and Saffron City
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 6,
        [DYNAMIC_WEATHER_CLEAR]     = 54,
        [DYNAMIC_WEATHER_CLOUDS]    = 16,
        [DYNAMIC_WEATHER_OVERCAST]  = 8,
        [DYNAMIC_WEATHER_FOG]       = 2,
        [DYNAMIC_WEATHER_RAIN]      = 10,
        [DYNAMIC_WEATHER_STORM]     = 4,
    },
    [CLIMATE_COAST] =
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 4,
        [DYNAMIC_WEATHER_CLEAR]     = 42,
        [DYNAMIC_WEATHER_CLOUDS]    = 18,
        [DYNAMIC_WEATHER_OVERCAST]  = 10,
        [DYNAMIC_WEATHER_FOG]       = 6,
        [DYNAMIC_WEATHER_RAIN]      = 14,
        [DYNAMIC_WEATHER_STORM]     = 6,
    },
    [CLIMATE_SEA] = // open water: the most storms
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 4,
        [DYNAMIC_WEATHER_CLEAR]     = 36,
        [DYNAMIC_WEATHER_CLOUDS]    = 18,
        [DYNAMIC_WEATHER_OVERCAST]  = 12,
        [DYNAMIC_WEATHER_FOG]       = 4,
        [DYNAMIC_WEATHER_RAIN]      = 16,
        [DYNAMIC_WEATHER_STORM]     = 10,
    },
    [CLIMATE_CAPE] = // Route 25: fog there has to mean A Shadow in the Fog (fog_shadow.inc)
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 4,
        [DYNAMIC_WEATHER_CLEAR]     = 48,
        [DYNAMIC_WEATHER_CLOUDS]    = 18,
        [DYNAMIC_WEATHER_OVERCAST]  = 10,
        [DYNAMIC_WEATHER_RAIN]      = 14,
        [DYNAMIC_WEATHER_STORM]     = 6,
    },
    [CLIMATE_WOODS] =
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 2,
        [DYNAMIC_WEATHER_CLEAR]     = 38,
        [DYNAMIC_WEATHER_CLOUDS]    = 14,
        [DYNAMIC_WEATHER_OVERCAST]  = 14,
        [DYNAMIC_WEATHER_FOG]       = 8,
        [DYNAMIC_WEATHER_RAIN]      = 18,
        [DYNAMIC_WEATHER_STORM]     = 6,
    },
    [CLIMATE_WET] = // Slowpoke's rain
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 2,
        [DYNAMIC_WEATHER_CLEAR]     = 30,
        [DYNAMIC_WEATHER_CLOUDS]    = 14,
        [DYNAMIC_WEATHER_OVERCAST]  = 14,
        [DYNAMIC_WEATHER_FOG]       = 8,
        [DYNAMIC_WEATHER_RAIN]      = 24,
        [DYNAMIC_WEATHER_STORM]     = 8,
    },
    [CLIMATE_MISTY] =
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 2,
        [DYNAMIC_WEATHER_CLEAR]     = 34,
        [DYNAMIC_WEATHER_CLOUDS]    = 12,
        [DYNAMIC_WEATHER_OVERCAST]  = 16,
        [DYNAMIC_WEATHER_FOG]       = 20,
        [DYNAMIC_WEATHER_RAIN]      = 12,
        [DYNAMIC_WEATHER_STORM]     = 4,
    },
    [CLIMATE_HIGHLAND] =
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 3,
        [DYNAMIC_WEATHER_CLEAR]     = 44,
        [DYNAMIC_WEATHER_CLOUDS]    = 16,
        [DYNAMIC_WEATHER_OVERCAST]  = 12,
        [DYNAMIC_WEATHER_FOG]       = 7,
        [DYNAMIC_WEATHER_RAIN]      = 12,
        [DYNAMIC_WEATHER_STORM]     = 6,
    },
    [CLIMATE_MOUNTAIN] = // some snow
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 2,
        [DYNAMIC_WEATHER_CLEAR]     = 38,
        [DYNAMIC_WEATHER_CLOUDS]    = 14,
        [DYNAMIC_WEATHER_OVERCAST]  = 12,
        [DYNAMIC_WEATHER_FOG]       = 8,
        [DYNAMIC_WEATHER_RAIN]      = 10,
        [DYNAMIC_WEATHER_STORM]     = 4,
        [DYNAMIC_WEATHER_SNOW]      = 12,
    },
    [CLIMATE_PEAK] = // the foot of Mt. Silver, next to maps where it always snows
    {
        [DYNAMIC_WEATHER_HARSH_SUN] = 1,
        [DYNAMIC_WEATHER_CLEAR]     = 27,
        [DYNAMIC_WEATHER_CLOUDS]    = 12,
        [DYNAMIC_WEATHER_OVERCAST]  = 14,
        [DYNAMIC_WEATHER_FOG]       = 8,
        [DYNAMIC_WEATHER_RAIN]      = 4,
        [DYNAMIC_WEATHER_SNOW]      = 34,
    },
};

// By region map section, for the outdoor maps whose header has no weather.
// A zone that is not here is left alone: the event islands, Alola, Sinjoh, the
// Battle Frontier, Trainer Hill, the Bell Tower's roof, and those whose maps all
// have their own weather (Ilex Forest, Viridian Forest, Route 17).
// A front has to hold zones next to each other: where two fronts meet, the two
// skies have nothing to do with each other.
const struct ClimateZone gClimateZones[MAPSEC_COUNT] =
{
#if IS_HNS
    [MAPSEC_NEW_BARK_TOWN]    = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_27]         = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_CHERRYGROVE_CITY] = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_29]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_30]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_31]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_VIOLET_CITY]      = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_EAST },
    [MAPSEC_ROUTE_46]         = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_EAST },

    [MAPSEC_ROUTE_32]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_RUINS_OF_ALPH]    = { CLIMATE_MISTY,     WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_ROUTE_33]         = { CLIMATE_WET,       WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_AZALEA_TOWN]      = { CLIMATE_WET,       WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_ROUTE_34]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_GOLDENROD_CITY]   = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_ROUTE_35]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SOUTH },
    [MAPSEC_NATIONAL_PARK]    = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SOUTH },

    [MAPSEC_ROUTE_36]         = { CLIMATE_WOODS,     WEATHER_FRONT_JOHTO_NORTH },
    [MAPSEC_ROUTE_37]         = { CLIMATE_WOODS,     WEATHER_FRONT_JOHTO_NORTH },
    [MAPSEC_ECRUTEAK_CITY]    = { CLIMATE_WOODS,     WEATHER_FRONT_JOHTO_NORTH },
    [MAPSEC_ROUTE_38]         = { CLIMATE_WOODS,     WEATHER_FRONT_JOHTO_NORTH },
    [MAPSEC_ROUTE_39]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_NORTH },
    [MAPSEC_ROUTE_42]         = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_NORTH },

    [MAPSEC_OLIVINE_CITY]     = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_ROUTE_40]         = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_CIANWOOD_CITY]    = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_ROUTE_47]         = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_ROUTE_48]         = { CLIMATE_COAST,     WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_ROUTE_41]         = { CLIMATE_SEA,       WEATHER_FRONT_JOHTO_SEA },
    [MAPSEC_SAFARI_ZONE_GATE] = { CLIMATE_TEMPERATE, WEATHER_FRONT_JOHTO_SEA },

    [MAPSEC_MAHOGANY_TOWN]    = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_PEAKS },
    [MAPSEC_ROUTE_43]         = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_PEAKS },
    [MAPSEC_LAKE_OF_RAGE]     = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_PEAKS },
    [MAPSEC_ROUTE_44]         = { CLIMATE_MOUNTAIN,  WEATHER_FRONT_JOHTO_PEAKS },
    [MAPSEC_BLACKTHORN_CITY]  = { CLIMATE_MOUNTAIN,  WEATHER_FRONT_JOHTO_PEAKS },
    [MAPSEC_ROUTE_45]         = { CLIMATE_HIGHLAND,  WEATHER_FRONT_JOHTO_PEAKS },

    [MAPSEC_ROUTE_26]         = { CLIMATE_COAST,     WEATHER_FRONT_SILVER },
    [MAPSEC_INDIGO_PLATEAU]   = { CLIMATE_HIGHLAND,  WEATHER_FRONT_SILVER },
    [MAPSEC_ROUTE_28]         = { CLIMATE_MOUNTAIN,  WEATHER_FRONT_SILVER },
    [MAPSEC_MT_SILVER]        = { CLIMATE_PEAK,      WEATHER_FRONT_SILVER },

    [MAPSEC_PALLET_TOWN]      = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_ROUTE_1]          = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_VIRIDIAN_CITY]    = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_ROUTE_22]         = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_ROUTE_2]          = { CLIMATE_WOODS,     WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_PEWTER_CITY]      = { CLIMATE_TEMPERATE, WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_ROUTE_3]          = { CLIMATE_HIGHLAND,  WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_MT_MOON]          = { CLIMATE_HIGHLAND,  WEATHER_FRONT_KANTO_WEST },
    [MAPSEC_ROUTE_4]          = { CLIMATE_HIGHLAND,  WEATHER_FRONT_KANTO_WEST },

    [MAPSEC_CERULEAN_CITY]    = { CLIMATE_TEMPERATE, WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_ROUTE_24]         = { CLIMATE_TEMPERATE, WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_ROUTE_25]         = { CLIMATE_CAPE,      WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_ROUTE_5]          = { CLIMATE_TEMPERATE, WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_ROUTE_9]          = { CLIMATE_HIGHLAND,  WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_ROUTE_10]         = { CLIMATE_HIGHLAND,  WEATHER_FRONT_KANTO_NORTH },
    [MAPSEC_LAVENDER_TOWN]    = { CLIMATE_MISTY,     WEATHER_FRONT_KANTO_NORTH },

    [MAPSEC_SAFFRON_CITY]     = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_ROUTE_6]          = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_ROUTE_7]          = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_ROUTE_8]          = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_CELADON_CITY]     = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_ROUTE_16]         = { CLIMATE_MILD,      WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_VERMILION_CITY]   = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_CENTER },
    [MAPSEC_ROUTE_11]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_CENTER },

    [MAPSEC_ROUTE_12]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },
    [MAPSEC_ROUTE_13]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },
    [MAPSEC_ROUTE_14]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },
    [MAPSEC_ROUTE_15]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },
    [MAPSEC_ROUTE_18]         = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },
    [MAPSEC_FUCHSIA_CITY]     = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SOUTH },

    [MAPSEC_ROUTE_19]         = { CLIMATE_SEA,       WEATHER_FRONT_KANTO_SEA },
    [MAPSEC_ROUTE_20]         = { CLIMATE_SEA,       WEATHER_FRONT_KANTO_SEA },
    [MAPSEC_ROUTE_21]         = { CLIMATE_SEA,       WEATHER_FRONT_KANTO_SEA },
    [MAPSEC_CINNABAR_ISLAND]  = { CLIMATE_COAST,     WEATHER_FRONT_KANTO_SEA },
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
