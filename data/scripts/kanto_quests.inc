@ Side quests of Kanto (docs/plans/side-quests-3.md): Garbage Disposal in Celadon
@ City, The Cat Burglars in Cerulean City. What the scripts can't do: src/kanto_quests.c.
@ State: src/side_deliveries.c. Dialogues: written by the owner of the project, in
@ Italian; those marked "added" are not.

@ ==== Garbage Disposal ====

@ From Celadon City's OnTransition. The night is this visit's only.
Garbage_EventScript_PreparePond::
	setflag FLAG_TEMP_6
	specialvar VAR_RESULT, Garbage_TakeScene
	copyvar VAR_TEMP_7, VAR_RESULT
	goto_if_ne VAR_TEMP_7, GARBAGE_SCENE_NIGHT, Garbage_EventScript_Return
	special FogShadow_SetNight
	@ Nobody else on that road: the grunt works alone.
	setflag FLAG_TEMP_ROCKET_RECRUIT
	setobjectxyperm LOCALID_CELADON_LASS, 0, 0
Garbage_EventScript_Return::
	return

@ After lock and faceplayer.
Garbage_EventScript_OldMan::
	specialvar VAR_RESULT, Garbage_IsNight
	goto_if_eq VAR_RESULT, TRUE, Garbage_EventScript_Hint
	deliverygoto QUEST_GARBAGE, DELIVERY_STATE_LOCKED, Garbage_EventScript_TooEarly
	deliverygoto QUEST_GARBAGE, DELIVERY_STATE_ACTIVE, Garbage_EventScript_Again
	deliverygoto QUEST_GARBAGE, DELIVERY_STATE_REWARD, Garbage_EventScript_Give
	deliverygoto QUEST_GARBAGE, DELIVERY_STATE_DONE, Garbage_EventScript_Done
	msgbox Garbage_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Garbage_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_GARBAGE, QUEST_STATE_ACTIVE
	questadded QUEST_GARBAGE
	msgbox Garbage_Text_Wait, MSGBOX_DEFAULT
	goto Garbage_EventScript_NightFalls

@ Lost, or gone away in the middle of the night.
Garbage_EventScript_Again::
	msgbox Garbage_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Garbage_EventScript_Refused
Garbage_EventScript_NightFalls::
	closemessage
	setvar VAR_0x8004, GARBAGE_SCENE_NIGHT
	goto Garbage_EventScript_ToTheLawn

@ VAR_0x8004: GARBAGE_SCENE_*.
Garbage_EventScript_ToTheLawn::
	fadescreen FADE_TO_BLACK
	delay 40
	special Garbage_ArmScene
	warpsilent MAP_CELADON_CITY_HNS, 25, 19
	waitstate
	releaseall
	end

Garbage_EventScript_TooEarly::
	msgbox CeladonCity_Text_Gramps1, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Garbage_EventScript_Refused::
	msgbox Garbage_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Garbage_EventScript_Hint::
	msgbox Garbage_Text_Hint, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Garbage_EventScript_Done::
	msgbox Garbage_Text_After, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Garbage_EventScript_Give::
	msgbox Garbage_Text_Give, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_SLUDGE
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_GARBAGE, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

@ The player and the old man on the lawn, the grunt on the road beyond the pond.
Garbage_EventScript_Night::
	lockall
	setvar VAR_TEMP_7, GARBAGE_SCENE_NONE
	setspeaker Garbage_Text_OldManName
	delay 40
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Garbage_Movement_CameraToRoad
	waitmovement LOCALID_CAMERA
	clearflag FLAG_TEMP_6
	addobject LOCALID_CELADON_POND_ROCKET
	applymovement LOCALID_CELADON_POND_ROCKET, Garbage_Movement_RocketComes
	waitmovement LOCALID_CELADON_POND_ROCKET
	@ Where he stays, and comes back to if the player goes far and returns.
	setobjectxyperm LOCALID_CELADON_POND_ROCKET, 28, 23
	delay 30
	special Garbage_ThrowSack
	delay 50
	playmoncry SPECIES_GRIMER, CRY_MODE_NORMAL
	applymovement LOCALID_CELADON_POND_OLD_MAN, Common_Movement_ExclamationMark
	waitmovement LOCALID_CELADON_POND_OLD_MAN
	waitmoncry
	applymovement LOCALID_CAMERA, Garbage_Movement_CameraBack
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	applymovement LOCALID_CELADON_POND_OLD_MAN, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox Garbage_Text_See, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CELADON_POND_OLD_MAN, Common_Movement_FaceDown
	waitmovement LOCALID_CELADON_POND_OLD_MAN
	special Garbage_ResumeNight
	releaseall
	end

