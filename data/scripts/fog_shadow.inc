@ A Shadow in the Fog (docs/plans/side-quests-2.md): Bill's grandpa tells of a
@ song from the sea, and one night takes the player to the cape. Sprites and
@ checks: src/fog_shadow.c. State: src/side_deliveries.c. Dialogues: written by the
@ owner of the project, in Italian; those marked "added" are not.

@ ---- Bill's house ----
@ Hearing the story is accepting the quest; "no" to the second question only
@ puts the night off.

FogShadow_EventScript_Start::
	deliverygoto QUEST_FOG_SHADOW, DELIVERY_STATE_DONE, FogShadow_EventScript_Done
	deliverygoto QUEST_FOG_SHADOW, DELIVERY_STATE_ACTIVE, FogShadow_EventScript_Again
	msgbox FogShadow_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FogShadow_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_FOG_SHADOW, QUEST_STATE_ACTIVE
	callnative SideQuestMarks_Hide
	msgbox FogShadow_Text_Tale, MSGBOX_YESNO
	copyvar VAR_0x8009, VAR_RESULT
	questadded QUEST_FOG_SHADOW
	goto_if_eq VAR_0x8009, NO, FogShadow_EventScript_Refused
	goto FogShadow_EventScript_Tea

FogShadow_EventScript_Again::
	msgbox FogShadow_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FogShadow_EventScript_Refused
FogShadow_EventScript_Tea::
	msgbox FogShadow_Text_Tea, MSGBOX_DEFAULT
	closemessage
	special FogShadow_StopMusic
	fadescreen FADE_TO_BLACK
	delay 20
	special FogShadow_Arm
	warpsilent MAP_ROUTE25_HNS, 98, 19
	waitstate
	release
	end

FogShadow_EventScript_Refused::
	msgbox FogShadow_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FogShadow_EventScript_Done::
	msgbox FogShadow_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ ---- The cape ----

@ From Route 25's OnTransition. Night, fog and who stands there are this visit's
@ only: the next map load undoes them.
FogShadow_EventScript_PrepareCape::
	@ Not FLAG_TEMP_1: it hides the Cut tree of this map.
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_2
	specialvar VAR_RESULT, FogShadow_IsArmed
	goto_if_eq VAR_RESULT, FALSE, FogShadow_EventScript_Return
	clearflag FLAG_TEMP_2
	setflag FLAG_TEMP_HIDE_FOLLOWER
	special FogShadow_SetNight
	setweather WEATHER_FOG_HORIZONTAL
	setobjectxyperm LOCALID_ROUTE25_MISTY, 0, 0
	setobjectxyperm LOCALID_ROUTE25_MAN, 0, 0
	setobjectxyperm LOCALID_ROUTE25_EUSINE, 0, 0
	setobjectxyperm LOCALID_ROUTE25_SUICUNE, 0, 0
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_4, 1
FogShadow_EventScript_Return::
	return

@ Both maps' ON_WARP_INTO_MAP table: a warp leaves the player facing south.
FogShadow_EventScript_FaceNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

@ From the house's OnTransition: back in front of him.
FogShadow_EventScript_PrepareHouse::
	specialvar VAR_RESULT, FogShadow_IsArmed
	call_if_eq VAR_RESULT, TRUE, FogShadow_EventScript_SetComesBack
	return

FogShadow_EventScript_SetComesBack::
	setvar VAR_TEMP_4, 1
	return

@ The player never has the controls: no way to walk off, fly or save.
FogShadow_EventScript_Cape::
	lockall
	setvar VAR_TEMP_1, 0
	special FogShadow_AllowMusic
	setspeaker FogShadow_Text_Name
	applymovement OBJ_EVENT_ID_PLAYER, FogShadow_Movement_FaceUp
	applymovement LOCALID_ROUTE25_GRANDPA, FogShadow_Movement_FaceUp
	waitmovement 0
	delay 40
	playmoncry SPECIES_DRAGONITE, CRY_MODE_DYNAMAX
	delay 60
	applymovement LOCALID_ROUTE25_GRANDPA, FogShadow_Movement_Startled
	waitmovement 0
	waitmoncry
	msgbox FogShadow_Text_Song, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, FogShadow_Movement_PlayerWalksUp
	waitmovement 0
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, FogShadow_Movement_CameraToSea
	waitmovement 0
	delay 40
	setvar VAR_0x8004, 110
	setvar VAR_0x8005, 16
	special FogShadow_ShowEyes
	delay 150
	playmoncry SPECIES_DRAGONITE, CRY_MODE_DYNAMAX
	delay 120
	waitmoncry
	call FogShadow_EventScript_FlyIn
	speakeroff
	msgbox FogShadow_Text_Sad, MSGBOX_DEFAULT
	msgbox FogShadow_Text_Voice, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DRAGONITE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	@ A scripted battle: no Nuzlocke or One Type rule stops the Ball.
	setwildbattle SPECIES_DRAGONITE, 65
	special SideBattle_MakeAlpha
	dowildbattle
	speakeron
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FogShadow_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FogShadow_EventScript_Beaten
	call FogShadow_EventScript_FlyAway
	call FogShadow_EventScript_GrandpaComes
	msgbox FogShadow_Text_Fled, MSGBOX_DEFAULT
	goto FogShadow_EventScript_GoHome

