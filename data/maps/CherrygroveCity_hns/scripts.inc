CherrygroveCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CherryGroveCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

CherryGroveCity_OnTransition::
	call CherrygroveCity_EventScript_AceTrainerVisibility
	callnative SetTimeBasedEncounters
	end

CherryGroveCity_EventScript_TriggerGent_Top::
	lock
	setflag FLAG_VISITED_CHERRYGROVE_CITY
	setflag FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE
	playse SE_PIN
	applymovement LOCALID_GUIDE_GENT, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_GUIDE_GENT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox CherrygroveCity_Text_GuideGentIntro, MSGBOX_YESNO
	waitmessage
	goto_if_eq VAR_RESULT, NO, CherryGroveCity_EventScript_TriggerGent_Cancel
	msgbox CherrygroveCity_Text_GuideGentTourStart, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Trigger_Top
	waitmovement 0 
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Trigger_Gent
	waitmovement 0 
	goto CherryGroveCity_EventScript_GentTour
	release
	end

CherryGroveCity_EventScript_TriggerGent_Mid::
	lock
	setflag FLAG_VISITED_CHERRYGROVE_CITY
	setflag FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE
	playse SE_PIN
	applymovement LOCALID_GUIDE_GENT, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_GUIDE_GENT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox CherrygroveCity_Text_GuideGentIntro, MSGBOX_YESNO
	waitmessage
	goto_if_eq VAR_RESULT, NO, CherryGroveCity_EventScript_TriggerGent_Cancel
	msgbox CherrygroveCity_Text_GuideGentTourStart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Trigger_Gent
	waitmovement 0 
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto CherryGroveCity_EventScript_GentTour
	release
	end

CherryGroveCity_EventScript_TriggerGent_Bottom::
	lock
	setflag FLAG_VISITED_CHERRYGROVE_CITY
	setflag FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE
	playse SE_PIN
	applymovement LOCALID_GUIDE_GENT, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_GUIDE_GENT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox CherrygroveCity_Text_GuideGentIntro, MSGBOX_YESNO
	waitmessage
	goto_if_eq VAR_RESULT, NO, CherryGroveCity_EventScript_TriggerGent_Cancel
	msgbox CherrygroveCity_Text_GuideGentTourStart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Trigger_Gent
	waitmovement 0 
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Trigger_Bottom
	waitmovement 0 
	goto CherryGroveCity_EventScript_GentTour
	release
	end

CherryGroveCity_EventScript_TriggerGent_Cancel::
	msgbox CherrygroveCity_Text_GuideGentDecline, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CHERRYGROVE_CITY_STATE, 1 @ CHANGE THIS TO 1 LATER
	release
	end

CherryGroveCity_EventScript_GentTour::
	playbgm MUS_HG_FOLLOW_ME_2, FALSE
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Pokecenter
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Pokecenter
	waitmovement 0
	waitmovement 0
	msgbox CherrygroveCity_Text_GuideGentPokecenter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Pokemart
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Pokemart
	waitmovement 0
	waitmovement 0
	msgbox CherrygroveCity_Text_GuideGentMart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Route30
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Route30
	waitmovement 0
	waitmovement 0
	msgbox CherrygroveCity_Text_GuideGentRoute30, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Sea
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Sea
	waitmovement 0
	waitmovement 0
	msgbox CherrygroveCity_Text_GuideGentSea, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_House_Gent
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_House_Player
	waitmovement 0
	waitmovement 0
	delay 20
	msgbox CherrygroveCity_Text_GuideGentMap, MSGBOX_DEFAULT
	closemessage

	applymovement LOCALID_GUIDE_GENT, CherryGroveCity_Movement_Gent_Leave
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 20
	opendoor 42, 14
	waitdooranim
	waitmovement 0
	removeobject LOCALID_GUIDE_GENT
	closedoor 42, 14
	waitdooranim
	
	clearflag FLAG_HIDE_CHERRYGROVE_GUIDE_GENT_HOUSE
	setflag FLAG_HIDE_GUIDE_GENT_CHERRYGROVE
	setvar VAR_CHERRYGROVE_CITY_STATE, 1
	fadedefaultbgm
	release
	end

CherryGroveCity_EventScript_Fisherman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_MYSTICWATER, CherryGroveCity_EventScript_Fisherman2
	msgbox CherrygroveCity_Text_MysticWaterGuyBefore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CherryGroveCity_EventScript_Fisherman2
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull 
	closemessage
	setflag FLAG_GOT_MYSTICWATER
	release
	end

