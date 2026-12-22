NewBarkTown_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

NewBarkTown_OnFrame::
	map_script_2 VAR_NEWBARK_TOWN_STATE, 6, NewBarkTown_EventScript_ElmCallAfterLeague
	.2byte 0

NewBarkTown_EventScript_ElmCallAfterLeague::
	lock
	setspeaker NewBarkTown_Text_ElmName
	pokenavcall BlackthornCity_Text_ElmCall
	waitmessage
	delay 30
	setvar VAR_NEWBARK_TOWN_STATE, 7
	setvar VAR_NEWBARKTOWN_LABSTATE, 10
	release
	end

NewBarkTown_Text_ElmName:
	.string "PROF.ELM$"

NewBarkTown_OnTransition::
	call NewBarkTown_EventScript_CensusAideVisibility
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_Set_TalkToElm
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_Set_TalkToMom
	end

NewBarkTown_Set_TalkToElm::
	clearflag FLAG_HIDE_SILVER_NEWBARKTOWN
	setobjectxyperm LOCALID_LASS, 0, 11
	callnative SetTimeBasedEncounters
	end

NewBarkTown_Set_TalkToMom::
	setobjectxyperm LOCALID_LASS, 0, 11
	callnative SetTimeBasedEncounters
	end

NewBarkTown_EventScript_LabSign::
	msgbox NewBarkTown_Text_LabSign, MSGBOX_SIGN
	end

NewBarkTown_EventScript_TownSign::
	msgbox NewBarkTown_Text_Sign, MSGBOX_SIGN
	closemessage
	end


NewBarkTown_EventScript_Lass::
	lock
	faceplayer
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_LassState2
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 3, NewBarkTown_EventScript_LassState3
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_EventScript_LassState4
	msgbox NewBarkTown_Text_LassState5, MSGBOX_DEFAULT
	closemessage
	release
	end
	
NewBarkTown_EventScript_LassState2::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_LassState2, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_LassState3::
	msgbox NewBarkTown_Text_LassState3, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_LassState4::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_LassState4, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_Wooper::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WOOPER, CRY_MODE_NORMAL
	msgbox NewBarkTown_Text_Wooper, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NewBarkTown_EventScript_LeaveTrigger::
	lock
	call_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_LeaveTriggersState2
	call_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_EventScript_LeaveTriggersState4
	applymovement OBJ_EVENT_ID_PLAYER, OldaleTown_Movement_PlayerStepBack
	waitmovement 0
	release
	end

NewBarkTown_EventScript_LeaveTriggersState2::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	applymovement LOCALID_LASS, NewBarkTown_Movement_FaceDown
	waitmovement 0
	msgbox NewBarkTown_Text_LassState2, MSGBOX_DEFAULT
	closemessage
	return

NewBarkTown_EventScript_LeaveTriggersState4::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	applymovement LOCALID_LASS, NewBarkTown_Movement_FaceDown
	waitmovement 0
	msgbox NewBarkTown_Text_LassState4, MSGBOX_DEFAULT
	closemessage
	return 



NewBarkTown_EventScript_FatMan::
	lock
	faceplayer
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_FatManState2
	msgbox NewBarkTown_Text_FatManState3, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_FatManState2::
	msgbox NewBarkTown_Text_FatManState2, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_Silver::
	lock
	setspeaker SP_NAME_UNKNOWN
	msgbox NewBarkTown_Text_Silver1, MSGBOX_DEFAULT
	delay 60
	playse SE_PIN
	applymovement LOCALID_SILVER, Common_Movement_ExclamationMark
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_Silver2, MSGBOX_DEFAULT
	playse SE_BANG
	applymovement LOCALID_SILVER, NewBarkTown_Movement_SilverPushesPlayer
	applymovement OBJ_EVENT_ID_PLAYER, NewBarkTown_Movement_PlayerPushedBySilver
	waitmovement 0
	applymovement LOCALID_SILVER, Common_Movement_FaceOriginalDirection
	waitmovement 0
	waitmovement 0
	release
	end


NewBarkTown_EventScript_Door::
	msgbox NewBarkTown_Text_Door, MSGBOX_SIGN
	end

NewBarkTown_EventScript_TestMan1::
	givebp 4
	speakeroff
	msgbox BattleFrontier_Text_ObtainedXBattlePoints, MSGBOX_GETPOINTS
	speakeron
	end

NewBarkTown_EventScript_TestMan2::
	setvar VAR_NEWBARK_TOWN_STATE, 4
	setflag FLAG_HIDE_MOMS_FRIEND
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_START_NUZLOCKE
	setflag FLAG_HIDE_SILVER_NEWBARKTOWN
	end

