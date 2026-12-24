#ifndef GUARD_CATCH_PANEL_H
#define GUARD_CATCH_PANEL_H

#define CATCH_PANEL_NAME_LENGTH 20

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

#endif // GUARD_CATCH_PANEL_H