CherryGroveCity_EventScript_Fisherman2::
	msgbox CherrygroveCity_Text_MysticWaterGuyAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CherryGroveCity_EventScript_Lass::
	goto_if_set FLAG_IS_CHAMPION, CherryGroveCity_EventScript_Lass_Champion
	lock
	faceplayer
	msgbox CherrygroveCity_Text_TeacherHaveMapCard, MSGBOX_DEFAULT
	closemessage
	release
	end

CherryGroveCity_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEDEX_GET, CherryGroveCity_EventScript_Boy2
	msgbox CherrygroveCity_Text_YoungsterNoPokedex, MSGBOX_DEFAULT
	closemessage
	release
	end

CherryGroveCity_EventScript_Boy2::
	msgbox CherrygroveCity_Text_YoungsterHavePokedex, MSGBOX_DEFAULT
	closemessage
	release
	end

CherryGroveCity_EventScript_Staryu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_STARYU, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Staryu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_EventScript_Corsola::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CORSOLA, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Corsola, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_EventScript_Krabby::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Krabby, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_EventScript_Sign::
	lock
	msgbox CherrygroveCity_Text_CitySign, MSGBOX_SIGN
	closemessage
	release
	end	

CherryGroveCity_EventScript_TriggerSilver_Top::
	lock
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Trigger_Silver_Top
	waitmovement 0
	goto CherryGroveCity_EventScript_TriggerSilver
	end

CherryGroveCity_EventScript_TriggerSilver_Bottom::
	lock
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Trigger_Silver_Bottom
	waitmovement 0
	goto CherryGroveCity_EventScript_TriggerSilver
	end

CherryGroveCity_EventScript_TriggerSilver::
	lock
	@ The rival does not give his name until he drops the TRAINER CARD.
	setspeaker SP_NAME_UNKNOWN
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	applymovement LOCALID_CHERRYGROVE_SILVER, CherryGroveCity_Movement_Silver_Enter
	waitmovement 0
	msgbox CherrygroveCity_Text_RivalSeen, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_STARTER_MON, 0, CherryGroveCity_Silver_Battle_Cyndaquil
	goto_if_eq VAR_STARTER_MON, 1, CherryGroveCity_Silver_Battle_Totodile
	goto_if_eq VAR_STARTER_MON, 2, CherryGroveCity_Silver_Battle_Chikorita
	release
	end

CherryGroveCity_Silver_Battle_Cyndaquil::
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_1_HNS, CherrygroveCity_Text_SilverWin
	goto CherryGroveCity_Silver_AfterBattle

CherryGroveCity_Silver_Battle_Totodile::
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_1_HNS, CherrygroveCity_Text_SilverWin
	goto CherryGroveCity_Silver_AfterBattle

CherryGroveCity_Silver_Battle_Chikorita::
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_1_HNS, CherrygroveCity_Text_SilverWin
	goto CherryGroveCity_Silver_AfterBattle

CherryGroveCity_Silver_AfterBattle::
	playbgm MUS_HG_RIVAL_EXIT, FALSE
	msgbox CherrygroveCity_Text_RivalAfter, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, CherryGroveCity_Movement_Silver_Leave1Player
	applymovement LOCALID_CHERRYGROVE_SILVER, CherryGroveCity_Movement_Silver_Leave1
	waitmovement 0
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_CHERRYGROVE_SILVER, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_CHERRYGROVE_SILVER
	turnobject LOCALID_CHERRYGROVE_SILVER, DIR_EAST
	delay 60
	turnobject LOCALID_CHERRYGROVE_SILVER, DIR_SOUTH
	delay 30
	applymovement LOCALID_CHERRYGROVE_SILVER, CherryGroveCity_Movement_Silver_Return
	waitmovement 0
	setspeaker SP_NAME_RIVAL
	msgbox CherrygroveCity_Text_RivalID, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHERRYGROVE_SILVER, CherryGroveCity_Movement_Silver_Leave2
	waitmovement 0
	removeobject LOCALID_CHERRYGROVE_SILVER
	setflag FLAG_HIDE_SILVER_CHERRYGROVE
	setvar VAR_CHERRYGROVE_CITY_STATE, 4
	fadedefaultbgm
	release
	end

