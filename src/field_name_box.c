#include "global.h"
#include "main.h"
#include "menu.h"
#include "bg.h"
#include "window.h"
#include "text.h"
#include "string_util.h"
#include "international_string_util.h"
#include "script_menu.h"
#include "field_message_box.h"
#include "graphics.h"
#include "script.h"
#include "field_name_box.h"
#include "event_data.h"
#include "match_call.h"
#include "malloc.h"
#include "constants/speaker_names.h"
#include "event_object_movement.h"
#include "constants/event_objects.h"
#include "data.h"
#include "battle_message.h"
#include "data/speaker_names.h"
#include "data/speaker_roles.h"
#include "palette.h"
#include "ui_kit.h"
#include "text_window.h"
#include "ui_theme.h"
#include "option_menu.h"
#include "constants/rgb.h"
#include "data/speaker_plate_colors.h"

static EWRAM_INIT u8 sNameboxWindowId = WINDOW_NONE;
EWRAM_DATA const u8 *gSpeakerName = NULL;
// Hasep (speaker-names): who is talking for the rest of the running script.
// gSpeakerName dies with the box (DestroyNamebox, i.e. every closemessage), so
// a conversation that closes the box between two lines would lose its name;
// this one lasts until the next script starts or the current one ends.
static EWRAM_DATA const u8 *sScriptSpeaker = NULL;
// Set by speakeroff for system lines inside a conversation ("obtained the
// item", "registered in the POKeGEAR"): no box until speakeron.
static EWRAM_DATA bool8 sScriptSpeakerOff = FALSE;
// The running script began by talking to an object, or is a Trainer's sight
// approach: only then do a Trainer's battle commands name the conversation.
// A cutscene battle (the rival) leaves it alone, since someone else may speak
// after it.
static EWRAM_DATA bool8 sScriptTalksToObject = FALSE;

static const u32 sNameBoxDefaultGfx[] = INCGFX_U32("graphics/text_window/name_box.png", ".4bpp");
static const u32 sNameBoxSlantGfx[] = INCBIN_U32("graphics/text_window/hns/name_box_22.4bpp");

// Hasep (#213): the plate's own colors on the message box palette. The name
// used to be printed with entries 1 and 2, the dialogue's text background and
// glyph: the dark UI swaps those two, so the name came out near-black with a
// white shadow. Its glyph now sits on entry 10 (no field drawing on that
// palette uses it: message_box.4bpp, name_box.4bpp and the field text only
// use 1-9 and 11-15), its shadow on 13 (the plate's own dark border), and its
// body stays on 15 (used by no other dialogue graphic), which a trainer class
// may tint without touching the dialogue's text.
#define PLATE_GLYPH_INDEX   10
#define PLATE_BORDER_INDEX  13
#define PLATE_BODY_INDEX    15

static EWRAM_DATA u16 sPlateBodyColor = 0;
static EWRAM_DATA u16 sPlateGlyphColor = 0;

// FRAME TYPE 22: the plate stands on the box from the left edge of the screen,
// a row higher than the others, and its oblique end takes two columns.
static bool32 IsPlateSlanted(void)
{
    return IsSlantFrame() || IsMatchCallTaskActive(); // a call always has the slanted box
}

static void DestroyNameboxFrame(void);
static void WindowFunc_DrawNamebox(u32, u32, u32, u32, u32, u32, u32);
static void WindowFunc_ClearNamebox(u8, u8, u8, u8, u8, u8);

// Relative luminance (WCAG 2.x) of each 5-bit channel value, x10000:
// round(10000 * ((v / 31) linearized with the sRGB curve)).
static const u16 sChannelLinear[32] =
{
       0,   25,   54,   95,  151,  223,  311,  417,  542,  685,  849, 1034,
    1240, 1468, 1720, 1994, 2293, 2616, 2964, 3338, 3738, 4165, 4619, 5100,
    5610, 6148, 6715, 7312, 7938, 8595, 9282, 10000,
};

