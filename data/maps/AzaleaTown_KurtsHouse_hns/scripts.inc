AzaleaTown_KurtsHouse_hns_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AzaleaTown_KurtsHouse_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_KurtsHouse_OnTransition
	.byte 0

AzaleaTown_KurtsHouse_OnTransition::
	goto_if_eq VAR_AZALEA_TOWN_STATE, 3, AzaleaTown_KurtsHouse_EventScript_ReturnFromWellSetup
	end

AzaleaTown_KurtsHouse_OnFrame::
	map_script_2 VAR_AZALEA_TOWN_STATE, 3, AzaleaTown_KurtsHouse_EventScript_ReturnFromWell
	.2byte 0

AzaleaTown_KurtsHouse_EventScript_KurtBefore::
	lock
	setspeaker SP_NAME_KURT
	faceplayer
	msgbox KurtsHouse_Text_KurtMakingBallsMustWait, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_FACING, DIR_NORTH, AzaleaTown_KurtsHouse_EventScript_PlayerMove
	applymovement LOCALID_AZALEA_TOWN_KURT_BEFORE, AzaleaTown_KurtsHouse_Movement_KurtWalkDown
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AZALEA_TOWN_KURT_BEFORE
	setflag FLAG_HIDE_KURT_1
	setflag FLAG_HIDE_AZALEA_TOWN_WELL_ROCKET
	setvar VAR_AZALEA_TOWN_STATE, 2
	release
	end

AzaleaTown_KurtsHouse_EventScript_PlayerMove::
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_KurtsHouse_Movement_Player
	waitmovement 0
	applymovement LOCALID_AZALEA_TOWN_KURT_BEFORE, AzaleaTown_KurtsHouse_Movement_KurtWalkDown
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_AZALEA_TOWN_KURT_BEFORE
	setflag FLAG_HIDE_KURT_1
	setflag FLAG_HIDE_AZALEA_TOWN_WELL_ROCKET
	release
	end

AzaleaTown_KurtsHouse_EventScript_Girl::
	lock
	faceplayer
	goto_if_unset FLAG_HIDE_KURT_2, AzaleaTown_KurtsHouse_EventScript_Girl2
	goto_if_set FLAG_HIDE_KURT_1, AzaleaTown_KurtsHouse_EventScript_Girl3
	msgbox KurtsHouse_Text_GranddaughterSlowpokeGone, MSGBOX_DEFAULT
	release
	end

AzaleaTown_KurtsHouse_EventScript_Girl2::
	goto_if_eq VAR_AZALEA_TOWN_STATE, 3, AzaleaTown_KurtsHouse_EventScript_Girl4
	goto_if_eq VAR_AZALEA_TOWN_STATE, 4, AzaleaTown_KurtsHouse_EventScript_Girl4
	goto_if_eq VAR_AZALEA_TOWN_STATE, 5, AzaleaTown_KurtsHouse_EventScript_Girl4
	goto_if_eq VAR_AZALEA_TOWN_STATE, 6, AzaleaTown_KurtsHouse_EventScript_Girl4
	goto_if_eq VAR_AZALEA_TOWN_STATE, 8, AzaleaTown_KurtsHouse_EventScript_Girl5
	goto_if_eq VAR_AZALEA_TOWN_STATE, 9, AzaleaTown_KurtsHouse_EventScript_Girl5

	msgbox KurtsHouse_Text_GranddaughterDad, MSGBOX_DEFAULT
	closemessage
	release
	end

AzaleaTown_KurtsHouse_EventScript_Girl3::
	msgbox KurtsHouse_Text_GranddaughterLonely, MSGBOX_DEFAULT
	closemessage
	release
	end

AzaleaTown_KurtsHouse_EventScript_Girl4::
	msgbox KurtsHouse_Text_GranddaughterSlowpokeBack, MSGBOX_DEFAULT
	closemessage
	release
	end	

AzaleaTown_KurtsHouse_EventScript_Girl5::
	msgbox KurtsHouse_Text_GranddaughterSound, MSGBOX_DEFAULT
	closemessage
	release
	end	

AzaleaTown_KurtsHouse_EventScript_ReturnFromWellSetup::
	setobjectmovementtype LOCALID_AZALEA_TOWN_KURT, MOVEMENT_TYPE_FACE_DOWN
	end

