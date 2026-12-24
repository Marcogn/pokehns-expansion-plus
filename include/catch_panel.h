#ifndef GUARD_CATCH_PANEL_H
#define GUARD_CATCH_PANEL_H

#define CATCH_PANEL_NAME_LENGTH 20

// The one BG palette the maps, the dialogues (15) and the frames (14) leave
// free, and that neither the time of day nor the weather tints
// (sBasePaletteColorMapTypes, field_weather.c).
#define CATCH_PANEL_PAL     13

// Entries of the panel's palette, as drawn in graphics/overworld_catch
enum
{
    PANEL_COLOR_TEXT = 1,
    PANEL_COLOR_TEXT_SHADOW,
    PANEL_COLOR_DOT,
    PANEL_COLOR_DOT_RIM,
    PANEL_COLOR_EDGE,
    PANEL_COLOR_RING,
    PANEL_COLOR_RING_LIGHT,
    PANEL_COLOR_INSIDE,
    PANEL_COLOR_TAB,
    PANEL_COLOR_OFF,        // the item wheel's rings that are not chosen
    PANEL_COLOR_OFF_LIGHT,
    PANEL_COLOR_COUNT
};

// What the selection panel shows. Compared byte by byte with what is on
// screen: clear it all before filling it in.
struct CatchPanelContent
{
    bool8 isMon;        // the Pokémon's side: a change of side slides the ball
    bool8 canScroll;    // the dots beside the ball
    u16 id;             // species or item, 0 = nothing in the ball
    u32 personality;
    u16 number;         // level or quantity, 0 = not shown
    u8 name[CATCH_PANEL_NAME_LENGTH + 1];
};

void CatchPanel_Show(const struct CatchPanelContent *content);
void CatchPanel_Hide(void);
void CatchPanel_LoadPalette(void);

#endif // GUARD_CATCH_PANEL_H