CherrygroveCity_Text_GuideGentIntro:
	.string "You're a rookie trainer,\n"
	.string "aren't you? I can tell!\p"
	.string "That's OK! Everyone is a\n"
	.string "rookie at some point!\p"
	.string "If you'd like, I can teach\n"
	.string "you a few things.$"

CherrygroveCity_Text_GuideGentTourStart:
	.string "OK, then!\n"
	.string "Follow me!$"

CherrygroveCity_Text_GuideGentPokecenter:
	.string "This is a POKéMON CENTER.\p"
	.string "They heal your POKéMON in no\n"
	.string "time at all.\p"
	.string "You'll be relying on them a lot,\n"
	.string "so you better learn about them.$"

CherrygroveCity_Text_GuideGentMart:
	.string "This is a POKéMON MART.\p"
	.string "They sell BALLS for catching wild\n"
	.string "POKéMON and other useful items.$"

CherrygroveCity_Text_GuideGentRoute30:
	.string "ROUTE 30 is out this way.\p"
	.string "Trainers will be battling\n"
	.string "their prized POKéMON there.$"

CherrygroveCity_Text_GuideGentSea:
	.string "This is the sea, as you can see.\p"
	.string "Some POKéMON are found only in\n"
	.string "water.$"

CherrygroveCity_Text_GuideGentMap:
	.string "Here…\p"
	.string "It's my house! Thanks for\n"
	.string "your company.\p"
	.string "Oh, and if you're ever lost, check\n"
	.string "the MAP on your POKéGEAR!\p"
	.string "I wish you luck on your journey!$"

CherrygroveCity_Text_GuideGentDecline:
	.string "Oh… It's something I enjoy\n"
	.string "doing…\p"
	.string "Fine. Come see me whenever\n"
	.string "you like.$"

CherrygroveCity_Text_RivalSeen:
	.string "… … … … … … … …\p"
	.string "You got a POKéMON at the LAB.\p"
	.string "What a waste.\n"
	.string "A wimp like you.\p"
	.string "… … … … … … … …\p"
	.string "Don't you get what I'm saying?\n"
	.string "Well, I too, have a good POKéMON.\p"
	.string "I'll show you what I mean!$"

CherrygroveCity_Text_SilverWin:
	.string "Humph. Are you happy you won?$"

CherrygroveCity_Text_RivalAfter:
	.string "… … … … … … … …\p"
	.string "Do you want to know who I am?\p"
	.string "I'm going to be the world's\n"
	.string "greatest POKéMON trainer.$"

CherrygroveCity_Text_RivalID:
	.string "Give it back!\n"
	.string "That's my TRAINER CARD!\p"
	.string "Oh no!\n"
	.string "You saw my name...$"

CherrygroveCity_Text_TeacherHaveMapCard:
	.string "When you're with POKéMON,\n"
	.string "going anywhere is fun.$"

CherrygroveCity_Text_YoungsterNoPokedex:
	.string "MR. POKéMON's house is still\n"
	.string "farther up ahead.$"

CherrygroveCity_Text_YoungsterHavePokedex:
	.string "I battled the trainers on the\n"
	.string "road.\p"
	.string "My POKéMON lost. They're a\n"
	.string "mess! I must take them to a\l"
	.string "POKéMON CENTER.$"

CherrygroveCity_Text_MysticWaterGuyBefore:
	.string "A POKéMON I caught had an\n"
	.string "item.\p"
	.string "I think it's MYSTIC WATER.\p"
	.string "I don't need it, so do you\n"
	.string "want it?$"

CherrygroveCity_Text_MysticWaterGuyAfter:
	.string "Back to fishing for me, then.$"

CherrygroveCity_Text_CitySign:
	.string "CHERRYGROVE CITY\p"
	.string "The City of Cute, Fragrant\n"
	.string "Flowers$"

CherrygroveCity_Text_GuideGentsHouseSign:
	.string "GUIDE GENT'S HOUSE$"

CherryGroveCity_Text_Staryu:
	.string "STARYU: Yuuuuuuuu.$"

CherryGroveCity_Text_Corsola:
	.string "CORSOLA: Corsola! La!$"

CherryGroveCity_Text_Krabby:
	.string "KRABBY: KOOOOKEEE!$"

CherryGroveCity_Movement_Trigger_Gent:
	walk_down
	walk_left
	walk_down
	face_left
	step_end

