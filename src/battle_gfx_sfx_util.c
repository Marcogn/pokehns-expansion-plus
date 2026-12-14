#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_ai_main.h"
#include "battle_anim.h"
#include "constants/battle_anim.h"
#include "battle_interface.h"
#include "main.h"
#include "menu.h"
#include "dma3.h"
#include "malloc.h"
#include "graphics.h"
#include "random.h"
#include "util.h"
#include "pokemon.h"
#include "constants/moves.h"
#include "task.h"
#include "sprite.h"
#include "sound.h"
#include "party_menu.h"
#include "m4a.h"
#include "event_data.h"
#include "decompress.h"
#include "data.h"
#include "load_save.h"
#include "palette.h"
#include "contest.h"
#include "trainer_pokemon_sprites.h"
#include "constants/songs.h"
#include "option_menu.h"
#include "ui_theme.h"
#include "constants/rgb.h"
#include "constants/battle_palace.h"
#include "constants/battle_move_effects.h"
#include "constants/event_objects.h" // only for SHADOW_SIZE constants

bool8 UseGen4BattleUI(void)
{
    return gSaveblock3.challengeSettings.newBattleUI;
}

// this file's functions
static u8 GetBattlePalaceMoveGroup(enum BattlerId battler, enum Move move);
static u16 GetBattlePalaceTarget(enum BattlerId battler);
static void SpriteCB_TrainerSlideVertical(struct Sprite *sprite);
static bool8 ShouldAnimBeDoneRegardlessOfSubstitute(u8 animId);
static void Task_ClearBitWhenBattleTableAnimDone(u8 taskId);
static void Task_ClearBitWhenSpecialAnimDone(u8 taskId);
static void ClearSpritesBattlerHealthboxAnimData(void);

// Getter functions for battle UI style switching
static struct CompressedSpriteSheet GetSinglesPlayerHealthbox(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ gHealthboxSinglesPlayerGfxGen4, 0x1000, TAG_HEALTHBOX_PLAYER1_TILE };
    else
        return (struct CompressedSpriteSheet){ gHealthboxSinglesPlayerGfxGen3, 0x1000, TAG_HEALTHBOX_PLAYER1_TILE };
}

static struct CompressedSpriteSheet GetSinglesOpponentHealthbox(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ gHealthboxSinglesOpponentGfxGen4, 0x1000, TAG_HEALTHBOX_OPPONENT1_TILE };
    else
        return (struct CompressedSpriteSheet){ gHealthboxSinglesOpponentGfxGen3, 0x1000, TAG_HEALTHBOX_OPPONENT1_TILE };
}

static struct CompressedSpriteSheet GetSinglesPlayerHealthboxFrontier(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ gHealthboxSinglesPlayerGfx_FrontierGen4, 0x1000, TAG_HEALTHBOX_PLAYER1_TILE };
    else
        return (struct CompressedSpriteSheet){ gHealthboxSinglesPlayerGfx_FrontierGen3, 0x1000, TAG_HEALTHBOX_PLAYER1_TILE };
}

static void GetDoublesPlayerHealthbox(struct CompressedSpriteSheet out[2])
{
    if (UseGen4BattleUI())
    {
        out[0] = (struct CompressedSpriteSheet){ gHealthboxDoublesPlayerGfxGen4, 0x800, TAG_HEALTHBOX_PLAYER1_TILE };
        out[1] = (struct CompressedSpriteSheet){ gHealthboxDoublesPlayerGfxGen4, 0x800, TAG_HEALTHBOX_PLAYER2_TILE };
    }
    else
    {
        out[0] = (struct CompressedSpriteSheet){ gHealthboxDoublesPlayerGfxGen3, 0x800, TAG_HEALTHBOX_PLAYER1_TILE };
        out[1] = (struct CompressedSpriteSheet){ gHealthboxDoublesPlayerGfxGen3, 0x800, TAG_HEALTHBOX_PLAYER2_TILE };
    }
}

static void GetDoublesOpponentHealthbox(struct CompressedSpriteSheet out[2])
{
    if (UseGen4BattleUI())
    {
        out[0] = (struct CompressedSpriteSheet){ gHealthboxDoublesOpponentGfxGen4, 0x800, TAG_HEALTHBOX_OPPONENT1_TILE };
        out[1] = (struct CompressedSpriteSheet){ gHealthboxDoublesOpponentGfxGen4, 0x800, TAG_HEALTHBOX_OPPONENT2_TILE };
    }
    else
    {
        out[0] = (struct CompressedSpriteSheet){ gHealthboxDoublesOpponentGfxGen3, 0x800, TAG_HEALTHBOX_OPPONENT1_TILE };
        out[1] = (struct CompressedSpriteSheet){ gHealthboxDoublesOpponentGfxGen3, 0x800, TAG_HEALTHBOX_OPPONENT2_TILE };
    }
}

static struct CompressedSpriteSheet GetSafariHealthbox(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ gHealthboxSafariGfxGen4, 0x1000, TAG_HEALTHBOX_SAFARI_TILE };
    else
        return (struct CompressedSpriteSheet){ gHealthboxSafariGfxGen3, 0x1000, TAG_HEALTHBOX_SAFARI_TILE };
}

static const struct CompressedSpriteSheet sSpriteSheets_HealthBar[MAX_BATTLERS_COUNT] =
{
    {gBlankGfxCompressed, 0x0100, TAG_HEALTHBAR_PLAYER1_TILE},
    {gBlankGfxCompressed, 0x0120, TAG_HEALTHBAR_OPPONENT1_TILE},
    {gBlankGfxCompressed, 0x0100, TAG_HEALTHBAR_PLAYER2_TILE},
    {gBlankGfxCompressed, 0x0120, TAG_HEALTHBAR_OPPONENT2_TILE}
};

// ---------------------------------------------------------------------------
// Healthbox palettes
//
// Each battle UI skin gets four: the normal box, the gold box a shiny Pokemon
// gets, and a dimmed version of each for the DARK UI option. The health bar is
// a separate sprite with its own palette, so it gets a dark variant too.
//
// Every entry below was read out of the skin's own ball_status_bar.gbapal and
// ball_display.gbapal; only the entries the artwork actually uses for the box
// body, its outline and the bar track are changed, and the original value of
// each of those is kept in a comment. The HP colours and the exp bar are left
// alone in all four.
//
// Unlike Soulgold, which keeps a shiny box light even in dark mode and then has
// to rewrite the health bar's pixels per sprite to match, every box here goes
// dark together, so the bar palette can simply be swapped and no sprite needs
// its VRAM patched.
// ---------------------------------------------------------------------------

