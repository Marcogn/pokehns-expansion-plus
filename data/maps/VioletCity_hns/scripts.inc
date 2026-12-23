VioletCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VioletCity_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, VioletCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

VioletCity_OnFrame::
	map_script_2 VAR_VIOLET_CITY_KIMONO_GIRL, 1, VioletCity_EventScript_Kimono_Girl
	map_script_2 VAR_VIOLET_CITY_STATE, 3, VioletCity_EventScript_ElmCall_Trigger
	.2byte 0

VioletCity_OnTransition::
	callnative SetTimeBasedEncounters
	end

VioletCity_EventScript_Trigger::
	@LOCAL FLAGHEAP
	clearflag FLAG_RECEIVED_TOGEPI_EGG
	clearflag FLAG_VIOLET_NPC_TRADE_COMPLETED
	clearflag FLAG_HIDE_SPROUT_TOWER_SILVER
	clearflag FLAG_HIDE_JOHTO_GYM_LEADERS
	clearflag FLAG_HOOH_BROUGHT
	clearflag FLAG_OMANYTE_BROUGHT
	clearflag FLAG_AERODACTYL_BROUGHT
	clearflag FLAG_KABUTO_BROUGHT
	clearflag FLAG_HIDE_SUDOWOODO
	clearflag FLAG_GOT_HARD_STONE
	clearflag FLAG_GOT_POISON_BARB
	clearflag FLAG_HIDE_UNION_CAVE_LAPRAS
	clearflag FLAG_GOT_BLACK_GLASSES
	
	setvar VAR_SLOWPOKE_TAIL, 0
	setvar VAR_VIOLET_CITY_KIMONO_GIRL, 0
	setvar VAR_RUINSOFALPH_STATE, 0
	
	setflag FLAG_ITEM_GS_BALL
	setflag FLAG_ITEM_DOME_FOSSIL
	setflag FLAG_ITEM_HELIX_FOSSIL
	setflag FLAG_ITEM_OLD_AMBER
	setflag FLAG_HIDE_TRAINER_SCHOOL_EARL
	setflag FLAG_HIDE_VIOLET_CITY_AIDE
	setflag FLAG_VISITED_VIOLET_CITY
	setflag FLAG_HIDE_VIOLET_CITY_KIMONO_GIRL
	
	setvar VAR_SPROUT_TOWER, 0
	setvar VAR_VIOLET_CITY_STATE, 1
	end

VioletCity_EventScript_Earl::
	lock
	faceplayer
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_Spin
	waitmovement 0
	faceplayer
	msgbox VioletCity_Text_EarlAsksIfYouBeatFalkner, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VioletCity_EventScript_EarlTrainerSchool
	msgbox VioletCity_Text_VeryNiceIndeed, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_EventScript_EarlTrainerSchool::
	msgbox VioletCity_Text_FollowEarl, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_HG_FOLLOW_ME_2, FALSE
	switch VAR_FACING
	case DIR_NORTH, VioletCity_EventScript_EarlTrainerSchoolSouth
	case DIR_WEST, VioletCity_EventScript_EarlTrainerSchoolEast
	release
	end

VioletCity_EventScript_EarlTrainerSchoolSouth::
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_South_Adjustment
	waitmovement 0
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_Spin
	applymovement OBJ_EVENT_ID_PLAYER, VioletCity_Movement_Player_South_Adjustment
	waitmovement 0
	waitmovement 0
	goto VioletCity_EventScript_EarlTrainerSchoolTransition
	release
	end

VioletCity_EventScript_EarlTrainerSchoolEast::
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_East_Adjustment
	applymovement OBJ_EVENT_ID_PLAYER, VioletCity_Movement_Player_East_Adjustment
	waitmovement 0
	waitmovement 0
	goto VioletCity_EventScript_EarlTrainerSchoolTransition
	release
	end

VioletCity_EventScript_EarlTrainerSchoolTransition:
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Walk_To_School
	applymovement OBJ_EVENT_ID_PLAYER, VioletCity_Movement_Walk_To_School
	waitmovement 0
	waitmovement 0
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_Spin
	waitmovement 0
	turnobject LOCALID_VIOLETCITY_EARL, DIR_WEST
	msgbox VioletCity_Text_HereTeacherIAm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLETCITY_EARL, VioletCity_Movement_Earl_Walk_Inside
	delay 20
	opendoor 39, 36
	waitdooranim
	waitmovement 0
	setflag FLAG_HIDE_VIOLET_CITY_EARL
	removeobject LOCALID_VIOLETCITY_EARL
	closedoor 39, 36
	waitdooranim
	clearflag FLAG_HIDE_TRAINER_SCHOOL_EARL
	fadedefaultbgm
	release
	end

VioletCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox VioletCity_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_EventScript_Boy::
	goto_if_set FLAG_IS_CHAMPION, VioletCity_EventScript_Boy_Champion
	lock
	faceplayer
	msgbox VioletCity_Text_Boy, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_EventScript_Gramps::
	goto_if_set FLAG_IS_CHAMPION, VioletCity_EventScript_Gramps_Champion
	lock
	faceplayer
	msgbox VioletCity_Text_Gramps, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_EventScript_Lass::
	lock
	faceplayer
	msgbox VioletCity_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_EventScript_Pichu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PICHU, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Pichu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_EventScript_Bellsprout::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BELLSPROUT, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Bellsprout, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_EventScript_Rattata::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RATTATA, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Rattata, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_EventScript_ElmCall_Trigger::
	lock
	setspeaker VioletCity_Text_ElmName
	pokenavcall VioletCity_Text_Elm_Call
	waitmessage
	delay 30
	clearflag FLAG_HIDE_VIOLET_CITY_AIDE
	setflag FLAG_HIDE_NEWBARKTOWN_LAB_AIDE
	setvar VAR_VIOLET_CITY_STATE, 4
	release
	end

VioletCity_EventScript_Kimono_Girl::
	lock
	playbgm MUS_HG_KIMONO_GIRL, FALSE
	playse SE_PIN
	applymovement LOCALID_VIOLET_KIMONO, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_VIOLET_KIMONO
	applymovement LOCALID_VIOLET_KIMONO, VioletCity_Movement_Kimono_Girl_1
	waitmovement 0
	msgbox VioletCity_Text_Kimono_Girl1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLET_KIMONO, VioletCity_Movement_Kimono_Girl_2
	waitmovement 0
	msgbox VioletCity_Text_Kimono_Girl2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLET_KIMONO, VioletCity_Movement_Kimono_Girl_3
	waitmovement 0
	msgbox VioletCity_Text_Kimono_Girl3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	applymovement LOCALID_VIOLET_KIMONO, VioletCity_Movement_Kimono_Girl_4
	waitmovement 0
	msgbox VioletCity_Text_Kimono_Girl4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLET_KIMONO, VioletCity_Movement_Kimono_Girl_5
	waitmovement 0
	fadedefaultbgm
	setvar VAR_VIOLET_CITY_KIMONO_GIRL, 2
	setflag FLAG_HIDE_VIOLET_CITY_KIMONO_GIRL
	removeobject LOCALID_VIOLET_KIMONO
	release
	end


VioletCity_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

VioletCity_EventScript_ItemPechaBerry::
	finditem ITEM_PECHA_BERRY
	end

VioletCity_EventScript_ItemHyperPotion::
	finditem ITEM_HYPER_POTION
	end

VioletCity_Movement_Earl_Spin:
	face_down
	face_right
	face_up
	face_left
	face_down
	face_right
	face_up
	face_left
	face_down
	face_right
	face_up
	face_left
	face_down
	step_end

VioletCity_Movement_Earl_East_Adjustment:
	walk_down
	walk_down
	walk_down
	walk_right
	step_end

VioletCity_Movement_Player_East_Adjustment:
	walk_down
	walk_down
	walk_left
	walk_down
	face_right
	step_end

VioletCity_Movement_Earl_South_Adjustment:
	walk_right
	walk_down
	walk_down
	walk_down
	face_right
	step_end

VioletCity_Movement_Player_South_Adjustment:
	walk_down
	walk_down
	step_end

VioletCity_Movement_Walk_To_School:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

VioletCity_Movement_Walk_To_School_Player:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Earl_Walk_Inside:
	walk_up
	walk_up
	step_end

VioletCity_Movement_Kimono_Girl_1:
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

VioletCity_Movement_Kimono_Girl_2:
	walk_up
	step_end

VioletCity_Movement_Kimono_Girl_3:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

VioletCity_Movement_Kimono_Girl_4:
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_up
	delay_8
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_up
	delay_8
	step_end

VioletCity_Movement_Kimono_Girl_5:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end	

VioletCity_EventScript_LiquidJustice::
	msgbox VioletCity_Text_LiquidJustice, MSGBOX_NPC
	end

VioletCity_EventScript_GymSign::
	msgbox VioletCity_Text_GymSign, MSGBOX_SIGN
	end