AzaleaTown_KurtsHouse_EventScript_ReturnFromWell::
	lock
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtHonoredToMakeBalls, MSGBOX_DEFAULT
	giveitem ITEM_FAST_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtBallsFromApricorns, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_NORTH
	setvar VAR_AZALEA_TOWN_STATE, 4
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtCheckGSBall::
	checkitem ITEM_GS_BALL
	goto_if_eq VAR_RESULT, TRUE, AzaleaTown_KurtsHouse_EventScript_KurtGsBall
	return

AzaleaTown_KurtsHouse_EventScript_Kurt::
	lock
	setspeaker SP_NAME_KURT
	faceplayer
	call AzaleaTown_KurtsHouse_EventScript_KurtBalls
	goto_if_eq VAR_AZALEA_TOWN_STATE, 8, AzaleaTown_KurtsHouse_EventScript_KurtGsBall2
	goto_if_eq VAR_AZALEA_TOWN_STATE, 9, AzaleaTown_KurtsHouse_EventScript_KurtGsBall3
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtAskYouHaveAnApricorn, MSGBOX_DEFAULT
	closemessage
	call_if_unset FLAG_CAUGHT_CELEBI, AzaleaTown_KurtsHouse_EventScript_KurtCheckGSBall
AzaleaTown_KurtsHouse_EventScript_Kurt2::
	special CreateKurtBallShop
	waitstate
	goto_if_eq VAR_RESULT, FALSE, AzaleaTown_KurtsHouse_EventScript_KurtCancel
	playse SE_BANG
	applymovement LOCALID_AZALEA_TOWN_KURT, AzaleaTownKurt_Movement_Making_Ball
	waitmovement 0
	playse SE_BANG
	applymovement LOCALID_AZALEA_TOWN_KURT, AzaleaTownKurt_Movement_Making_Ball
	waitmovement 0
	call_if_eq VAR_FACING, DIR_EAST, AzaleaTown_KurtsHouse_EventScript_TurnWest
	call_if_eq VAR_FACING, DIR_WEST, AzaleaTown_KurtsHouse_EventScript_TurnEast
	call_if_eq VAR_FACING, DIR_NORTH, AzaleaTown_KurtsHouse_EventScript_TurnSouth
	goto_if_eq VAR_0x8005, 1, AzaleaTown_KurtsHouse_EventScript_SingularBall
	bufferitemname STR_VAR_1, VAR_0x8004
	buffernumberstring STR_VAR_2, VAR_0x8005
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtFinishedPlural, MSGBOX_DEFAULT
	speakeroff
	message KurtsHouse_Text_KurtObtainedPlural
	speakeron
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	additem VAR_0x8004, VAR_0x8005
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtTurnedOutGreat, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_NORTH
	release
	end

AzaleaTown_KurtsHouse_EventScript_TurnSouth::
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_SOUTH
	return
AzaleaTown_KurtsHouse_EventScript_TurnWest::
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_WEST
	return
AzaleaTown_KurtsHouse_EventScript_TurnEast::
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_EAST
	return


AzaleaTown_KurtsHouse_EventScript_SingularBall::
	bufferitemname STR_VAR_1, VAR_0x8004
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtFinishedSingular, MSGBOX_DEFAULT
	speakeroff
	message KurtsHouse_Text_KurtObtainedSingular
	speakeron
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	additem VAR_0x8004, VAR_0x8005
	setspeaker SP_NAME_KURT
	msgbox KurtsHouse_Text_KurtTurnedOutGreat, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_NORTH
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtCancel::
	closemessage
	turnobject LOCALID_AZALEA_TOWN_KURT, DIR_NORTH
	release
	end

AzaleaTown_KurtsHouse_EventScript_KurtGsBall::
	msgbox KurtsHouse_Text_KurtWhatIsThat, MSGBOX_DEFAULT
	closemessage
	removeitem ITEM_GS_BALL
	playse SE_BANG
	applymovement LOCALID_AZALEA_TOWN_KURT, AzaleaTownKurt_Movement_Making_Ball
	waitmovement 0
	playse SE_BANG
	applymovement LOCALID_AZALEA_TOWN_KURT, AzaleaTownKurt_Movement_Making_Ball
	waitmovement 0
	faceplayer
	msgbox KurtsHouse_Text_KurtThisBallStartedToShake, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	waitse
	playse SE_PIN
	applymovement LOCALID_AZALEA_TOWN_KURT, Common_Movement_ExclamationMark
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement OBJ_EVENT_ID_PLAYER
	waitse
	playse SE_M_PETAL_DANCE
	waitse
	applymovement LOCALID_AZALEA_TOWN_KURT, AzaleaTownKurt_Movement_Look_Around
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTownKurt_Movement_Look_Around
	waitmovement 0
	waitmovement 0
