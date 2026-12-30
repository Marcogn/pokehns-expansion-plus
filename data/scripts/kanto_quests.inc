@ Side quests of Kanto (docs/plans/side-quests-3.md): Garbage Disposal in Celadon
@ City, The Cat Burglars in Cerulean City; Mourning Marowak in
@ Lavender Town, Hot Tracks on Cinnabar Island, Blue Tea in Pallet Town. What the scripts can't do: src/kanto_quests.c.
@ State: src/side_deliveries.c. Dialogues: written by the owner of the project, in
@ Italian; those marked "added" are not.

@ ==== Garbage Disposal ====

@ From Celadon City's OnTransition. The night is this visit's only.
Garbage_EventScript_PreparePond::
	setflag FLAG_TEMP_6
	specialvar VAR_RESULT, KantoQuest_TakeScene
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
	special KantoQuest_ArmScene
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
	setvar VAR_TEMP_7, KANTO_SCENE_NONE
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
	setvar VAR_TEMP_7, KANTO_SCENE_NONE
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
	@ Not for who comes out of that door (30, 34): it stands on the step in front of it.
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 30, CatBurglars_EventScript_MeowthIsOut
	goto_if_eq VAR_0x8009, 34, CatBurglars_EventScript_Return
CatBurglars_EventScript_MeowthIsOut::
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

@ ==== Mourning Marowak ====

@ ---- Mr. Fuji's house ----

@ In mourning it does not wander: it looks toward the Radio Tower, east of the house.
Marowak_EventScript_PrepareHouse::
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_NEW, Marowak_EventScript_Mourns
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_ACTIVE, Marowak_EventScript_Mourns
	end

Marowak_EventScript_Mourns::
	setobjectxyperm LOCALID_LAVENDER_FUJI_MAROWAK, 10, 2
	setobjectmovementtype LOCALID_LAVENDER_FUJI_MAROWAK, MOVEMENT_TYPE_FACE_RIGHT
	end

@ After lock and faceplayer. Also the one who comes along to the Soul House.
Marowak_EventScript_Boy::
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_LOCKED, Marowak_EventScript_TooEarly
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_REWARD, Marowak_EventScript_Give
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_DONE, Marowak_EventScript_Done
	special Marowak_GetScriptStage
	goto_if_eq VAR_RESULT, MAROWAK_STAGE_BOX, Marowak_EventScript_Back
	goto_if_eq VAR_RESULT, MAROWAK_STAGE_FUJI, Marowak_EventScript_AskFuji
	goto_if_eq VAR_RESULT, MAROWAK_STAGE_SHOW, Marowak_EventScript_ShowIt
	msgbox Marowak_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Marowak_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_MAROWAK, QUEST_STATE_ACTIVE
	questadded QUEST_MAROWAK
Marowak_EventScript_Back::
	msgbox Marowak_Text_Back, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_TooEarly::
	msgbox LavenderTown_House1_Text_Guy, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_Refused::
	msgbox Marowak_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_AskFuji::
	msgbox Marowak_Text_AskFuji, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_ShowIt::
	msgbox Marowak_Text_ShowIt, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_Done::
	msgbox Marowak_Text_After, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ After lock, from the first Badge that opens the quest on.
Marowak_EventScript_Marowak::
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_REWARD, Marowak_EventScript_Give
	deliverygoto QUEST_MAROWAK, DELIVERY_STATE_DONE, Marowak_EventScript_Chatty
	special Marowak_GetScriptStage
	goto_if_eq VAR_RESULT, MAROWAK_STAGE_SHOW, Marowak_EventScript_Bone
	msgbox LavenderTown_House1_Text_Marowak, MSGBOX_DEFAULT
	msgbox Marowak_Text_Silent, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Marowak_EventScript_Chatty::
	faceplayer
	callnative SideQuestMarks_Hide
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_MAROWAK, CRY_MODE_ENCOUNTER
	msgbox Marowak_Text_Chatty, MSGBOX_DEFAULT
	waitmoncry
	goto SideDelivery_EventScript_End

@ The prize that did not fit in the Bag.
Marowak_EventScript_Give::
	call Marowak_EventScript_GiveClub
	goto SideDelivery_EventScript_End

Marowak_EventScript_GiveClub::
	speakeroff
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	msgbox Marowak_Text_Give, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_THICK_CLUB
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_SayBagFull
	questlog QUEST_LOG_SET_STATE, QUEST_MAROWAK, QUEST_STATE_COMPLETED
	return

@ ---- The bone ----