NewBarkTown_EventScript_TestMan3::
	setvar VAR_NEWBARK_TOWN_STATE, 5
	
	clearflag FLAG_COMPLETED_AERODACTYL_PUZZLE
	clearflag FLAG_COMPLETED_HOOH_PUZZLE
	clearflag FLAG_COMPLETED_KABUTO_PUZZLE
	clearflag FLAG_COMPLETED_OMANYTE_PUZZLE
	end

NewBarkTown_Movement_SilverPushesPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	face_down
	lock_facing_direction
	unlock_facing_direction
	walk_fast_up
	walk_fast_right
	walk_fast_right
	step_end


NewBarkTown_Movement_PlayerPushedBySilver:
	walk_fast_left
	face_up
	walk_fast_down
	face_up
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	face_down
	step_end

	


NewBarkTown_Movement_FaceDown:
	face_down
	step_end

NewBarkTown_Text_LabSign:
	.string "PROF.ELM'S LAB$"

NewBarkTown_Text_Door:
	.string "The door is locked.$"

NewBarkTown_Text_Wooper:
	.string "WOOPER: Woooooop.$"

NewBarkTown_Text_FatManState2:
	.string "Wow, your POKéGEAR is impressive!\n"
	.string "Did your mom get it for you?$"

NewBarkTown_Text_FatManState3:
	.string "Yo, {PLAYER}!\p"
	.string "I hear PROF.ELM discovered\n"
	.string "some new POKéMON.$"

NewBarkTown_Text_LassState2:
	.string "Wait, {PLAYER}!\p"
	.string "It's dangerous to go out\n"
	.string "without a POKéMON!\p"
	.string "Wild POKéMON jump out of the grass\n"
	.string "on the way to the next town.$"

NewBarkTown_Text_LassState3:
	.string "Oh! Your POKéMON is adorable!\n"
	.string "I wish I had one!$"

NewBarkTown_Text_LassState4:
	.string "Hi, {PLAYER}! Leaving again?\p"
	.string "You should tell your mom if\n"
	.string "you are leaving.$"

NewBarkTown_Text_LassState5:
	.string "Call your mom on your POKéGEAR\n"
	.string "to let her know how you're doing.$\p"

NewBarkTown_Text_Silver1:
	.string ". . .\p"
	.string "So this is the famous ELM\n"
	.string "POKéMON LAB…$"

NewBarkTown_Text_Silver2:
	.string "…What are you staring at?$"

NewBarkTown_Text_Sign:
	.string "NEW BARK TOWN\p"
	.string "The Town Where the Winds of\n"
	.string "a New Beginning Blow$"

NewBarkTown_EventScript_PlayersHouseMailbox::
	msgbox NewBarkTown_Text_PlayersHouse, MSGBOX_SIGN
	end

NewBarkTown_EventScript_ElmsHouseMailbox::
	msgbox NewBarkTown_Text_ElmsHouse, MSGBOX_SIGN
	end

NewBarkTown_Text_PlayersHouse:
	.string "{PLAYER}'S HOUSE$"

NewBarkTown_Text_ElmsHouse:
	.string "PROF.ELM'S HOUSE$"


@ Al, Elm's aide (side quest L, plan D9, Census_* in src/side_quests.c). He is
@ outside and wanders; he only appears with the Pokédex (FLAG_TEMP_2 is the
@ object's flag and is cleared on every map load). Texts by the user (plan D1,
@ 29/11), translated; the "after" line, the no-room line and the calls (the
@ completion one and the Pokégear ones, in pokenav_match_call_data.c) are the
@ session's.
@ The two conditions of CENSUS_STATE_NOT_READY, read here: the special would
@ scan every route at each arrival and overwrite VAR_RESULT and STR_VAR_1.
NewBarkTown_EventScript_CensusAideVisibility::
	goto_if_unset FLAG_SYS_POKEDEX_GET, NewBarkTown_EventScript_CensusAideHide
	goto_if_ge VAR_NEWBARKTOWN_LABSTATE, JOHTO_DEX_LAB_STATE, Common_EventScript_NopReturn
NewBarkTown_EventScript_CensusAideHide:
	setflag FLAG_TEMP_2
	return

