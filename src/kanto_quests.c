#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "item.h"
#include "kanto_quests.h"
#include "overworld.h"
#include "quest_log.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "trig.h"
#include "constants/field_effects.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/side_quests.h"
#include "constants/songs.h"

// Garbage Disposal (Celadon City), The Cat Burglars (Cerulean City), Mourning Marowak
// (Lavender Town), Hot Tracks (Cinnabar Island) and Blue Tea (Pallet Town), side quests of
// docs/plans/side-quests-3.md. The scenes and the dialogues are in data/scripts/kanto_quests.inc; what opens them is IsOpen in side_deliveries.c.

// The Gyms and not VAR_NUM_BADGES, which starts again from zero in Kanto.
u32 CountKantoGymsBeaten(void)
{
    u32 count = 0;

    for (u32 flag = FLAG_DEFEATED_PEWTER_GYM; flag <= FLAG_DEFEATED_VIRIDIAN_GYM; flag++)
        count += FlagGet(flag) != FALSE;
    return count;
}

STATIC_ASSERT(FLAG_DEFEATED_VIRIDIAN_GYM - FLAG_DEFEATED_PEWTER_GYM == 7, KantoGymFlagsAreARun);

// Set right before a scene's own warp: the VAR_TEMPs are cleared by it, so the map has
// to know why the player lands there. Not saved: the player has no controls in between.
static EWRAM_DATA u8 sArmedScene = KANTO_SCENE_NONE;

// VAR_0x8004: a *_SCENE_*.
void KantoQuest_ArmScene(void)
{
    sArmedScene = gSpecialVar_0x8004;
}

// For the map's OnTransition, which uses it up.
u16 KantoQuest_TakeScene(void)
{
    u32 scene = sArmedScene;

    sArmedScene = KANTO_SCENE_NONE;
    return scene;
}

// ---- What is thrown or carried ----

#define TAG_QUEST_THROWN 0x5E53

static const u8 sQuestThrownGfx[] = INCBIN_U8("graphics/field_effects/pics/quest_thrown.4bpp");
static const u16 sQuestThrownPal[] = INCBIN_U16("graphics/field_effects/pics/quest_thrown.gbapal");

static const struct SpritePalette sSpritePalette_QuestThrown = {sQuestThrownPal, TAG_QUEST_THROWN};

enum
{
    THROWN_SACK,
    THROWN_GLINT, // the small gold thing in the Meowth's mouth
};

static const struct SpriteFrameImage sPicTable_QuestThrown[] =
{
    {sQuestThrownGfx, 16 * 16 / 2},
    {sQuestThrownGfx + 16 * 16 / 2, 16 * 16 / 2},
};