Marowak_EventScript_Bone::
	faceplayer
	callnative SideQuestMarks_Hide
	delay 30
	speakeroff
	msgbox Marowak_Text_Look, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8005, LOCALID_LAVENDER_FUJI_MAROWAK
	setvar VAR_0x8006, SIDE_EMOTE_SAD
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	playmoncry SPECIES_MAROWAK, CRY_MODE_WEAK
	waitmoncry
	delay 20
	@ The boy, from the kitchen to the end of the fence.
	applymovement LOCALID_LAVENDER_FUJI_BOY, Common_Movement_ExclamationMark
	waitmovement LOCALID_LAVENDER_FUJI_BOY
	applymovement LOCALID_LAVENDER_FUJI_BOY, Marowak_Movement_BoyComes
	waitmovement LOCALID_LAVENDER_FUJI_BOY
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, Marowak_EventScript_FaceBoyBelow
	call_if_ne VAR_0x8008, 9, Marowak_EventScript_FaceBoyAside
	waitmovement 0
	waitmovement LOCALID_LAVENDER_FUJI_BOY
	speakeron
	setspeaker Marowak_Text_BoyName
	msgbox Marowak_Text_Pick, MSGBOX_DEFAULT
	dynmultichoice 18, 7, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, Marowak_Text_OptMarowak, Marowak_Text_OptSoulHouse
	copyvar VAR_0x8008, VAR_RESULT
	removeitem ITEM_GREEN_BOX
	questlog QUEST_LOG_SET_STATE, QUEST_MAROWAK, QUEST_STATE_REWARD
	goto_if_eq VAR_0x8008, 1, Marowak_EventScript_ToTheGrave
	msgbox Marowak_Text_Stays, MSGBOX_DEFAULT
	closemessage
	call Marowak_EventScript_FaceMarowak
	waitmovement 0
	setvar VAR_0x8005, LOCALID_LAVENDER_FUJI_MAROWAK
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	call Marowak_EventScript_GiveClub
	closemessage
	@ Out of the way: next to the fence there is no other way out.
	applymovement LOCALID_LAVENDER_FUJI_BOY, Marowak_Movement_BoyGoesBack
	waitmovement LOCALID_LAVENDER_FUJI_BOY
	goto SideDelivery_EventScript_End

Marowak_EventScript_FaceBoyBelow::
	applymovement LOCALID_LAVENDER_FUJI_BOY, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	return

Marowak_EventScript_FaceBoyAside::
	applymovement LOCALID_LAVENDER_FUJI_BOY, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	return

Marowak_EventScript_FaceMarowak::
	getplayerxy VAR_0x8008, VAR_0x8009
	switch VAR_0x8008
	case 9, Marowak_EventScript_PlayerRight
	case 11, Marowak_EventScript_PlayerLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	return
Marowak_EventScript_PlayerRight::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	return
Marowak_EventScript_PlayerLeft::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	return

Marowak_EventScript_ToTheGrave::
	closemessage
	fadescreen FADE_TO_BLACK
	delay 40
	setvar VAR_0x8004, MAROWAK_SCENE_GRAVE
	special KantoQuest_ArmScene
	warpsilent MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS, 10, 9
	waitstate
	releaseall
	end

@ ---- The Radio Tower ----

Marowak_EventScript_Director::
	msgbox Marowak_Text_Found, MSGBOX_DEFAULT
	giveitem ITEM_GREEN_BOX
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	msgbox Marowak_Text_BackToWork, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ ---- The Soul House ----

@ The boy and the Marowak come along for this visit only.
Marowak_EventScript_PrepareSoulHouse::
	setflag FLAG_TEMP_1
	specialvar VAR_RESULT, KantoQuest_TakeScene
	copyvar VAR_TEMP_7, VAR_RESULT
	goto_if_ne VAR_TEMP_7, MAROWAK_SCENE_GRAVE, Marowak_EventScript_Return
	clearflag FLAG_TEMP_1
	setobjectxyperm LOCALID_SOUL_HOUSE_FUJI, 8, 9
	setobjectmovementtype LOCALID_SOUL_HOUSE_FUJI, MOVEMENT_TYPE_FACE_RIGHT
Marowak_EventScript_Return::
	return

Marowak_EventScript_FujiStory::
	msgbox Marowak_Text_Story, MSGBOX_DEFAULT
	setflag FLAG_SQ_MAROWAK_STORY
	msgbox Marowak_Text_Errand, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ In front of one of the two golden graves of the last row, all on the same line: a