static u32 GetPlateLuminance(u16 color)
{
    u32 r = sChannelLinear[color & 31];
    u32 g = sChannelLinear[(color >> 5) & 31];
    u32 b = sChannelLinear[(color >> 10) & 31];

    return (2126 * r + 7152 * g + 722 * b) / 10000;
}

// Contrast ratio x100, (lighter + 0.05) / (darker + 0.05).
static u32 GetPlateContrast(u16 a, u16 b)
{
    u32 la = GetPlateLuminance(a) + 500;
    u32 lb = GetPlateLuminance(b) + 500;

    return la > lb ? la * 100 / lb : lb * 100 / la;
}

// The trainer whose name the speaker string is, if it is one: trainer names
// are arrays inside struct Trainer, so the color follows the very string on
// the plate, whoever set it (intro, after-battle lines, setspeakertrainer).
static const struct Trainer *GetSpeakerTrainer(const u8 *speaker)
{
    const struct Trainer *tables[] = {&gTrainers[0][0], &gBattlePartners[0][0]};
    const u32 counts[] = {DIFFICULTY_COUNT * TRAINERS_COUNT, DIFFICULTY_COUNT * PARTNER_COUNT};

    for (u32 i = 0; i < ARRAY_COUNT(tables); i++)
    {
        uintptr_t start = (uintptr_t)tables[i];
        uintptr_t addr = (uintptr_t)speaker;

        if (addr >= start && addr < start + counts[i] * sizeof(struct Trainer))
        {
            const struct Trainer *trainer = &tables[i][(addr - start) / sizeof(struct Trainer)];

            if (speaker == trainer->trainerName)
                return trainer;
        }
    }
    return NULL;
}

// Body: the trainer class's color (sPlateClassColors), else the theme's
// accent, else the file's blue. Glyph: whichever of the theme's light text
// and the plate's dark border reads better on that body; with the dark one
// there is no shadow (the shadow would be the glyph's own color).
static bool32 SetPlateColors(const u8 *speaker)
{
    const u16 *theme = GetUiThemeColors();
    const struct Trainer *trainer = GetSpeakerTrainer(speaker);
    u16 body, light, dark;

    if (IsPlateSlanted())
    {
        u16 kit[UI_KIT_COLOR_COUNT];

        UiKit_GetPalette(kit);
        body = kit[UI_KIT_TAB];
        light = kit[UI_KIT_WHITE];
        dark = kit[UI_KIT_BASE];
    }
    else if (theme != NULL)
    {
        body = theme[UI_COLOR_ACCENT];
        light = IsDarkUiEnabled() ? theme[UI_COLOR_TEXT] : theme[UI_COLOR_BG];
        dark = theme[UI_COLOR_FRAME_DARK];
    }
    else
    {
        body = GetOverworldTextboxPalettePtr()[PLATE_BODY_INDEX];
        light = RGB_WHITE;
        dark = GetOverworldTextboxPalettePtr()[PLATE_BORDER_INDEX];
    }
    if (trainer != NULL && trainer->trainerClass < ARRAY_COUNT(sPlateClassColors)
     && sPlateClassColors[trainer->trainerClass] & PLATE_COLOR_SET)
        body = sPlateClassColors[trainer->trainerClass] & ~PLATE_COLOR_SET;

    sPlateBodyColor = body;
    sPlateGlyphColor = light;
    return GetPlateContrast(light, body) >= GetPlateContrast(dark, body);
}