VioletCity_Text_LiquidJustice:
	.string "Look around!\p"
	.string "It's easy to see what POKéMON\n"
	.string "you can catch in an area without\l"
	.string "having to run around in tall\l"
	.string "grass all day!$"

VioletCity_Text_EarlAsksIfYouBeatFalkner:
	.string "Hello!\n"
	.string "You are trainer?\p"
	.string "Battle GYM LEADER,\n"
	.string "win you did?$"

VioletCity_Text_VeryNiceIndeed:
	.string "Ooh, la la!\n"
	.string "Very indeed nice!$"

VioletCity_Text_FollowEarl:
	.string "Is that so? Then study shall\n"
	.string "you! Follow me!$"

VioletCity_Text_HereTeacherIAm:
	.string "Here, teacher I am.\n"
	.string "Good it is you study here!$"

VioletCity_Text_Lass:
	.string "Ghosts are rumored to appear\n"
	.string "in SPROUT TOWER.\p"
	.string "They say that GHOST-type\n"
	.string "moves can bypass the defenses\p"
	.string "of tough POKéMON like ONIX\n"
	.string "and GEODUDE.$"

VioletCity_Text_Boy:
	.string "Hey, you're a POKéMON trainer?\p"
	.string "If you head to the ACADEMY,\n"
	.string "you might learn something new!$"

VioletCity_Text_Gramps:
	.string "FALKNER, from the VIOLET\n"
	.string "POKéMON GYM, is a fine trainer!\p"
	.string "He inherited his father's gym\n"
	.string "and has done a great job with\l"
	.string "it.$"

VioletCity_Text_Youngster:
	.string "I saw a wiggly tree up ahead!\p"
	.string "If you touch it, it squirms\n"
	.string "and dances! Cool!$"

VioletCity_Text_Sign:
	.string "VIOLET CITY\p"
	.string "The City of Nostalgic Scents$"

VioletCity_Text_GymSign:
	.string "VIOLET CITY POKéMON GYM\p"
	.string "LEADER: FALKNER, The Elegant\n"
	.string "Master of Flying POKéMON$"

VioletCity_Text_SproutTowerSign:
	.string "SPROUT TOWER\p"
	.string "Experience the Way of POKéMON$"

VioletCity_Text_EarlsAcademySign:
	.string "EARL'S POKéMON ACADEMY$"

VioletCity_Text_Pichu:
	.string "PICHU: Chuuuu!$"

VioletCity_Text_Bellsprout:
	.string "BELLSPROUT: Sprouuuut.$"

VioletCity_Text_Rattata:
	.string "RATTATA: RATTATARATTA!$"

VioletCity_Text_ElmName:
	.string "PROF.ELM$"

VioletCity_Text_Elm_Call:
	.string "Hello, {PLAYER}? We\n"
	.string "discovered something about the EGG!\p"
	.string "My assistant is at the POKéMON\n"
	.string "CENTER in VIOLET CITY.\p"
	.string "Could you talk to him?$"

VioletCity_Text_Kimono_Girl1:
.string "Me oh my...\n"
.string "That EGG must be...!$"

VioletCity_Text_Kimono_Girl2:
.string "I see...\p"
.string "So it was handed from MR. POKéMON\n"
.string "to PROF.ELM, then from \l"
.string "PROF.ELM to you.\p"
.string "Now I get it...$"

VioletCity_Text_Kimono_Girl3:
.string "That EGG is truly an important EGG.\p"
.string "Please do take good care of it\n"
.string "for me. Is that understood?$"

VioletCity_Text_Kimono_Girl4:
.string "I am counting on you.$"



@ ---- Side quest N: Alpha Hunter (docs/plans/overworld-catch.md, phase 14) ----
@ A camper by the road to Route 32. Every alpha caught counts, also before
@ meeting him; prizes in sAlphaHuntPrizes, state in VAR_SQ_ALPHA_HUNT, read
@ and written by the AlphaHunt_* specials (src/side_quests.c). Texts approved
@ by the user (07/12). giveitem writes gStringVar1 and 0x8006/7, so the
@ special is asked again after it.
VioletCity_EventScript_AlphaCamper::
	lock
	faceplayer
	special AlphaHunt_GetScriptState
	switch VAR_RESULT
	case ALPHA_HUNT_STATE_NEW, VioletCity_EventScript_AlphaHuntIntro
	case ALPHA_HUNT_STATE_ACTIVE, VioletCity_EventScript_AlphaHuntNotYet
	case ALPHA_HUNT_STATE_REWARD, VioletCity_EventScript_AlphaHuntPrize
	case ALPHA_HUNT_STATE_FINAL, VioletCity_EventScript_AlphaHuntFinal
	case ALPHA_HUNT_STATE_DONE, VioletCity_EventScript_AlphaHuntAfter
