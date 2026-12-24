#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"

// A Shadow in the Fog (docs/plans/side-quests-2.md): the night on the cape with
// Bill's grandpa. The scene is data/scripts/fog_shadow.inc.

// Set right before the warps from Bill's house and back: a script does not outlive
// a warp and the VAR_TEMPs are cleared by it, so the map has to know why the
// player comes. Not saved: the scene can't be left or saved in.
static EWRAM_DATA bool8 sIsArmed = FALSE;

void FogShadow_Arm(void)
{
    sIsArmed = TRUE;
}

// Only the song on the cape: silent until FogShadow_AllowMusic.
void FogShadow_StopMusic(void)
{
    gDisableMapMusicChangeOnMapLoad = MUSIC_DISABLE_STOP;
}

// For the map's OnTransition, which uses it up.
bool8 FogShadow_IsArmed(void)
{
    bool32 isArmed = sIsArmed;

    sIsArmed = FALSE;
    return isArmed;
}

// Until the next map load, which goes back to the real time.
void FogShadow_SetNight(void)
{
    SetTimeOfDay(1);
}

// As soon as the cape is loaded: the silence must not follow a lost battle to
// the Pokémon Center.
void FogShadow_AllowMusic(void)
{
    gDisableMapMusicChangeOnMapLoad = MUSIC_DISABLE_OFF;
}

// ---- Two white lights in the fog ----

// Same colors by night and in the fog: they are the only thing that shines.
#define TAG_FOG_EYES (0x5E52 | BLEND_IMMUNE_FLAG)

#define sTimer data[0]

static const u8 sFogEyesGfx[] = INCBIN_U8("graphics/field_effects/pics/fog_eyes.4bpp");
static const u16 sFogEyesPal[] = INCBIN_U16("graphics/field_effects/pics/fog_eyes.gbapal");

static const struct SpritePalette sSpritePalette_FogEyes = {sFogEyesPal, TAG_FOG_EYES};

static const struct SpriteFrameImage sPicTable_FogEyes[] = {{sFogEyesGfx, sizeof(sFogEyesGfx)}};

static const union AnimCmd sAnim_FogEyes[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims_FogEyes[] = {sAnim_FogEyes};

static const struct OamData sOamData_FogEyes =
{
    .shape = SPRITE_SHAPE(16x8),
    .size = SPRITE_SIZE(16x8),
    .priority = 1, // over the fog (priority 2)
};

// Open, and shut (hidden), in turn; the last one is for good.
static const u8 sEyesFrames[] = {70, 6, 50, 6, 8, 6, 100};

static void SpriteCB_FogEyes(struct Sprite *sprite)
{
    u32 passed = 0;
    u32 i;

    sprite->sTimer++;
    for (i = 0; i < ARRAY_COUNT(sEyesFrames); i++)
    {
        passed += sEyesFrames[i];
        if (sprite->sTimer < passed)
            break;
    }
    if (i == ARRAY_COUNT(sEyesFrames))
    {
        FreeSpritePaletteByTag(TAG_FOG_EYES);
        DestroySprite(sprite);
        return;
    }
    sprite->invisible = i % 2;
    sprite->y2 = Sin((sprite->sTimer * 2) & 0xFF, 2);
}

static const struct SpriteTemplate sSpriteTemplate_FogEyes =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_FOG_EYES,
    .oam = &sOamData_FogEyes,
    .anims = sAnims_FogEyes,
    .images = sPicTable_FogEyes,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_FogEyes,
};

// VAR_0x8004, VAR_0x8005: the tile. They blink and go out by themselves.
void FogShadow_ShowEyes(void)
{
    s16 x = gSpecialVar_0x8004 + MAP_OFFSET;
    s16 y = gSpecialVar_0x8005 + MAP_OFFSET;
    u32 spriteId;

    if (LoadSpritePalette(&sSpritePalette_FogEyes) == 0xFF)
        return;
    SetSpritePosToOffsetMapCoords(&x, &y, 8, 8);
    spriteId = CreateSprite(&sSpriteTemplate_FogEyes, x, y, 0);
    if (spriteId == MAX_SPRITES)
    {
        FreeSpritePaletteByTag(TAG_FOG_EYES);
        return;
    }
    gSprites[spriteId].coordOffsetEnabled = TRUE;
}

#undef sTimer

// ---- Flight ----

#define tLocalId data[0]
#define tHeight  data[1]
#define tTarget  data[2]
#define tTimer   data[3]

// Lifts an object off its shadow, which stays on the ground. Ends when it is
// down, or with the object.
static void Task_Flight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 id = GetObjectEventIdByLocalId(tLocalId);
    struct Sprite *sprite;

    if (id >= OBJECT_EVENTS_COUNT || gObjectEvents[id].spriteId >= MAX_SPRITES)
    {
        DestroyTask(taskId);
        return;
    }
    sprite = &gSprites[gObjectEvents[id].spriteId];
    if (tHeight < tTarget)
        tHeight++;
    else if (tHeight > tTarget)
        tHeight--;
    sprite->y2 = -tHeight;
    if (tHeight > 8)
        sprite->y2 += Sin((++tTimer * 6) & 0xFF, 3);
    if (tHeight == 0 && tTarget == 0)
        DestroyTask(taskId);
}

// VAR_0x8004: a local id. VAR_0x8005: the height, in pixels, it goes to; an
// object that is not flying yet starts from VAR_0x8006.
void FogShadow_SetFlight(void)
{
    u32 taskId = FindTaskIdByFunc(Task_Flight);

    if (taskId == TASK_NONE)
    {
        taskId = CreateTask(Task_Flight, 80);
        gTasks[taskId].tHeight = gSpecialVar_0x8006;
    }
    gTasks[taskId].tLocalId = gSpecialVar_0x8004;
    gTasks[taskId].tTarget = gSpecialVar_0x8005;
    Task_Flight(taskId);
}

// VAR_0x8004: a local id just added. Its colors were loaded after the fade in,
// which is what darkens everybody else's.
void FogShadow_TintObject(void)
{
    u32 id = GetObjectEventIdByLocalId(gSpecialVar_0x8004);

    if (id < OBJECT_EVENTS_COUNT && gObjectEvents[id].spriteId < MAX_SPRITES)
        UpdateSpritePaletteWithWeather(gSprites[gObjectEvents[id].spriteId].oam.paletteNum, FALSE);
}