// Shiny healthbox: the box body turns gold, everything else is the normal palette.
static const u16 sShinyHealthboxPalGen3[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB( 8,  8,  8),
    [ 2] = RGB(29, 25,  2),  // was RGB(31, 31, 31)
    [ 3] = RGB(27, 22,  0),  // was RGB(27, 26, 27)
    [ 4] = RGB(24, 19,  0),  // was RGB(23, 23, 23)
    [ 5] = RGB(15, 18, 16),
    [ 6] = RGB(10, 13, 12),
    [ 7] = RGB( 4,  7,  0),
    [ 8] = RGB( 7, 10,  8),
    [ 9] = RGB(31, 28,  0),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Gen 3 skin. Entries 2..4 are the box body; 5..8 are its green border and stay
// as they are. The box art never uses entry 1, only sHealthBoxTextColor does, so
// entry 1 becomes the white text foreground and entry 3 (body + text shadow) goes
// dark: the text colour spec needs no dark variant on this skin.
static const u16 sDarkHealthboxPalGen3[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB(31, 31, 31),  // was RGB(8, 8, 8)
    [ 2] = RGB( 5,  5,  5),  // was RGB(31, 31, 31)
    [ 3] = RGB( 2,  2,  2),  // was RGB(27, 26, 27)
    [ 4] = RGB( 3,  3,  3),  // was RGB(23, 23, 23)
    [ 5] = RGB(15, 18, 16),
    [ 6] = RGB(10, 13, 12),
    [ 7] = RGB( 4,  7,  0),
    [ 8] = RGB( 7, 10,  8),
    [ 9] = RGB(31, 28,  0),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Shiny healthbox under the dark theme: a dark bronze body (a bright gold one
// under white text read as a light box, contrast 2.2:1; a near-black one, issue
// #146, could not be told from a normal box) with the gold on the border. White
// text on the bronze body measures 9.1:1 (entry 2) and 11.7:1 (entry 4). Entry 7
// is the outer ring and 5/8 its corners; 7 also draws part of the exp bar frame
// and 8 the outline of the shiny star, which go gold with it; 6 is the diagonal
// tail. Entry 3 stays dark: it is the text shadow as well as the inner ring.
static const u16 sDarkShinyHealthboxPalGen3[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB(31, 31, 31),  // was RGB(8, 8, 8)
    [ 2] = RGB(12,  8,  2),  // was RGB(31, 31, 31)
    [ 3] = RGB( 2,  2,  2),  // was RGB(27, 26, 27) - stays dark, it is the text shadow
    [ 4] = RGB(10,  6,  1),  // was RGB(23, 23, 23)
    [ 5] = RGB(31, 27,  8),  // was RGB(15, 18, 16)
    [ 6] = RGB(20, 15,  0),  // was RGB(10, 13, 12), the diagonal tail
    [ 7] = RGB(27, 21,  2),  // was RGB(4, 7, 0)
    [ 8] = RGB(20, 15,  0),  // was RGB(7, 10, 8)
    [ 9] = RGB(31, 28,  0),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Health bar under the dark theme. Only the bar track and its frame are darkened;
// entries 8..15 are the HP colours and the damage flash and must not move.
static const u16 sDarkHealthbarPalGen3[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB(31, 31, 31),  // white for the caught-Pokemon indicator, see GetBallCaughtWhiteIndex
    [ 2] = RGB( 5,  5,  5),  // was RGB(31, 31, 31)
    [ 3] = RGB( 4,  4,  4),  // was RGB(26, 25, 23)
    [ 4] = RGB( 3,  3,  3),  // was RGB(16, 16, 17)
    [ 5] = RGB( 9,  8, 11),
    [ 6] = RGB(10, 13, 11),
    [ 7] = RGB(31, 22, 15),
    [ 8] = RGB(30, 18, 14),
    [ 9] = RGB(27, 13, 11),
    [10] = RGB(14, 31, 21),
    [11] = RGB(11, 26, 16),
    [12] = RGB(31, 28,  7),
    [13] = RGB(25, 21,  1),
    [14] = RGB(31, 11,  7),
    [15] = RGB(21,  8,  9),
};

// Shiny healthbox: the box body turns gold, everything else is the normal palette.
static const u16 sShinyHealthboxPalGen4[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB( 8,  8,  8),
    [ 2] = RGB(29, 25,  2),  // was RGB(28, 28, 28)
    [ 3] = RGB(27, 22,  0),  // was RGB(23, 23, 23)
    [ 4] = RGB(24, 19,  0),  // was RGB(19, 19, 19)
    [ 5] = RGB(15, 18, 16),
    [ 6] = RGB(31, 31, 31),
    [ 7] = RGB(14, 14, 14),
    [ 8] = RGB( 6, 12, 27),
    [ 9] = RGB( 9, 18, 31),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Gen 4 skin. Entry 1 is the box outline and entries 2..4 its body; entry 6 is the
// white the outline highlight and the dark text are drawn from.
static const u16 sDarkHealthboxPalGen4[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB( 2,  2,  2),  // was RGB(8, 8, 8)
    [ 2] = RGB( 5,  5,  5),  // was RGB(28, 28, 28)
    [ 3] = RGB( 4,  4,  4),  // was RGB(23, 23, 23)
    [ 4] = RGB( 3,  3,  3),  // was RGB(19, 19, 19)
    [ 5] = RGB(15, 18, 16),
    [ 6] = RGB(31, 31, 31),
    [ 7] = RGB(14, 14, 14),
    [ 8] = RGB( 6, 12, 27),
    [ 9] = RGB( 9, 18, 31),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Shiny healthbox under the dark theme, Gen 4 skin: dark bronze body (issue
// #146; white text on it measures 9.1:1 on entry 2, 11.7:1 on entry 3), gold lines.
// Entry 1 cannot carry the gold here: it is the outline and also the shadow of
// the dark theme's text (sDarkHealthBoxTextColorGen4). Entry 4 is the thin line
// under the top edge and along the bottom, so that is where the gold goes;
// 2 and 3 are the upper and lower body.
static const u16 sDarkShinyHealthboxPalGen4[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB( 2,  2,  2),  // was RGB(8, 8, 8)
    [ 2] = RGB(12,  8,  2),  // was RGB(28, 28, 28)
    [ 3] = RGB(10,  6,  1),  // was RGB(23, 23, 23)
    [ 4] = RGB(27, 21,  2),  // was RGB(19, 19, 19)
    [ 5] = RGB(15, 18, 16),
    [ 6] = RGB(31, 31, 31),
    [ 7] = RGB(14, 14, 14),
    [ 8] = RGB( 6, 12, 27),
    [ 9] = RGB( 9, 18, 31),
    [10] = RGB(31, 19, 18),
    [11] = RGB( 8, 25, 31),
    [12] = RGB( 0,  0, 31),
    [13] = RGB( 0, 31,  0),
    [14] = RGB(31,  0,  0),
    [15] = RGB(13, 18, 31),
};

// Health bar under the dark theme. Only the bar track and its frame are darkened;
// entries 8..15 are the HP colours and the damage flash and must not move.
static const u16 sDarkHealthbarPalGen4[16] =
{
    [ 0] = RGB( 0,  0,  0),
    [ 1] = RGB( 2,  2,  2),  // was RGB(8, 8, 8)
    [ 2] = RGB( 6,  6,  6),  // was RGB(31, 31, 31)
    [ 3] = RGB( 5,  5,  5),  // was RGB(19, 19, 19)
    [ 4] = RGB( 4,  4,  4),  // was RGB(16, 16, 17)
    [ 5] = RGB( 9,  8, 11),
    [ 6] = RGB(10, 13, 11),
    [ 7] = RGB( 5,  5,  5),  // was RGB(19, 19, 19)
    [ 8] = RGB(31, 22,  0),
    [ 9] = RGB(31, 31, 31),  // white for the caught-Pokemon indicator, see GetBallCaughtWhiteIndex
    [10] = RGB( 0, 18,  0),
    [11] = RGB( 3, 24,  4),
    [12] = RGB(31, 22,  0),
    [13] = RGB(22, 13,  1),
    [14] = RGB(31, 11,  5),
    [15] = RGB(21,  6,  7),
};

// ---------------------------------------------------------------------------
// COLOR option (docs/plans/ui-theme.md, phase 4). The theme repaints the box on
// top of the palette of the current mode (light or dark above), on the entries
// counted on the .4bpp files of each skin (singles, doubles and safari share
// them); the HP and exp colors, the shiny star and the bar sprite stay.
//
// Gen 3 (hns/): 2 body, 3 inner ring and text shadow, 4 the dotted exp track
// and small details, 6 the thick edge and the tail, 7 the outline, 5 and 8 its
// corners; the text is 1 (no artwork uses it). Entry 6 is also the whole of
// enemy_mon_shadow.4bpp, the shadow under the opponent: it stays a dark shade
// (today a dark green-gray, the box's own hue), never the bright FRAME. Gen 4: 1 outline, and the text
// in light mode; 2 upper and 3 lower body (3 is also the light text shadow),
// 4 the thin line under the top edge, 6 the highlight along the outline and
// the dark text. Light bodies are a tint between BG and SELECT, as in the
// mockup; dark ones are BG.
// ---------------------------------------------------------------------------

static const struct UiThemeEntry sThemeHealthboxEntriesGen3[2][8] =
{
    [FALSE] = {
        UI_THEME_ENTRY(1, TEXT),                  // was RGB(8, 8, 8)
        UI_THEME_MIX(  2, BG, SELECT, 4),         // was RGB(31, 31, 31)
        UI_THEME_ENTRY(3, SHADOW),                // was RGB(27, 26, 27)
        UI_THEME_MIX(  4, SHADOW, FRAME, 4),      // was RGB(23, 23, 23)
        UI_THEME_MIX(  5, FRAME_DARK, FRAME, 6),  // was RGB(15, 18, 16)
        UI_THEME_MIX(  6, FRAME_DARK, FRAME, 3),  // was RGB(10, 13, 12)
        UI_THEME_ENTRY(7, FRAME_DARK),            // was RGB(4, 7, 0)
        UI_THEME_MIX(  8, FRAME_DARK, FRAME, 3),  // was RGB(7, 10, 8)
    },
    [TRUE] = {
        UI_THEME_ENTRY(1, TEXT),                  // was RGB(31, 31, 31)
        UI_THEME_ENTRY(2, BG),                    // was RGB(5, 5, 5)
        UI_THEME_ENTRY(3, FRAME_DARK),            // was RGB(2, 2, 2)
        UI_THEME_MIX(  4, BG, FRAME_DARK, 4),     // was RGB(3, 3, 3)
        UI_THEME_ENTRY(5, FRAME_LIGHT),           // was RGB(15, 18, 16)
        UI_THEME_MIX(  6, FRAME_DARK, FRAME, 3),  // was RGB(10, 13, 12)
        UI_THEME_ENTRY(7, FRAME),                 // was RGB(4, 7, 0)
        UI_THEME_MIX(  8, FRAME, FRAME_DARK, 3),  // was RGB(7, 10, 8)
    },
};

// Entry 7 is left as it is: three 2-pixel notches on the left diagonal, a
// dark grey in every mode, as the default skin has them.
static const struct UiThemeEntry sThemeHealthboxEntriesGen4[2][5] =
{
    [FALSE] = {
        UI_THEME_ENTRY(1, FRAME_DARK),            // was RGB(8, 8, 8)
        UI_THEME_MIX(  2, BG, SELECT, 4),         // was RGB(28, 28, 28)
        UI_THEME_ENTRY(3, SELECT),                // was RGB(23, 23, 23)
        UI_THEME_ENTRY(4, FRAME),                 // was RGB(19, 19, 19)
        UI_THEME_ENTRY(6, FRAME_LIGHT),           // was RGB(31, 31, 31)
    },
    [TRUE] = {
        UI_THEME_ENTRY(1, FRAME_DARK),            // was RGB(2, 2, 2)
        UI_THEME_ENTRY(2, BG),                    // was RGB(5, 5, 5)
        UI_THEME_ENTRY(3, SELECT),                // was RGB(4, 4, 4)
        UI_THEME_ENTRY(4, FRAME),                 // was RGB(3, 3, 3)
        UI_THEME_ENTRY(6, TEXT),                  // was RGB(31, 31, 31)
    },
};

// With GOLD the normal boxes are gold already, so a shiny one is ruby (D5);
// SILVER and CRYSTAL keep today's gold shiny box. Drawn for this game in the
// plan's mockup ("Shiny" board), hex beside each value.
static const u16 sRubyShinyColors[2][UI_COLOR_COUNT] =
{
    [FALSE] = {
        [UI_COLOR_FRAME_DARK]  = RGB(18, 4, 7),   // #902038
        [UI_COLOR_FRAME]       = RGB(28, 11, 14), // #E05870
        [UI_COLOR_FRAME_LIGHT] = RGB(31, 25, 26), // #F8C8D0
        [UI_COLOR_BG]          = RGB(31, 30, 30), // #F8F0F0
        [UI_COLOR_TEXT]        = RGB(9, 2, 4),    // #481020
        [UI_COLOR_SHADOW]      = RGB(29, 18, 20), // #E890A0
        [UI_COLOR_ACCENT]      = RGB(28, 11, 14), // #E05870
        [UI_COLOR_SELECT]      = RGB(29, 18, 20), // #E890A0
    },
    [TRUE] = {
        // A saturated wine body, not a near-black one: issue #146 showed that
        // a dark shiny box too close to the normal one is not noticed. The
        // first body (#581828, lower body #782038) was still too close to
        // Gold dark's #302818 (user, 13/12, Gen 4): same lightness, and at
        // that lightness the hue does not show. Now about the dark bronze
        // DEFAULT uses (#146), with the light text still near 8:1.
        [UI_COLOR_FRAME_DARK]  = RGB(4, 1, 2),    // #200810
        [UI_COLOR_FRAME]       = RGB(28, 11, 14), // #E05870
        [UI_COLOR_FRAME_LIGHT] = RGB(31, 20, 22), // #F8A0B0
        [UI_COLOR_BG]          = RGB(17, 4, 8),   // #882040, was RGB(11, 3, 5)
        [UI_COLOR_TEXT]        = RGB(31, 29, 29), // #F8E8E8
        [UI_COLOR_SHADOW]      = RGB(5, 1, 2),    // #280810
        [UI_COLOR_ACCENT]      = RGB(28, 11, 14), // #E05870
        [UI_COLOR_SELECT]      = RGB(14, 3, 6),   // #701830, was RGB(15, 4, 7)
    },
};

static EWRAM_DATA u16 sThemeHealthboxPal[2][16] = {0};

static const u16 *GetThemedHealthboxPal(u32 slot, const u16 *base, const u16 *theme)
{
    bool32 dark = IsDarkUiEnabled() ? TRUE : FALSE;

    CpuCopy16(base, sThemeHealthboxPal[slot], sizeof(sThemeHealthboxPal[slot]));
    if (UseGen4BattleUI())
        ApplyUiThemeEntries(sThemeHealthboxPal[slot], theme, sThemeHealthboxEntriesGen4[dark], ARRAY_COUNT(sThemeHealthboxEntriesGen4[dark]));
    else
        ApplyUiThemeEntries(sThemeHealthboxPal[slot], theme, sThemeHealthboxEntriesGen3[dark], ARRAY_COUNT(sThemeHealthboxEntriesGen3[dark]));
    return sThemeHealthboxPal[slot];
}

static void ApplyUiThemeHealthboxPalettes(struct SpritePalette out[3])
{
    const u16 *theme = GetUiThemeColors();

    if (theme == NULL)
        return;
    // The ruby box is the normal box of the mode with the ruby roles: every
    // entry the box art uses is rewritten, so the base only gives the rest.
    if (GetUiTheme() == UI_THEME_GOLD)
        out[2].data = GetThemedHealthboxPal(1, out[0].data, sRubyShinyColors[IsDarkUiEnabled() ? TRUE : FALSE]);
    out[0].data = GetThemedHealthboxPal(0, out[0].data, theme);
}

void GetHealthBoxHealthBarPalettes(struct SpritePalette out[3])
{
    bool8 dark = IsDarkUiEnabled();

    if (UseGen4BattleUI())
    {
        out[0] = (struct SpritePalette){ dark ? sDarkHealthboxPalGen4 : gBattleInterface_BallStatusBarPalGen4, TAG_HEALTHBOX_PAL };
        out[1] = (struct SpritePalette){ dark ? sDarkHealthbarPalGen4 : gBattleInterface_BallDisplayPalGen4, TAG_HEALTHBAR_PAL };
        out[2] = (struct SpritePalette){ dark ? sDarkShinyHealthboxPalGen4 : sShinyHealthboxPalGen4, TAG_HEALTHBOX_SHINY_PAL };
    }
    else
    {
        out[0] = (struct SpritePalette){ dark ? sDarkHealthboxPalGen3 : gBattleInterface_BallStatusBarPalGen3, TAG_HEALTHBOX_PAL };
        out[1] = (struct SpritePalette){ dark ? sDarkHealthbarPalGen3 : gBattleInterface_BallDisplayPalGen3, TAG_HEALTHBAR_PAL };
        out[2] = (struct SpritePalette){ dark ? sDarkShinyHealthboxPalGen3 : sShinyHealthboxPalGen3, TAG_HEALTHBOX_SHINY_PAL };
    }
    ApplyUiThemeHealthboxPalettes(out);
}

struct CompressedSpriteSheet GetEnemyShadowSheet(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ .data = gEnemyMonShadow_GfxGen4, .size = 0x80, .tag = TAG_SHADOW_TILE };
    else
        return (struct CompressedSpriteSheet){ .data = gEnemyMonShadow_GfxGen3, .size = 0x80, .tag = TAG_SHADOW_TILE };
}

struct CompressedSpriteSheet GetEnemyShadowsSizedSheet(void)
{
    if (UseGen4BattleUI())
        return (struct CompressedSpriteSheet){ .data = gEnemyMonShadowsSized_GfxGen4, .size = TILE_SIZE_4BPP * 8 * 4, .tag = TAG_SHADOW_TILE };
    else
        return (struct CompressedSpriteSheet){ .data = gEnemyMonShadowsSized_GfxGen3, .size = TILE_SIZE_4BPP * 8 * 4, .tag = TAG_SHADOW_TILE };
}

static const struct OamData sOamData_EnemyShadow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0
};

const struct SpriteTemplate gSpriteTemplate_EnemyShadow =
{
    .tileTag = TAG_SHADOW_TILE,
    .paletteTag = TAG_SHADOW_PAL,
    .oam = &sOamData_EnemyShadow,
};

// code
void AllocateBattleSpritesData(void)
{
    gBattleSpritesDataPtr = AllocZeroed(sizeof(struct BattleSpriteData));
    gBattleSpritesDataPtr->battlerData = AllocZeroed(sizeof(struct BattleSpriteInfo) * MAX_BATTLERS_COUNT);
    gBattleSpritesDataPtr->healthBoxesData = AllocZeroed(sizeof(struct BattleHealthboxInfo) * MAX_BATTLERS_COUNT);
    gBattleSpritesDataPtr->animationData = AllocZeroed(sizeof(struct BattleAnimationInfo));
    gBattleSpritesDataPtr->battleBars = AllocZeroed(sizeof(struct BattleBarInfo) * MAX_BATTLERS_COUNT);
}

void FreeBattleSpritesData(void)
{
    if (gBattleSpritesDataPtr == NULL)
        return;

    FREE_AND_SET_NULL(gBattleSpritesDataPtr->battleBars);
    FREE_AND_SET_NULL(gBattleSpritesDataPtr->animationData);
    FREE_AND_SET_NULL(gBattleSpritesDataPtr->healthBoxesData);
    FREE_AND_SET_NULL(gBattleSpritesDataPtr->battlerData);
    FREE_AND_SET_NULL(gBattleSpritesDataPtr);
}

// Pokémon chooses move to use in Battle Palace rather than player
u16 ChooseMoveAndTargetInBattlePalace(enum BattlerId battler)
{
    s32 i, var1, var2;
    s32 chosenMoveIndex = -1;
    struct ChooseMoveStruct *moveInfo = (struct ChooseMoveStruct *)(&gBattleResources->bufferA[battler][4]);
    u8 unusableMovesBits = CheckMoveLimitations(battler, 0, MOVE_LIMITATIONS_ALL);
    s32 percent = Random() % 100;

    // Heavy variable re-use here makes this hard to read without defines
    // Possibly just optimization? might still match with additional vars
    #define maxGroupNum var1
    #define minGroupNum var2
    #define selectedGroup percent
    #define selectedMoves var2
    #define numMovesPerGroup var1
    #define numMultipleMoveGroups var2
    #define randSelectGroup var2

    // If battler is < 50% HP and not asleep, use second set of move group likelihoods
    // otherwise use first set
    i = (gBattleStruct->palaceFlags & (1u << battler)) ? 2 : 0;
    minGroupNum = i;

    maxGroupNum = i + 2; // + 2 because there are two percentages per set of likelihoods

    // Each nature has a different percent chance to select a move from one of 3 move groups
    // If percent is less than 1st check, use move from "Attack" group
    // If percent is less than 2nd check, use move from "Defense" group
    // Otherwise use move from "Support" group
    for (; i < maxGroupNum; i++)
    {
        if (gNaturesInfo[GetNatureFromPersonality(gBattleMons[battler].personality)].battlePalacePercents[i] > percent)
            break;
    }
    selectedGroup = i - minGroupNum;
    if (i == maxGroupNum)
        selectedGroup = PALACE_MOVE_GROUP_SUPPORT;

    // Flag moves that match selected group, to be passed to AI
    for (selectedMoves = 0, i = 0; i < MAX_MON_MOVES; i++)
    {
        if (moveInfo->moves[i] == MOVE_NONE)
            break;
        if (selectedGroup == GetBattlePalaceMoveGroup(battler, moveInfo->moves[i]) && moveInfo->currentPp[i] != 0)
            selectedMoves |= 1u << i;
    }

    // Pass selected moves to AI, pick one
    if (selectedMoves != 0)
    {
        // Lower 4 bits of palaceFlags are flags for each battler.
        // Clear the rest of palaceFlags, then set the selected moves in the upper 4 bits.
        gBattleStruct->palaceFlags &= (1 << MAX_BATTLERS_COUNT) - 1;
        gBattleStruct->palaceFlags |= (selectedMoves << MAX_BATTLERS_COUNT);
        BattleAI_SetupAIData(selectedMoves, battler);
        chosenMoveIndex = BattleAI_ChooseMoveIndex(battler);
    }

    // If no moves matched the selected group, pick a new move from groups the Pokémon has
    // In this case the AI is not checked again, so the choice may be worse
    // If a move is chosen this way, there's a 50% chance that it will be unable to use it anyway
    if (chosenMoveIndex == -1 || chosenMoveIndex >= MAX_MON_MOVES)
    {
        chosenMoveIndex = -1;
        if (unusableMovesBits != ALL_MOVES_MASK)
        {
            numMovesPerGroup = 0, numMultipleMoveGroups = 0;

            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                // Count the number of usable moves the battler has in each move group.
                // The totals will be stored separately in 3 groups of 4 bits each in numMovesPerGroup.
                if (GetBattlePalaceMoveGroup(battler, moveInfo->moves[i]) == PALACE_MOVE_GROUP_ATTACK && !((1u << i) & unusableMovesBits))
                    numMovesPerGroup += (1 << 0);
                if (GetBattlePalaceMoveGroup(battler, moveInfo->moves[i]) == PALACE_MOVE_GROUP_DEFENSE && !((1u << i) & unusableMovesBits))
                    numMovesPerGroup += (1 << 4);
                if (GetBattlePalaceMoveGroup(battler, moveInfo->moves[i]) == PALACE_MOVE_GROUP_SUPPORT && !((1u << i) & unusableMovesBits))
                    numMovesPerGroup += (1 << 8);
            }

            // Count the number of move groups for which the battler has at least 2 usable moves.
            // This is a roundabout way to determine if there is a move group that should be
            // preferred, because it has multiple move options and the others do not.
            // The condition intended to check the total for the Support group is accidentally
            // checking the Defense total, and is never true. As a result the preferences for
            // random move selection here will skew away from the Support move group.
            if ((numMovesPerGroup & 0xF) >= 2)
                numMultipleMoveGroups++;
            if ((numMovesPerGroup & (0xF << 4)) >= (2 << 4))
                numMultipleMoveGroups++;
#ifdef BUGFIX
            if ((numMovesPerGroup & (0xF << 8)) >= (2 << 8))
#else
            if ((numMovesPerGroup & (0xF << 4)) >= (2 << 8))
#endif
                numMultipleMoveGroups++;


            // By this point we already know the battler only has usable moves from at most 2 of the 3 move groups,
            // because they had no usable moves from the move group that was selected based on Nature.
            //
            // The below condition is effectively 'numMultipleMoveGroups != 1'.
            // There is no stand-out group with multiple moves to choose from, so we pick randomly.
            // Note that because of the bug above the battler may actually have any number of Support moves.
            if (numMultipleMoveGroups > 1 || numMultipleMoveGroups == 0)
            {
                do
                {
                    i = Random() % MAX_MON_MOVES;
                    if (!((1u << i) & unusableMovesBits))
                        chosenMoveIndex = i;
                } while (chosenMoveIndex == -1);
            }
            else
            {
                // The battler has just 1 move group with multiple move options to choose from.
                // Choose a move randomly from this group.

                // Same bug as the previous set of conditions (the condition for Support is never true).
                // This bug won't cause a softlock below, because if Support is the only group with multiple
                // moves then it won't have been counted, and the 'numMultipleMoveGroups == 0' above will be true.
                if ((numMovesPerGroup & 0xF) >= 2)
                    randSelectGroup = PALACE_MOVE_GROUP_ATTACK;
                if ((numMovesPerGroup & (0xF << 4)) >= (2 << 4))
                    randSelectGroup = PALACE_MOVE_GROUP_DEFENSE;
#ifdef BUGFIX
                if ((numMovesPerGroup & (0xF << 8)) >= (2 << 8))
#else
                if ((numMovesPerGroup & (0xF << 4)) >= (2 << 8))
#endif
                    randSelectGroup = PALACE_MOVE_GROUP_SUPPORT;

                do
                {
                    i = Random() % MAX_MON_MOVES;
                    if (!((1u << i) & unusableMovesBits) && randSelectGroup == GetBattlePalaceMoveGroup(battler, moveInfo->moves[i]))
                        chosenMoveIndex = i;
                } while (chosenMoveIndex == -1);
            }

            // Because the selected move was not from the Nature-chosen move group there's a 50% chance
            // that it will be unable to use it. This could have been checked earlier to avoid the above work.
            if (Random() % 100 >= 50)
            {
                gProtectStructs[battler].palaceUnableToUseMove = TRUE;
                return 0;
            }
        }
        else
        {
            // All the battler's moves were flagged as unusable.
            gProtectStructs[battler].palaceUnableToUseMove = TRUE;
            return 0;
        }
    }

    enum MoveTarget moveTarget = GetBattlerMoveTargetType(battler, moveInfo->moves[chosenMoveIndex]);

    if (moveTarget == TARGET_USER || moveTarget == TARGET_USER_OR_ALLY || moveTarget == TARGET_USER_AND_ALLY)
        chosenMoveIndex |= (battler << 8);
    else if (moveTarget == TARGET_SELECTED || moveTarget == TARGET_SMART)
        chosenMoveIndex |= GetBattlePalaceTarget(battler);
    else
        chosenMoveIndex |= (GetBattlerAtPosition(BATTLE_OPPOSITE(GetBattlerSide(battler))) << 8);

    return chosenMoveIndex;
}

#undef maxGroupNum
#undef minGroupNum
#undef selectedGroup
#undef selectedMoves
#undef moveTarget
#undef numMovesPerGroup
#undef numMultipleMoveGroups
#undef randSelectGroup

static u8 GetBattlePalaceMoveGroup(enum BattlerId battler, enum Move move)
{
    switch (GetBattlerMoveTargetType(battler, move))
    {
    case TARGET_SELECTED:
    case TARGET_USER_AND_ALLY:
    case TARGET_SMART:
    case TARGET_OPPONENT:
    case TARGET_RANDOM:
    case TARGET_BOTH:
    case TARGET_FOES_AND_ALLY:
    case TARGET_ALL_BATTLERS:
    case TARGET_FIELD:
        if (IsBattleMoveStatus(move))
            return PALACE_MOVE_GROUP_SUPPORT;
        else
            return PALACE_MOVE_GROUP_ATTACK;
        break;
    case TARGET_DEPENDS:
    case TARGET_OPPONENTS_FIELD:
    case TARGET_ALLY:
    case TARGET_USER_OR_ALLY:
        return PALACE_MOVE_GROUP_SUPPORT;
    case TARGET_USER:
        return PALACE_MOVE_GROUP_DEFENSE;
    default:
        return PALACE_MOVE_GROUP_ATTACK;
    }
}

static u16 GetBattlePalaceTarget(enum BattlerId battler)
{
    if (IsDoubleBattle())
    {
        enum BattlerId opposing1, opposing2;

        if (IsOnPlayerSide(battler))
        {
            opposing1 = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
            opposing2 = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
        }
        else
        {
            opposing1 = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
            opposing2 = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
        }

        if (gBattleMons[opposing1].hp == gBattleMons[opposing2].hp)
            return (BATTLE_OPPOSITE(battler & BIT_SIDE) + (Random() & 2)) << 8;

        switch (gNaturesInfo[GetNatureFromPersonality(gBattleMons[battler].personality)].battlePalaceSmokescreen)
        {
        case PALACE_TARGET_STRONGER:
            if (gBattleMons[opposing1].hp > gBattleMons[opposing2].hp)
                return opposing1 << 8;
            else
                return opposing2 << 8;
        case PALACE_TARGET_WEAKER:
            if (gBattleMons[opposing1].hp < gBattleMons[opposing2].hp)
                return opposing1 << 8;
            else
                return opposing2 << 8;
        case PALACE_TARGET_RANDOM:
            return (BATTLE_OPPOSITE(battler & BIT_SIDE) + (Random() & 2)) << 8;
        }
    }

    return BATTLE_OPPOSITE(battler) << 8;
}

// Wait for the Pokémon to finish appearing out from the Poké Ball on send out
void SpriteCB_WaitForBattlerBallReleaseAnim(struct Sprite *sprite)
{
    u8 spriteId = sprite->data[1];

    if (!gSprites[spriteId].affineAnimEnded)
        return;
    if (gSprites[spriteId].invisible)
        return;

    if (gSprites[spriteId].animPaused)
    {
        gSprites[spriteId].animPaused = 0;
    }
    else
    {
        if (gSprites[spriteId].animEnded)
            sprite->callback = SpriteCallbackDummy;
    }
}

static void UNUSED UnusedDoBattleSpriteAffineAnim(struct Sprite *sprite, bool8 pointless)
{
    sprite->animPaused = TRUE;
    sprite->callback = SpriteCallbackDummy;

    if (!pointless)
        StartSpriteAffineAnim(sprite, 1);
    else
        StartSpriteAffineAnim(sprite, 1);

    AnimateSprite(sprite);
}

#define sSpeedX data[0]

void SpriteCB_TrainerSlideIn(struct Sprite *sprite)
{
    if (!(gIntroSlideFlags & 1))
    {
        sprite->x2 += sprite->sSpeedX;
        if (sprite->x2 == 0)
        {
            if (sprite->y2 != 0)
                sprite->callback = SpriteCB_TrainerSlideVertical;
            else
                sprite->callback = SpriteCallbackDummy;
        }
    }
}

void SpriteCB_TrainerSpawn(struct Sprite *sprite)
{
    if (!(gIntroSlideFlags & 1))
    {
        sprite->x2 = 0;
        if (sprite->y2 != 0)
            sprite->callback = SpriteCB_TrainerSlideVertical;
        else
            sprite->callback = SpriteCallbackDummy;
    }
}

// Slide up to 0 if necessary (used by multi battle intro)
static void SpriteCB_TrainerSlideVertical(struct Sprite *sprite)
{
    sprite->y2 -= 2;
    if (sprite->y2 == 0)
        sprite->callback = SpriteCallbackDummy;
}

#undef sSpeedX

void InitAndLaunchChosenStatusAnimation(enum BattlerId battler, bool32 isVolatile, u32 status)
{
    gBattleSpritesDataPtr->healthBoxesData[battler].statusAnimActive = 1;
    if (!isVolatile)
    {
        if (status == STATUS1_FREEZE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_FRZ);
        else if (status == STATUS1_FROSTBITE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_FRB);
        else if (status == STATUS1_POISON || status & STATUS1_TOXIC_POISON)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_PSN);
        else if (status == STATUS1_BURN)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_BRN);
        else if (status & STATUS1_SLEEP)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_SLP);
        else if (status == STATUS1_PARALYSIS)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_PRZ);
        else // no animation
            gBattleSpritesDataPtr->healthBoxesData[battler].statusAnimActive = 0;
    }
    else
    {
        if (status == VOLATILE_INFATUATION)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_INFATUATION);
        else if (status == VOLATILE_CONFUSION)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_CONFUSION);
        else if (status == VOLATILE_CURSED)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_CURSED);
        else if (status == VOLATILE_NIGHTMARE)
            LaunchStatusAnimation(battler, B_ANIM_STATUS_NIGHTMARE);
        else // no animation
            gBattleSpritesDataPtr->healthBoxesData[battler].statusAnimActive = 0;
    }
}