@ step below, the statue hides whoever is there.
Marowak_EventScript_AtTheGrave::
	lockall
	setvar VAR_TEMP_7, KANTO_SCENE_NONE
	callnative SideQuestMarks_Hide
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	delay 40
	applymovement LOCALID_SOUL_HOUSE_FUJI, Marowak_Movement_FujiLaysIt
	waitmovement LOCALID_SOUL_HOUSE_FUJI
	delay 30
	setspeaker SP_NAME_FUJI
	msgbox Marowak_Text_Grave, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8005, LOCALID_SOUL_HOUSE_MAROWAK
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	applymovement LOCALID_SOUL_HOUSE_MAROWAK, Common_Movement_FaceRight
	waitmovement LOCALID_SOUL_HOUSE_MAROWAK
	call Marowak_EventScript_GiveClub
	closemessage
	applymovement LOCALID_SOUL_HOUSE_MAROWAK, Common_Movement_FaceUp
	waitmovement LOCALID_SOUL_HOUSE_MAROWAK
	speakeron
	releaseall
	end

Marowak_Movement_FujiLaysIt:
	face_up
	delay_16
	delay_16
	delay_16
	face_right
	step_end

@ (6, 2) to (9, 3), around the table and the fence.
Marowak_Movement_BoyComes:
	walk_down
	walk_right
	walk_down
	walk_right
	walk_right
	walk_up
	step_end

Marowak_Movement_BoyGoesBack:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_left
	walk_up
	face_down
	step_end

Marowak_Text_BoyName:
	.string "BOY$"

Marowak_Text_OptMarowak:
	.string "MAROWAK$"

Marowak_Text_OptSoulHouse:
	.string "SOUL HOUSE$"

Marowak_Text_Ask:
	.string "Hey, TRAINER, you seem good with\n"
	.string "POKéMON. Could we ask you for help?\p"
	.string "This MAROWAK hasn't eaten for days,\n"
	.string "and it's been silent for weeks.\p"
	.string "We don't know how to help it. Not\n"
	.string "even NURSE JOY could tell us\l"
	.string "anything.\p"
	.string "Would you look into it with us?$"

Marowak_Text_Refused:
	.string "Okay, never mind. Thanks!$"

Marowak_Text_Back:
	.string "MAROWAK seems to look toward the\n"
	.string "RADIO TOWER a lot lately.\p"
	.string "It couldn't be because of…\p"
	.string "No, it must be a coincidence…$"

@ Added.
Marowak_Text_AskFuji:
	.string "A box with a bone, and a photo of a\n"
	.string "MAROWAK?\p"
	.string "MR. FUJI may know something. He's at\n"
	.string "the SOUL HOUSE.$"

@ Added.
Marowak_Text_ShowIt:
	.string "So that's what happened…\p"
	.string "Go on, show the bone to MAROWAK.$"

@ Added.
Marowak_Text_Silent:
	.string "MAROWAK doesn't make a sound. It\n"
	.string "keeps looking toward the RADIO\l"
	.string "TOWER.$"

@ Added.
Marowak_Text_Chatty:
	.string "MAROWAK has a lot to tell you!$"

Marowak_Text_Found:
	.string "Hey, TRAINER! I heard you're trying\n"
	.string "to help that MAROWAK!\p"
	.string "Everybody in town knows. It's a small\n"
	.string "place, and rumors fly here. So do the\l"
	.string "spirits…\p"
	.string "I have something that might interest\n"
	.string "you.\p"
	.string "My workers found it. It's a box with\n"
	.string "a bone inside, and a photo…\p"
	.string "There's a little CUBONE and a\n"
	.string "grown-up MAROWAK.\p"
	.string "I don't know what it is, but it could\n"
	.string "help you… couldn't it?$"

Marowak_Text_BackToWork:
	.string "Well, I have to get back to work.\n"
	.string "Have a good day!$"

@ Shortened with the owner: what the bone means to the MAROWAK is left to the next scene.
Marowak_Text_Story:
	.string "Oh, this box… I thought it was lost.\p"
	.string "The photo is still here. Look: the\n"
	.string "little one is the MAROWAK you met.\l"
	.string "Next to it is its mother.\p"
	.string "Some years ago, TEAM ROCKET took over\n"
	.string "the POKéMON TOWER, the cemetery that\l"
	.string "stood where the RADIO TOWER is now.\p"
	.string "She never made it out. A good TRAINER\n"
	.string "gave her peace again.\p"
	.string "We never found her body. In her grave\n"
	.string "I laid her bone, and this photo.\p"
	.string "Then they tore the tower down. I never\n"
	.string "had the heart to tell MAROWAK that\l"
	.string "everything was gone.$"

Marowak_Text_Errand:
	.string "Show it to MAROWAK. Let's see what\n"
	.string "happens.$"

Marowak_Text_Look:
	.string "MAROWAK holds the bone tight in its\n"
	.string "hands, with its eyes closed.\p"
	.string "You see a tear run down.$"