@ Two censuses, one Al: Census_SelectRegion picks the one he has most to say
@ about, Census_GetScriptState leaves it in VAR_0x8006.
NewBarkTown_EventScript_CensusAide::
	lock
	faceplayer
	special Census_SelectRegion
	special Census_GetScriptState
	switch VAR_RESULT
	case CENSUS_STATE_NEW, NewBarkTown_EventScript_CensusAideIntro
	case CENSUS_STATE_REWARD, NewBarkTown_EventScript_CensusAideReward
	case CENSUS_STATE_REWARDS, NewBarkTown_EventScript_CensusAideRewards
	case CENSUS_STATE_FINAL, NewBarkTown_EventScript_CensusAideFinal
	case CENSUS_STATE_DONE, NewBarkTown_EventScript_CensusAideAfter
	case CENSUS_STATE_RANDOM, NewBarkTown_EventScript_CensusAideRandom
	goto_if_eq VAR_0x8006, CENSUS_KANTO, NewBarkTown_EventScript_CensusAideKantoActive
	msgbox NewBarkTown_Text_CensusAideActive, MSGBOX_DEFAULT
NewBarkTown_EventScript_CensusAideEnd::
	closemessage
	release
	end

NewBarkTown_EventScript_CensusAideKantoActive::
	msgbox NewBarkTown_Text_CensusAideKantoActive, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideEnd

NewBarkTown_EventScript_CensusAideIntro::
	goto_if_eq VAR_0x8006, CENSUS_KANTO, NewBarkTown_EventScript_CensusAideKantoIntro
	msgbox NewBarkTown_Text_CensusAideIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NewBarkTown_EventScript_CensusAideJohtoNo
	special Census_Accept
	msgbox NewBarkTown_Text_CensusAideYes, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	speakeroff
	msgbox NewBarkTown_Text_CensusAideRegistered, MSGBOX_DEFAULT
	speakeron
	waitfanfare
	questadded QUEST_DEXNAV_CENSUS
	goto NewBarkTown_EventScript_CensusAideNextRegion

@ His number is in the Pokégear already: Johto's census comes first.
NewBarkTown_EventScript_CensusAideKantoIntro::
	msgbox NewBarkTown_Text_CensusAideKantoIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NewBarkTown_EventScript_CensusAideNo
	special Census_Accept
	msgbox NewBarkTown_Text_CensusAideKantoYes, MSGBOX_DEFAULT
	call_if_unset FLAG_SQ_CENSUS_ACCEPTED, NewBarkTown_EventScript_CensusAideRegister
	questadded QUEST_DEXNAV_KANTO
	goto NewBarkTown_EventScript_CensusAideEnd

@ Johto's was refused: the number is new.
NewBarkTown_EventScript_CensusAideRegister::
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	speakeroff
	msgbox NewBarkTown_Text_CensusAideRegistered, MSGBOX_DEFAULT
	speakeron
	waitfanfare
	return

NewBarkTown_EventScript_CensusAideJohtoNo::
	msgbox NewBarkTown_Text_CensusAideNo, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideNextRegion

NewBarkTown_EventScript_CensusAideNo::
	msgbox NewBarkTown_Text_CensusAideNo, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideEnd

@ The room is checked before the reward line, so a full bag does not hear
@ "here's your reward" first.
NewBarkTown_EventScript_CensusAideReward::
	special Census_PrepareClaim
	goto_if_eq VAR_RESULT, CENSUS_CLAIM_NO_ROOM, Common_EventScript_ShowBagIsFull
	msgbox NewBarkTown_Text_CensusAideReward, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideClaim

NewBarkTown_EventScript_CensusAideRewards::
	special Census_PrepareClaim
	goto_if_eq VAR_RESULT, CENSUS_CLAIM_NO_ROOM, Common_EventScript_ShowBagIsFull
	msgbox NewBarkTown_Text_CensusAideRewards, MSGBOX_DEFAULT
@ One route at a time, lowest first: Census_PrepareClaim checks the bag takes
@ the whole route's prize before anything is given (so the claim never stops
@ half way), every giveitem is checked anyway (the randomizer can change one).
NewBarkTown_EventScript_CensusAideClaim::
	special Census_PrepareClaim
	goto_if_eq VAR_RESULT, CENSUS_CLAIM_NONE, NewBarkTown_EventScript_CensusAideClaimed
	goto_if_eq VAR_RESULT, CENSUS_CLAIM_NO_ROOM, Common_EventScript_ShowBagIsFull
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special Census_GetClaimGold
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_EventScript_CensusAideMarkClaimed
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
NewBarkTown_EventScript_CensusAideMarkClaimed::
	special Census_MarkClaimed
	goto NewBarkTown_EventScript_CensusAideClaim