static const union AnimCmd sAnim_Sack[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Glint[] = {ANIMCMD_FRAME(1, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims_QuestThrown[] =
{
    [THROWN_SACK]  = sAnim_Sack,
    [THROWN_GLINT] = sAnim_Glint,
};

static const struct OamData sOamData_QuestThrown =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const struct SpriteTemplate sSpriteTemplate_QuestThrown =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_QUEST_THROWN,
    .oam = &sOamData_QuestThrown,
    .anims = sAnims_QuestThrown,
    .images = sPicTable_QuestThrown,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static struct Sprite *CreateThrownSprite(u32 anim, SpriteCallback callback)
{
    u32 paletteNum = IndexOfSpritePaletteTag(TAG_QUEST_THROWN);
    u32 spriteId;

    if (paletteNum == 0xFF)
    {
        paletteNum = LoadSpritePalette(&sSpritePalette_QuestThrown);
        if (paletteNum == 0xFF)
            return NULL;
        UpdateSpritePaletteWithWeather(paletteNum, FALSE);
    }
    spriteId = CreateSpriteAtEnd(&sSpriteTemplate_QuestThrown, 0, 0, 0);
    if (spriteId == MAX_SPRITES)
    {
        FieldEffectFreePaletteIfUnused(paletteNum);
        return NULL;
    }
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].callback = callback;
    StartSpriteAnim(&gSprites[spriteId], anim);
    return &gSprites[spriteId];
}

static void DestroyThrownSprite(struct Sprite *sprite)
{
    u32 paletteNum = sprite->oam.paletteNum;

    DestroySprite(sprite);
    FieldEffectFreePaletteIfUnused(paletteNum);
}

static struct Sprite *GetObjectSprite(u32 localId)
{
    u32 id = GetObjectEventIdByLocalId(localId);

    if (id >= OBJECT_EVENTS_COUNT || gObjectEvents[id].spriteId >= MAX_SPRITES)
        return NULL;
    return &gSprites[gObjectEvents[id].spriteId];
}

// ---- Garbage Disposal ----

// The night lasts as long as the grunt is by the pond: his flag is saved with the
// map, so a game saved in the middle of it goes on by night. The quest's state too:
// a save made in the city by an older version has the flag clear.
bool8 Garbage_IsNight(void)
{
    return !FlagGet(FLAG_TEMP_6) && QuestLog_GetState(QUEST_GARBAGE) == QUEST_STATE_ACTIVE;
}

#define POND_ROCKET_X 28
#define POND_ROCKET_Y 23

#define SACK_FRAMES       32
#define SACK_FRAMES_EVERY 210 // three seconds and a half

#define sTimer   data[0]
#define sStartX  data[1]
#define sStartY  data[2]
#define sTargetX data[3] // tile, with MAP_OFFSET
#define sTargetY data[4]

static void SpriteCB_Sack(struct Sprite *sprite)
{
    s16 x = sprite->sTargetX, y = sprite->sTargetY;

    sprite->sTimer++;
    SetSpritePosToOffsetMapCoords(&x, &y, 8, 8);
    sprite->x = sprite->sStartX + (x - sprite->sStartX) * sprite->sTimer / SACK_FRAMES;
    sprite->y = sprite->sStartY + (y - sprite->sStartY) * sprite->sTimer / SACK_FRAMES;
    sprite->y2 = -Sin(sprite->sTimer * 128 / SACK_FRAMES, 24);
    if (sprite->sTimer < SACK_FRAMES)
        return;
    gFieldEffectArguments[0] = sprite->sTargetX;
    gFieldEffectArguments[1] = sprite->sTargetY;
    gFieldEffectArguments[2] = 0;
    gFieldEffectArguments[3] = 2;
    FieldEffectStart(FLDEFF_JUMP_BIG_SPLASH);
    PlaySE(SE_PUDDLE);
    DestroyThrownSprite(sprite);
}

static bool32 IsPlayerNear(s32 x, s32 y)
{
    s32 dx = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x - x;
    s32 dy = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y - y;

    return abs(dx) + abs(dy) <= 1;
}

// From the grunt's hands into the pond, away from whoever is surfing there.
void Garbage_ThrowSack(void)
{
    static const s8 sOffsets[] = {0, -1, 1, -2};
    static EWRAM_DATA u8 sNext = 0;
    struct Sprite *rocket = GetObjectSprite(LOCALID_CELADON_POND_ROCKET);
    struct Sprite *sack;
    s32 x = 0, y = POND_ROCKET_Y - 2 + MAP_OFFSET;
    u32 i;

    if (rocket == NULL)
        return;
    for (i = 0; i < ARRAY_COUNT(sOffsets); i++)
    {
        x = POND_ROCKET_X + MAP_OFFSET + sOffsets[sNext++ % ARRAY_COUNT(sOffsets)];
        if (!IsPlayerNear(x, y))
            break;
    }
    if (i == ARRAY_COUNT(sOffsets))
        return;
    sack = CreateThrownSprite(THROWN_SACK, SpriteCB_Sack);
    if (sack == NULL)
        return;
    sack->sStartX = sack->x = rocket->x;
    sack->sStartY = sack->y = rocket->y - 8;
    sack->sTargetX = x;
    sack->sTargetY = y;
    PlaySE(SE_BALL_THROW);
}

#undef sTimer
#undef sStartX
#undef sStartY
#undef sTargetX
#undef sTargetY

#define tTimer data[0]

// One sack after another, until the player speaks to him.
static void Task_DumpGarbage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!Garbage_IsNight() || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_CELADON_CITY_HNS)
     || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_CELADON_CITY_HNS))
    {
        DestroyTask(taskId);
        return;
    }
    if (ArePlayerFieldControlsLocked() || ++tTimer < SACK_FRAMES_EVERY)
        return;
    tTimer = 0;
    Garbage_ThrowSack();
}

#undef tTimer

// The city's OnResume: the map loaded, back from a battle or a menu, or a game
// continued. The tasks and the forced time are not saved.
void Garbage_ResumeNight(void)
{
    if (!Garbage_IsNight())
        return;
    SetTimeOfDay(1);
    if (!FuncIsActiveTask(Task_DumpGarbage))
        CreateTask(Task_DumpGarbage, 80);
}

// ---- The Cat Burglars ----