Marowak_Text_Pick:
	.string "So it really is its mother's bone.\p"
	.string "We should take it back to the SOUL\n"
	.string "HOUSE, though…\p"
	.string "It's your choice. What do we do?$"

Marowak_Text_Stays:
	.string "Yes, I agree. It's better if it stays\n"
	.string "with MAROWAK.$"

Marowak_Text_Grave:
	.string "I agree. Now MAROWAK has a place where\n"
	.string "it can visit its mother.$"

Marowak_Text_Give:
	.string "MAROWAK leaves you its old bone.\p"
	.string "It's its way to thank you, and to\n"
	.string "wish you to always win.$"

Marowak_Text_After:
	.string "Since you helped us, MAROWAK has\n"
	.string "become a real chatterbox!\p"
	.string "It's a joy to have it here!$"

@ ==== Hot Tracks ====

@ ---- The Cinnabar Pokémon Center ----

@ After lock and faceplayer.
HotTracks_EventScript_Trainer::
	deliverygoto QUEST_HOT_TRACKS, DELIVERY_STATE_LOCKED, HotTracks_EventScript_TooEarly
	deliverygoto QUEST_HOT_TRACKS, DELIVERY_STATE_ACTIVE, HotTracks_EventScript_Active
	deliverygoto QUEST_HOT_TRACKS, DELIVERY_STATE_REWARD, HotTracks_EventScript_Give
	deliverygoto QUEST_HOT_TRACKS, DELIVERY_STATE_DONE, HotTracks_EventScript_Done
	msgbox HotTracks_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HotTracks_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_HOT_TRACKS, QUEST_STATE_ACTIVE
	questadded QUEST_HOT_TRACKS
HotTracks_EventScript_Active::
	goto_if_set FLAG_SQ_HOT_TRACKS_MAGMAR, HotTracks_EventScript_Fled
	msgbox HotTracks_Text_Back, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HotTracks_EventScript_TooEarly::
	msgbox CinnabarIsland_PokemonCenter1F_Text_CooltrainerF, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HotTracks_EventScript_Refused::
	msgbox HotTracks_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HotTracks_EventScript_Fled::
	msgbox HotTracks_Text_Fled, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HotTracks_EventScript_Done::
	msgbox HotTracks_Text_After, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HotTracks_EventScript_Give::
	msgbox HotTracks_Text_Give, MSGBOX_DEFAULT
	giveitem ITEM_HEAT_ROCK
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_HOT_TRACKS, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

@ ---- The volcano ----

@ From Cinnabar Island's OnTransition. FLAG_TEMP_6 is the Slugma to follow, 7 the egg and
@ the three that are already there.
HotTracks_EventScript_PrepareIsland::
	setflag FLAG_TEMP_6
	setflag FLAG_TEMP_7
	special HotTracks_GetScriptStage
	copyvar VAR_TEMP_7, VAR_RESULT
	call_if_ge VAR_TEMP_7, HOT_TRACKS_STAGE_RIM, HotTracks_EventScript_ShowNest
	goto_if_ne VAR_TEMP_7, HOT_TRACKS_STAGE_EGG, HotTracks_EventScript_Return
	call HotTracks_EventScript_SlugmaIsThere
HotTracks_EventScript_Return::
	return

HotTracks_EventScript_ShowNest::
	clearflag FLAG_TEMP_7
	return

@ With its flag off, or once off the screen it would not come back (removeobject sets it).
HotTracks_EventScript_SlugmaIsThere::
	clearflag FLAG_TEMP_6
	setobjectxyperm LOCALID_CINNABAR_TRACKED_SLUGMA, 39, 13
	setobjectmovementtype LOCALID_CINNABAR_TRACKED_SLUGMA, MOVEMENT_TYPE_FACE_LEFT
	return

@ No words up here: only what they do. The egg is on the front row, or whoever is below
@ covers it.
HotTracks_EventScript_Stairs::
	lockall
	setvar VAR_TEMP_7, HOT_TRACKS_STAGE_GRASS
	setflag FLAG_SQ_HOT_TRACKS_STAIRS
	setobjectxyperm LOCALID_CINNABAR_TRACKED_SLUGMA, 39, 22
	addobject LOCALID_CINNABAR_TRACKED_SLUGMA
	delay 20
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_LooksAround
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	setvar VAR_0x8005, LOCALID_CINNABAR_TRACKED_SLUGMA
	setvar VAR_0x8006, SIDE_EMOTE_THINKING
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_GoesEast
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	removeobject LOCALID_CINNABAR_TRACKED_SLUGMA
	releaseall
	end