AzaleaTown_KurtsHouse_EventScript_KurtGsBall2::
	msgbox KurtsHouse_Text_Kurt_Whatwasthat, MSGBOX_DEFAULT
	setvar VAR_AZALEA_TOWN_STATE, 8
	closemessage
	call_if_unset FLAG_QUEST_FOREST_OPEN, AzaleaTown_KurtsHouse_EventScript_OpenForestQuest
	release
	end

@ Once: with Celebi not caught, Kurt takes the GS Ball again.
AzaleaTown_KurtsHouse_EventScript_OpenForestQuest::
	setflag FLAG_QUEST_FOREST_OPEN
	questadded QUEST_FOREST
	return

AzaleaTown_KurtsHouse_EventScript_KurtGsBall3::
	msgbox KurtsHouse_Text_Forest, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox KurtsHouse_Text_BallAnyway, MSGBOX_DEFAULT
	closemessage
	goto AzaleaTown_KurtsHouse_EventScript_Kurt2
	release
	end
KurtsHouse_Text_BallAnyway:
	.string "Anyway, can I make you some BALLS?$"

AzaleaTown_KurtsHouse_EventScript_OakPhoto::
	msgbox KurtsHouse_Text_OakPhoto, MSGBOX_SIGN
	closemessage
	end

AzaleaTown_KurtsHouse_EventScript_CelebiStatue::
	msgbox KurtsHouse_Text_CelebiStatue, MSGBOX_SIGN
	closemessage
	end

AzaleaTownKurt_Movement_Look_Around:
	face_left
	delay_8
	face_right
	delay_8
	face_up
	delay_8
	face_down
	delay_8
	face_left
	step_end

AzaleaTownKurt_Movement_Making_Ball:
	face_up
	walk_in_place_fast_up
	delay_8
	walk_in_place_fast_up
	delay_8
	walk_in_place_fast_up
	step_end

AzaleaTown_KurtsHouse_Movement_Player:
	face_right
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

AzaleaTown_KurtsHouse_Movement_KurtWalkDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

KurtsHouse_Text_KurtGetStarted:
	.string "I'll get started right now!$"

KurtsHouse_Text_KurtMakingBallsMustWait:
	.string "Hm? Who are you?\p"
	.string "{PLAYER}, eh? You want me to make\n"
	.string "some BALLS?\p"
	.string "Sorry, but that'll have to wait.\p"
	.string "Do you know TEAM ROCKET?\n"
	.string "Ah, don't worry.\p"
	.string "I'll tell you anyhow.\p"
	.string "TEAM ROCKET's an evil gang that\n"
	.string "uses POKéMON for their dirty work.\p"
	.string "They're supposed to have disbanded\n"
	.string "three years ago.\p"
	.string "Anyway, they're at the WELL,\n"
	.string "cutting off SLOWPOKETAILS to sell!\p"
	.string "So I'm going to go give them a\n"
	.string "lesson in pain!\p"
	.string "Hang on, SLOWPOKE! Old KURT\n"
	.string "is on his way!$"

KurtsHouse_Text_KurtHonoredToMakeBalls:
	.string "Hi, {PLAYER}!\p"
	.string "You handled yourself like a\n"
	.string "real hero at the WELL.\p"
	.string "I like your style!\p"
	.string "I would be honored to make\n"
	.string "BALLS for a trainer like you.\p"
	.string "This is all I have now, \n"
	.string "but take it.$"

KurtsHouse_Text_KurtBallsFromApricorns:
	.string "I make BALLS from BERRIES.\p"
	.string "Collect them from trees and bring\n"
	.string "'em to me.\p"
	.string "I'll make POKé BALLS out of them.$"