FogShadow_EventScript_Beaten::
	call FogShadow_EventScript_FlyAway
	call FogShadow_EventScript_GrandpaComes
	msgbox FogShadow_Text_Beaten, MSGBOX_DEFAULT
	goto FogShadow_EventScript_GoHome

FogShadow_EventScript_Caught::
	removeobject LOCALID_ROUTE25_DRAGONITE
	questlog QUEST_LOG_SET_STATE, QUEST_FOG_SHADOW, QUEST_STATE_COMPLETED
	call FogShadow_EventScript_GrandpaComes
	msgbox FogShadow_Text_Caught, MSGBOX_DEFAULT
FogShadow_EventScript_GoHome::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, FogShadow_Movement_FaceUp
	waitmovement 0
	fadescreen FADE_TO_BLACK
	delay 30
	special FogShadow_Arm
	warpsilent MAP_ROUTE25_BILLS_HOUSE_HNS, 7, 7
	waitstate
	releaseall
	end

@ From the sea to in front of the player at (98, 16), the camera with it.
FogShadow_EventScript_FlyIn::
	clearflag FLAG_TEMP_3
	addobject LOCALID_ROUTE25_DRAGONITE
	setvar VAR_0x8004, LOCALID_ROUTE25_DRAGONITE
	special FogShadow_Emerge
	@ 12: where its eyes are the two that were already there.
	setvar VAR_0x8005, 12
	setvar VAR_0x8006, 12
	special FogShadow_SetFlight
	applymovement LOCALID_ROUTE25_DRAGONITE, FogShadow_Movement_DragoniteHovers
	waitmovement LOCALID_ROUTE25_DRAGONITE
	special FogShadow_CloseEyes
	setvar VAR_0x8005, 24
	special FogShadow_SetFlight
	playse SE_M_WING_ATTACK
	applymovement LOCALID_ROUTE25_DRAGONITE, FogShadow_Movement_DragoniteFromSea
	delay 16
	applymovement LOCALID_CAMERA, FogShadow_Movement_CameraBack
	delay 48
	playse SE_M_WING_ATTACK
	@ Lower before it turns up: over the edge of the screen it would lose its head.
	setvar VAR_0x8005, 10
	special FogShadow_SetFlight
	waitmovement LOCALID_ROUTE25_DRAGONITE
	setvar VAR_0x8005, 0
	special FogShadow_SetFlight
	applymovement LOCALID_ROUTE25_DRAGONITE, FogShadow_Movement_DragoniteLands
	waitmovement LOCALID_ROUTE25_DRAGONITE
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	delay 20
	waitmoncry
	return

FogShadow_EventScript_FlyAway::
	setvar VAR_0x8004, LOCALID_ROUTE25_DRAGONITE
	setvar VAR_0x8005, 32
	setvar VAR_0x8006, 0
	special FogShadow_SetFlight
	playse SE_M_WING_ATTACK
	applymovement LOCALID_ROUTE25_DRAGONITE, FogShadow_Movement_DragoniteLeaves
	waitmovement LOCALID_ROUTE25_DRAGONITE
	removeobject LOCALID_ROUTE25_DRAGONITE
	setflag FLAG_TEMP_3
	playmoncry SPECIES_DRAGONITE, CRY_MODE_DYNAMAX
	waitmoncry
	return

FogShadow_EventScript_GrandpaComes::
	applymovement LOCALID_ROUTE25_GRANDPA, FogShadow_Movement_GrandpaComes
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FogShadow_Movement_FaceRight
	waitmovement 0
	return