HotTracks_EventScript_Grass::
	lockall
	setvar VAR_TEMP_7, HOT_TRACKS_STAGE_RIM
	setflag FLAG_SQ_HOT_TRACKS_GRASS
	setobjectxyperm LOCALID_CINNABAR_TRACKED_SLUGMA, 46, 18
	addobject LOCALID_CINNABAR_TRACKED_SLUGMA
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_StopsUphill
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	playmoncry SPECIES_SLUGMA, CRY_MODE_NORMAL
	setvar VAR_0x8005, LOCALID_CINNABAR_TRACKED_SLUGMA
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_GoesUphill
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	removeobject LOCALID_CINNABAR_TRACKED_SLUGMA
	call HotTracks_EventScript_ShowNest
	releaseall
	end

@ The last stretch: it takes its place next to the others.
HotTracks_EventScript_Rim::
	lockall
	setvar VAR_TEMP_7, HOT_TRACKS_STAGE_EGG
	setflag FLAG_SQ_HOT_TRACKS_RIM
	setobjectxyperm LOCALID_CINNABAR_TRACKED_SLUGMA, 44, 13
	addobject LOCALID_CINNABAR_TRACKED_SLUGMA
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_AlongTheRim
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	call HotTracks_EventScript_SlugmaIsThere
	releaseall
	end

HotTracks_EventScript_Egg::
	lockall
	delay 20
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_SLUGMA_1
	setvar VAR_0x8006, SIDE_EMOTE_SAD
	special SideQuest_Emote
	delay 24
	setvar VAR_0x8005, LOCALID_CINNABAR_TRACKED_SLUGMA
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	delay 24
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_SLUGMA_2
	setvar VAR_0x8006, SIDE_EMOTE_SAD
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	delay 40
	@ The Magmar notices the player.
	setflag FLAG_SQ_HOT_TRACKS_MAGMAR
	setwildbattle SPECIES_MAGMAR, 52
	special SideBattle_GetEnemy
	applymovement LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_Movement_Notices
	waitmovement LOCALID_CINNABAR_NEST_MAGMAR
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_MAGMAR
	copyvar VAR_0x8007, VAR_0x8006
	setvar VAR_0x8006, SIDE_EMOTE_ANGRY
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8009, 12, HotTracks_EventScript_MagmarStraight
	call_if_eq VAR_0x8009, 13, HotTracks_EventScript_MagmarDown
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playmoncry VAR_0x8007, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	@ It guards the Egg: it can't be taken away from it. Set after setwildbattle, or level
	@ scaling would leave it behind. A defeat clears it too (EventScript_WhiteOut).
	setflag FLAG_NO_WILD_CATCHING
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HotTracks_EventScript_MagmarBeaten
	@ Ran away: back to its place, and the player a step away from it.
	applymovement OBJ_EVENT_ID_PLAYER, HotTracks_Movement_PlayerBacksOff
	call HotTracks_EventScript_MagmarGoesBack
	releaseall
	end

HotTracks_EventScript_MagmarStraight::
	applymovement LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_Movement_MagmarStraight
	waitmovement LOCALID_CINNABAR_NEST_MAGMAR
	return

HotTracks_EventScript_MagmarDown::
	applymovement LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_Movement_MagmarDown
	waitmovement LOCALID_CINNABAR_NEST_MAGMAR
	return

HotTracks_EventScript_MagmarGoesBack::
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8009, 12, HotTracks_EventScript_MagmarBackStraight
	call_if_eq VAR_0x8009, 13, HotTracks_EventScript_MagmarBackUp
	waitmovement 0
	return

HotTracks_EventScript_MagmarBackStraight::
	applymovement LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_Movement_MagmarBackStraight
	waitmovement LOCALID_CINNABAR_NEST_MAGMAR
	return

HotTracks_EventScript_MagmarBackUp::
	applymovement LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_Movement_MagmarBackUp
	waitmovement LOCALID_CINNABAR_NEST_MAGMAR
	return

HotTracks_EventScript_MagmarBeaten::
	call HotTracks_EventScript_MagmarGoesBack
	goto HotTracks_EventScript_Hatches