#define tBattlerId data[0]

bool8 TryHandleLaunchBattleTableAnimation(u8 activeBattler, u8 atkBattler, u8 defBattler, u8 tableId, u16 argument)
{
    u8 taskId;

    if (gBattleSpritesDataPtr->battlerData[activeBattler].behindSubstitute
        && !ShouldAnimBeDoneRegardlessOfSubstitute(tableId))
    {
        return TRUE;
    }
    if (gBattleSpritesDataPtr->battlerData[activeBattler].behindSubstitute
        && tableId == B_ANIM_SUBSTITUTE_FADE
        && gSprites[gBattlerSpriteIds[activeBattler]].invisible)
    {
        LoadBattleMonGfxAndAnimate(activeBattler, TRUE, gBattlerSpriteIds[activeBattler]);
        ClearBehindSubstituteBit(activeBattler);
        return TRUE;
    }

    if (tableId == B_ANIM_ILLUSION_OFF)
        gBattleStruct->illusion[activeBattler].state = ILLUSION_OFF;

    gBattleAnimAttacker = atkBattler;
    gBattleAnimTarget = defBattler;
    gBattleSpritesDataPtr->animationData->animArg = argument;
    LaunchBattleAnimation(ANIM_TYPE_GENERAL, tableId);
    taskId = CreateTask(Task_ClearBitWhenBattleTableAnimDone, 10);
    gTasks[taskId].tBattlerId = activeBattler;
    gBattleSpritesDataPtr->healthBoxesData[gTasks[taskId].tBattlerId].animFromTableActive = 1;

    return FALSE;
}

