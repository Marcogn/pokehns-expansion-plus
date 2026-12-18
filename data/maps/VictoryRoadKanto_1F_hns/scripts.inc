VictoryRoadKanto_1F_hns_MapScripts::
	.byte 0

VictoryRoadKanto_1F_EventScript_Item_RareCandy::
	finditem ITEM_RARE_CANDY
	end
VictoryRoadKanto_1F_EventScript_Item_MaxEther::
	finditem ITEM_MAX_ETHER
	end
VictoryRoadKanto_EventScript_Item_Dark_Pulse::
    finditem ITEM_TM_DARK_PULSE
    end

VictoryRoadKanto_1F_Trigger::
	lock
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	delay 5
	playse SE_PIN
	applymovement2 OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement OBJ_EVENT_ID_PLAYER
	addobject LOCALID_VICTORYROAD_SILVER
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 27, VictoryRoadKanto_1F_EventScript_SilverEnterLeft
	call_if_eq VAR_TEMP_0, 28, VictoryRoadKanto_1F_EventScript_SilverEnterMid
	call_if_eq VAR_TEMP_0, 29, VictoryRoadKanto_1F_EventScript_SilverEnterRight
	setspeaker SP_NAME_RIVAL
	msgbox VictoryRoad_Text_RivalBefore, MSGBOX_DEFAULT
	call_if_eq VAR_STARTER_MON, 0, VictoryRoadKanto_1F_Silver_Battle_Cyndaquil
	call_if_eq VAR_STARTER_MON, 1, VictoryRoadKanto_1F_Silver_Battle_Totodile
	call_if_eq VAR_STARTER_MON, 2, VictoryRoadKanto_1F_Silver_Battle_Chikorita
	playbgm MUS_HG_RIVAL_EXIT, FALSE
	msgbox VictoryRoad_Text_RivalAfter, MSGBOX_DEFAULT
	closemessage
	applymovement2 LOCALID_VICTORYROAD_SILVER, VictoryRoadKanto_1F_Movement_SilverLeave
	waitmovement 0
	removeobject LOCALID_VICTORYROAD_SILVER
	fadedefaultbgm
	release
	setvar VAR_ROUTE27_STATE, 3
	end

VictoryRoadKanto_1F_EventScript_SilverEnterLeft::
	applymovement2 LOCALID_VICTORYROAD_SILVER, VictoryRoadKanto_1F_Movement_SilverEnterLeft
	applymovement2 OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	applymovement2 OBJ_EVENT_ID_FOLLOWER, Common_Movement_WalkUp1
	waitmovement LOCALID_VICTORYROAD_SILVER
	return

VictoryRoadKanto_1F_EventScript_SilverEnterMid::
	applymovement2 LOCALID_VICTORYROAD_SILVER, VictoryRoadKanto_1F_Movement_SilverEnterMid
	applymovement2 OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	applymovement2 OBJ_EVENT_ID_FOLLOWER, Common_Movement_WalkUp1
	waitmovement LOCALID_VICTORYROAD_SILVER
	return

VictoryRoadKanto_1F_EventScript_SilverEnterRight::
	applymovement2 LOCALID_VICTORYROAD_SILVER, VictoryRoadKanto_1F_Movement_SilverEnterRight
	applymovement2 OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	applymovement2 OBJ_EVENT_ID_FOLLOWER, Common_Movement_WalkUp1
	waitmovement LOCALID_VICTORYROAD_SILVER
	return


VictoryRoadKanto_1F_Silver_Battle_Cyndaquil::
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_5_HNS, VictoryRoad_Text_RivalDefeat
	return

VictoryRoadKanto_1F_Silver_Battle_Totodile::
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_5_HNS, VictoryRoad_Text_RivalDefeat
	return

VictoryRoadKanto_1F_Silver_Battle_Chikorita::
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_5_HNS, VictoryRoad_Text_RivalDefeat
	return