@ Every prize collected: the final one comes next, in the same visit, or else
@ the other region's prizes if some are waiting.
NewBarkTown_EventScript_CensusAideClaimed::
	special Census_GetScriptState
	goto_if_eq VAR_RESULT, CENSUS_STATE_FINAL, NewBarkTown_EventScript_CensusAideFinal
@ Johto done with for now: on to Kanto's offer or prizes, if any.
NewBarkTown_EventScript_CensusAideNextRegion::
	special Census_SelectKanto
	goto_if_eq VAR_RESULT, CENSUS_STATE_NEW, NewBarkTown_EventScript_CensusAideKantoIntro
	goto_if_eq VAR_RESULT, CENSUS_STATE_REWARD, NewBarkTown_EventScript_CensusAideReward
	goto_if_eq VAR_RESULT, CENSUS_STATE_REWARDS, NewBarkTown_EventScript_CensusAideRewards
	goto_if_eq VAR_RESULT, CENSUS_STATE_FINAL, NewBarkTown_EventScript_CensusAideFinal
	goto NewBarkTown_EventScript_CensusAideEnd

@ Johto: Elm's third starter (the ball he kept); Kanto: the partner Pikachu.
@ A Gold Bottle Cap with either. The room for
@ the cap is checked first, the Pokémon goes to the PC with a full party.
NewBarkTown_EventScript_CensusAideFinal::
	special Census_CanGiveFinal
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_EventScript_CensusAideFinalNoBag
	call_if_eq VAR_0x8006, CENSUS_JOHTO, NewBarkTown_EventScript_CensusAideFinalLine
	call_if_eq VAR_0x8006, CENSUS_KANTO, NewBarkTown_EventScript_CensusAideKantoFinalLine
	special Census_GiveFinal
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NewBarkTown_EventScript_CensusAideNoRoom
	call Common_EventScript_GiftMon
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto NewBarkTown_EventScript_CensusAideNextRegion

NewBarkTown_EventScript_CensusAideFinalLine::
	msgbox NewBarkTown_Text_CensusAideFinal, MSGBOX_DEFAULT
	return

NewBarkTown_EventScript_CensusAideKantoFinalLine::
	msgbox NewBarkTown_Text_CensusAideKantoFinal, MSGBOX_DEFAULT
	return

@ With no room for Johto's final, Kanto's prizes are still offered. Only from
@ Johto: Census_SelectKanto from Kanto would come back here for ever.
NewBarkTown_EventScript_CensusAideFinalNoBag::
	msgbox NewBarkTown_Text_CensusAideFinalNoBag, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8006, CENSUS_JOHTO, NewBarkTown_EventScript_CensusAideNextRegion
	goto NewBarkTown_EventScript_CensusAideEnd

NewBarkTown_EventScript_CensusAideNoRoom::
	msgbox NewBarkTown_Text_CensusAideNoRoom, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8006, CENSUS_JOHTO, NewBarkTown_EventScript_CensusAideNextRegion
	goto NewBarkTown_EventScript_CensusAideEnd

@ Wild randomizer on without MAP BASED (user 29/11, option A): no fixed
@ species per route, so nothing to survey. Line by the session.
NewBarkTown_EventScript_CensusAideRandom::
	msgbox NewBarkTown_Text_CensusAideRandom, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideEnd

NewBarkTown_EventScript_CensusAideAfter::
	goto_if_eq VAR_0x8006, CENSUS_KANTO, NewBarkTown_EventScript_CensusAideKantoAfter
	msgbox NewBarkTown_Text_CensusAideAfter, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideEnd

NewBarkTown_EventScript_CensusAideKantoAfter::
	msgbox NewBarkTown_Text_CensusAideKantoAfter, MSGBOX_DEFAULT
	goto NewBarkTown_EventScript_CensusAideEnd

@ Run from the step script (CheckForCensusCall in field_control_avatar.c)
@ after a catch that was a new Pokédex entry: the routes it completed.
NewBarkTown_EventScript_CensusCall::
	lock
	special Census_BufferCalledRoutes
	goto_if_eq VAR_RESULT, 0, NewBarkTown_EventScript_CensusAideEnd
	setspeaker NewBarkTown_Text_CensusAideName
	pokenavcall NewBarkTown_Text_CensusCall
	waitmessage
	delay 30
	release
	end

NewBarkTown_Text_CensusAideName:
	.string "AL$"

NewBarkTown_Text_CensusCall:
	.string "AL: Hello, {PLAYER}!\n"
	.string "You've caught every POKéMON of\l"
	.string "{STR_VAR_1}!\p"
	.string "Come to NEW BARK TOWN to collect\n"
	.string "your reward!$"