@ From the road or from the water.
Garbage_EventScript_Rocket::
	lock
	faceplayer
	setspeakertrainer TRAINER_POND_GRUNT_HNS
	playbgm MUS_HG_ENCOUNTER_ROCKET, FALSE
	msgbox Garbage_Text_Grunt, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_POND_GRUNT_HNS, Garbage_Text_GruntBeaten
	questlog QUEST_LOG_SET_STATE, QUEST_GARBAGE, QUEST_STATE_REWARD
	setspeakertrainer TRAINER_POND_GRUNT_HNS
	msgbox Garbage_Text_GruntFlees, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8005, VAR_0x8006
	goto_if_gt VAR_0x8005, 28, Garbage_EventScript_FleesWest
	applymovement LOCALID_CELADON_POND_ROCKET, Garbage_Movement_FleesEast
	goto Garbage_EventScript_Fled
Garbage_EventScript_FleesWest::
	applymovement LOCALID_CELADON_POND_ROCKET, Garbage_Movement_FleesWest
Garbage_EventScript_Fled::
	waitmovement LOCALID_CELADON_POND_ROCKET
	setvar VAR_0x8004, GARBAGE_SCENE_THANKS
	goto Garbage_EventScript_ToTheLawn

@ At the real time again.
Garbage_EventScript_Thanks::
	lockall
	setvar VAR_TEMP_7, GARBAGE_SCENE_NONE
	setspeaker Garbage_Text_OldManName
	delay 30
	applymovement LOCALID_CELADON_POND_OLD_MAN, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox Garbage_Text_Give, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_SLUDGE
	call_if_eq VAR_RESULT, TRUE, Garbage_EventScript_Complete
	call_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_SayBagFull
	closemessage
	applymovement LOCALID_CELADON_POND_OLD_MAN, Common_Movement_FaceDown
	waitmovement LOCALID_CELADON_POND_OLD_MAN
	releaseall
	end

Garbage_EventScript_Complete::
	questlog QUEST_LOG_SET_STATE, QUEST_GARBAGE, QUEST_STATE_COMPLETED
	setvar VAR_RESULT, TRUE
	return

@ (25, 19) to (26, 22): the road, clear of the message box.
Garbage_Movement_CameraToRoad:
	walk_down
	walk_down
	walk_down
	walk_right
	step_end

Garbage_Movement_CameraBack:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ From the Game Corner's side, past the edge of the screen.
Garbage_Movement_RocketComes:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	delay_16
	delay_16
	face_up
	step_end

Garbage_Movement_FleesEast:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Garbage_Movement_FleesWest:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Garbage_Text_OldManName:
	.string "OLD MAN$"

Garbage_Text_Ask:
	.string "TRAINER! May I ask you a favor?\p"
	.string "For many nights now, somebody has\n"
	.string "been coming to dump garbage in this\l"
	.string "pond.\p"
	.string "I'd like to face them, but I'm too\n"
	.string "old, and I have no POKéMON to\l"
	.string "protect me.\p"
	.string "Could you wait for them with me and\n"
	.string "tell them to stop?\p"
	.string "The GRIMER and MUK that live in this\n"
	.string "pond are restless. That garbage is\l"
	.string "no good for them…$"

Garbage_Text_Refused:
	.string "Oh, okay… If you change your mind,\n"
	.string "come back. We'll always be here…$"

Garbage_Text_Wait:
	.string "Thank you! They might come this very\n"
	.string "night!\p"
	.string "I'll make something to eat while we\n"
	.string "wait, and I can tell you about the\l"
	.string "war between KANTO and JOHTO, back\l"
	.string "when I was young…$"

