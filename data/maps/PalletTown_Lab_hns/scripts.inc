PalletTown_Lab_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_Lab_OnTransition
	.byte 0

PalletTown_Lab_OnTransition::
	call TCloner_EventScript_UpdateNpcs
	end

PalletTown_Lab_EventScript_Oak::
	lock
	faceplayer
	call_if_unset FLAG_SYS_NATIONAL_DEX, PalletTown_Lab_EventScript_OakGiveNatDex_ForPlaytesters
	call PalletTown_Lab_EventScript_OakStarters
	e4questgoto E4_AGATHA, E4_STATE_NEW, EliteFour_EventScript_OakStory
	goto_if_eq VAR_PALLETTOWN_LABSTATE, 1, PalletTown_Lab_EventScript_OakBadgeCheck
	goto_if_eq VAR_PALLETTOWN_LABSTATE, 2, PalletTown_Lab_EventScript_OakDex
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakWelcomeKanto, MSGBOX_DEFAULT
	msgbox PalletTown_Lab_Text_OakLabGoodbye, MSGBOX_DEFAULT
	setvar VAR_PALLETTOWN_LABSTATE, 1
	goto_if_ge VAR_NUM_BADGES, 16, PalletTown_Lab_EventScript_OakBadgeCheck
	closemessage
	release
	end

@ Side quest D, Oak's Starters (docs/plans/side-quests.md): after the
@ challenges of Red's Path he tells a story and offers a starter. A call, so
@ the usual talk goes on afterwards, whatever the answer was. Texts: the
@ user's story (new_quests.md section 2), English wording to be approved (D1).
PalletTown_Lab_EventScript_OakStarters::
	special Oak_GetScriptState
	goto_if_eq VAR_RESULT, OAK_STATE_NEW, PalletTown_Lab_EventScript_OakStartersOffer
	goto_if_eq VAR_RESULT, OAK_STATE_READY, PalletTown_Lab_EventScript_OakStartersOffer
	return

PalletTown_Lab_EventScript_OakStartersOffer::
	switch VAR_0x8004
	case OAK_PART_BULBASAUR, PalletTown_Lab_EventScript_OakBulbasaur
	case OAK_PART_SQUIRTLE, PalletTown_Lab_EventScript_OakSquirtle
	case OAK_PART_CHARMANDER, PalletTown_Lab_EventScript_OakCharmander
	return

PalletTown_Lab_EventScript_OakBulbasaur::
	goto_if_eq VAR_0x8005, TRUE, PalletTown_Lab_EventScript_OakBulbasaurAsk
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakBulbasaurStory, MSGBOX_DEFAULT
	special Oak_MarkStoryTold
	questadded QUEST_OAK_STARTERS
PalletTown_Lab_EventScript_OakBulbasaurAsk::
	msgbox PalletTown_Lab_Text_OakBulbasaurAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PalletTown_Lab_EventScript_OakGiveStarter
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakStarterNo, MSGBOX_DEFAULT
	return

PalletTown_Lab_EventScript_OakSquirtle::
	goto_if_eq VAR_0x8005, TRUE, PalletTown_Lab_EventScript_OakSquirtleAsk
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakSquirtleStory, MSGBOX_DEFAULT
	special Oak_MarkStoryTold
PalletTown_Lab_EventScript_OakSquirtleAsk::
	msgbox PalletTown_Lab_Text_OakSquirtleAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PalletTown_Lab_EventScript_OakGiveStarter
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakStarterNo, MSGBOX_DEFAULT
	return

PalletTown_Lab_EventScript_OakCharmander::
	goto_if_eq VAR_0x8005, TRUE, PalletTown_Lab_EventScript_OakCharmanderAsk
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakCharmanderStory, MSGBOX_DEFAULT
	special Oak_MarkStoryTold
PalletTown_Lab_EventScript_OakCharmanderAsk::
	msgbox PalletTown_Lab_Text_OakCharmanderAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PalletTown_Lab_EventScript_OakGiveStarter
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakStarterNo, MSGBOX_DEFAULT
	return

@ With a full party the starter goes to the PC, like the Eevee of side quest C.
PalletTown_Lab_EventScript_OakGiveStarter::
	special Oak_GiveStarter
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, PalletTown_Lab_EventScript_OakStarterNoRoom
	@ msgbox leaves its own value in VAR_RESULT, which GiftMon reads.
	copyvar VAR_0x8006, VAR_RESULT
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakStarterThanks, MSGBOX_DEFAULT
	copyvar VAR_RESULT, VAR_0x8006
	call Common_EventScript_GiftMon
	return

@ Party and every PC box full: nothing given, he offers it again next time.
PalletTown_Lab_EventScript_OakStarterNoRoom::
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakStarterNoRoom, MSGBOX_DEFAULT
	return

