// Hasep (speaker-names): the role shown in the name box of a passer-by,
// by the look (graphicsId) of the object the player talked to. A look that is
// not here (Poke Balls, trees, Pokemon, characters with their own setspeaker)
// gets no box. Phase 1 holds a few test roles; phase 2 generates the full
// table from the map.json files.
struct SpeakerRole
{
    u16 graphicsId;
    const u8 *role;
};

static const struct SpeakerRole sSpeakerRoles[] =
{
    { OBJ_EVENT_GFX_FISHERMAN_HNS,   COMPOUND_STRING("FISHERMAN") },
    { OBJ_EVENT_GFX_LASS_HNS,        COMPOUND_STRING("LASS") },
    { OBJ_EVENT_GFX_YOUNGSTER_HNS,   COMPOUND_STRING("YOUNGSTER") },
    { OBJ_EVENT_GFX_OLD_MAN_HNS,     COMPOUND_STRING("OLD MAN") },
    { OBJ_EVENT_GFX_SCIENTIST_M_HNS, COMPOUND_STRING("SCIENTIST") },
    { OBJ_EVENT_GFX_BUG_CATCHER_HNS, COMPOUND_STRING("BUG CATCHER") },
};