FogShadow_Movement_FaceUp:
	face_up
	step_end

FogShadow_Movement_FaceRight:
	face_right
	step_end

FogShadow_Movement_Startled:
	emote_exclamation_mark
	delay_16
	delay_16
	face_left
	step_end

FogShadow_Movement_PlayerWalksUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

@ (98, 16) to (104, 17), with the sea in the right half of the screen.
FogShadow_Movement_CameraToSea:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

FogShadow_Movement_CameraBack:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

FogShadow_Movement_DragoniteHovers:
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	step_end

@ (110, 18) to (98, 14): two tiles from the player, it is an alpha.
FogShadow_Movement_DragoniteFromSea:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	lock_facing_direction
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	unlock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

FogShadow_Movement_DragoniteLands:
	face_down
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	face_down
	step_end

FogShadow_Movement_DragoniteLeaves:
	walk_in_place_down
	walk_in_place_down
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

@ (99, 19) to (99, 16), beside the player.
FogShadow_Movement_GrandpaComes:
	walk_up
	walk_up
	walk_up
	face_left
	step_end

FogShadow_Text_Name:
	.string "OLD MAN$"

FogShadow_Text_Ask:
	.string "Hello, TRAINER! I have a story for\n"
	.string "you. Would you like to hear it?$"

FogShadow_Text_Tale:
	.string "BILL was little more than a boy. One\n"
	.string "moonless night, he says, he heard a\l"
	.string "song coming from the sea.\p"
	.string "He went to the window to look, and\n"
	.string "all he saw were two white lights,\l"
	.string "far off, staring at him through the\l"
	.string "fog.\p"
	.string "Nothing else. Only darkness.\p"
	.string "Many years went by. Every month he\n"
	.string "heard that song, until one night I\l"
	.string "managed to see those eyes, too.\p"
	.string "Believe me, they were eyes, not\n"
	.string "lights.\p"
	.string "Maybe that's what made BILL throw\n"
	.string "himself into the world of POKéMON.\l"
	.string "Or maybe not. All I know is that I\l"
	.string "still hear that song.\p"
	.string "It should soon be the right night\n"
	.string "again. I don't want to bother BILL\l"
	.string "with these old legends…\p"
	.string "Would you like to look into it with\n"
	.string "me?$"

FogShadow_Text_Refused:
	.string "Oh, all right. Do come back when you\n"
	.string "have more time for this poor old\l"
	.string "man!$"

@ Added.
FogShadow_Text_Again:
	.string "Tonight could be the right night to\n"
	.string "hear that song again.\p"
	.string "Would you like to look into it with\n"
	.string "me?$"

FogShadow_Text_Tea:
	.string "Splendid! It's still early now, but\n"
	.string "there's time for some tea.\p"
	.string "I'll go and make it. In the meantime,\n"
	.string "you can tell me about your\l"
	.string "adventures…$"

FogShadow_Text_Song:
	.string "Do you hear it? A song, coming from\n"
	.string "the sea.\p"
	.string "Try to get closer!$"

FogShadow_Text_Sad:
	.string "DRAGONITE looks sad.\p"
	.string "You hear a voice…\n"
	.string "It's DRAGONITE speaking!$"

FogShadow_Text_Voice:
	.string "“Do not be afraid, TRAINER.\p"
	.string "For years I have wandered these seas,\n"
	.string "looking for someone who is no more.\p"
	.string "My lament travels over the waves\n"
	.string "until it reaches the shore.\p"
	.string "Many years ago I lost my TRAINER in a\n"
	.string "shipwreck, and I have been searching\l"
	.string "ever since. But I am tired.\p"
	.string "I feel a great strength in you.\n"
	.string "Battle me, and help me heal the\l"
	.string "wounds in my soul.”$"

FogShadow_Text_Caught:
	.string "I see it let itself be caught. It\n"
	.string "must have seen a big heart in you.\p"
	.string "I'm happy for you both.$"

FogShadow_Text_Beaten:
	.string "A hard battle doesn't always solve\n"
	.string "things. Perhaps you could try being\l"
	.string "gentler?\p"
	.string "I'm sure it will come back to sing,\n"
	.string "sooner or later.$"

FogShadow_Text_Fled:
	.string "Don't give up. I'm sure it needs\n"
	.string "your help very much.$"

FogShadow_Text_Done:
	.string "We finally helped that poor\n"
	.string "DRAGONITE. Thank you again!$"