CherryGroveCity_Movement_Trigger_Top:
	walk_down
	face_up
	step_end

CherryGroveCity_Movement_Trigger_Bottom:
	walk_up
	face_up
	step_end

CherryGroveCity_Movement_Pokecenter:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

CherryGroveCity_Movement_Pokemart:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherryGroveCity_Movement_Route30:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

CherryGroveCity_Movement_Sea:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

CherryGroveCity_Movement_House_Gent:
	walk_down
	walk_right
	walk_down
	walk_down
	walk_down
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
	face_up
	step_end

CherryGroveCity_Movement_House_Player:
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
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
	face_up
	step_end

CherryGroveCity_Movement_Gent_Leave:
	walk_up
	walk_up
	step_end

CherryGroveCity_Movement_Trigger_Silver_Top:
	walk_down
	face_right
	step_end

CherryGroveCity_Movement_Trigger_Silver_Bottom:
	walk_up
	face_right
	step_end

CherryGroveCity_Movement_Silver_Enter:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

CherryGroveCity_Movement_Silver_Leave1:
	delay_16
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

CherryGroveCity_Movement_Silver_Leave1Player:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	face_up
	step_end

CherryGroveCity_Movement_Silver_Return:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_down
	step_end


CherryGroveCity_Movement_Silver_Leave2:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ The Ace Trainers (side quest K, plan 5.8, AceTrainers_* in src/side_quests.c):
@ Cody here (Johto's routes) and Cara in Vermilion City (Kanto's) have a
@ challenge and a Pokégear number each; VAR_0x800A says whose for the
@ specials. They share the claim of the route prizes. Cody only appears with the Pokégear (FLAG_TEMP_1 is his object's
@ flag, cleared on every map load). Texts by the user (plan D1, 30/11),
@ translated; the "1 trainer", "after", call and split lines are the session's.
@ Only the Pokégear flag: no special here, so entering the city leaves
@ VAR_RESULT, VAR_0x8004/5 and STR_VAR_1 as they were.
CherrygroveCity_EventScript_AceTrainerVisibility::
	goto_if_set FLAG_SYS_POKENAV_GET, Common_EventScript_NopReturn
	setflag FLAG_TEMP_1
	return

CherrygroveCity_EventScript_AceTrainer::
	lock
	faceplayer
	setvar VAR_0x800A, ACE_JOHTO
	special AceTrainers_GetScriptState
	switch VAR_RESULT
	case ACE_STATE_NOT_READY, CherrygroveCity_EventScript_AceTrainerEnd
	case ACE_STATE_NEW, CherrygroveCity_EventScript_AceTrainerIntro
	case ACE_STATE_REWARD, CherrygroveCity_EventScript_AceTrainerReward
	case ACE_STATE_DONE, CherrygroveCity_EventScript_AceTrainerAfter
	case ACE_STATE_FINAL, CherrygroveCity_EventScript_AceTrainerFinal
	goto_if_eq VAR_0x8005, 1, CherrygroveCity_EventScript_AceTrainerActiveOne
	msgbox CherrygroveCity_Text_AceTrainerActive, MSGBOX_DEFAULT
CherrygroveCity_EventScript_AceTrainerEnd::
	closemessage
	release
	end

CherrygroveCity_EventScript_AceTrainerActiveOne::
	msgbox CherrygroveCity_Text_AceTrainerActiveOne, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

@ Trainers beaten before count: a player who already cleared routes collects
@ right after registering.
CherrygroveCity_EventScript_AceTrainerIntro::
	msgbox CherrygroveCity_Text_AceTrainerIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CherrygroveCity_EventScript_AceTrainerNo
	special AceTrainers_Accept
	msgbox CherrygroveCity_Text_AceTrainerYes, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	speakeroff
	msgbox CherrygroveCity_Text_AceTrainerRegistered, MSGBOX_DEFAULT
	speakeron
	waitfanfare
	questadded QUEST_ACE_TRAINERS
	special AceTrainers_GetScriptState
	goto_if_eq VAR_RESULT, ACE_STATE_REWARD, CherrygroveCity_EventScript_AceTrainerReward
	goto_if_eq VAR_RESULT, ACE_STATE_FINAL, CherrygroveCity_EventScript_AceTrainerFinal
	goto CherrygroveCity_EventScript_AceTrainerEnd

CherrygroveCity_EventScript_AceTrainerNo::
	msgbox CherrygroveCity_Text_AceTrainerNo, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