@ Added.
Garbage_Text_Again:
	.string "They're still dumping garbage here.\p"
	.string "Shall we wait for them again\n"
	.string "tonight?$"

Garbage_Text_See:
	.string "There! That must be one of them!\p"
	.string "Go, please, and be careful!$"

Garbage_Text_Hint:
	.string "Do you need something?\p"
	.string "If I were you, I'd hurry, before\n"
	.string "they dump it all and leave!$"

Garbage_Text_Grunt:
	.string "Hey, you! What do you want?\p"
	.string "This? I'm just feeding the GRIMER!\p"
	.string "The GAME CORNER's storeroom won't\n"
	.string "clean itself, will it? Hahahaha!\p"
	.string "Mind your own business, kid, and\n"
	.string "leave me alone.\p"
	.string "What? I'm bothering the old man?\p"
	.string "Let him come and tell me himself.\n"
	.string "You'll see how happy he'll be!\p"
	.string "Oh, come on, what do you want?\n"
	.string "Fine, bring it on, then!$"

Garbage_Text_GruntBeaten:
	.string "All right, all right,\n"
	.string "we're leaving!$"

Garbage_Text_GruntFlees:
	.string "We'll find another place to lay our\n"
	.string "stuff down. Farewell.$"

Garbage_Text_Give:
	.string "Thank you, young one! I saw and\n"
	.string "heard everything.\p"
	.string "That scoundrel… Who knows where\n"
	.string "he'll go to dump his trash now.\p"
	.string "Anyway, thank you, from the GRIMER\n"
	.string "and the MUK too!\p"
	.string "Here is your reward!$"

Garbage_Text_After:
	.string "The pond is cleaner now. Maybe even\n"
	.string "too clean, ohoho!$"

@ ==== The Cat Burglars ====

@ ---- The robbed man's house ----

@ The Meowth lives here from the visit after the reward on.
CatBurglars_EventScript_PrepareHouse::
	setflag FLAG_TEMP_1
	questlog QUEST_LOG_GET_STATE, QUEST_CAT_BURGLARS
	call_if_eq VAR_RESULT, QUEST_STATE_COMPLETED, CatBurglars_EventScript_MeowthIsHome
	end

CatBurglars_EventScript_MeowthIsHome::
	clearflag FLAG_TEMP_1
	return

@ After lock and faceplayer.
CatBurglars_EventScript_Man::
	deliverygoto QUEST_CAT_BURGLARS, DELIVERY_STATE_LOCKED, CatBurglars_EventScript_TooEarly
	deliverygoto QUEST_CAT_BURGLARS, DELIVERY_STATE_ACTIVE, CatBurglars_EventScript_Back
	deliverygoto QUEST_CAT_BURGLARS, DELIVERY_STATE_REWARD, CatBurglars_EventScript_Give
	deliverygoto QUEST_CAT_BURGLARS, DELIVERY_STATE_DONE, CatBurglars_EventScript_Done
	msgbox CatBurglars_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CatBurglars_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_CAT_BURGLARS, QUEST_STATE_ACTIVE
	questadded QUEST_CAT_BURGLARS
CatBurglars_EventScript_Back::
	msgbox CatBurglars_Text_Back, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

CatBurglars_EventScript_TooEarly::
	msgbox CeruleanPolice_Text_FishingGuru, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

CatBurglars_EventScript_Refused::
	msgbox CatBurglars_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

CatBurglars_EventScript_Give::
	msgbox CatBurglars_Text_Give, MSGBOX_DEFAULT
	giveitem ITEM_BIG_NUGGET
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_CAT_BURGLARS, QUEST_STATE_COMPLETED
CatBurglars_EventScript_StillLooking::
	msgbox CatBurglars_Text_Abandoned, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

CatBurglars_EventScript_Done::
	goto_if_set FLAG_TEMP_1, CatBurglars_EventScript_StillLooking
	msgbox CatBurglars_Text_After, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

