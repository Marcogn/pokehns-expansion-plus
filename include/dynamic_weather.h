#ifndef GUARD_DYNAMIC_WEATHER_H
#define GUARD_DYNAMIC_WEATHER_H

// DYNAMIC WEATHER (Options, OVERWORLD). See docs/plans/item-wheel-weather.md.

// Six slots of four hours. The first starts with the morning, so the second and
// the third are the whole TIME_DAY: "by day only" is a matter of slot.
#define DYNAMIC_WEATHER_SLOT_HOURS  4
#define DYNAMIC_WEATHER_SLOTS       (HOURS_PER_DAY / DYNAMIC_WEATHER_SLOT_HOURS)

// How often a slot brings a new draw, and how far back an old one can last.
#define DYNAMIC_WEATHER_CHANGE_CHANCE  60
#define DYNAMIC_WEATHER_MAX_CARRY      3

// From the driest to the wettest. Every climate of a front reads the same draw
// on this scale, so where one has a storm its neighbour has rain, not harsh sun.
enum DynamicWeatherKind
{
    DYNAMIC_WEATHER_HARSH_SUN, // by day only, otherwise clear
    DYNAMIC_WEATHER_CLEAR,
    DYNAMIC_WEATHER_CLOUDS,
    DYNAMIC_WEATHER_OVERCAST,
    DYNAMIC_WEATHER_FOG,
    DYNAMIC_WEATHER_RAIN,
    DYNAMIC_WEATHER_STORM,
    DYNAMIC_WEATHER_SNOW,
    DYNAMIC_WEATHER_KIND_COUNT,
};

enum Climate
{
    CLIMATE_NONE, // the zone keeps the weather of its map
    CLIMATE_TEMPERATE,
    CLIMATE_MILD,
    CLIMATE_COAST,
    CLIMATE_SEA,
    CLIMATE_CAPE,
    CLIMATE_WOODS,
    CLIMATE_WET,
    CLIMATE_MISTY,
    CLIMATE_HIGHLAND,
    CLIMATE_MOUNTAIN,
    CLIMATE_PEAK,
    CLIMATE_COUNT,
};

// Zones that share the sky.
enum WeatherFront
{
    WEATHER_FRONT_JOHTO_EAST,
    WEATHER_FRONT_JOHTO_SOUTH,
    WEATHER_FRONT_JOHTO_NORTH,
    WEATHER_FRONT_JOHTO_SEA,
    WEATHER_FRONT_JOHTO_PEAKS,
    WEATHER_FRONT_SILVER,
    WEATHER_FRONT_KANTO_WEST,
    WEATHER_FRONT_KANTO_NORTH,
    WEATHER_FRONT_KANTO_CENTER,
    WEATHER_FRONT_KANTO_SOUTH,
    WEATHER_FRONT_KANTO_SEA,
    WEATHER_FRONT_COUNT,
};

struct ClimateZone
{
    u8 climate:4;
    u8 front:4;
} PACKED; // one byte: this ABI pads a struct of bitfields to four
STATIC_ASSERT(sizeof(struct ClimateZone) == 1, ClimateZoneIsOneByte);

extern const u8 gClimateWeights[CLIMATE_COUNT][DYNAMIC_WEATHER_KIND_COUNT];
extern const struct ClimateZone gClimateZones[];

u32 GetDynamicWeatherAt(u32 mapSec, u32 seed, s32 days, u32 hours);
u32 GetDynamicWeather(void);

#endif // GUARD_DYNAMIC_WEATHER_H