static void Task_ClearBitWhenBattleTableAnimDone(u8 taskId)
{
    gAnimScriptCallback();
    if (!gAnimScriptActive)
    {
        gBattleSpritesDataPtr->healthBoxesData[gTasks[taskId].tBattlerId].animFromTableActive = 0;
        DestroyTask(taskId);
    }
}

#undef tBattlerId

static bool8 ShouldAnimBeDoneRegardlessOfSubstitute(u8 animId)
{
    switch (animId)
    {
    case B_ANIM_ILLUSION_OFF:
    case B_ANIM_FOCUS_PUNCH_SETUP:
    case B_ANIM_SWAP_TO_SUBSTITUTE:
    case B_ANIM_SWAP_FROM_SUBSTITUTE:
    case B_ANIM_SUBSTITUTE_FADE:
    case B_ANIM_RAIN_CONTINUES:
    case B_ANIM_SUN_CONTINUES:
    case B_ANIM_SANDSTORM_CONTINUES:
    case B_ANIM_HAIL_CONTINUES:
    case B_ANIM_SNOW_CONTINUES:
    case B_ANIM_FOG_CONTINUES:
    case B_ANIM_SNATCH_MOVE:
    case B_ANIM_STATS_CHANGE:
        return TRUE;
    default:
        return FALSE;
    }
}

