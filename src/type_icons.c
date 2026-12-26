#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_healthbox.h"
#include "battle_interface.h"
#include "pokedex.h"
#include "palette.h"
#include "sprite.h"
#include "type_icons.h"

static void LoadTypeTagPalette(void);
static void LoadTypeIconsPerBattler(enum BattlerId, u32);

static enum Type GetMonPublicType(enum BattlerId, u32);
static bool32 ShouldHideUncaughtType(u32 species);
static bool32 ShouldHideUnseenType(u32 species);
static enum Type GetMonDefensiveTeraType(struct Pokemon *, struct Pokemon *, enum BattlerId, u32, u32, u32);
static bool32 IsIllusionActiveAndTypeUnchanged(struct Pokemon *, u32, enum BattlerId);

static void CreateSpriteFromType(u32, enum Type[], u32, enum BattlerId);
static bool32 ShouldSkipSecondType(enum Type[], u32);


static void SpriteCB_TypeIcon(struct Sprite*);
static void DestroyTypeIcon(struct Sprite*);
static bool32 ShouldHideTypeIcon(enum BattlerId);
static s32 GetTypeIconBounceMovement(s32, u32);

// Two tags for each type, the upper and the lower one, drawn by
// docs/plans/ui-restyle-2/type_tags.py from the icons of the panel.
#define TYPE_TAG_FRAME_SIZE (32 * 16 / 2)

static const u8 ALIGNED(4) sTypeTags_Gfx[] = INCBIN_U8("graphics/battle_interface/kit/type_tags.4bpp");
static const u16 sTypeTags_Pal[] = INCBIN_U16("graphics/battle_interface/kit/type_tags.gbapal");

STATIC_ASSERT(sizeof(sTypeTags_Gfx) == NUMBER_OF_MON_TYPES * 2 * TYPE_TAG_FRAME_SIZE, OneTagForEveryType);

static const struct OamData sOamData_TypeTag =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 1,
};

// Every tag is as big: the picture is copied when the sprite is created.
static const struct SpriteFrameImage sTypeTagImage = {sTypeTags_Gfx, TYPE_TAG_FRAME_SIZE};

static const struct SpriteTemplate sSpriteTemplate_TypeTag =
{
    .tileTag = TAG_NONE,
    .paletteTag = TYPE_ICON_TAG,
    .oam = &sOamData_TypeTag,
    .images = &sTypeTagImage,
    .callback = SpriteCB_TypeIcon
};

void LoadTypeIcons(enum BattlerId battler)
{
    u32 position;

    struct Pokemon* mon = GetBattlerMon(battler);
    u32 species = GetMonData(mon, MON_DATA_SPECIES);

    if (B_SHOW_TYPES == SHOW_TYPES_NEVER
        || (B_SHOW_TYPES == SHOW_TYPES_SEEN && !GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN)))
        return;

    LoadTypeTagPalette();

    for (position = 0; position < gBattlersCount; ++position)
        LoadTypeIconsPerBattler(battler, position);
}

void GetTypeTagPalette(u16 *palette)
{
    u16 box[HEALTHBOX_COLOR_COUNT];

    Healthbox_GetPalette(box, FALSE);
    CpuCopy16(sTypeTags_Pal, palette, PLTT_SIZE_4BPP);
    palette[TYPE_TAG_BASE] = box[HEALTHBOX_BASE];
}

static void LoadTypeTagPalette(void)
{
    u16 colors[16];
    struct SpritePalette palette = {colors, TYPE_ICON_TAG};

    if (IndexOfSpritePaletteTag(TYPE_ICON_TAG) != UCHAR_MAX)
        return;

    GetTypeTagPalette(colors);
    LoadSpritePalette(&palette);
}

static void LoadTypeIconsPerBattler(enum BattlerId battler, u32 position)
{
    u32 typeNum;
    enum Type types[2];
    enum BattlerId battlerId = GetBattlerAtPosition(position);

    // Only the opposing side gets icons, as in Soulgold: your own Pokemon's
    // types are never a question.
    if (IsOnPlayerSide(battlerId) || !IsBattlerAlive(battlerId))
        return;

    for (typeNum = 0; typeNum < 2; ++typeNum)
        types[typeNum] = GetMonPublicType(battlerId, typeNum);

    for (typeNum = 0; typeNum < 2; ++typeNum)
        CreateSpriteFromType(position, types, typeNum, battler);
}