VioletCity_EventScript_AlphaHuntEnd::
	release
	end

VioletCity_EventScript_AlphaHuntIntro::
	msgbox VioletCity_Text_AlphaHuntIntro, MSGBOX_DEFAULT
	special AlphaHunt_Meet
	questadded QUEST_ALPHA_HUNT
	special AlphaHunt_GetScriptState
	goto_if_eq VAR_RESULT, ALPHA_HUNT_STATE_REWARD, VioletCity_EventScript_AlphaHuntPrize
	goto_if_eq VAR_RESULT, ALPHA_HUNT_STATE_FINAL, VioletCity_EventScript_AlphaHuntFinal
	goto_if_eq VAR_0x8007, FALSE, VioletCity_EventScript_AlphaHuntOff
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_EventScript_AlphaHuntNotYet::
	goto_if_eq VAR_0x8007, FALSE, VioletCity_EventScript_AlphaHuntOff
	msgbox VioletCity_Text_AlphaHuntNotYet, MSGBOX_DEFAULT
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_EventScript_AlphaHuntOff::
	msgbox VioletCity_Text_AlphaHuntOff, MSGBOX_DEFAULT
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_EventScript_AlphaHuntPrize::
	msgbox VioletCity_Text_AlphaHuntPrize, MSGBOX_DEFAULT
	special AlphaHunt_GetScriptState
	giveitem VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special AlphaHunt_MarkStepGiven
	special AlphaHunt_GetScriptState
	goto_if_eq VAR_RESULT, ALPHA_HUNT_STATE_REWARD, VioletCity_EventScript_AlphaHuntPrize
	goto_if_eq VAR_RESULT, ALPHA_HUNT_STATE_FINAL, VioletCity_EventScript_AlphaHuntFinal
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_EventScript_AlphaHuntFinal::
	msgbox VioletCity_Text_AlphaHuntFinal, MSGBOX_DEFAULT
	special AlphaHunt_GetScriptState
	giveitem VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special AlphaHunt_MarkStepGiven
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_EventScript_AlphaHuntAfter::
	msgbox VioletCity_Text_AlphaHuntAfter, MSGBOX_DEFAULT
	goto VioletCity_EventScript_AlphaHuntEnd

VioletCity_Text_AlphaHuntIntro:
	.string "Ever seen a wild POKéMON far\n"
	.string "bigger than the rest of its\l"
	.string "kind?\p"
	.string "We call them alphas.\p"
	.string "They hit harder, and until you're\n"
	.string "strong enough they shrug off\l"
	.string "any BALL.\p"
	.string "Catch alphas for my research and\n"
	.string "I'll reward you: at 1, 5, 10\l"
	.string "and 30!$"

VioletCity_Text_AlphaHuntNotYet:
	.string "Alphas you've caught: {STR_VAR_1}.\n"
	.string "Come back at {STR_VAR_2}!$"

VioletCity_Text_AlphaHuntOff:
	.string "Alphas only appear with\n"
	.string "OVERWORLD CATCH on.$"

VioletCity_Text_AlphaHuntPrize:
	.string "Alphas caught: {STR_VAR_1}!\n"
	.string "Here, you've earned this.$"

VioletCity_Text_AlphaHuntFinal:
	.string "Thirty alphas! Nobody has ever\n"
	.string "done that.\p"
	.string "Take my MASTER BALL!$"

VioletCity_Text_AlphaHuntAfter:
	.string "My alpha research is complete\n"
	.string "thanks to you!$"

VioletCity_EventScript_Gramps_Champion::
	msgbox VioletCity_Text_Gramps_Champion, MSGBOX_NPC
	end

VioletCity_Text_Gramps_Champion:
	.string "FALKNER told me about you.\p"
	.string "He says that losing to a future\n"
	.string "CHAMPION is nothing to hide.$"

VioletCity_EventScript_Boy_Champion::
	msgbox VioletCity_Text_Boy_Champion, MSGBOX_NPC
	end

VioletCity_Text_Boy_Champion:
	.string "You're the CHAMPION?\p"
	.string "Then the ACADEMY should ask you\n"
	.string "to teach a class!$"