@ The room is checked before the reward line, so a full bag does not hear
@ "here's your prize" first.
CherrygroveCity_EventScript_AceTrainerReward::
	special AceTrainers_PrepareClaim
	goto_if_eq VAR_RESULT, ACE_CLAIM_NO_ROOM, CherrygroveCity_EventScript_AceTrainerBagFull
	call_if_eq VAR_0x800A, ACE_JOHTO, CherrygroveCity_EventScript_AceTrainerRewardLine
	call_if_eq VAR_0x800A, ACE_KANTO, VermilionCity_EventScript_AceTrainerRewardLine
@ One route at a time, in order: AceTrainers_PrepareClaim checks the bag
@ takes the route's item and its caps before anything is given; every
@ giveitem is checked anyway (the randomizer can change one).
CherrygroveCity_EventScript_AceTrainerClaim::
	special AceTrainers_PrepareClaim
	goto_if_eq VAR_RESULT, ACE_CLAIM_NONE, CherrygroveCity_EventScript_AceTrainerClaimed
	goto_if_eq VAR_RESULT, ACE_CLAIM_NO_ROOM, CherrygroveCity_EventScript_AceTrainerBagFull
	msgbox CherrygroveCity_Text_AceTrainerRoutePrize, MSGBOX_DEFAULT
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_AceTrainerBagFull
@ Marked as soon as the route's item is in the bag: a cap that then fails
@ must not let the same item be claimed twice.
	special AceTrainers_MarkClaimed
	goto_if_eq VAR_0x8008, ACE_CAPS_NONE, CherrygroveCity_EventScript_AceTrainerClaim
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_AceTrainerBagFull
	goto CherrygroveCity_EventScript_AceTrainerClaim

CherrygroveCity_EventScript_AceTrainerClaimed::
	special AceTrainers_GetScriptState
	goto_if_eq VAR_RESULT, ACE_STATE_FINAL, CherrygroveCity_EventScript_AceTrainerFinal
	goto CherrygroveCity_EventScript_AceTrainerEnd

CherrygroveCity_EventScript_AceTrainerRewardLine::
	msgbox CherrygroveCity_Text_AceTrainerReward, MSGBOX_DEFAULT
	return

CherrygroveCity_EventScript_AceTrainerBagFull::
	msgbox CherrygroveCity_Text_AceTrainerBagFull, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

@ Every route of the region collected: its shiny Pokémon and a Gold Bottle
@ Cap. The room for the cap is checked first; with no room for either it all
CherrygroveCity_EventScript_AceTrainerFinalCara::
	msgbox CherrygroveCity_Text_AceTrainerFinalCara, MSGBOX_DEFAULT
	return

CherrygroveCity_EventScript_AceTrainerAfterBoth::
	msgbox CherrygroveCity_Text_AceTrainerAfterBoth, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

@ waits for the next visit. The lines name no species: it can be randomized.
CherrygroveCity_EventScript_AceTrainerFinal::
	special Census_CanGiveFinal
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_AceTrainerBagFull
	call_if_eq VAR_0x800A, ACE_JOHTO, CherrygroveCity_EventScript_AceTrainerFinalLine
	call_if_eq VAR_0x800A, ACE_KANTO, VermilionCity_EventScript_AceTrainerFinalLine
	special AceTrainers_GiveFinal
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, CherrygroveCity_EventScript_AceTrainerNoRoom
	call Common_EventScript_GiftMon
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_AceTrainerBagFull
	goto CherrygroveCity_EventScript_AceTrainerEnd

CherrygroveCity_EventScript_AceTrainerFinalLine::
	msgbox CherrygroveCity_Text_AceTrainerFinal, MSGBOX_DEFAULT
	call_if_unset FLAG_SQ_ACE_KANTO_FINAL, CherrygroveCity_EventScript_AceTrainerFinalCara
	return

CherrygroveCity_EventScript_AceTrainerNoRoom::
	msgbox CherrygroveCity_Text_AceTrainerNoRoom, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

CherrygroveCity_EventScript_AceTrainerAfter::
	goto_if_set FLAG_SQ_ACE_KANTO_FINAL, CherrygroveCity_EventScript_AceTrainerAfterBoth
	msgbox CherrygroveCity_Text_AceTrainerAfter, MSGBOX_DEFAULT
	goto CherrygroveCity_EventScript_AceTrainerEnd