KurtsHouse_Text_KurtAskYouHaveAnApricorn:
	.string "You have BERRIES for me?\p"
	.string "Fine! I'll turn them into POKé BALLS.$"

KurtsHouse_Text_KurtThatsALetdown:
	.string "I don't see any {STR_VAR_1}s!$"

KurtsHouse_Text_KurtFinishedPlural:
	.string "{PLAYER}!\n"
	.string "Your {STR_VAR_1}s are done. Here!$"

KurtsHouse_Text_KurtObtainedPlural:
	.string "{PLAYER} obtained\n"
	.string "{STR_VAR_2} {STR_VAR_1}s!$"

KurtsHouse_Text_KurtFinishedSingular:
	.string "{PLAYER}!\n"
	.string "Your {STR_VAR_1} is done. Here!$"

KurtsHouse_Text_KurtObtainedSingular:
	.string "{PLAYER} obtained\n"
	.string "the {STR_VAR_1}!$"

KurtsHouse_Text_KurtTurnedOutGreat:
	.string "That turned out great.\p"
	.string "Try catching POKéMON with it.$"

KurtsHouse_Text_KurtWhatIsThat:
	.string "Wh-what is that?\p"
	.string "I've never seen one before.\p"
	.string "It looks a like a POKé BALL, but\n"
	.string "it appears to be something else.\p"
	.string "Let me check it for you.$"

KurtsHouse_Text_KurtImCheckingItNow:
	.string "I'm checking it now.$"

KurtsHouse_Text_KurtAhHaISee:
	.string "Ah-ha! I see! So…$"

KurtsHouse_Text_KurtThisBallStartedToShake:
	.string "{PLAYER}!\p"
	.string "This BALL started to shake\n"
	.string "while I was checking it.\p"
	.string "There must be something to this!$"

KurtsHouse_Text_Kurt_Whatwasthat:
	.string "What was that sound?!\p"
	.string "Let's go outside to investigate!$"

KurtsHouse_Text_GranddaughterSlowpokeGone:
	.string "The SLOWPOKE are gone… \n"
	.string "Were they taken away by bad people?$"

KurtsHouse_Text_GranddaughterLonely:
	.string "Grandpa's gone… I'm so lonely…$"

KurtsHouse_Text_GranddaughterSlowpokeBack:
	.string "The SLOWPOKE my dad gave me came back!\p"
	.string "Its TAIL is growing back too!$"

KurtsHouse_Text_GranddaughterDad:
	.string "Dad works at SILPH where\n"
	.string "he studies POKé BALLS.\p"
	.string "I have to stay home\n"
	.string "with Grandpa and SLOWPOKE.$"

KurtsHouse_Text_GranddaughterHelp:
	.string "I get to help Grandpa now!\p"
	.string "We'll make good BALLS\n"
	.string "for you, so please wait!$"

KurtsHouse_Text_GranddaughterFun:
	.string "It's fun to make BALLS!$"

KurtsHouse_Text_GranddaughterSound:
	.string "Did that sound come from\n"
	.string "ILEX FOREST????$"

KurtsHouse_Text_Forest:
	.string "Did you check ILEX FOREST yet?\n"
	.string "It sounds very restless.$"

KurtsHouse_Text_Slowpoke:
	.string "SLOWPOKE: … Yawn?$"

KurtsHouse_Text_OakPhoto:
	.string "…A young PROF. OAK?$"

KurtsHouse_Text_CelebiStatue:
	.string "It's a statue of the forest's\n"
	.string "protector.$"

@ ---- Side quest E: Kurt's Balls (docs/plans/side-quests.md) ----
@ Prizes in sKurtBallPrizes, state in VAR_SQ_KURT_BALLS, read and written by the
@ KurtBalls_* specials (src/side_quests.c). A call at the head of Kurt's talk,
@ before the GS Ball branches (states 8-9 close the script). Texts by the
@ user (plan D1, 29/11); the "after" line is said on every visit once done.
@ giveitem writes gStringVar1 and 0x8006/0x8007, so the specials are asked
@ again after it, before the next text.
AzaleaTown_KurtsHouse_EventScript_KurtBalls::
	special KurtBalls_GetScriptState
	switch VAR_RESULT
	case KURT_BALLS_STATE_NEW, AzaleaTown_KurtsHouse_EventScript_KurtBallsIntro
	case KURT_BALLS_STATE_ACTIVE, AzaleaTown_KurtsHouse_EventScript_KurtBallsReminder
	case KURT_BALLS_STATE_REWARD, AzaleaTown_KurtsHouse_EventScript_KurtBallsPrize
	case KURT_BALLS_STATE_FINAL, AzaleaTown_KurtsHouse_EventScript_KurtBallsFinal
	case KURT_BALLS_STATE_DONE, AzaleaTown_KurtsHouse_EventScript_KurtBallsAfter
	return