HotTracks_EventScript_Hatches::
	questlog QUEST_LOG_SET_STATE, QUEST_HOT_TRACKS, QUEST_STATE_REWARD
	setvar VAR_TEMP_7, HOT_TRACKS_STAGE_NONE
	delay 40
	applymovement LOCALID_CINNABAR_EGG, HotTracks_Movement_EggHops
	waitmovement LOCALID_CINNABAR_EGG
	applymovement LOCALID_CINNABAR_NEST_SLUGMA_1, HotTracks_Movement_Startled
	applymovement LOCALID_CINNABAR_NEST_SLUGMA_2, HotTracks_Movement_Startled
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_Startled
	waitmovement LOCALID_CINNABAR_TRACKED_SLUGMA
	delay 20
	playse SE_ICE_CRACK
	applymovement LOCALID_CINNABAR_EGG, HotTracks_Movement_EggCracks
	waitmovement LOCALID_CINNABAR_EGG
	delay 30
	playse SE_EGG_HATCH
	fadescreen FADE_TO_WHITE
	@ For good: it must not be whole again if it goes off the screen.
	setobjectmovementtype LOCALID_CINNABAR_EGG, MOVEMENT_TYPE_FACE_LEFT
	turnobject LOCALID_CINNABAR_EGG, DIR_WEST
	delay 20
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_SLUGMA, CRY_MODE_HIGH_PITCH
	applymovement LOCALID_CINNABAR_EGG, HotTracks_Movement_BabyHops
	waitmovement LOCALID_CINNABAR_EGG
	waitmoncry
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_SLUGMA_1
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	applymovement LOCALID_CINNABAR_NEST_SLUGMA_1, HotTracks_Movement_HopsRight
	delay 16
	setvar VAR_0x8005, LOCALID_CINNABAR_TRACKED_SLUGMA
	special SideQuest_Emote
	applymovement LOCALID_CINNABAR_TRACKED_SLUGMA, HotTracks_Movement_HopsLeft
	delay 16
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_SLUGMA_2
	setvar VAR_0x8006, SIDE_EMOTE_HAPPY
	special SideQuest_Emote
	applymovement LOCALID_CINNABAR_NEST_SLUGMA_2, HotTracks_Movement_HopsRight
	playmoncry SPECIES_SLUGMA, CRY_MODE_NORMAL
	waitfieldeffect FLDEFF_EMOTE
	waitmovement LOCALID_CINNABAR_NEST_SLUGMA_2
	waitmoncry
	setvar VAR_0x8005, LOCALID_CINNABAR_NEST_MAGMAR
	special SideQuest_Emote
	playmoncry SPECIES_MAGMAR, CRY_MODE_NORMAL
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	setvar VAR_0x8005, LOCALID_CINNABAR_EGG
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	releaseall
	end

@ For the rest of the visit. No faceplayer: the way they look is part of the scene, and
@ the little one's is its picture.
HotTracks_EventScript_Mon::
	lock
	copyvar VAR_0x8005, VAR_LAST_TALKED
	setvar VAR_0x8006, SIDE_EMOTE_HAPPY
	call_if_eq VAR_LAST_TALKED, LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_EventScript_MagmarCry
	call_if_ne VAR_LAST_TALKED, LOCALID_CINNABAR_NEST_MAGMAR, HotTracks_EventScript_SlugmaCry
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	release
	end

HotTracks_EventScript_MagmarCry::
	playmoncry SPECIES_MAGMAR, CRY_MODE_NORMAL
	return

HotTracks_EventScript_SlugmaCry::
	playmoncry SPECIES_SLUGMA, CRY_MODE_NORMAL
	return

HotTracks_EventScript_Baby::
	lock
	setvar VAR_0x8005, LOCALID_CINNABAR_EGG
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	playmoncry SPECIES_SLUGMA, CRY_MODE_HIGH_PITCH
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	release
	end

HotTracks_Movement_LooksAround:
	walk_slow_right
	walk_slow_right
	delay_16
	delay_16
	face_up
	delay_16
	delay_16
	face_down
	delay_16
	delay_16
	emote_question_mark
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

HotTracks_Movement_GoesEast:
	emote_exclamation_mark
	face_right
	delay_16
	delay_16
	delay_16
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_up
	step_end

HotTracks_Movement_StopsUphill:
	walk_slow_up
	walk_slow_up
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	step_end

HotTracks_Movement_GoesUphill:
	walk_slow_up
	walk_slow_up
	step_end

HotTracks_Movement_AlongTheRim:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end

HotTracks_Movement_Notices:
	emote_exclamation_mark
	delay_16
	delay_16
	face_right
	delay_16
	step_end

HotTracks_Movement_MagmarStraight:
	walk_right
	walk_right
	step_end

HotTracks_Movement_MagmarDown:
	walk_right
	walk_right
	walk_down
	face_right
	step_end

HotTracks_Movement_MagmarBackStraight:
	walk_left
	walk_left
	face_down
	step_end

HotTracks_Movement_MagmarBackUp:
	walk_up
	walk_left
	walk_left
	face_down
	step_end

HotTracks_Movement_PlayerBacksOff:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

HotTracks_Movement_EggHops:
	jump_in_place_down
	delay_16
	delay_16
	jump_in_place_down
	jump_in_place_down
	step_end

HotTracks_Movement_Startled:
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

HotTracks_Movement_EggCracks:
	face_up
	delay_16
	delay_16
	jump_in_place_up
	step_end