@ Run from the step script (field_control_avatar.c) after a won battle that
@ beat the last trainer of a route.
CherrygroveCity_EventScript_AceTrainerCall::
	lock
	special AceTrainers_BufferCalledRoutes
	goto_if_eq VAR_RESULT, 0, CherrygroveCity_EventScript_AceTrainerEnd
	goto_if_eq VAR_0x8004, ACE_KANTO, VermilionCity_EventScript_AceTrainerCall
	setspeaker CherrygroveCity_Text_AceTrainerName
	pokenavcall CherrygroveCity_Text_AceTrainerCall
	waitmessage
	delay 30
	release
	end

CherrygroveCity_Text_AceTrainerName:
	.string "CODY$"

CherrygroveCity_Text_AceTrainerCall:
	.string "CODY: Hello, {PLAYER}!\n"
	.string "You've beaten every TRAINER on\l"
	.string "{STR_VAR_1}!\p"
	.string "Come to CHERRYGROVE\n"
	.string "to collect your prize!$"

CherrygroveCity_Text_AceTrainerIntro:
	.string "Greetings, TRAINER!\p"
	.string "Would you like to take part in a\n"
	.string "challenge organized by the\l"
	.string "POKéMON LEAGUE?\p"
	.string "The goal is to defeat every other\n"
	.string "TRAINER on the routes of JOHTO.\p"
	.string "Each route you clear earns a\n"
	.string "prize: I'll call you when it's\l"
	.string "waiting.\p"
	.string "KANTO is my colleague CARA's\n"
	.string "business, in VERMILION CITY.\p"
	.string "So? Are you in?$"

CherrygroveCity_Text_AceTrainerYes:
	.string "Perfect, let's swap numbers!\n"
	.string "Talk to you soon!$"

CherrygroveCity_Text_AceTrainerRegistered:
	.string "Registered the ACE TRAINER's number\n"
	.string "in the POKéGEAR.$"

CherrygroveCity_Text_AceTrainerNo:
	.string "No? Are you sure?\n"
	.string "The prizes are really nice, you\l"
	.string "know! Think it over!$"

CherrygroveCity_Text_AceTrainerActive:
	.string "You still have {STR_VAR_1} TRAINERS\n"
	.string "left to beat. Come on, go, go, go!$"

CherrygroveCity_Text_AceTrainerActiveOne:
	.string "Only one TRAINER left to beat!\n"
	.string "Come on, go, go, go!$"

CherrygroveCity_Text_AceTrainerReward:
	.string "Well, I see you've cleared a lot\n"
	.string "of challenges.$"

CherrygroveCity_Text_AceTrainerRoutePrize:
	.string "Here's the prize for {STR_VAR_1}.\n"
	.string "Congratulations!$"

CherrygroveCity_Text_AceTrainerBagFull:
	.string "Oh, looks like your BAG is full.\p"
	.string "Come back later, I'll be waiting\n"
	.string "right here!$"

CherrygroveCity_Text_AceTrainerFinal:
	.string "You really did beat every TRAINER\n"
	.string "in JOHTO!\p"
	.string "On behalf of the POKéMON LEAGUE,\n"
	.string "this rare POKéMON is yours.$"

CherrygroveCity_Text_AceTrainerFinalCara:
	.string "CARA would love to see you try\n"
	.string "the same in KANTO!$"

CherrygroveCity_Text_AceTrainerNoRoom:
	.string "There's no room for another\n"
	.string "POKéMON! Make some room and\l"
	.string "come back.$"

CherrygroveCity_Text_AceTrainerAfter:
	.string "Every TRAINER in JOHTO...\n"
	.string "You're the strongest around here,\l"
	.string "{PLAYER}!\p"
	.string "Have you met CARA in VERMILION?$"

CherrygroveCity_Text_AceTrainerAfterBoth:
	.string "Every TRAINER in JOHTO, and CARA\n"
	.string "tells me in KANTO too.\p"
	.string "You're the strongest there is,\n"
	.string "{PLAYER}!$"

CherryGroveCity_EventScript_Lass_Champion::
	msgbox CherryGroveCity_Text_Lass_Champion, MSGBOX_NPC
	end

CherryGroveCity_Text_Lass_Champion:
	.string "You're the CHAMPION!\p"
	.string "You left on your journey down this\n"
	.string "very road. I'll tell everyone!$"