u32 CatBurglars_GetStage(void)
{
    // Not QuestLog_GetProgress: the book asks from inside it.
    if (QuestLog_CountSubquestsDone(QUEST_CAT_BURGLARS) < QUEST_BURGLARS_SUBQUEST_COUNT)
        return BURGLARS_STAGE_WITNESSES;
    if (!HasTrainerBeenFought(TRAINER_CAT_BURGLAR_1_HNS))
        return BURGLARS_STAGE_CHASE;
    if (!HasTrainerBeenFought(TRAINER_CAT_BURGLAR_2_HNS))
        return BURGLARS_STAGE_BOSS;
    return BURGLARS_STAGE_LOOT;
}

// VAR_RESULT: BURGLARS_STAGE_*.
void CatBurglars_GetScriptStage(void)
{
    gSpecialVar_Result = QuestLog_GetState(QUEST_CAT_BURGLARS) == QUEST_STATE_ACTIVE ? CatBurglars_GetStage() : BURGLARS_STAGE_NONE;
}

// VAR_0x8004: BURGLARS_WITNESS_*. VAR_RESULT: TRUE if they tell it, and the book has it.
void CatBurglars_HearWitness(void)
{
    gSpecialVar_Result = QuestLog_GetState(QUEST_CAT_BURGLARS) == QUEST_STATE_ACTIVE;
    if (gSpecialVar_Result)
        QuestLog_SetSubquestDone(QUEST_CAT_BURGLARS, gSpecialVar_0x8004);
}

// From the centre of the Meowth to its mouth, by the way it looks.
static const s8 sMouthOffsets[][2] =
{
    [DIR_NONE]  = {0, 4},
    [DIR_SOUTH] = {0, 4},
    [DIR_NORTH] = {0, 4}, // hidden: SpriteCB_Glint
    [DIR_WEST]  = {-8, 4},
    [DIR_EAST]  = {8, 4},
};

static void SpriteCB_Glint(struct Sprite *sprite)
{
    u32 id = GetObjectEventIdByLocalId(LOCALID_ROUTE5_BURGLARS_MEOWTH);
    struct Sprite *meowth = GetObjectSprite(LOCALID_ROUTE5_BURGLARS_MEOWTH);
    u32 direction;

    if (meowth == NULL)
    {
        DestroyThrownSprite(sprite);
        return;
    }
    direction = gObjectEvents[id].facingDirection;
    sprite->x = meowth->x + sMouthOffsets[direction][0];
    sprite->y = meowth->y + sMouthOffsets[direction][1];
    sprite->x2 = meowth->x2;
    sprite->y2 = meowth->y2;
    sprite->subpriority = meowth->subpriority - 1;
    sprite->oam.priority = meowth->oam.priority;
    sprite->invisible = meowth->invisible || direction == DIR_NORTH;
}

// While the Meowth of Route 5 is there.
void CatBurglars_ShowGlint(void)
{
    CreateThrownSprite(THROWN_GLINT, SpriteCB_Glint);
}

// ---- Mourning Marowak ----

u32 Marowak_GetStage(void)
{
    if (!CheckBagHasItem(ITEM_GREEN_BOX, 1))
        return MAROWAK_STAGE_BOX;
    return FlagGet(FLAG_SQ_MAROWAK_STORY) ? MAROWAK_STAGE_SHOW : MAROWAK_STAGE_FUJI;
}

// VAR_RESULT: MAROWAK_STAGE_*.
void Marowak_GetScriptStage(void)
{
    gSpecialVar_Result = QuestLog_GetState(QUEST_MAROWAK) == QUEST_STATE_ACTIVE ? Marowak_GetStage() : MAROWAK_STAGE_NONE;
}

// ---- Hot Tracks ----

u32 HotTracks_GetStage(void)
{
    if (FlagGet(FLAG_SQ_HOT_TRACKS_RIM))
        return HOT_TRACKS_STAGE_EGG;
    if (FlagGet(FLAG_SQ_HOT_TRACKS_GRASS))
        return HOT_TRACKS_STAGE_RIM;
    if (FlagGet(FLAG_SQ_HOT_TRACKS_STAIRS))
        return HOT_TRACKS_STAGE_GRASS;
    return HOT_TRACKS_STAGE_STAIRS;
}

// VAR_RESULT: HOT_TRACKS_STAGE_*.
void HotTracks_GetScriptStage(void)
{
    gSpecialVar_Result = QuestLog_GetState(QUEST_HOT_TRACKS) == QUEST_STATE_ACTIVE ? HotTracks_GetStage() : HOT_TRACKS_STAGE_NONE;
}
