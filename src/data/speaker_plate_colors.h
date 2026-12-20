// Hasep (#213, open-issues-2 D4): name plate body color per trainer class.
// Only a trainer's own name gets it (field_name_box.c, GetSpeakerTrainer):
// passers-by, roles and named characters keep the theme's plate color.
// Story classes (Leaders, Elite Four, Champion, rival, Rocket Admins,
// Frontier Brains, professor) have no entry on purpose: before the battle
// they speak under their own name (SP_NAME_*, theme color), and a class
// color after it would change the plate mid-conversation.
// One color for light and dark themes; the glyph is picked for contrast on
// it (SetPlateColors). Every color below reads at 4.5:1 or more with the
// glyph it gets (white, or the plate's dark border on the light ones).
// Table chosen by the user from rendered plates (open-issues-2 phase 12).
#define PLATE_COLOR_SET 0x8000
#define PLATE_COLOR(r, g, b) (RGB(r, g, b) | PLATE_COLOR_SET)

static const u16 sPlateClassColors[TRAINER_CLASS_COUNT] =
{
    // Water
    [TRAINER_CLASS_SWIMMER_M_HNS]     = PLATE_COLOR(2, 13, 18),
    [TRAINER_CLASS_SWIMMER_F_HNS]     = PLATE_COLOR(2, 13, 18),
    [TRAINER_CLASS_TUBER_M]           = PLATE_COLOR(2, 13, 18),
    [TRAINER_CLASS_FISHERMAN_HNS]     = PLATE_COLOR(3, 10, 13),
    [TRAINER_CLASS_SAILOR_HNS]        = PLATE_COLOR(4, 7, 17),
    // Outdoors
    [TRAINER_CLASS_HIKER_HNS]         = PLATE_COLOR(15, 9, 4),
    [TRAINER_CLASS_CAMPER_HNS]        = PLATE_COLOR(6, 15, 5),
    [TRAINER_CLASS_PICNICKER_HNS]     = PLATE_COLOR(6, 15, 5),
    [TRAINER_CLASS_SKIER_HNS]         = PLATE_COLOR(22, 27, 31), // dark glyph
    [TRAINER_CLASS_BUG_CATCHER_HNS]   = PLATE_COLOR(11, 15, 2),
    [TRAINER_CLASS_BIRD_KEEPER_HNS]   = PLATE_COLOR(8, 14, 25),
    // Kids
    [TRAINER_CLASS_YOUNGSTER_HNS]     = PLATE_COLOR(24, 10, 2),
    [TRAINER_CLASS_LASS_HNS]          = PLATE_COLOR(24, 8, 16),
    [TRAINER_CLASS_SCHOOL_KID_HNS]    = PLATE_COLOR(6, 11, 21),
    [TRAINER_CLASS_TWINS_HNS]         = PLATE_COLOR(31, 20, 26), // dark glyph
    // Fighters
    [TRAINER_CLASS_BLACK_BELT_HNS]    = PLATE_COLOR(20, 5, 4),
    [TRAINER_CLASS_BATTLE_GIRL_HNS]   = PLATE_COLOR(20, 5, 4),
    [TRAINER_CLASS_COOLTRAINER_HNS]   = PLATE_COLOR(2, 16, 12),
    [TRAINER_CLASS_DRAGON_TAMER_HNS]  = PLATE_COLOR(15, 3, 20),
    // Mystics
    [TRAINER_CLASS_SAGE_HNS]          = PLATE_COLOR(13, 11, 8),
    [TRAINER_CLASS_PSYCHIC_HNS]       = PLATE_COLOR(22, 5, 18),
    [TRAINER_CLASS_PSYCHIC_M_HNS]     = PLATE_COLOR(22, 5, 18),
    [TRAINER_CLASS_HEX_MANIAC_HNS]    = PLATE_COLOR(11, 4, 14),
    [TRAINER_CLASS_KIMONO_GIRL_HNS]   = PLATE_COLOR(24, 5, 9),
    // Enthusiasts
    [TRAINER_CLASS_POKEMANIAC_HNS]    = PLATE_COLOR(18, 6, 20),
    [TRAINER_CLASS_SUPER_NERD_HNS]    = PLATE_COLOR(9, 12, 14),
    [TRAINER_CLASS_POKEFAN_HNS]       = PLATE_COLOR(22, 10, 16),
    [TRAINER_CLASS_COLLECTOR_HNS]     = PLATE_COLOR(18, 13, 3),
    // Elegant
    [TRAINER_CLASS_BEAUTY_HNS]        = PLATE_COLOR(25, 8, 14),
    [TRAINER_CLASS_PARASOL_LADY_HNS]  = PLATE_COLOR(25, 21, 31), // dark glyph
    [TRAINER_CLASS_GENTLEMAN_HNS]     = PLATE_COLOR(5, 6, 14),
    [TRAINER_CLASS_YOUNG_COUPLE_HNS]  = PLATE_COLOR(24, 9, 11),
    // Tough
    [TRAINER_CLASS_BIKER_HNS]         = PLATE_COLOR(7, 7, 8),
    [TRAINER_CLASS_BURGLAR_HNS]       = PLATE_COLOR(11, 11, 11),
    [TRAINER_CLASS_TEAM_ROCKET_HNS]   = PLATE_COLOR(17, 2, 3),
    [TRAINER_CLASS_FIREBREATHER_HNS]  = PLATE_COLOR(26, 8, 2),
    [TRAINER_CLASS_JUGGLER_HNS]       = PLATE_COLOR(18, 6, 24),
    // Others
    [TRAINER_CLASS_OFFICER_HNS]       = PLATE_COLOR(4, 8, 20),
    [TRAINER_CLASS_GUITARIST_HNS]     = PLATE_COLOR(21, 11, 3),
    [TRAINER_CLASS_EXPERT_HNS]        = PLATE_COLOR(14, 10, 6),
    [TRAINER_CLASS_MYSTERY_MAN_HNS]   = PLATE_COLOR(6, 6, 6),
};