void PrepareNamebox(u32 tileNum)
{
    u8 *strbuf = AllocZeroed(32 * sizeof(u8));
    if (FlagGet(OW_FLAG_SUPPRESS_NAME_BOX) || !gSpeakerName || !strbuf)
    {
        // Re-check again in case anything but !strbuf is TRUE.
        if (strbuf)
            Free(strbuf);

        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }

    StringExpandPlaceholders(strbuf, gSpeakerName);

    u32 fontId = FONT_SMALL;
    u32 winWidth = OW_NAME_BOX_DEFAULT_WIDTH;

    if (OW_NAME_BOX_USE_DYNAMIC_WIDTH)
    {
        winWidth = ConvertPixelWidthToTileWidth(GetStringWidth(fontId, strbuf, -1));
        if (winWidth > OW_NAME_BOX_DEFAULT_WIDTH)
            winWidth = OW_NAME_BOX_DEFAULT_WIDTH;
    }

    if (sNameboxWindowId != WINDOW_NONE)
    {
        DestroyNameboxFrame();
        RedrawDialogueFrame();
    }

    struct WindowTemplate template =
    {
        .bg = 0,
        .tilemapLeft = IsPlateSlanted() ? 1 : 2,
        .tilemapTop = IsPlateSlanted() ? 12 : 13,
        .width = winWidth,
        .height = OW_NAME_BOX_DEFAULT_HEIGHT,
        .paletteNum = DLG_WINDOW_PALETTE_NUM,
        .baseBlock = tileNum,
    };

    sNameboxWindowId = AddWindow(&template);
    FillNamebox();

    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, OW_NAME_BOX_FOREGROUND_COLOR, OW_NAME_BOX_SHADOW_COLOR};
    int strX = GetStringCenterAlignXOffset(fontId, strbuf, (winWidth * 8));
    // A signpost loads its own palette on pal 15 (entry 15 is its outline):
    // there the plate keeps its old colors and writes no entry (review of #233).
    // TYPE 22 has the same entries on its signs.
    if (!gMsgIsSignPost || IsPlateSlanted())
    {
        if (SetPlateColors(gSpeakerName))
        {
            colors[1] = PLATE_GLYPH_INDEX;
            colors[2] = PLATE_BORDER_INDEX;
        }
        else
        {
            colors[1] = PLATE_BORDER_INDEX;
            colors[2] = PLATE_BODY_INDEX;
        }
    }

    union TextColor savedTextColors = SaveTextColors();
    AddTextPrinterParameterized3(sNameboxWindowId, fontId, strX, IsPlateSlanted() ? 1 : 0, colors, TEXT_SKIP_DRAW, strbuf);
    RestoreTextColors(savedTextColors);
    Free(strbuf);
}

u32 GetNameboxWindowId(void)
{
    return sNameboxWindowId;
}

void ResetNameboxData(void)
{
    sNameboxWindowId = WINDOW_NONE;
    gSpeakerName = NULL;
}

static void DestroyNameboxFrame(void)
{
    ClearNamebox(sNameboxWindowId, FALSE);
    ClearWindowTilemap(sNameboxWindowId);
    RemoveWindow(sNameboxWindowId);
}

void DestroyNamebox(void)
{
    if (sNameboxWindowId == WINDOW_NONE)
        return;

    DestroyNameboxFrame();
    ResetNameboxData();
}

u32 GetNameboxWidth(void)
{
    return gWindows[sNameboxWindowId].window.width;
}

static const u32 *GetNameboxGraphics(void)
{
    if (IsPlateSlanted())
        return sNameBoxSlantGfx;
    else
        return sNameBoxDefaultGfx;
}

void FillNamebox(void)
{
    u32 winSize = GetNameboxWidth();
    const u32 *gfx = GetNameboxGraphics();

    for (u32 i = 0; i < winSize; i++)
    {
        #define TILE(x) (8 * x)
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(1)], TILE_SIZE_4BPP, i);
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(4)], TILE_SIZE_4BPP, i + winSize);
        #undef TILE
    }
}