static enum Type GetMonPublicType(enum BattlerId battlerId, u32 typeNum)
{
    struct Pokemon *mon = GetBattlerMon(battlerId);
    u32 monSpecies = GetMonData(mon,MON_DATA_SPECIES,NULL);
    struct Pokemon *monIllusion;
    u32 illusionSpecies;

    if (ShouldHideUncaughtType(monSpecies) || ShouldHideUnseenType(monSpecies))
        return TYPE_MYSTERY;

    monIllusion = GetIllusionMonPtr(battlerId);
    // GetIllusionMonPtr() returns NULL whenever no Illusion is up, which is the
    // common case. Both helpers below already guard for it; this read did not.
    // Ported from Soulgold.
    illusionSpecies = monIllusion != NULL ? GetMonData(monIllusion, MON_DATA_SPECIES) : SPECIES_NONE;

    if (GetActiveGimmick(battlerId) == GIMMICK_TERA)
        return GetMonDefensiveTeraType(mon,monIllusion,battlerId,typeNum,illusionSpecies,monSpecies);

    if (IsIllusionActiveAndTypeUnchanged(monIllusion,monSpecies, battlerId))
        return GetSpeciesType(illusionSpecies, typeNum);

    return gBattleMons[battlerId].types[typeNum];
}

static bool32 ShouldHideUncaughtType(u32 species)
{
    if (B_SHOW_TYPES != SHOW_TYPES_CAUGHT)
        return FALSE;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return FALSE;

    return TRUE;
}

static bool32 ShouldHideUnseenType(u32 species)
{
    if (B_SHOW_TYPES != SHOW_TYPES_SEEN)
        return FALSE;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
        return FALSE;

    return TRUE;
}

static enum Type GetMonDefensiveTeraType(struct Pokemon *mon, struct Pokemon *monIllusion, enum BattlerId battlerId, u32 typeNum, u32 illusionSpecies, u32 monSpecies)
{
    enum Type teraType = GetBattlerTeraType(battlerId);
    u32 targetSpecies;

    if (teraType != TYPE_STELLAR)
        return teraType;

    targetSpecies = (monIllusion != NULL) ? illusionSpecies : monSpecies;

    return GetSpeciesType(targetSpecies, typeNum);
}

static bool32 IsIllusionActiveAndTypeUnchanged(struct Pokemon *monIllusion, u32 monSpecies, enum BattlerId battlerId)
{
    u32 typeNum;

    if (monIllusion == NULL)
        return FALSE;

    for (typeNum = 0; typeNum < 2; typeNum++)
        if (GetSpeciesType(monSpecies, typeNum) != gBattleMons[battlerId].types[typeNum])
        return FALSE;

    return TRUE;
}

static void CreateSpriteFromType(u32 position, enum Type types[], u32 typeNum, enum BattlerId battler)
{
    struct Sprite *sprite;
    s32 x, y;
    u32 spriteId;

    if (ShouldSkipSecondType(types, typeNum))
        return;

    GetTypeTagRest(GetHealthboxKind(GetBattlerAtPosition(position)), typeNum, &x, &y);
    // Under the box; the lower tag over the last row of the upper one, which
    // is the line between the two.
    spriteId = CreateSpriteAtEnd(&sSpriteTemplate_TypeTag, x - TYPE_TAG_SLIDE, y, UCHAR_MAX - typeNum);
    if (spriteId == MAX_SPRITES)
        return;

    sprite = &gSprites[spriteId];
    sprite->animBeginning = FALSE;
    sprite->animPaused = TRUE;  // or it reads past the end of the dummy animation
    CpuCopy32(&sTypeTags_Gfx[(types[typeNum] * 2 + typeNum) * TYPE_TAG_FRAME_SIZE],
              (void *)(OBJ_VRAM0 + sprite->oam.tileNum * TILE_SIZE_4BPP), TYPE_TAG_FRAME_SIZE);
    sprite->tMonPosition = position;
    sprite->tBattlerId = battler;
    sprite->tVerticalPosition = y;
    sprite->tHorizontalPosition = x;
}