HotTracks_Movement_BabyHops:
	jump_in_place_left
	jump_in_place_left
	step_end

HotTracks_Movement_HopsRight:
	jump_in_place_right
	jump_in_place_right
	step_end

HotTracks_Movement_HopsLeft:
	jump_in_place_left
	jump_in_place_left
	step_end

HotTracks_Text_Ask:
	.string "Hey, are you here for the volcano\n"
	.string "too?\p"
	.string "Ever since the eruption, the FIRE-\n"
	.string "type POKéMON have been restless. They\l"
	.string "keep trying to climb to the crater.\p"
	.string "Some even let themselves out of their\n"
	.string "POKé BALLS!\p"
	.string "I run the relief work here, and I\n"
	.string "can't leave. Could you find out why?\l"
	.string "We'll make it worth your while.$"

HotTracks_Text_Refused:
	.string "All right. We'll look for another\n"
	.string "capable TRAINER.$"

HotTracks_Text_Back:
	.string "It's like the crater is calling them.\n"
	.string "Try the path that leads up to it.$"

@ Added.
HotTracks_Text_Fled:
	.string "Don't give up! That MAGMAR must be\n"
	.string "guarding something up there.$"

@ Added.
HotTracks_Text_Give:
	.string "An EGG? They were all going up there\n"
	.string "to keep it warm…\p"
	.string "I was ready to evacuate the island,\n"
	.string "and it was a birth.\p"
	.string "Here, take this. It's still warm,\n"
	.string "too.$"

@ Added.
HotTracks_Text_After:
	.string "The little SLUGMA came by today. It\n"
	.string "has already burned my mat.$"

@ ==== Blue Tea ====

@ ---- Daisy's house ----

@ After setspeaker, lock and faceplayer.
BlueTea_EventScript_Daisy::
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_LOCKED, PalletTown_House2_EventScript_DaisyUsual
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_REWARD, BlueTea_EventScript_Give
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_DONE, BlueTea_EventScript_Done
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_ACTIVE, BlueTea_EventScript_Back
	msgbox BlueTea_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BlueTea_EventScript_Refused
	giveitem ITEM_TEA
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_BLUE_TEA, QUEST_STATE_ACTIVE
	questadded QUEST_BLUE_TEA
	msgbox BlueTea_Text_Back, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ With Blue back in his Gym she also grooms a Pokémon a day: the quest must not take
@ that away.
BlueTea_EventScript_Refused::
	msgbox BlueTea_Text_Refused, MSGBOX_DEFAULT
	goto_if_set FLAG_HIDE_CINNABAR_BLUE, PalletTown_House2_EventScript_DaisyUsual
	goto SideDelivery_EventScript_End

BlueTea_EventScript_Back::
	msgbox BlueTea_Text_Back, MSGBOX_DEFAULT
	goto_if_set FLAG_HIDE_CINNABAR_BLUE, PalletTown_House2_EventScript_DaisyUsual
	goto SideDelivery_EventScript_End

BlueTea_EventScript_Give::
	msgbox BlueTea_Text_Give, MSGBOX_DEFAULT
	questlog QUEST_LOG_SET_STATE, QUEST_BLUE_TEA, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

@ The prize: as often as the player likes.
BlueTea_EventScript_Done::
	msgbox BlueTea_Text_After, MSGBOX_DEFAULT
	msgbox BlueTea_Text_Groom, MSGBOX_YESNO
	goto PalletTown_House2_EventScript_DaisyGroomAnswer

@ ---- The Viridian Gym ----

@ After lock and faceplayer, while Blue is at Cinnabar Island.
BlueTea_EventScript_GymGuy::
	msgbox BlueTea_Text_Guide, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ ---- Blue ----

@ After lock and faceplayer. In front of what is left of the town, before the 15th Badge.
BlueTea_EventScript_BlueCinnabar::
	setvar VAR_TEMP_8, LOCALID_CINNABAR_BLUE
	msgbox BlueTea_Text_Meet, MSGBOX_DEFAULT
	call BlueTea_EventScript_ThePhoto
	msgbox BlueTea_Text_Tired, MSGBOX_DEFAULT
	goto BlueTea_EventScript_TheMessage

@ In his Gym, from then on.
BlueTea_EventScript_BlueGym::
	setvar VAR_TEMP_8, LOCALID_VIRIDIAN_GYM_BLUE
	msgbox BlueTea_Text_MeetGym, MSGBOX_DEFAULT
	call BlueTea_EventScript_ThePhoto
	msgbox BlueTea_Text_TiredGym, MSGBOX_DEFAULT
	goto BlueTea_EventScript_TheMessage