#define tBattlerId data[0]

void InitAndLaunchSpecialAnimation(enum BattlerId activeBattler, enum BattlerId atkBattler, enum BattlerId defBattler, u8 tableId)
{
    u8 taskId;

    gBattleAnimAttacker = atkBattler;
    gBattleAnimTarget = defBattler;
    LaunchBattleAnimation(ANIM_TYPE_SPECIAL, tableId);
    taskId = CreateTask(Task_ClearBitWhenSpecialAnimDone, 10);
    gTasks[taskId].tBattlerId = activeBattler;
    gBattleSpritesDataPtr->healthBoxesData[gTasks[taskId].tBattlerId].specialAnimActive = 1;
}

static void Task_ClearBitWhenSpecialAnimDone(u8 taskId)
{
    gAnimScriptCallback();
    if (!gAnimScriptActive)
    {
        gBattleSpritesDataPtr->healthBoxesData[gTasks[taskId].tBattlerId].specialAnimActive = 0;
        DestroyTask(taskId);
    }
}

#undef tBattlerId

// Check if SE has finished or 30 calls, whichever comes first
bool8 IsBattleSEPlaying(enum BattlerId battler)
{
    u8 zero = 0;

    if (IsSEPlaying())
    {
        gBattleSpritesDataPtr->healthBoxesData[battler].soundTimer++;
        if (gBattleSpritesDataPtr->healthBoxesData[battler].soundTimer < 30)
            return TRUE;

        m4aMPlayStop(&gMPlayInfo_SE1);
        m4aMPlayStop(&gMPlayInfo_SE2);
    }
    if (zero == 0)
    {
        gBattleSpritesDataPtr->healthBoxesData[battler].soundTimer = 0;
        return FALSE;
    }

    // Never reached
    return TRUE;
}

void BattleLoadMonSpriteGfx(struct Pokemon *mon, enum BattlerId battler)
{
    u32 personalityValue, isShiny, species, paletteOffset;
    enum BattlerPosition position;
    const u16 *paletteData;
    struct Pokemon *illusionMon = GetIllusionMonPtr(battler);
    if (illusionMon != NULL)
        mon = illusionMon;

    if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE) // Don't load GFX of egg pokemon.
        return;

    isShiny = GetMonData(mon, MON_DATA_IS_SHINY);
    species = GetMonData(mon, MON_DATA_SPECIES);
    personalityValue = GetMonData(mon, MON_DATA_PERSONALITY);

    if (gBattleSpritesDataPtr->battlerData[battler].transformSpecies != SPECIES_NONE)
    {
        species = gBattleSpritesDataPtr->battlerData[battler].transformSpecies;
        // If battler has Gigantamax factor, try convert gfx to G-Max version
        if (GetActiveGimmick(battler) == GIMMICK_DYNAMAX && GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR))
            gBattleSpritesDataPtr->battlerData[battler].transformSpecies = species = GetGMaxTargetSpecies(species);

        if (gBattleMons[battler].volatiles.transformed)
        {
            personalityValue = gTransformedPersonalities[battler];
            isShiny = gTransformedShininess[battler];
        }
    }

    position = GetBattlerPosition(battler);
    HandleLoadSpecialPokePic(!IsOnPlayerSide(battler),
                             gMonSpritesGfxPtr->spritesGfx[position],
                             species, personalityValue);

    paletteOffset = OBJ_PLTT_ID(battler);

    if (gBattleSpritesDataPtr->battlerData[battler].transformSpecies == SPECIES_NONE)
        paletteData = GetMonFrontSpritePal(mon);
    else
        paletteData = GetMonSpritePalFromSpeciesAndPersonality(species, isShiny, personalityValue);

    LoadPalette(paletteData, paletteOffset, PLTT_SIZE_4BPP);
    LoadPalette(paletteData, BG_PLTT_ID(8) + BG_PLTT_ID(battler), PLTT_SIZE_4BPP);

    // transform's pink color
    if (gBattleMons[battler].volatiles.transformed)
    {
        BlendPalette(paletteOffset, 16, 6, RGB_WHITE);
        CpuCopy32(&gPlttBufferFaded[paletteOffset], &gPlttBufferUnfaded[paletteOffset], PLTT_SIZEOF(16));
    }

    // dynamax tint
    if (GetActiveGimmick(battler) == GIMMICK_DYNAMAX)
    {
        // Calyrex and its forms have a blue dynamax aura instead of red.
        if (GET_BASE_SPECIES_ID(species) == SPECIES_CALYREX)
            BlendPalette(paletteOffset, 16, 4, RGB(12, 0, 31));
        else
            BlendPalette(paletteOffset, 16, 4, RGB(31, 0, 12));
        CpuCopy32(gPlttBufferFaded + paletteOffset, gPlttBufferUnfaded + paletteOffset, PLTT_SIZEOF(16));
    }

    // Terastallization's tint
    if (GetActiveGimmick(battler) == GIMMICK_TERA)
    {
        BlendPalette(paletteOffset, 16, 8, GetTeraTypeRGB(GetBattlerTeraType(battler)));
        CpuCopy32(gPlttBufferFaded + paletteOffset, gPlttBufferUnfaded + paletteOffset, PLTT_SIZEOF(16));
    }
}

void BattleGfxSfxDummy2(u16 species)
{
}

void DecompressTrainerFrontPic(u16 frontPicId, enum BattlerId battler)
{
    enum BattlerPosition position = GetBattlerPosition(battler);
    DecompressPicFromTable(&gTrainerSprites[frontPicId].frontPic,
                           gMonSpritesGfxPtr->spritesGfx[position]);
    LoadSpritePalette(&gTrainerSprites[frontPicId].palette);
}

void DecompressTrainerBackPic(enum TrainerPicID backPicId, enum BattlerId battler)
{
    enum BattlerPosition position = GetBattlerPosition(battler);
    CopyTrainerBackspriteFramesToDest(backPicId, gMonSpritesGfxPtr->spritesGfx[position]);
    LoadSpritePalette(&gTrainerBacksprites[backPicId].palette);
}

void FreeTrainerFrontPicPalette(u16 frontPicId)
{
    FreeSpritePaletteByTag(gTrainerSprites[frontPicId].palette.tag);
}