CatBurglars_EventScript_HomeMeowth::
	lock
	faceplayer
	callnative SideQuestMarks_Hide
	playmoncry SPECIES_MEOWTH, CRY_MODE_WEAK
	setvar VAR_0x8005, LOCALID_CERULEAN_HOUSE2_MEOWTH
	setvar VAR_0x8006, SIDE_EMOTE_SAD
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	delay 20
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	setvar VAR_0x8005, LOCALID_CERULEAN_HOUSE2_MEOWTH
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	release
	end

@ ---- Route 5 ----

CatBurglars_EventScript_PrepareRoute5::
	setflag FLAG_TEMP_1
	special CatBurglars_GetScriptStage
	goto_if_ne VAR_RESULT, BURGLARS_STAGE_CHASE, CatBurglars_EventScript_Return
	clearflag FLAG_TEMP_1
	setvar VAR_TEMP_7, 1
CatBurglars_EventScript_Return::
	return

@ It sees the player and runs down into the Underground Path.
CatBurglars_EventScript_RouteMeowth::
	lockall
	setvar VAR_TEMP_7, 0
	special CatBurglars_ShowGlint
	applymovement LOCALID_ROUTE5_BURGLARS_MEOWTH, CatBurglars_Movement_MeowthLooks
	waitmovement LOCALID_ROUTE5_BURGLARS_MEOWTH
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	playse SE_PIN
	applymovement LOCALID_ROUTE5_BURGLARS_MEOWTH, Common_Movement_ExclamationMark
	waitmovement LOCALID_ROUTE5_BURGLARS_MEOWTH
	delay 40
	applymovement LOCALID_ROUTE5_BURGLARS_MEOWTH, Common_Movement_FaceUp
	waitmovement LOCALID_ROUTE5_BURGLARS_MEOWTH
	opendoor 30, 34
	waitdooranim
	applymovement LOCALID_ROUTE5_BURGLARS_MEOWTH, CatBurglars_Movement_MeowthIntoDoor
	waitmovement LOCALID_ROUTE5_BURGLARS_MEOWTH
	setflag FLAG_TEMP_1
	removeobject LOCALID_ROUTE5_BURGLARS_MEOWTH
	closedoor 30, 34
	waitdooranim
	releaseall
	end

@ To where the player can be, then away.
CatBurglars_Movement_MeowthLooks:
	face_left
	delay_16
	delay_16
	delay_16
	step_end

CatBurglars_Movement_MeowthIntoDoor:
	walk_fast_up
	set_invisible
	step_end

@ ---- The Underground Path ----

@ The thieves are across the middle of the tunnel, the accomplice on the player's
@ side. FLAG_TEMP_1: the thieves, 2: the Meowth, 3: the loot.
CatBurglars_EventScript_PrepareTunnel::
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	special CatBurglars_GetScriptStage
	copyvar VAR_TEMP_6, VAR_RESULT
	goto_if_eq VAR_TEMP_6, BURGLARS_STAGE_LOOT, CatBurglars_EventScript_OnlyLoot
	goto_if_lt VAR_TEMP_6, BURGLARS_STAGE_CHASE, CatBurglars_EventScript_End
	clearflag FLAG_TEMP_1
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	setvar VAR_TEMP_7, 1
	setvar VAR_TEMP_8, 1
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_gt VAR_TEMP_2, 20, CatBurglars_EventScript_FromSouth
	setobjectxyperm LOCALID_SAFFRONTUNNEL_UNCLE_RAGE, 2, 8
	setobjectmovementtype LOCALID_SAFFRONTUNNEL_UNCLE_RAGE, MOVEMENT_TYPE_FACE_RIGHT
	goto_if_eq VAR_TEMP_6, BURGLARS_STAGE_BOSS, CatBurglars_EventScript_AccompliceBeaten
	end

CatBurglars_EventScript_FromSouth::
	setobjectxyperm LOCALID_SAFFRONTUNNEL_UNCLE_RAGE, 4, 35
	setobjectmovementtype LOCALID_SAFFRONTUNNEL_UNCLE_RAGE, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_TUNNEL_BURGLAR_1, 2, 20
	setobjectmovementtype LOCALID_TUNNEL_BURGLAR_1, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_TUNNEL_BURGLAR_2, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_TUNNEL_MEOWTH, MOVEMENT_TYPE_FACE_DOWN
	goto_if_eq VAR_TEMP_6, BURGLARS_STAGE_BOSS, CatBurglars_EventScript_AccompliceBeaten
	end