AzaleaTown_KurtsHouse_EventScript_KurtBallsIntro::
	msgbox KurtsHouse_Text_KurtBallsIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AzaleaTown_KurtsHouse_EventScript_KurtBallsDeclined
	special KurtBalls_Accept
	special KurtBalls_BufferMissing
	msgbox KurtsHouse_Text_KurtBallsAccepted, MSGBOX_DEFAULT
	questadded QUEST_KURT_BALLS
	return

AzaleaTown_KurtsHouse_EventScript_KurtBallsDeclined::
	msgbox KurtsHouse_Text_KurtBallsDeclined, MSGBOX_DEFAULT
	return

@ Nothing to say before the first Ball is done: the book has the list.
AzaleaTown_KurtsHouse_EventScript_KurtBallsReminder::
	special KurtBalls_BufferMissing
	goto_if_eq VAR_RESULT, 0, AzaleaTown_KurtsHouse_EventScript_KurtBallsEnd
	msgbox KurtsHouse_Text_KurtBallsReminder, MSGBOX_DEFAULT
AzaleaTown_KurtsHouse_EventScript_KurtBallsEnd::
	return

AzaleaTown_KurtsHouse_EventScript_KurtBallsPrize::
	msgbox KurtsHouse_Text_KurtBallsPrize, MSGBOX_DEFAULT
	special KurtBalls_GetScriptState
	giveitem VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special KurtBalls_MarkStepGiven
	special KurtBalls_GetScriptState
	goto_if_eq VAR_RESULT, KURT_BALLS_STATE_REWARD, AzaleaTown_KurtsHouse_EventScript_KurtBallsPrize
	goto_if_eq VAR_RESULT, KURT_BALLS_STATE_FINAL, AzaleaTown_KurtsHouse_EventScript_KurtBallsFinal
	return

AzaleaTown_KurtsHouse_EventScript_KurtBallsFinal::
	msgbox KurtsHouse_Text_KurtBallsFinal, MSGBOX_DEFAULT
	special KurtBalls_GetScriptState
	giveitem VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special KurtBalls_MarkStepGiven
	return

AzaleaTown_KurtsHouse_EventScript_KurtBallsAfter::
	msgbox KurtsHouse_Text_KurtBallsAfter, MSGBOX_DEFAULT
	return

KurtsHouse_Text_KurtBallsIntro:
	.string "I see you're interested in my\n"
	.string "work.\p"
	.string "But I want to see whether my\n"
	.string "creations really work in the field,\l"
	.string "so I have a challenge for you.\p"
	.string "Catch at least one POKéMON with\n"
	.string "each of my BALLS. For every one\l"
	.string "that does, you get a prize.\p"
	.string "Are you in?$"

KurtsHouse_Text_KurtBallsAccepted:
	.string "Perfect! The BALLS to use are:\p"
	.string "{STR_VAR_1}$"

KurtsHouse_Text_KurtBallsDeclined:
	.string "Never mind. Whenever you like,\n"
	.string "I'd be glad of your help!$"

KurtsHouse_Text_KurtBallsReminder:
	.string "I see you've already put some of\n"
	.string "my creations to use.\p"
	.string "You still need:\p"
	.string "{STR_VAR_1}$"

KurtsHouse_Text_KurtBallsPrize:
	.string "Well done! Here's your prize for\n"
	.string "using my creations.$"

KurtsHouse_Text_KurtBallsFinal:
	.string "Excellent! Every one of my BALLS\n"
	.string "has proved itself.\p"
	.string "Here's your final prize.\n"
	.string "See you soon!$"

KurtsHouse_Text_KurtBallsAfter:
	.string "You helped me with my creations.\n"
	.string "Thank you!$"