VictoryRoadKanto_1F_Movement_SilverEnterLeft:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end
VictoryRoadKanto_1F_Movement_SilverEnterMid:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end
VictoryRoadKanto_1F_Movement_SilverEnterRight:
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
	walk_up
	walk_up
	step_end
VictoryRoadKanto_1F_Movement_SilverLeave:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

VictoryRoad_Text_RivalBefore:
    .string "Hold it.\p"
    .string "…Are you going to take the POKéMON\n"
    .string "LEAGUE challenge?\p"
    .string "…Don't make me laugh.\p"
    .string "You're so much weaker than I am.\p"
    .string "I'm not like I was before.\p"
    .string "I now have the best and strongest\n"
    .string "POKéMON with me.\p"
    .string "I'm invincible!\p"
    .string "{PLAYER}!\n"
    .string "I challenge you!$"

VictoryRoad_Text_RivalDefeat:
    .string "…I couldn't win…\p"
    .string "I gave it every-thing I had…\p"
    .string "What you possess, and what I lack…\p"
    .string "I'm beginning to understand what\n"
    .string "that dragon master said to me…$"

VictoryRoad_Text_RivalAfter:
    .string "…I haven't given up on becoming the\n"
    .string "greatest trainer…\p"
    .string "I'm going to find out why I can't\n"
    .string "win and become stronger…\p"
    .string "When I do, I will challenge you.\p"
    .string "And I'll beat you down with all my\n"
    .string "power.\p"
    .string "…Humph! You keep at it until then.$"

@ Bottle Cap seller (docs/plans/side-quests.md, phase 5): the one shop for
@ the caps the side quests and the Hyper Training (Saffron City) use, at
@ their own prices (src/data/items.h). His story only the first time
@ (FLAG_SQ_CAP_SELLER_MET); the texts are the session's, from the user's
@ brief (29/11).
VictoryRoadKanto_1F_EventScript_CapSeller::
	lock
	faceplayer
	goto_if_set FLAG_SQ_CAP_SELLER_MET, VictoryRoadKanto_1F_EventScript_CapSellerAgain
	msgbox VictoryRoadKanto_1F_Text_CapSellerStory, MSGBOX_DEFAULT
	setflag FLAG_SQ_CAP_SELLER_MET
	goto VictoryRoadKanto_1F_EventScript_CapSellerShop
VictoryRoadKanto_1F_EventScript_CapSellerAgain::
	message VictoryRoadKanto_1F_Text_CapSellerAgain
	waitmessage
VictoryRoadKanto_1F_EventScript_CapSellerShop::
	pokemart VictoryRoadKanto_1F_Pokemart_Caps
	msgbox VictoryRoadKanto_1F_Text_CapSellerBye, MSGBOX_DEFAULT
	release
	end

	.align 2
VictoryRoadKanto_1F_Pokemart_Caps:
	.2byte ITEM_BOTTLE_CAP
	.2byte ITEM_GOLD_BOTTLE_CAP
	pokemartlistend

VictoryRoadKanto_1F_Text_CapSellerStory:
	.string "Hey there! Headed up to the\n"
	.string "POKéMON LEAGUE, ya know?\p"
	.string "Me, I collect BOTTLE CAPS. Picked\n"
	.string "'em up all around the world,\l"
	.string "ya know?\p"
	.string "Thing is, I'm saving up for a trip\n"
	.string "to GALAR.\p"
	.string "I wanna go study with the DIGGING\n"
	.string "DUO. Best diggers there are,\l"
	.string "ya know?\p"
	.string "So I'm selling a few of my caps.\n"
	.string "Wanna take a look?$"

VictoryRoadKanto_1F_Text_CapSellerAgain:
	.string "Hey, it's you! Need some more\n"
	.string "BOTTLE CAPS, ya know?$"

VictoryRoadKanto_1F_Text_CapSellerBye:
	.string "Every cap gets me closer to GALAR,\n"
	.string "ya know? Come back anytime!$"
