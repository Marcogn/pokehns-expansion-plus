#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/map_event_ids.h"
#include "constants/rgb.h"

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
// It fades out with the screen: fadeoutbgm would hold the script for it.
void FogShadow_StopMusic(void)
{
    FadeOutMapMusic(4);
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

// Open, and shut (hidden), in turn; then open until FogShadow_CloseEyes.
static const u8 sEyesFrames[] = {70, 6, 50, 6, 8, 6};

// From the object's centre to the eyes of the Dragonite looking south, drawn
// 1.5 times as big with its feet in the same place.
#define EYES_OFFSET_Y (-12)

static struct Sprite *GetDragoniteSprite(void)
{
    u32 id = GetObjectEventIdByLocalId(LOCALID_ROUTE25_DRAGONITE);

    if (id >= OBJECT_EVENTS_COUNT || gObjectEvents[id].spriteId >= MAX_SPRITES)
        return NULL;
    return &gSprites[gObjectEvents[id].spriteId];
}

static void SpriteCB_FogEyes(struct Sprite *sprite)
{
    struct Sprite *dragonite = GetDragoniteSprite();
    u32 passed = 0;
    u32 i;
    s32 y2;

    if (sprite->sTimer < 0x7FFF)
        sprite->sTimer++;
    for (i = 0; i < ARRAY_COUNT(sEyesFrames); i++)
    {
        passed += sEyesFrames[i];
        if (sprite->sTimer < passed)
            break;
    }
    sprite->invisible = i % 2;
    // They are its eyes: once it is there they move with it.
    if (dragonite != NULL)
        y2 = dragonite->y + dragonite->y2 + EYES_OFFSET_Y - sprite->y;
    else
        y2 = Sin((sprite->sTimer * 2) & 0xFF, 2);
    if (sprite->y2 < y2)
        sprite->y2++;
    else if (sprite->y2 > y2)
        sprite->y2--;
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

// VAR_0x8004, VAR_0x8005: the tile.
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

void FogShadow_CloseEyes(void)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_FogEyes)
        {
            DestroySprite(&gSprites[i]);
            FreeSpritePaletteByTag(TAG_FOG_EYES);
        }
    }
}

#undef sTimer

// ---- Out of the fog ----

#define tTimer data[0]

// Half see-through like the fog, whose blend (12 of the sprite, 8 of what is
// under it) needs two thirds of the sea's color to look like nothing at all.
// The sea by night in the fog, measured on the screen: (87, 101, 166).
#define FOG_COLOR           RGB(7, 8, 14)
#define EMERGE_FRAMES_STEP  5

static void Task_Emerge(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = GetDragoniteSprite();
    u32 step = tTimer++ / EMERGE_FRAMES_STEP;
    u16 *palette;

    if (sprite == NULL)
    {
        DestroyTask(taskId);
        return;
    }
    // Its colors were loaded after the fade in, which is what darkens
    // everybody else's: from the night's ones each time.
    UpdateSpritePaletteWithWeather(sprite->oam.paletteNum, FALSE);
    if (step >= 16)
    {
        sprite->oam.objMode = ST_OAM_OBJ_NORMAL;
        DestroyTask(taskId);
        return;
    }
    sprite->oam.objMode = ST_OAM_OBJ_BLEND;
    palette = &gPlttBufferFaded[OBJ_PLTT_ID(sprite->oam.paletteNum)];
    BlendPalettesFine(1, palette, palette, 16 - step, FOG_COLOR);
}

// Right after the Dragonite's addobject. Wait 80 frames.
void FogShadow_Emerge(void)
{
    Task_Emerge(CreateTask(Task_Emerge, 80));
}

#undef tTimer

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