PalletTown_Lab_EventScript_OakGiveNatDex_ForPlaytesters::
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	return

PalletTown_Lab_EventScript_OakBadgeCheck::
	goto_if_ge VAR_NUM_BADGES, 16, PalletTown_Lab_EventScript_Oak16Badges
	goto_if_ge VAR_NUM_BADGES, 9, PalletTown_Lab_EventScript_Oak9Badges
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakNoKantoBadges, MSGBOX_DEFAULT
	closemessage
	release
	end

PalletTown_Lab_EventScript_Oak16Badges::
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakOpenMtSilver, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_INDIGOJUNCTION_HIDE_SILVER_GUARD
	setvar VAR_ROUTE28_SCIENTIST, 1
	setvar VAR_PALLETTOWN_LABSTATE, 2
	call_if_unset FLAG_IS_KANTO_CHAMPION, PalletTown_Lab_EventScript_OakKantoLeague
	release
	end

PalletTown_Lab_EventScript_OakKantoLeague::
	msgbox PalletTown_Lab_Text_OakOpenIndigoPlateau, MSGBOX_DEFAULT
	closemessage
	return

PalletTown_Lab_EventScript_Oak9Badges::
	setspeaker SP_NAME_OAK
	msgbox PalletTown_Lab_Text_OakYesKantoBadges, MSGBOX_DEFAULT
	closemessage
	release
	end

PalletTown_Lab_EventScript_OakDex::
	msgbox PalletTown_Lab_Text_OakLabDexCheck, MSGBOX_DEFAULT
	closemessage
	release
	end

PalletTown_Lab_EventScript_Assistant1::
	msgbox PalletTown_Lab_Text_OaksAssistant1, MSGBOX_NPC
	end

PalletTown_Lab_EventScript_Assistant2::
	msgbox PalletTown_Lab_Text_OaksAssistant2, MSGBOX_NPC
	end

PalletTown_Lab_EventScript_Assistant3::
	msgbox PalletTown_Lab_Text_OaksAssistant3, MSGBOX_NPC
	end

PalletTown_Lab_EventScript_PC::
	msgbox PalletTown_Lab_Text_OaksLabPC, MSGBOX_SIGN
	end

PalletTown_Lab_Text_OakBulbasaurStory:
	.string "Ah, {PLAYER}! I have a story\n"
	.string "about RED for you.\p"
	.string "When RED became KANTO's CHAMPION,\n"
	.string "he asked me to look after the\l"
	.string "last starter left: BULBASAUR.\p"
	.string "Years later, with only the LEAGUE\n"
	.string "left to beat, it had become a\l"
	.string "VENUSAUR. RED told me it was very\l"
	.string "attached to VIRIDIAN FOREST.\p"
	.string "I answered there had never been\n"
	.string "any BULBASAUR in that place.\p"
	.string "Much later I sent an assistant\n"
	.string "there, and he found a colony of\l"
	.string "BULBASAUR, surely descendants of\l"
	.string "RED's VENUSAUR.\p"
	.string "One of them was hurt in a fight\n"
	.string "with a PIDGEY.$"

PalletTown_Lab_Text_OakBulbasaurAsk:
	.string "Would you take care of that\n"
	.string "BULBASAUR?$"

PalletTown_Lab_Text_OakSquirtleStory:
	.string "{PLAYER}, I remembered another\n"
	.string "story about RED.\p"
	.string "He once fought a gang of\n"
	.string "rough trainers who mistreated\l"
	.string "their POKéMON.\p"
	.string "I had my own troubles with that\n"
	.string "gang in LAVENDER TOWN when I was\l"
	.string "young. I chased them all the way\l"
	.string "to the other side of CERULEAN.\p"
	.string "Fleeing, they dropped a POKé BALL\n"
	.string "with a SQUIRTLE inside, badly\l"
	.string "hurt.\p"
	.string "I called the authorities and, in\n"
	.string "the meantime, gave it to RED.\p"
	.string "He cared for it until it became\n"
	.string "a BLASTOISE, which in turn had a\l"
	.string "SQUIRTLE and entrusted it to me.\p"
	.string "That SQUIRTLE now waits for a\n"
	.string "TRAINER who can keep up with it.$"

PalletTown_Lab_Text_OakSquirtleAsk:
	.string "Would you be that TRAINER?$"