void DrawNamebox(u32 windowId, u32 tileNum, bool32 copyToVram)
{
    // manual instead of using CallWindowFunction for extra tileNum param
    struct WindowTemplate *w = &gWindows[windowId].window;
    u32 size = TILE_OFFSET_4BPP(NAME_BOX_BASE_TILES_TOTAL);

    LoadBgTiles(GetWindowAttribute(sNameboxWindowId, WINDOW_BG), GetNameboxGraphics(), size, tileNum);
    // After the message box palette, which Task_DrawFieldMessage loads once
    // the plate has been printed (TrySpawnNamebox picked these two colors).
    if (w->paletteNum == DLG_WINDOW_PALETTE_NUM && (!gMsgIsSignPost || IsPlateSlanted()))
    {
        LoadPalette(&sPlateGlyphColor, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM) + PLATE_GLYPH_INDEX, PLTT_SIZEOF(1));
        LoadPalette(&sPlateBodyColor, BG_PLTT_ID(DLG_WINDOW_PALETTE_NUM) + PLATE_BODY_INDEX, PLTT_SIZEOF(1));
    }
    WindowFunc_DrawNamebox(w->bg, w->tilemapLeft, w->tilemapTop, w->width, w->height, w->paletteNum, tileNum);
    PutWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

void ClearNamebox(u32 windowId, bool32 copyToVram)
{
    CallWindowFunction(windowId, WindowFunc_ClearNamebox);
    ClearWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void WindowFunc_DrawNamebox(u32 bg, u32 L, u32 T, u32 w, u32 h, u32 p, u32 tileNum)
{
    if (IsPlateSlanted())
    {
        FillBgTilemapBufferRect(bg, tileNum + 1, L - 1, T,         1, 1, p);
        FillBgTilemapBufferRect(bg, tileNum + 4, L - 1, T + 1,     1, 1, p);
        FillBgTilemapBufferRect(bg, tileNum + 0, L + w, T,         1, 1, p);
        FillBgTilemapBufferRect(bg, tileNum + 2, L + w + 1, T,     1, 1, p);
        FillBgTilemapBufferRect(bg, tileNum + 3, L + w, T + 1,     1, 1, p);
        FillBgTilemapBufferRect(bg, tileNum + 5, L + w + 1, T + 1, 1, 1, p);
        return;
    }

    // left-most
    FillBgTilemapBufferRect(bg, tileNum,     L - 1, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 3, L - 1, T + 1, 1, 1, p);

    // right-most
    FillBgTilemapBufferRect(bg, tileNum + 2, L + w, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 5, L + w, T + 1, 1, 1, p);
}

static void WindowFunc_ClearNamebox(u8 bg, u8 L, u8 T, u8 w, u8 h, u8 p)
{
    FillBgTilemapBufferRect(bg, 0, L - 1, T, w + (IsPlateSlanted() ? 3 : 2), h, 0); // palette doesn't matter
}

void SetSpeaker(struct ScriptContext *ctx)
{
    u32 arg = ScriptReadWord(ctx);
    const u8 *speaker = NULL;

    if (arg < SP_NAME_COUNT)
        speaker = gSpeakerNamesTable[arg];
    else if (arg >= ROM_START && arg < ROM_END)
        speaker = (const u8 *)arg;

    gSpeakerName = speaker;
    // Hasep: the name also holds for the lines after a closemessage, and wins
    // over the role of the object's look (SP_NAME_NONE: no box from here on).
    sScriptSpeaker = speaker;
}

// Hasep (speaker-names). Every script starts with no speaker: only talking to
// an object (SpeakerName_SetFromObjectEvent) or a trainer gives one.
void SpeakerName_ResetForScript(void)
{
    sScriptSpeaker = NULL;
    sScriptSpeakerOff = FALSE;
    sScriptTalksToObject = FALSE;
}

bool32 SpeakerName_ScriptTalksToObject(void)
{
    return sScriptTalksToObject;
}

// EventScript_StartTrainerApproach: the Trainer who saw the player talks.
void ScriptSpeakerTrainerApproach(struct ScriptContext *ctx)
{
    sScriptTalksToObject = TRUE;
}

// setspeakertrainer TRAINER_X: the script of an NPC with a passer-by look who
// is a Trainer (no sight, battle started from the script) speaks under the
// Trainer's name from the first line, as after the battle (D3), not under
// the role of the look.
// Hasep (speaker-names): a Trainer's name as a plate. The rival's Trainers
// are named "{B_RIVAL_NAME}", a battle-only placeholder that expands to an
// empty string in the field (review of #209): use the rival's plate instead.
// Any other placeholder name gives no plate (NULL).
const u8 *SpeakerName_FromTrainer(u16 trainerId)
{
    const u8 *name = GetTrainerNameFromId(trainerId);

    if (name[0] != PLACEHOLDER_BEGIN)
        return name;
    if (name[1] == B_TXT_RIVAL_NAME)
        return gSpeakerNamesTable[SP_NAME_RIVAL];
    return NULL;
}

void SetSpeakerTrainer(struct ScriptContext *ctx)
{
    const u8 *speaker = SpeakerName_FromTrainer(ScriptReadHalfword(ctx));

    gSpeakerName = speaker;
    sScriptSpeaker = speaker;
}

void SpeakerName_SetScriptSpeaker(const u8 *speaker)
{
    sScriptSpeaker = speaker;
}

// A named character comes from its look (sSpeakerNamedLooks), a passer-by's role
// from its look too (sSpeakerRoles): a look with neither (Poke Ball, sign, tree,
// Pokemon) gets no box.
void SpeakerName_SetFromObjectEvent(u32 objectEventId)
{
    u32 graphicsId = gObjectEvents[objectEventId].graphicsId;

    sScriptTalksToObject = TRUE;
    sScriptSpeaker = NULL;
    for (u32 i = 0; i < ARRAY_COUNT(sSpeakerNamedLooks); i++)
    {
        if (sSpeakerNamedLooks[i].graphicsId == graphicsId)
        {
            sScriptSpeaker = gSpeakerNamesTable[sSpeakerNamedLooks[i].name];
            return;
        }
    }
    for (u32 i = 0; i < ARRAY_COUNT(sSpeakerRoles); i++)
    {
        if (sSpeakerRoles[i].graphicsId == graphicsId)
        {
            sScriptSpeaker = sSpeakerRoles[i].role;
            break;
        }
    }
}

// The name for the field message about to be drawn: a name set for this box
// (setspeaker, a trainer's intro) first, then the conversation's.
void SpeakerName_ResolveForMessage(void)
{
    if (sScriptSpeakerOff)
        gSpeakerName = NULL;
    else if (gSpeakerName == NULL)
        gSpeakerName = sScriptSpeaker;
}

void ScriptSpeakerOff(struct ScriptContext *ctx)
{
    sScriptSpeakerOff = TRUE;
}

void ScriptSpeakerOn(struct ScriptContext *ctx)
{
    sScriptSpeakerOff = FALSE;
}

// useful for other context e.g. match call
void TrySpawnAndShowNamebox(const u8 *speaker, u32 tileNum)
{
    gSpeakerName = speaker;
    if (sNameboxWindowId != WINDOW_NONE && gSpeakerName == NULL)
    {
        ClearNamebox(sNameboxWindowId, TRUE);
        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }

    PrepareNamebox(tileNum);
    DrawNamebox(sNameboxWindowId, tileNum - NAME_BOX_BASE_TILES_TOTAL, TRUE);
}

bool32 IsSpeakerBuffered(const u8 *str)
{
    if (str[0] == EXT_CTRL_CODE_BEGIN
     && str[1] == EXT_CTRL_CODE_SPEAKER
     && str[2] >= SP_NAME_NONE)
    {
        gSpeakerName = gSpeakerNamesTable[str[2]];
    }

    u32 res = FALSE;
    if (gSpeakerName)
        res = TRUE;

    return res;
}