@ The player lost to the other one: he has nothing left to send out.
CatBurglars_EventScript_AccompliceBeaten::
	setobjectxyperm LOCALID_TUNNEL_BURGLAR_1, 4, 19
	end

CatBurglars_EventScript_OnlyLoot::
	clearflag FLAG_TEMP_3
CatBurglars_EventScript_End::
	end

@ The man of the Underground Path, at the foot of the stairs.
CatBurglars_EventScript_Warning::
	lockall
	setvar VAR_TEMP_8, 0
	setspeaker CatBurglars_Text_TunnelManName
	playse SE_PIN
	applymovement LOCALID_SAFFRONTUNNEL_UNCLE_RAGE, Common_Movement_ExclamationMark
	waitmovement LOCALID_SAFFRONTUNNEL_UNCLE_RAGE
	msgbox CatBurglars_Text_Warning, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CatBurglars_EventScript_HideoutNorth::
	lockall
	setvar VAR_TEMP_7, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	call CatBurglars_EventScript_Battles
	applymovement LOCALID_TUNNEL_BURGLAR_2, CatBurglars_Movement_RunsDown
	delay 16
	call_if_eq VAR_TEMP_9, 1, CatBurglars_EventScript_FollowsDown2
	call_if_eq VAR_TEMP_9, 2, CatBurglars_EventScript_FollowsDown1
	call_if_ge VAR_TEMP_9, 3, CatBurglars_EventScript_FollowsDown
	call CatBurglars_EventScript_ThievesGone
	applymovement LOCALID_TUNNEL_MEOWTH, CatBurglars_Movement_MeowthLeavesDown
	goto CatBurglars_EventScript_MeowthGone

CatBurglars_EventScript_HideoutSouth::
	lockall
	setvar VAR_TEMP_7, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call CatBurglars_EventScript_Battles
	applymovement LOCALID_TUNNEL_BURGLAR_2, CatBurglars_Movement_RunsUp
	delay 16
	call_if_eq VAR_TEMP_9, 1, CatBurglars_EventScript_FollowsUp2
	call_if_eq VAR_TEMP_9, 2, CatBurglars_EventScript_FollowsUp1
	call_if_ge VAR_TEMP_9, 3, CatBurglars_EventScript_FollowsUp
	call CatBurglars_EventScript_ThievesGone
	applymovement LOCALID_TUNNEL_MEOWTH, CatBurglars_Movement_MeowthLeavesUp
	goto CatBurglars_EventScript_MeowthGone

@ VAR_TEMP_9: the column the accomplice is left in.
CatBurglars_EventScript_Battles::
	playbgm MUS_HG_ENCOUNTER_SUSPICIOUS_1, FALSE
	setvar VAR_TEMP_9, 4
	special CatBurglars_GetScriptStage
	goto_if_eq VAR_RESULT, BURGLARS_STAGE_BOSS, CatBurglars_EventScript_BattleBoss
	setspeakertrainer TRAINER_CAT_BURGLAR_1_HNS
	playse SE_PIN
	applymovement LOCALID_TUNNEL_BURGLAR_1, Common_Movement_ExclamationMark
	waitmovement LOCALID_TUNNEL_BURGLAR_1
	@ In front of the player.
	getplayerxy VAR_TEMP_9, VAR_TEMP_2
	call_if_eq VAR_TEMP_9, 1, CatBurglars_EventScript_StepLeft
	call_if_eq VAR_TEMP_9, 3, CatBurglars_EventScript_StepRight
	call_if_eq VAR_TEMP_9, 4, CatBurglars_EventScript_StepRight2
	msgbox CatBurglars_Text_Accomplice, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAT_BURGLAR_1_HNS, CatBurglars_Text_AccompliceBeaten
	delay 20
	playbgm MUS_HG_ENCOUNTER_SUSPICIOUS_1, FALSE