PalletTown_Lab_Text_OakCharmanderStory:
	.string "{PLAYER}, tell me: what was\n"
	.string "your first POKéMON?\p"
	.string "It reminds me of the day I gave\n"
	.string "CHARMANDER to RED.\p"
	.string "After winning the LEAGUE, RED set\n"
	.string "off for CINNABAR ISLAND to help\l"
	.string "after the volcano erupted.\p"
	.string "While he helped the people, his\n"
	.string "CHARIZARD found a CHARMANDER\l"
	.string "in the rubble and saved it.\p"
	.string "Nobody claimed it, so RED thought\n"
	.string "it was wild and brought it to me\l"
	.string "to be looked after.\p"
	.string "It has regained its strength and\n"
	.string "now looks for a TRAINER to help\l"
	.string "it become a CHARIZARD.$"

PalletTown_Lab_Text_OakCharmanderAsk:
	.string "Would you be that TRAINER?$"

PalletTown_Lab_Text_OakStarterNo:
	.string "I see. Come back whenever\n"
	.string "you change your mind.$"

PalletTown_Lab_Text_OakStarterNoRoom:
	.string "Oh! Your party and your PC\n"
	.string "are full. Make some room and come\l"
	.string "back to see me.$"

PalletTown_Lab_Text_OakStarterThanks:
	.string "Thank you, {PLAYER}!\n"
	.string "Take good care of it.$"

PalletTown_Lab_Text_OakLabDexCheck:
	.string "How is your POKéDEX coming?$"

PalletTown_Lab_Text_OakWelcomeKanto:
	.string "Ah, {PLAYER}!\n"
	.string "It's good of you to come all this\l"
	.string "way to KANTO.\p"
	.string "What do you think of the trainers\n"
	.string "out here? Pretty tough, huh?$"

PalletTown_Lab_Text_OakLabGoodbye:
	.string "If you're in the area, I hope you\n"
	.string "come visit again.$"

PalletTown_Lab_Text_OakOpenMtSilver:
	.string "Wow! That's excellent!\p"
	.string "You collected the BADGES of GYMS\n"
	.string "in KANTO. Well done!\p"
	.string "I was right in my assessment of\n"
	.string "you.\p"
	.string "Tell you what, {PLAYER}. I'll make\n"
	.string "arrangements so that you can go\l"
	.string "to MT.SILVER.\p"
	.string "MT.SILVER is a big mountain that\n"
	.string "is home to many wild POKéMON.\p"
	.string "It's too dangerous for your average\n"
	.string "trainer, so it's off limits. But\l"
	.string "we can make an exception in your\l"
	.string "case, {PLAYER}.\p"
	.string "Go up to INDIGO PLATEAU. You can\n"
	.string "reach MT.SILVER from there.$"

PalletTown_Lab_Text_OakOpenIndigoPlateau:
	.string "Oh, and speaking of the INDIGO\n"
	.string "PLATEAU, now that you've earned\l"
	.string "16 badges, the KANTO LEAGUE\l"
	.string "will be ready to accept\l"
	.string "your challenge once again.\p"
	.string "But be warned, LANCE and his\n"
	.string "ELITE FOUR won't go easy on you\l"
	.string "this time.\p"
	.string "Good luck, {PLAYER}!$"

PalletTown_Lab_Text_OakNoKantoBadges:
	.string "Hmm? You're not collecting\n"
	.string "KANTO GYM BADGES?\p"
	.string "The GYM LEADERS in KANTO are as\n"
	.string "tough as any you battled in JOHTO.\p"
	.string "I recommend that you challenge them.$"

PalletTown_Lab_Text_OakYesKantoBadges:
	.string "Ah, you're collecting KANTO\n"
	.string "GYM BADGES.\p"
	.string "I imagine that it's hard, but the\n"
	.string "experience is sure to help you.\p"
	.string "Come see me when you get them all.\p"
	.string "I'll have a gift for you.\p"
	.string "Keep trying hard, {PLAYER}!$"

PalletTown_Lab_Text_OaksAssistant1:
	.string "The PROF's POKéMON TALK radio\n"
	.string "program isn't aired here in KANTO.\p"
	.string "It's a shame--I'd like to hear it.$"

PalletTown_Lab_Text_OaksAssistant2:
	.string "Thanks to your work on the POKéDEX,\n"
	.string "the PROF's research is coming along\l"
	.string "great.$"

PalletTown_Lab_Text_OaksAssistant3:
	.string "Don't tell anyone, but PROF.OAK'S\n"
	.string "POKéMON TALK isn't a live broadcast.$"

PalletTown_Lab_Text_OaksLabPC:
	.string "There's an e-mail message on the PC.\p"
	.string "…\p"
	.string "PROF.OAK, how is your research\n"
	.string "coming along?\p"
	.string "I'm still plugging away.\p"
	.string "I heard rumors that {PLAYER} is\n"
	.string "getting quite a reputation.\p"
	.string "I'm delighted to hear that.\p"
	.string "ELM in NEW BARK TOWN 8-)$"