// Unused.
void BattleLoadAllHealthBoxesGfxAtOnce(void)
{
    u8 numberOfBattlers = 0;
    u8 i;
    struct SpritePalette palettes[3];
    struct CompressedSpriteSheet sheet;

    GetHealthBoxHealthBarPalettes(palettes);
    LoadSpritePalette(&palettes[0]);
    LoadSpritePalette(&palettes[1]);
    if (!IsDoubleBattle())
    {
        sheet = GetSinglesPlayerHealthbox();
        LoadCompressedSpriteSheet(&sheet);
        sheet = GetSinglesOpponentHealthbox();
        LoadCompressedSpriteSheet(&sheet);
        numberOfBattlers = 2;
    }
    else
    {
        struct CompressedSpriteSheet doublesSheets[2];
        GetDoublesPlayerHealthbox(doublesSheets);
        LoadCompressedSpriteSheet(&doublesSheets[0]);
        LoadCompressedSpriteSheet(&doublesSheets[1]);
        GetDoublesOpponentHealthbox(doublesSheets);
        LoadCompressedSpriteSheet(&doublesSheets[0]);
        LoadCompressedSpriteSheet(&doublesSheets[1]);
        numberOfBattlers = MAX_BATTLERS_COUNT;
    }
    for (i = 0; i < numberOfBattlers; i++)
        LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(i)]);
}

bool8 BattleLoadAllHealthBoxesGfx(u8 state)
{
    bool8 retVal = FALSE;
    struct CompressedSpriteSheet sheet;
    struct CompressedSpriteSheet doublesSheets[2];
    struct SpritePalette palettes[3];

    if (state != 0)
    {
        if (state == 1)
        {
            GetHealthBoxHealthBarPalettes(palettes);
            LoadSpritePalette(&palettes[0]);
            LoadSpritePalette(&palettes[1]);
                    CategoryIcons_LoadSpritesGfx();
        }
        else if (!IsDoubleBattle())
        {
            if (state == 2)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                    sheet = GetSafariHealthbox();
                else
                    sheet = GetSinglesPlayerHealthbox();
                LoadCompressedSpriteSheet(&sheet);
            }
            else if (state == 3)
            {
                sheet = GetSinglesOpponentHealthbox();
                LoadCompressedSpriteSheet(&sheet);
            }
            else if (state == 4)
            {
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_0)]);
            }
            else if (state == 5)
            {
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_1)]);
            }
            else
            {
                retVal = TRUE;
            }
        }
        else
        {
            if (state == 2)
            {
                switch (GetBattlerCoordsIndex(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)))
                {
                default:
                    GetDoublesPlayerHealthbox(doublesSheets);
                    LoadCompressedSpriteSheet(&doublesSheets[0]);
                    break;
                case BATTLE_COORDS_SINGLES:
                    sheet = GetSinglesPlayerHealthbox();
                    LoadCompressedSpriteSheet(&sheet);
                    break;
                }
            }
            else if (state == 3)
            {
                GetDoublesPlayerHealthbox(doublesSheets);
                LoadCompressedSpriteSheet(&doublesSheets[1]);
            }
            else if (state == 4)
            {
                GetDoublesOpponentHealthbox(doublesSheets);
                LoadCompressedSpriteSheet(&doublesSheets[0]);
            }
            else if (state == 5)
            {
                GetDoublesOpponentHealthbox(doublesSheets);
                LoadCompressedSpriteSheet(&doublesSheets[1]);
            }
            else if (state == 6)
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_0)]);
            else if (state == 7)
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_1)]);
            else if (state == 8)
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_2)]);
            else if (state == 9)
                LoadCompressedSpriteSheet(&sSpriteSheets_HealthBar[GetBattlerPosition(B_BATTLER_3)]);
            else
                retVal = TRUE;
        }
    }

    return retVal;
}

void LoadBattleBarGfx(u8 unused)
{
    DecompressDataWithHeaderWram(gBattleInterfaceGfx_BattleBar, gMonSpritesGfxPtr->barFontGfx);
}

bool8 BattleInitAllSprites(u8 *state1, u8 *battler)
{
    bool8 retVal = FALSE;

    switch (*state1)
    {
    case 0:
        ClearSpritesBattlerHealthboxAnimData();
        (*state1)++;
        break;
    case 1:
        if (!BattleLoadAllHealthBoxesGfx(*battler))
        {
            (*battler)++;
        }
        else
        {
            *battler = 0;
            (*state1)++;
        }
        break;
    case 2:
        (*state1)++;
        break;
    case 3:
        if ((gBattleTypeFlags & BATTLE_TYPE_SAFARI) && *battler == 0)
            gHealthboxSpriteIds[*battler] = CreateSafariPlayerHealthboxSprites();
        else
            gHealthboxSpriteIds[*battler] = CreateBattlerHealthboxSprites(*battler);

        (*battler)++;
        if (*battler == gBattlersCount)
        {
            *battler = 0;
            (*state1)++;
        }
        break;
    case 4:
        InitBattlerHealthboxCoords(*battler);
        if (GetBattlerPosition(*battler) <= B_POSITION_OPPONENT_LEFT)
            DummyBattleInterfaceFunc(gHealthboxSpriteIds[*battler], FALSE);
        else
            DummyBattleInterfaceFunc(gHealthboxSpriteIds[*battler], TRUE);

        (*battler)++;
        if (*battler == gBattlersCount)
        {
            *battler = 0;
            (*state1)++;
        }
        break;
    case 5:
        if (!IsOnPlayerSide(*battler) || !(gBattleTypeFlags & BATTLE_TYPE_SAFARI))
            UpdateHealthboxAttribute(gHealthboxSpriteIds[*battler], GetBattlerMon(*battler), HEALTHBOX_ALL);
        SetHealthboxSpriteInvisible(gHealthboxSpriteIds[*battler]);
        (*battler)++;
        if (*battler == gBattlersCount)
        {
            *battler = 0;
            (*state1)++;
        }
        break;
    case 6:
        LoadAndCreateEnemyShadowSprites();
        BufferBattlePartyCurrentOrder();
        retVal = TRUE;
        break;
    }

    return retVal;
}

void ClearSpritesHealthboxAnimData(void)
{
    memset(gBattleSpritesDataPtr->healthBoxesData, 0, sizeof(struct BattleHealthboxInfo) * MAX_BATTLERS_COUNT);
    memset(gBattleSpritesDataPtr->animationData, 0, sizeof(struct BattleAnimationInfo));
}

static void ClearSpritesBattlerHealthboxAnimData(void)
{
    ClearSpritesHealthboxAnimData();
    memset(gBattleSpritesDataPtr->battlerData, 0, sizeof(struct BattleSpriteInfo) * MAX_BATTLERS_COUNT);
}

void CopyAllBattleSpritesInvisibilities(void)
{
    for (enum BattlerId i = 0; i < gBattlersCount; i++)
        gBattleSpritesDataPtr->battlerData[i].invisible = gSprites[gBattlerSpriteIds[i]].invisible;
}

void CopyBattleSpriteInvisibility(enum BattlerId battler)
{
    gBattleSpritesDataPtr->battlerData[battler].invisible = gSprites[gBattlerSpriteIds[battler]].invisible;
}

void HandleSpeciesGfxDataChange(enum BattlerId battlerAtk, enum BattlerId battlerDef, u8 changeType)
{
    u32 personalityValue, paletteOffset, targetSpecies;
    enum BattlerPosition position;
    bool32 isShiny;
    const void *src;
    const u16 *paletteData;
    struct Pokemon *monAtk = GetBattlerMon(battlerAtk);
    struct Pokemon *monDef = GetBattlerMon(battlerDef);
    void *dst;

    if (IsContest())
    {
        position = B_POSITION_PLAYER_LEFT;
        targetSpecies = gContestResources->moveAnim->targetSpecies;
        personalityValue = gContestResources->moveAnim->personality;
        isShiny = gContestResources->moveAnim->isShiny;

        HandleLoadSpecialPokePic(FALSE,
                                 gMonSpritesGfxPtr->spritesGfx[position],
                                 targetSpecies,
                                 gContestResources->moveAnim->targetPersonality);
    }
    else
    {
        position = GetBattlerPosition(battlerAtk);
        if (changeType == SPECIES_GFX_CHANGE_TRANSFORM)
        {
            // Get base form if its currently Gigantamax
            if (IsGigantamaxed(battlerDef))
                targetSpecies = GetBattlerPartyState(battlerDef)->changedSpecies;
            else if (gBattleStruct->illusion[battlerDef].state == ILLUSION_ON)
                targetSpecies = GetIllusionMonSpecies(battlerDef);
            else
                targetSpecies = GetMonData(monDef, MON_DATA_SPECIES);
        }
        else
        {
            targetSpecies = GetMonData(monAtk, MON_DATA_SPECIES);
        }
        gBattleSpritesDataPtr->battlerData[battlerAtk].transformSpecies = targetSpecies;

        if (changeType == SPECIES_GFX_CHANGE_TRANSFORM)
        {
            personalityValue = gTransformedPersonalities[battlerAtk];
            isShiny = gTransformedShininess[battlerAtk];
        }
        else
        {
            personalityValue = GetMonData(monAtk, MON_DATA_PERSONALITY);
            isShiny = GetMonData(monAtk, MON_DATA_IS_SHINY);
        }
        HandleLoadSpecialPokePic(!IsOnPlayerSide(battlerAtk),
                                 gMonSpritesGfxPtr->spritesGfx[position],
                                 targetSpecies,
                                 personalityValue);
    }
    src = gMonSpritesGfxPtr->spritesGfx[position];
    dst = (void *)(OBJ_VRAM0 + gSprites[gBattlerSpriteIds[battlerAtk]].oam.tileNum * 32);
    DmaCopy32(3, src, dst, MON_PIC_SIZE);
    paletteOffset = OBJ_PLTT_ID(battlerAtk);
    paletteData = GetMonSpritePalFromSpeciesAndPersonality(targetSpecies, isShiny, personalityValue);
    LoadPalette(paletteData, paletteOffset, PLTT_SIZE_4BPP);

    if (changeType == SPECIES_GFX_CHANGE_GHOST_UNVEIL)
    {
        SetMonData(&gEnemyParty[gBattlerPartyIndexes[battlerAtk]], MON_DATA_NICKNAME, gSpeciesInfo[targetSpecies].speciesName);
        UpdateNickInHealthbox(gHealthboxSpriteIds[battlerAtk], &gEnemyParty[gBattlerPartyIndexes[battlerAtk]]);
        TryAddPokeballIconToHealthbox(gHealthboxSpriteIds[battlerAtk], TRUE);
    }
    else if (changeType == SPECIES_GFX_CHANGE_TRANSFORM)
    {
        BlendPalette(paletteOffset, 16, 6, RGB_WHITE);
        CpuCopy32(&gPlttBufferFaded[paletteOffset], &gPlttBufferUnfaded[paletteOffset], PLTT_SIZEOF(16));
    }

    // dynamax tint
    if (GetActiveGimmick(battlerAtk) == GIMMICK_DYNAMAX)
    {
        // Calyrex and its forms have a blue dynamax aura instead of red.
        if (GET_BASE_SPECIES_ID(targetSpecies) == SPECIES_CALYREX)
            BlendPalette(paletteOffset, 16, 4, RGB(12, 0, 31));
        else
            BlendPalette(paletteOffset, 16, 4, RGB(31, 0, 12));
        CpuCopy32(gPlttBufferFaded + paletteOffset, gPlttBufferUnfaded + paletteOffset, PLTT_SIZEOF(16));
    }

    // Terastallization's tint
    if (changeType != SPECIES_GFX_CHANGE_ILLUSION_OFF && GetActiveGimmick(battlerAtk) == GIMMICK_TERA)
    {
        BlendPalette(paletteOffset, 16, 8, GetTeraTypeRGB(GetBattlerTeraType(battlerAtk)));
        CpuCopy32(gPlttBufferFaded + paletteOffset, gPlttBufferUnfaded + paletteOffset, PLTT_SIZEOF(16));
    }

    gSprites[gBattlerSpriteIds[battlerAtk]].y = GetBattlerSpriteDefault_Y(battlerAtk);
    StartSpriteAnim(&gSprites[gBattlerSpriteIds[battlerAtk]], 0);
}