CatBurglars_EventScript_BattleBoss::
	setspeakertrainer TRAINER_CAT_BURGLAR_2_HNS
	playse SE_PIN
	applymovement LOCALID_TUNNEL_BURGLAR_2, Common_Movement_ExclamationMark
	waitmovement LOCALID_TUNNEL_BURGLAR_2
	msgbox CatBurglars_Text_Boss, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_CAT_BURGLAR_2_HNS, CatBurglars_Text_BossBeaten
	setspeakertrainer TRAINER_CAT_BURGLAR_2_HNS
	msgbox CatBurglars_Text_ThievesFlee, MSGBOX_DEFAULT
	closemessage
	return

CatBurglars_EventScript_StepLeft::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_StepLeft
	waitmovement LOCALID_TUNNEL_BURGLAR_1
	goto CatBurglars_EventScript_StepFace
CatBurglars_EventScript_StepRight::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_StepRight
	waitmovement LOCALID_TUNNEL_BURGLAR_1
	goto CatBurglars_EventScript_StepFace
CatBurglars_EventScript_StepRight2::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_StepRight2
	waitmovement LOCALID_TUNNEL_BURGLAR_1
CatBurglars_EventScript_StepFace::
	applymovement LOCALID_TUNNEL_BURGLAR_1, Common_Movement_FacePlayer
	waitmovement LOCALID_TUNNEL_BURGLAR_1
	return

CatBurglars_EventScript_FollowsDown2::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_FollowsDown2
	return
CatBurglars_EventScript_FollowsDown1::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_FollowsDown1
	return
CatBurglars_EventScript_FollowsDown::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_RunsDown
	return
CatBurglars_EventScript_FollowsUp2::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_FollowsUp2
	return
CatBurglars_EventScript_FollowsUp1::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_FollowsUp1
	return
CatBurglars_EventScript_FollowsUp::
	applymovement LOCALID_TUNNEL_BURGLAR_1, CatBurglars_Movement_RunsUp
	return

@ The Meowth watches them go, does not understand, then does.
CatBurglars_EventScript_ThievesGone::
	delay 16
	applymovement LOCALID_TUNNEL_MEOWTH, CatBurglars_Movement_MeowthTurnsToThieves
	waitmovement 0
	waitmovement LOCALID_TUNNEL_BURGLAR_2
	waitmovement LOCALID_TUNNEL_BURGLAR_1
	setflag FLAG_TEMP_1
	removeobject LOCALID_TUNNEL_BURGLAR_1
	removeobject LOCALID_TUNNEL_BURGLAR_2
	delay 40
	applymovement LOCALID_TUNNEL_MEOWTH, CatBurglars_Movement_MeowthWonders
	waitmovement LOCALID_TUNNEL_MEOWTH
	delay 60
	playmoncry SPECIES_MEOWTH, CRY_MODE_WEAK
	setvar VAR_0x8005, LOCALID_TUNNEL_MEOWTH
	setvar VAR_0x8006, SIDE_EMOTE_SAD
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	delay 20
	return

CatBurglars_EventScript_MeowthGone::
	waitmovement LOCALID_TUNNEL_MEOWTH
	setflag FLAG_TEMP_2
	removeobject LOCALID_TUNNEL_MEOWTH
	releaseall
	end

@ It stays there until it is picked up.
CatBurglars_EventScript_Loot::
	lock
	setflag FLAG_TEMP_3
	removeobject LOCALID_TUNNEL_LOOT
	questlog QUEST_LOG_SET_STATE, QUEST_CAT_BURGLARS, QUEST_STATE_REWARD
	speakeroff
	playfanfare MUS_HG_OBTAIN_KEY_ITEM
	message CatBurglars_Text_LootFound
	waitfanfare
	waitmessage
	waitbuttonpress
	closemessage
	release
	end

CatBurglars_Movement_StepLeft:
	walk_left
	step_end

CatBurglars_Movement_StepRight2:
	walk_right
CatBurglars_Movement_StepRight:
	walk_right
	step_end

@ Past the loot and the Meowth, in columns 3 and 4.
CatBurglars_Movement_FollowsDown2:
	walk_fast_right
CatBurglars_Movement_FollowsDown1:
	walk_fast_right
CatBurglars_Movement_RunsDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

CatBurglars_Movement_FollowsUp2:
	walk_fast_right