static bool32 ShouldSkipSecondType(enum Type types[], u32 typeNum)
{
    if (!typeNum)
        return FALSE;

    if (types[0] != types[1])
        return FALSE;

    return TRUE;
}

// The center of a tag that goes on where the oblique edge of the box ends. The
// upper one begins on the outline over the page, the lower one eleven rows
// down, five pixels to the left: a pixel every two rows, as the box.
void GetTypeTagRest(enum HealthboxKind kind, u32 typeNum, s32 *x, s32 *y)
{
    const struct HealthboxLayout *layout = &gHealthboxLayouts[kind];
    s32 boxLeft = layout->x - HEALTHBOX_SPRITE_WIDTH / 2;
    s32 boxTop = layout->y - layout->tiles / 2;

    *x = boxLeft + layout->edge + HEALTHBOX_OUTLINE + 1 - TYPE_TAG_FIRST + 32 / 2 - typeNum * (TYPE_TAG_ROWS / 2);
    *y = boxTop + HEALTHBOX_PAGE_TOP - 1 + 16 / 2 + typeNum * TYPE_TAG_ROWS;
}

static void SpriteCB_TypeIcon(struct Sprite *sprite)
{
    u32 position = sprite->tMonPosition;
    enum BattlerId battlerId = sprite->tBattlerId;

    if (sprite->tHideIconTimer == NUM_FRAMES_HIDE_TYPE_ICON)
    {
        DestroyTypeIcon(sprite);
        return;
    }

    if (ShouldHideTypeIcon(battlerId))
    {
        sprite->x -= TYPE_TAG_SLIDE / NUM_FRAMES_HIDE_TYPE_ICON;
        ++sprite->tHideIconTimer;
        return;
    }

    // tHideIconTimer is the frame counter of the retract animation, so it has
    // to start over every time the icon is visible again. Upstream only ever
    // increments it: any frame on which gBattlerControllerFuncs briefly holds
    // something outside sShowTypesControllerFuncs is banked, and after ten such
    // frames - spread over as long as it takes - the icon drifts back into the
    // healthbox and destroys itself in the middle of move selection. Resetting
    // it makes the retract need ten consecutive frames, which is what the
    // animation was written for; the slide below then pulls the icon back to
    // its resting x on its own.
    sprite->tHideIconTimer = 0;

    sprite->x = min(sprite->x + TYPE_TAG_SLIDE / NUM_FRAMES_HIDE_TYPE_ICON, sprite->tHorizontalPosition);
    sprite->y = GetTypeIconBounceMovement(sprite->tVerticalPosition,position);
}

static void DestroyTypeIcon(struct Sprite* sprite)
{
    DestroySprite(sprite);
    for (u32 i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse && gSprites[i].template == &sSpriteTemplate_TypeTag)
            return;
    FreeSpritePaletteByTag(TYPE_ICON_TAG);
}

static void (*const sShowTypesControllerFuncs[])(enum BattlerId battler) =
{
    PlayerHandleChooseMove,
    HandleChooseMoveAfterDma3,
    HandleInputChooseTarget,
    HandleInputShowTargets,
    HandleInputShowEntireFieldTargets,
    HandleMoveSwitching,
    HandleInputChooseMove,
};


static bool32 ShouldHideTypeIcon(enum BattlerId battlerId)
{
    u32 funcIndex;

    for (funcIndex = 0; funcIndex < ARRAY_COUNT(sShowTypesControllerFuncs); funcIndex++)
        if (gBattlerControllerFuncs[battlerId] == sShowTypesControllerFuncs[funcIndex])
            return FALSE;

    return TRUE;
}

static s32 GetTypeIconBounceMovement(s32 originalY, u32 position)
{
    struct Sprite *healthbox = &gSprites[gHealthboxSpriteIds[GetBattlerAtPosition(position)]];
    return originalY + healthbox->y2;
}