void BattleLoadSubstituteOrMonSpriteGfx(enum BattlerId battler, bool8 loadMonSprite)
{
    s32 i, palOffset;
    enum BattlerPosition position;

    if (!loadMonSprite)
    {
        if (IsContest())
            position = B_POSITION_PLAYER_LEFT;
        else
            position = GetBattlerPosition(battler);

        if (IsContest())
            DecompressDataWithHeaderVram(gBattleAnimSpriteGfx_SubstituteBack, gMonSpritesGfxPtr->spritesGfx[position]);
        else if (!IsOnPlayerSide(battler))
            DecompressDataWithHeaderVram(gBattleAnimSpriteGfx_Substitute, gMonSpritesGfxPtr->spritesGfx[position]);
        else
            DecompressDataWithHeaderVram(gBattleAnimSpriteGfx_SubstituteBack, gMonSpritesGfxPtr->spritesGfx[position]);

        for (i = 1; i < 4; i++)
        {
            Dma3CopyLarge32_(gMonSpritesGfxPtr->spritesGfx[position], &gMonSpritesGfxPtr->spritesGfx[position][MON_PIC_SIZE * i], MON_PIC_SIZE);
        }

        palOffset = OBJ_PLTT_ID(battler);
        LoadPalette(gBattleAnimSpritePal_Substitute, palOffset, PLTT_SIZE_4BPP);
    }
    else
    {
        if (!IsContest())
            BattleLoadMonSpriteGfx(GetBattlerMon(battler), battler);
    }
}

void LoadBattleMonGfxAndAnimate(enum BattlerId battler, bool8 loadMonSprite, u8 spriteId)
{
    BattleLoadSubstituteOrMonSpriteGfx(battler, loadMonSprite);
    StartSpriteAnim(&gSprites[spriteId], 0);

    if (!loadMonSprite)
        gSprites[spriteId].y = GetSubstituteSpriteDefault_Y(battler);
    else
        gSprites[spriteId].y = GetBattlerSpriteDefault_Y(battler);
}

void TrySetBehindSubstituteSpriteBit(enum BattlerId battler, enum Move move)
{
    enum BattleMoveEffects effect = GetMoveEffect(move);
    if (effect == EFFECT_SUBSTITUTE || effect == EFFECT_SHED_TAIL)
        gBattleSpritesDataPtr->battlerData[battler].behindSubstitute = 1;
}

void ClearBehindSubstituteBit(enum BattlerId battler)
{
    gBattleSpritesDataPtr->battlerData[battler].behindSubstitute = 0;
}

void HandleLowHpMusicChange(struct Pokemon *mon, enum BattlerId battler)
{
    u16 hp = GetMonData(mon, MON_DATA_HP);
    u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    if (GetHPBarLevel(hp, maxHP) == HP_BAR_RED)
    {
        if (!gBattleSpritesDataPtr->battlerData[battler].lowHpSong)
        {
            if (!gBattleSpritesDataPtr->battlerData[BATTLE_PARTNER(battler)].lowHpSong)
                PlaySE(SE_LOW_HEALTH);
            gBattleSpritesDataPtr->battlerData[battler].lowHpSong = 1;
        }
    }
    else
    {
        gBattleSpritesDataPtr->battlerData[battler].lowHpSong = 0;
        if (!IsDoubleBattle())
        {
            m4aSongNumStop(SE_LOW_HEALTH, FlagGet(FLAG_SYS_GBS_ENABLED));
            return;
        }
        if (IsDoubleBattle() && !gBattleSpritesDataPtr->battlerData[BATTLE_PARTNER(battler)].lowHpSong)
        {
            m4aSongNumStop(SE_LOW_HEALTH, FlagGet(FLAG_SYS_GBS_ENABLED));
            return;
        }
    }
}

void BattleStopLowHpSound(void)
{
    enum BattlerId playerBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);

    gBattleSpritesDataPtr->battlerData[playerBattler].lowHpSong = 0;
    if (IsDoubleBattle())
        gBattleSpritesDataPtr->battlerData[BATTLE_PARTNER(playerBattler)].lowHpSong = 0;

    m4aSongNumStop(SE_LOW_HEALTH, FlagGet(FLAG_SYS_GBS_ENABLED));
}

u8 GetMonHPBarLevel(struct Pokemon *mon)
{
    u16 hp = GetMonData(mon, MON_DATA_HP);
    u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    return GetHPBarLevel(hp, maxHP);
}

void HandleBattleLowHpMusicChange(void)
{
    if (gMain.inBattle)
    {
        enum BattlerId playerBattler1 = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId playerBattler2 = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
        u8 battler1PartyId = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[playerBattler1]);
        u8 battler2PartyId = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[playerBattler2]);

        if (GetMonData(&gPlayerParty[battler1PartyId], MON_DATA_HP) != 0)
            HandleLowHpMusicChange(&gPlayerParty[battler1PartyId], playerBattler1);
        if (IsDoubleBattle() && GetMonData(&gPlayerParty[battler2PartyId], MON_DATA_HP) != 0)
            HandleLowHpMusicChange(&gPlayerParty[battler2PartyId], playerBattler2);
    }
}

void SetBattlerSpriteAffineMode(u8 affineMode)
{
    for (enum BattlerId i = 0; i < gBattlersCount; i++)
    {
        if (IsBattlerSpritePresent(i))
        {
            gSprites[gBattlerSpriteIds[i]].oam.affineMode = affineMode;
            if (affineMode == ST_OAM_AFFINE_OFF)
            {
                gBattleSpritesDataPtr->healthBoxesData[i].matrixNum = gSprites[gBattlerSpriteIds[i]].oam.matrixNum;
                gSprites[gBattlerSpriteIds[i]].oam.matrixNum = 0;
            }
            else
            {
                gSprites[gBattlerSpriteIds[i]].oam.matrixNum = gBattleSpritesDataPtr->healthBoxesData[i].matrixNum;
            }
        }
    }
}

#define tBattlerId   data[0]
#define tSpriteSide  data[1]
#define tBaseTileNum data[2]

#define SPRITE_SIDE_LEFT    0
#define SPRITE_SIDE_RIGHT   1

void CreateEnemyShadowSprite(enum BattlerId battler)
{
    if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
    {
        u16 species = GetBattlerVisualSpecies(battler);
        u8 size = gSpeciesInfo[species].enemyShadowSize;

        gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary = CreateSprite(&gSpriteTemplate_EnemyShadow,
                                                                                             GetBattlerSpriteCoord(battler, BATTLER_COORD_X),
                                                                                             GetBattlerSpriteCoord(battler, BATTLER_COORD_Y),
                                                                                             0xC8);
        if (gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary < MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary];
            sprite->tBattlerId = battler;
            sprite->tSpriteSide = SPRITE_SIDE_LEFT;
            sprite->tBaseTileNum = sprite->oam.tileNum;
            sprite->oam.tileNum = sprite->tBaseTileNum + (8 * size);
            sprite->invisible = TRUE;
        }

        gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary = CreateSprite(&gSpriteTemplate_EnemyShadow,
                                                                                               GetBattlerSpriteCoord(battler, BATTLER_COORD_X),
                                                                                               GetBattlerSpriteCoord(battler, BATTLER_COORD_Y),
                                                                                               0xC8);
        if (gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary < MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary];
            sprite->tBattlerId = battler;
            sprite->tSpriteSide = SPRITE_SIDE_RIGHT;
            sprite->tBaseTileNum = sprite->oam.tileNum + 4;
            sprite->oam.tileNum = sprite->tBaseTileNum + (8 * size);
            sprite->invisible = TRUE;
        }
    }
    else
    {
        gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary = CreateSprite(&gSpriteTemplate_EnemyShadow,
                                                                                             GetBattlerSpriteCoord(battler, BATTLER_COORD_X),
                                                                                             GetBattlerSpriteCoord(battler, BATTLER_COORD_Y) + 29,
                                                                                             0xC8);
        if (gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary < MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary];
            sprite->tBattlerId = battler;
            sprite->tBaseTileNum = sprite->oam.tileNum;
            sprite->invisible = TRUE;
        }
    }
}