CatBurglars_Movement_FollowsUp1:
	walk_fast_right
CatBurglars_Movement_RunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ Toward the two who run past, on its right: away from the player could be the wall.
CatBurglars_Movement_MeowthTurnsToThieves:
	face_right
	step_end

CatBurglars_Movement_MeowthWonders:
	emote_question_mark
	delay_16
	delay_16
	delay_16
	step_end

CatBurglars_Movement_MeowthLeavesDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	delay_16
	delay_16
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

CatBurglars_Movement_MeowthLeavesUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	delay_16
	delay_16
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

CatBurglars_Text_TunnelManName:
	.string "MAN$"

CatBurglars_Text_Ask:
	.string "Do come in, TRAINER, make yourself\n"
	.string "at home!\p"
	.string "After all, everybody does! This is\n"
	.string "the third time we've been robbed!\p"
	.string "The police seem to be groping in the\n"
	.string "dark, and we're getting fed up!\p"
	.string "Would you give us a hand?\n"
	.string "We'll reward you!$"

CatBurglars_Text_Refused:
	.string "Sure. You're just like the police,\n"
	.string "eh?$"

CatBurglars_Text_Back:
	.string "Have you tried asking around?\p"
	.string "Maybe you'll do a better job than\n"
	.string "the police. Not that it takes much,\l"
	.string "eh!$"

CatBurglars_Text_Woman:
	.string "You're helping us? Oh, thank you!\p"
	.string "I can only tell you what I already\n"
	.string "told the police…\p"
	.string "Only things that shine are gone,\n"
	.string "even the cheap ones.\p"
	.string "What is worth a lot but doesn't\n"
	.string "shine was left behind.\p"
	.string "I wouldn't know what to make of\n"
	.string "it…$"

CatBurglars_Text_Granny:
	.string "Oh, you're helping with the\n"
	.string "burglaries? I knew you could be\l"
	.string "trusted!\p"
	.string "The night they robbed me, I heard\n"
	.string "light footsteps on the roof.\p"
	.string "I told myself it was some night\n"
	.string "POKéMON and went back to sleep.\l"
	.string "I should have thought twice…$"

CatBurglars_Text_Hiker:
	.string "Those darn thieves! Are you helping\n"
	.string "the police?\p"
	.string "I followed them! Well, I tried to…\p"
	.string "They were heading south!!\n"
	.string "Toward SAFFRON CITY!$"

CatBurglars_Text_Warning:
	.string "Hey, you! Watch out, there are bad\n"
	.string "people in here.$"

CatBurglars_Text_Accomplice:
	.string "Hey, you! What are you doing here?\n"
	.string "Did you follow us, by any chance?\p"
	.string "Well, you won't be telling anyone!$"

CatBurglars_Text_AccompliceBeaten:
	.string "Ooof… Looks like I'll be the\n"
	.string "one telling someone…$"

CatBurglars_Text_Boss:
	.string "You've got guts, kid, coming all the\n"
	.string "way here.\p"
	.string "We made ourselves a nice little pile\n"
	.string "thanks to our MEOWTH, and we were\l"
	.string "already thinking of a change of\l"
	.string "air…\p"
	.string "Let's say you're making it easier\n"
	.string "for us…$"

CatBurglars_Text_BossBeaten:
	.string "Maybe we should change\n"
	.string "region altogether…$"

CatBurglars_Text_ThievesFlee:
	.string "Let's go, before the police get\n"
	.string "here! Go, go!$"

@ Added.
CatBurglars_Text_LootFound:
	.string "{PLAYER} recovered the stolen goods!$"

CatBurglars_Text_Give:
	.string "Thank you so much! I knew I could\n"
	.string "count on you!$"

CatBurglars_Text_Abandoned:
	.string "What? They abandoned their MEOWTH?\n"
	.string "Hmm…\p"
	.string "If I run into it, I'll try to bring\n"
	.string "it home with us…\p"
	.string "You don't abandon POKéMON, those\n"
	.string "scoundrels!$"

CatBurglars_Text_After:
	.string "Oh, TRAINER! We lock the door now,\n"
	.string "eh!\p"
	.string "Look who we found! I hope it's\n"
	.string "happier here…$"