BlueTea_EventScript_ThePhoto::
	closemessage
	applymovement VAR_TEMP_8, Common_Movement_ExclamationMark
	waitmovement VAR_TEMP_8
	delay 40
	msgbox BlueTea_Text_Smell, MSGBOX_DEFAULT
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	msgbox BlueTea_Text_Fine, MSGBOX_DEFAULT
	closemessage
	removeitem ITEM_TEA
	questlog QUEST_LOG_SET_STATE, QUEST_BLUE_TEA, QUEST_STATE_REWARD
	delay 20
	@ Not fadeoutbgm: it pauses the song, this one waits for it to stop, and the next warp
	@ would wait for both, forever.
	fadedefaultbgm
	applymovement VAR_TEMP_8, Common_Movement_FaceUp
	waitmovement VAR_TEMP_8
	delay 50
	msgbox BlueTea_Text_Photo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8006, SIDE_EMOTE_THINKING
	copyvar VAR_0x8005, VAR_TEMP_8
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	delay 30
	faceplayer
	msgbox BlueTea_Text_NoMood, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement VAR_TEMP_8, Common_Movement_FaceUp
	waitmovement VAR_TEMP_8
	return

BlueTea_EventScript_TheMessage::
	closemessage
	faceplayer
	delay 20
	msgbox BlueTea_Text_Red, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox BlueTea_Text_Message, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ He has already met the player: what he says of the challenge, without the introductions.
BlueTea_EventScript_BlueKnowsYou::
	msgbox BlueTea_Text_Badges, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

BlueTea_Text_Ask:
	.string "Hi! Are you taking on the GYM\n"
	.string "LEADERS? My kid brother is one of\l"
	.string "them. Have you met him?\p"
	.string "He never calls home, that rascal.\p"
	.string "Could you do me a favor? If you find\n"
	.string "him, would you give him some things\l"
	.string "from me?$"

BlueTea_Text_Refused:
	.string "Oh, OK. No problem.$"

BlueTea_Text_Back:
	.string "You could try his GYM. They say he's\n"
	.string "hardly ever there, though…$"

BlueTea_Text_Guide:
	.string "The LEADER? He said he was going to\n"
	.string "CINNABAR ISLAND. That's all I know.$"

BlueTea_Text_Meet:
	.string "What do you want? A challenger? This\n"
	.string "isn't my GYM. Get lost.\p"
	.string "…A delivery? Wait.$"

BlueTea_Text_MeetGym:
	.string "What do you want? A challenger?\p"
	.string "…A delivery? Wait.$"

BlueTea_Text_Smell:
	.string "That smell…\p"
	.string "DAISY sent you.$"

BlueTea_Text_Fine:
	.string "Fine. Show me how you battle, and\n"
	.string "then we'll talk about my sister!$"

@ Added.
BlueTea_Text_Photo:
	.string "…She put a photo in here.$"

@ Added.
BlueTea_Text_NoMood:
	.string "Put that POKé BALL away. I'm not in\n"
	.string "the mood anymore.$"

BlueTea_Text_Tired:
	.string "When I'm tired, I come back here to\n"
	.string "look at what nature can do.$"

BlueTea_Text_TiredGym:
	.string "When I'm tired, I go back to CINNABAR\n"
	.string "to look at what nature can do.$"

BlueTea_Text_Red:
	.string "See the kid in the red cap? You've\n"
	.string "got the same look in your eyes.\p"
	.string "He never let me win when it mattered.\p"
	.string "…I wonder where he is now.$"

BlueTea_Text_Message:
	.string "Tell DAISY she worries too much.\p"
	.string "And tell her the tea was too sweet.\p"
	.string "…The photo stays with me.$"

@ Added.
BlueTea_Text_Badges:
	.string "You again? If you want to battle me,\n"
	.string "you'll need 15 badges first.\p"
	.string "I'll take you on then.$"

@ Added.
BlueTea_Text_ComeToGym:
	.string "You again? So you have the badges.\p"
	.string "If you want to battle me, come to the\n"
	.string "VIRIDIAN GYM. I'll take you on.$"

BlueTea_Text_Give:
	.string "Too sweet? He's said that since he\n"
	.string "was little, that rascal.\p"
	.string "He always finishes the cup.\p"
	.string "Thank you. I hope he wasn't too much\n"
	.string "trouble.\p"
	.string "Come by anytime you like. I'll always\n"
	.string "have time to groom one of your\l"
	.string "POKéMON.$"

BlueTea_Text_After:
	.string "You know, he finally calls me more\n"
	.string "often!\p"
	.string "Only to ask for more tea, though.$"

@ Added.
BlueTea_Text_Groom:
	.string "Shall I groom one of your POKéMON?$"