NewBarkTown_Text_CensusAideIntro:
	.string "Hi, {PLAYER}! I'm AL, an aide of\n"
	.string "PROF. ELM.\p"
	.string "How is your mission going?\p"
	.string "ELM asked me to take a census of\n"
	.string "every POKéMON species in every\l"
	.string "area, but I got stuck right at\l"
	.string "the start... Would you help me?\p"
	.string "All you have to do is come show me\n"
	.string "your DEXNAV once you've caught\l"
	.string "every POKéMON of an area, and I'll\l"
	.string "reward you!\p"
	.string "I have EXP. CANDY, and some spare\n"
	.string "BOTTLE CAPS a strange HIKER gave\l"
	.string "me.\p"
	.string "So, are you in?$"

NewBarkTown_Text_CensusAideYes:
	.string "Thanks! Then register my number in\n"
	.string "your POKéGEAR.\p"
	.string "When your DEXNAV shows you've\n"
	.string "caught them all, I'll get a\l"
	.string "notification and call you to say\l"
	.string "if your prize is ready!\p"
	.string "Good luck!$"

NewBarkTown_Text_CensusAideRegistered:
	.string "Registered ELM'S AIDE AL\n"
	.string "in the POKéGEAR.$"

NewBarkTown_Text_CensusAideNo:
	.string "Okay, then I'll keep going on my\n"
	.string "own... I hope you change your\l"
	.string "mind... See you soon!$"

NewBarkTown_Text_CensusAideActive:
	.string "There sure are a lot of POKéMON,\n"
	.string "aren't there? Keep it up!$"

NewBarkTown_Text_CensusAideReward:
	.string "Great job! Here's your reward!\n"
	.string "See you soon!$"

NewBarkTown_Text_CensusAideRewards:
	.string "Here's your total reward for all\n"
	.string "the areas you've completed so\l"
	.string "far. Great!$"

NewBarkTown_Text_CensusAideFinal:
	.string "Congratulations, we've surveyed\n"
	.string "every POKéMON of JOHTO!\l"
	.string "Great!\p"
	.string "I talked to ELM and he agreed to\n"
	.string "give you this POKéMON as a reward\l"
	.string "for all your efforts. Here it is!\p"
	.string "Thanks again!$"

NewBarkTown_Text_CensusAideFinalNoBag:
	.string "I've got your last reward, but\n"
	.string "your BAG is full!\p"
	.string "Make some room and come see me\n"
	.string "again!$"

NewBarkTown_Text_CensusAideNoRoom:
	.string "Oh, there's no room for another\n"
	.string "POKéMON! Make some room in your\l"
	.string "PC and come see me again!$"

NewBarkTown_Text_CensusAideRandom:
	.string "My DEXNAV readings make no sense!\n"
	.string "The POKéMON around here change\l"
	.string "every time I look.\p"
	.string "I can't take a census like this...\n"
	.string "Sorry, {PLAYER}!$"

NewBarkTown_Text_CensusAideAfter:
	.string "Thanks to you, the census is\n"
	.string "complete! Say hi to PROF. ELM for\l"
	.string "me!$"

NewBarkTown_Text_CensusAideKantoIntro:
	.string "{PLAYER}, the new CHAMPION!\n"
	.string "Congratulations!\p"
	.string "ELM wants the census to cover\n"
	.string "KANTO too, and I can't think of\l"
	.string "anyone better for the job.\p"
	.string "Same deal as before: every area\n"
	.string "you complete earns you a reward.\p"
	.string "So, are you in?$"

NewBarkTown_Text_CensusAideKantoYes:
	.string "Wonderful! I'll call you when\n"
	.string "your DEXNAV shows an area done.\p"
	.string "Good luck in KANTO!$"

NewBarkTown_Text_CensusAideKantoActive:
	.string "KANTO has so many POKéMON!\n"
	.string "Keep it up!$"

NewBarkTown_Text_CensusAideKantoFinal:
	.string "Incredible! We've surveyed every\n"
	.string "POKéMON of KANTO!\p"
	.string "ELM and I want you to have this.\n"
	.string "It's a very friendly PIKACHU that\l"
	.string "deserves a TRAINER like you.\p"
	.string "Thanks for everything!$"

NewBarkTown_Text_CensusAideKantoAfter:
	.string "JOHTO and KANTO, all surveyed!\n"
	.string "ELM is over the moon. Thank you!$"