void LoadAndCreateEnemyShadowSprites(void)
{
    enum BattlerId battler;
    enum BattlerId i;

    if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
    {
        {
            struct CompressedSpriteSheet sizedSheet = GetEnemyShadowsSizedSheet();
            LoadCompressedSpriteSheet(&sizedSheet);
        }

        // initialize shadow sprite ids
        for (i = 0; i < gBattlersCount; i++)
        {
            gBattleSpritesDataPtr->healthBoxesData[i].shadowSpriteIdPrimary = MAX_SPRITES;
            gBattleSpritesDataPtr->healthBoxesData[i].shadowSpriteIdSecondary = MAX_SPRITES;
        }
    }
    else
    {
        {
            struct CompressedSpriteSheet shadowSheet = GetEnemyShadowSheet();
            LoadCompressedSpriteSheet(&shadowSheet);
        }

        // initialize shadow sprite ids
        for (i = 0; i < gBattlersCount; i++)
        {
            gBattleSpritesDataPtr->healthBoxesData[i].shadowSpriteIdPrimary = MAX_SPRITES;
        }
    }

    battler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
    CreateEnemyShadowSprite(battler);

    if (IsDoubleBattle())
    {
        battler = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
        CreateEnemyShadowSprite(battler);
    }
}

void SpriteCB_EnemyShadow(struct Sprite *shadowSprite)
{
    if (gBattleSpritesDataPtr == NULL)
    {
        shadowSprite->callback = SpriteCB_SetInvisible;
        return;
    }

    bool8 invisible = FALSE;
    enum BattlerId battler = shadowSprite->tBattlerId;
    struct Sprite *battlerSprite = &gSprites[gBattlerSpriteIds[battler]];
    u16 transformSpecies = SanitizeSpeciesId(gBattleSpritesDataPtr->battlerData[battler].transformSpecies);

    if (!battlerSprite->inUse || !IsBattlerSpritePresent(battler))
    {
        shadowSprite->callback = SpriteCB_SetInvisible;
        return;
    }

    s8 xOffset = 0, UNUSED yOffset = 0, size = SHADOW_SIZE_S;
    if (gAnimScriptActive || battlerSprite->invisible)
    {
        invisible = TRUE;
    }
    else if (transformSpecies != SPECIES_NONE)
    {
        xOffset = gSpeciesInfo[transformSpecies].enemyShadowXOffset;
        yOffset = gSpeciesInfo[transformSpecies].enemyShadowYOffset + 16;
        size = gSpeciesInfo[transformSpecies].enemyShadowSize;

        if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4)
            xOffset += (shadowSprite->tSpriteSide == SPRITE_SIDE_LEFT ? -16 : 16);

        invisible = (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
                  ? gSpeciesInfo[transformSpecies].suppressEnemyShadow
                  : gSpeciesInfo[transformSpecies].enemyMonElevation == 0;
    }
    else if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
    {
        u16 species = GetBattlerVisualSpecies(battler);
        xOffset = gSpeciesInfo[species].enemyShadowXOffset + (shadowSprite->tSpriteSide == SPRITE_SIDE_LEFT ? -16 : 16);
        yOffset = gSpeciesInfo[species].enemyShadowYOffset + 16;
        size = gSpeciesInfo[species].enemyShadowSize;
    }

    if (gBattleSpritesDataPtr->battlerData[battler].behindSubstitute)
        invisible = TRUE;

    shadowSprite->x = battlerSprite->x + xOffset;
    shadowSprite->x2 = battlerSprite->x2;
    shadowSprite->invisible = invisible;

    if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
    {
        shadowSprite->oam.tileNum = shadowSprite->tBaseTileNum + (8 * size);
        shadowSprite->y = battlerSprite->y + yOffset;
    }
}

#undef tBattlerId

void SpriteCB_SetInvisible(struct Sprite *sprite)
{
    sprite->invisible = TRUE;
}

void SetBattlerShadowSpriteCallback(enum BattlerId battler, u16 species)
{
    if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
    {
        if (IsOnPlayerSide(battler) || gBattleScripting.monCaught)
        {
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_SetInvisible;
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary].callback = SpriteCB_SetInvisible;
            return;
        }

        if (gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary >= MAX_SPRITES
            || gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary >= MAX_SPRITES)
            return;

        if (gBattleSpritesDataPtr->battlerData[battler].transformSpecies != SPECIES_NONE)
            species = gBattleSpritesDataPtr->battlerData[battler].transformSpecies;

        if (gSpeciesInfo[SanitizeSpeciesId(species)].suppressEnemyShadow == FALSE)
        {
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_EnemyShadow;
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary].callback = SpriteCB_EnemyShadow;
        }
        else
        {
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_SetInvisible;
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary].callback = SpriteCB_SetInvisible;
        }
    }
    else
    {
        if (IsOnPlayerSide(battler) || gBattleScripting.monCaught)
        {
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_SetInvisible;
            return;
        }

        if (gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary >= MAX_SPRITES)
            return;

        if (gBattleSpritesDataPtr->battlerData[battler].transformSpecies != SPECIES_NONE)
            species = gBattleSpritesDataPtr->battlerData[battler].transformSpecies;

        if (gSpeciesInfo[SanitizeSpeciesId(species)].enemyMonElevation != 0)
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_EnemyShadow;
        else
            gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_SetInvisible;
    }
}

void HideBattlerShadowSprite(enum BattlerId battler)
{
    gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdPrimary].callback = SpriteCB_SetInvisible;
    if (B_ENEMY_MON_SHADOW_STYLE >= GEN_4 && P_GBA_STYLE_SPECIES_GFX == FALSE)
        gSprites[gBattleSpritesDataPtr->healthBoxesData[battler].shadowSpriteIdSecondary].callback = SpriteCB_SetInvisible;
}

// Color the background tiles surrounding the action selection and move windows
void FillAroundBattleWindows(void)
{
    u16 *vramPtr = (u16 *)(VRAM + 0x240);
    s32 i;
    s32 j;

    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 16; j++)
        {
            if (!(*vramPtr & 0xF000))
                *vramPtr |= 0xF000;
            if (!(*vramPtr & 0x0F00))
                *vramPtr |= 0x0F00;
            if (!(*vramPtr & 0x00F0))
                *vramPtr |= 0x00F0;
            if (!(*vramPtr & 0x000F))
                *vramPtr |= 0x000F;
            vramPtr++;
        }
    }
}

void ClearTemporarySpeciesSpriteData(enum BattlerId battler, bool32 dontClearTransform, bool32 dontClearSubstitute)
{
    if (!dontClearTransform)
        gBattleSpritesDataPtr->battlerData[battler].transformSpecies = SPECIES_NONE;
    if (!dontClearSubstitute)
        ClearBehindSubstituteBit(battler);
}

void AllocateMonSpritesGfx(void)
{
    u8 i = 0, j;

    gMonSpritesGfxPtr = NULL;
    gMonSpritesGfxPtr = AllocZeroed(sizeof(*gMonSpritesGfxPtr));
    gMonSpritesGfxPtr->firstDecompressed = AllocZeroed(MON_PIC_SIZE * 4 * MAX_BATTLERS_COUNT);

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        gMonSpritesGfxPtr->spritesGfx[i] = gMonSpritesGfxPtr->firstDecompressed + (i * MON_PIC_SIZE * 4);
        gMonSpritesGfxPtr->templates[i] = gBattlerSpriteTemplates[i];

        for (j = 0; j < MAX_MON_PIC_FRAMES; j++)
        {
            if (gMonSpritesGfxPtr->spritesGfx[i])
            {
                gMonSpritesGfxPtr->frameImages[i][j].data = gMonSpritesGfxPtr->spritesGfx[i] + (j * MON_PIC_SIZE);
                gMonSpritesGfxPtr->frameImages[i][j].size = MON_PIC_SIZE;
            }
        }

        gMonSpritesGfxPtr->templates[i].images = gMonSpritesGfxPtr->frameImages[i];
    }

    gMonSpritesGfxPtr->barFontGfx = AllocZeroed(0x1000);
}

void FreeMonSpritesGfx(void)
{
    if (gMonSpritesGfxPtr == NULL)
        return;

    TRY_FREE_AND_SET_NULL(gMonSpritesGfxPtr->buffer);
    FREE_AND_SET_NULL(gMonSpritesGfxPtr->barFontGfx);
    FREE_AND_SET_NULL(gMonSpritesGfxPtr->firstDecompressed);
    gMonSpritesGfxPtr->spritesGfx[B_POSITION_PLAYER_LEFT] = NULL;
    gMonSpritesGfxPtr->spritesGfx[B_POSITION_OPPONENT_LEFT] = NULL;
    gMonSpritesGfxPtr->spritesGfx[B_POSITION_PLAYER_RIGHT] = NULL;
    gMonSpritesGfxPtr->spritesGfx[B_POSITION_OPPONENT_RIGHT] = NULL;
    FREE_AND_SET_NULL(gMonSpritesGfxPtr);
}

bool32 ShouldPlayNormalMonCry(struct Pokemon *mon)
{
    s16 hp, maxHP;
    s32 barLevel;

    if (GetMonData(mon, MON_DATA_STATUS) & (STATUS1_ANY | STATUS1_TOXIC_COUNTER))
        return FALSE;

    hp = GetMonData(mon, MON_DATA_HP);
    maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    barLevel = GetHPBarLevel(hp, maxHP);
    if (barLevel <= HP_BAR_YELLOW)
        return FALSE;

    return TRUE;
}

void DecompressGhostFrontPic(u32 battler)
{
    u16 palOffset;
    enum BattlerPosition position = GetBattlerPosition(battler);

    DecompressDataWithHeaderWram(gGhostFrontPic, gMonSpritesGfxPtr->spritesGfx[position]);
    palOffset = OBJ_PLTT_ID(battler);
    LoadPalette(gGhostPalette, palOffset, PLTT_SIZE_4BPP);
    LoadPalette(gGhostPalette, BG_PLTT_ID(8) + BG_PLTT_ID(battler), PLTT_SIZE_4BPP);
}
