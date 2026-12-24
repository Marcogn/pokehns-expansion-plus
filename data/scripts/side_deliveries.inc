@ Delivery quests (docs/plans/side-quests-2.md): somebody asks for some items and
@ pays with a prize. State, items and amounts: src/side_deliveries.c. The prize
@ is here. Dialogues: written by the owner of the project, in Italian.

SideDelivery_EventScript_End::
	closemessage
	release
	end

@ giveitem says nothing when there is no room: the prize waits for the next talk.
SideDelivery_EventScript_BagFull::
	call SideDelivery_EventScript_SayBagFull
	goto SideDelivery_EventScript_End

SideDelivery_EventScript_SayBagFull::
	speakeroff
	call Common_EventScript_BagIsFull
	speakeron
	return

@ VAR_0x8004: the quest.
SideDelivery_EventScript_HandOver::
	special SideDelivery_HandOver
	speakeroff
	playfanfare MUS_OBTAIN_TMHM
	message SideDelivery_Text_HandedOver
	waitmessage
	waitfanfare
	speakeron
	return

SideDelivery_Text_HandedOver:
	.string "{PLAYER} handed over\n"
	.string "{STR_VAR_1}.$"

@ After a scene: the player looks at the NPC again.
SideDelivery_EventScript_RestoreFacing::
	call_if_eq VAR_FACING, DIR_NORTH, SideDelivery_EventScript_FaceNorth
	call_if_eq VAR_FACING, DIR_SOUTH, SideDelivery_EventScript_FaceSouth
	call_if_eq VAR_FACING, DIR_WEST, SideDelivery_EventScript_FaceWest
	call_if_eq VAR_FACING, DIR_EAST, SideDelivery_EventScript_FaceEast
	return

SideDelivery_EventScript_FaceNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	return
SideDelivery_EventScript_FaceSouth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	return
SideDelivery_EventScript_FaceWest::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	return
SideDelivery_EventScript_FaceEast::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	return

@ ---- Viridian Forest, south gate ----

ViridianGate_EventScript_BugCatcher::
	lock
	faceplayer
	deliverygoto QUEST_FOREST_FRIENDS, DELIVERY_STATE_ACTIVE, ForestFriends_EventScript_Wait
	deliverygoto QUEST_FOREST_FRIENDS, DELIVERY_STATE_READY, ForestFriends_EventScript_HandOver
	deliverygoto QUEST_FOREST_FRIENDS, DELIVERY_STATE_REWARD, ForestFriends_EventScript_Prize
	deliverygoto QUEST_FOREST_FRIENDS, DELIVERY_STATE_DONE, ForestFriends_EventScript_Done
	msgbox ForestFriends_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ForestFriends_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_FOREST_FRIENDS, QUEST_STATE_ACTIVE
	questadded QUEST_FOREST_FRIENDS
	@ Whoever already has everything hands it over at once.
	deliverygoto QUEST_FOREST_FRIENDS, DELIVERY_STATE_READY, ForestFriends_EventScript_HandOver
	goto SideDelivery_EventScript_End

ForestFriends_EventScript_Refused::
	msgbox ForestFriends_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ForestFriends_EventScript_Wait::
	msgbox ForestFriends_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ForestFriends_EventScript_HandOver::
	call SideDelivery_EventScript_HandOver
	msgbox ForestFriends_Text_Thanks, MSGBOX_DEFAULT
ForestFriends_EventScript_Prize::
	msgbox ForestFriends_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_FOREST_FRIENDS, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

ForestFriends_EventScript_Done::
	msgbox ForestFriends_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ForestFriends_Text_Ask:
	.string "Hi! Do you have a moment?\p"
	.string "I'd like to join my friends in the\n"
	.string "forest, but my whole team is METAPOD,\l"
	.string "and all they know is HARDEN!\p"
	.string "I'm scared to go in there.\n"
	.string "I'd like some REPELS, but I don't\l"
	.string "have any money.\p"
	.string "Would you happen to have… Let me\n"
	.string "see… 3 to give me?$"

ForestFriends_Text_Refused:
	.string "Oh… Okay… No problem.\p"
	.string "If you change your mind, I'll be here,\n"
	.string "waiting for my METAPOD to evolve…$"

ForestFriends_Text_Wait:
	.string "I worked it out: with 3 REPELS I can\n"
	.string "reach my friends and come back.\p"
	.string "I'm ready when you are!$"

ForestFriends_Text_Thanks:
	.string "Thanks! I'll run to my friends now.\n"
	.string "See you soon!$"

ForestFriends_Text_Prize:
	.string "Oh, right! Here's your reward!$"

ForestFriends_Text_Done:
	.string "My friends had already left!\p"
	.string "Now I have to wait for at least one\n"
	.string "METAPOD to evolve. Then we can catch\l"
	.string "up with them…$"

@ ---- Olivine Cafe ----

OlivineCity_EventScript_Cook::
	lock
	faceplayer
	setspeaker SeaOfMilk_Text_OwnerName
	deliverygoto QUEST_SEA_OF_MILK, DELIVERY_STATE_ACTIVE, SeaOfMilk_EventScript_Wait
	deliverygoto QUEST_SEA_OF_MILK, DELIVERY_STATE_READY, SeaOfMilk_EventScript_HandOver
	deliverygoto QUEST_SEA_OF_MILK, DELIVERY_STATE_REWARD, SeaOfMilk_EventScript_Prize
	deliverygoto QUEST_SEA_OF_MILK, DELIVERY_STATE_DONE, SeaOfMilk_EventScript_Done
	msgbox SeaOfMilk_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SeaOfMilk_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_SEA_OF_MILK, QUEST_STATE_ACTIVE
	questadded QUEST_SEA_OF_MILK
	@ Whoever already has everything hands it over at once.
	deliverygoto QUEST_SEA_OF_MILK, DELIVERY_STATE_READY, SeaOfMilk_EventScript_HandOver
	goto SideDelivery_EventScript_End

SeaOfMilk_EventScript_Refused::
	msgbox SeaOfMilk_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

SeaOfMilk_EventScript_Wait::
	msgbox SeaOfMilk_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

SeaOfMilk_EventScript_HandOver::
	call SideDelivery_EventScript_HandOver
	msgbox SeaOfMilk_Text_Thanks, MSGBOX_DEFAULT
SeaOfMilk_EventScript_Prize::
	msgbox SeaOfMilk_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_M, 3
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_SEA_OF_MILK, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

SeaOfMilk_EventScript_Done::
	msgbox SeaOfMilk_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

SeaOfMilk_Text_OwnerName:
	.string "OWNER$"

SeaOfMilk_Text_Ask:
	.string "Where has that errand boy gone?!\p"
	.string "Hey, you! Do you come from the farm?\n"
	.string "I need a favor.\p"
	.string "These sailors are going through all\n"
	.string "my milk! I need at least 6 bottles\l"
	.string "of MOOMOO MILK.\p"
	.string "You only have to fetch it from the\n"
	.string "farm. I will reward you, and that\l"
	.string "wretched boy will pay me back.\p"
	.string "Where IS he?!\p"
	.string "So, will you help me?$"

SeaOfMilk_Text_Refused:
	.string "Oh, okay. Thanks anyway.$"

SeaOfMilk_Text_Wait:
	.string "These sailors are very thirsty.\n"
	.string "6 bottles should be enough.\p"
	.string "As long as they don't get angry!$"

SeaOfMilk_Text_Thanks:
	.string "Oh, thank you! Now we can relax!$"

SeaOfMilk_Text_Prize:
	.string "Here's your reward!$"

SeaOfMilk_Text_Done:
	.string "That was a close call. They were\n"
	.string "getting really restless!$"

@ ---- Azalea Town, Pokémon Center ----

AzaleaPokeCenter_EventScript_Cook::
	lock
	faceplayer
	deliverygoto QUEST_FAMOUS_SOUP, DELIVERY_STATE_ACTIVE, FamousSoup_EventScript_Wait
	deliverygoto QUEST_FAMOUS_SOUP, DELIVERY_STATE_READY, FamousSoup_EventScript_HandOver
	deliverygoto QUEST_FAMOUS_SOUP, DELIVERY_STATE_REWARD, FamousSoup_EventScript_Prize
	deliverygoto QUEST_FAMOUS_SOUP, DELIVERY_STATE_DONE, FamousSoup_EventScript_Done
	msgbox FamousSoup_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FamousSoup_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_FAMOUS_SOUP, QUEST_STATE_ACTIVE
	questadded QUEST_FAMOUS_SOUP
	@ Whoever already has everything hands it over at once.
	deliverygoto QUEST_FAMOUS_SOUP, DELIVERY_STATE_READY, FamousSoup_EventScript_HandOver
	goto SideDelivery_EventScript_End

FamousSoup_EventScript_Refused::
	msgbox FamousSoup_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FamousSoup_EventScript_Wait::
	msgbox FamousSoup_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FamousSoup_EventScript_HandOver::
	call SideDelivery_EventScript_HandOver
	msgbox FamousSoup_Text_Thanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	delay 60
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox FamousSoup_Text_Tasting, MSGBOX_DEFAULT
FamousSoup_EventScript_Prize::
	msgbox FamousSoup_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_LEAF_STONE
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_FAMOUS_SOUP, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

FamousSoup_EventScript_Done::
	msgbox FamousSoup_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FamousSoup_Text_Ask:
	.string "Could you give me a hand?\n"
	.string "You look capable.\p"
	.string "Lots of TRAINERS are asking me for my\n"
	.string "famous TINY MUSHROOM soup.\p"
	.string "The trouble is, I've run out of them!\p"
	.string "Could you go to the forest and get me\n"
	.string "5? PARAS usually hold one.$"

FamousSoup_Text_Refused:
	.string "All right, no problem!$"

FamousSoup_Text_Wait:
	.string "Did you manage to find 5?\p"
	.string "With that many I should be able to\n"
	.string "make enough for everyone!$"

FamousSoup_Text_Thanks:
	.string "There you are. Thank you!\n"
	.string "I'll make it right away…$"

FamousSoup_Text_Tasting:
	.string "Mmmh… Yes, I would say it turned out\n"
	.string "really well.\p"
	.string "The TRAINERS will be thrilled!\n"
	.string "Thank you so much!$"

FamousSoup_Text_Prize:
	.string "Here's a prize for your trouble!$"

FamousSoup_Text_Done:
	.string "The soup I made was gone in a second!\n"
	.string "It was delicious!\p"
	.string "Who knows, sooner or later I might ask\n"
	.string "you to get me some more…$"

@ ---- Mt. Moon Square: The Moon Dance ----
@
@ By day AMY only says to come back at night (the CLEFAIRY are out on the same
@ flag). The steps are those of Crystal's MountMoonSquare ClefairyDance, around
@ the POKé DOLL instead of the rock and with the two CLEFAIRY on opposite sides.

MtMoon_Outside_EventScript_Amy::
	lock
	faceplayer
	setspeaker MoonDance_Text_AmyName
	deliverygoto QUEST_MOON_DANCE, DELIVERY_STATE_REWARD, MoonDance_EventScript_Prize
	deliverygoto QUEST_MOON_DANCE, DELIVERY_STATE_DONE, MoonDance_EventScript_Done
	goto_if_set FLAG_NIGHT_POKEMON, MoonDance_EventScript_Day
	deliverygoto QUEST_MOON_DANCE, DELIVERY_STATE_ACTIVE, MoonDance_EventScript_Wait
	deliverygoto QUEST_MOON_DANCE, DELIVERY_STATE_READY, MoonDance_EventScript_HandOver
	msgbox MoonDance_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MoonDance_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_MOON_DANCE, QUEST_STATE_ACTIVE
	questadded QUEST_MOON_DANCE
	deliverygoto QUEST_MOON_DANCE, DELIVERY_STATE_READY, MoonDance_EventScript_HandOver
	goto SideDelivery_EventScript_End

MoonDance_EventScript_Day::
	msgbox MoonDance_Text_Day, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

MoonDance_EventScript_Refused::
	msgbox MoonDance_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

MoonDance_EventScript_Wait::
	msgbox MoonDance_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

MoonDance_EventScript_HandOver::
	@ No mark over Amy while the Clefairy dance.
	callnative SideQuestMarks_Hide
	call SideDelivery_EventScript_HandOver
	msgbox MoonDance_Text_Thanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_TEMP_1
	clearflag FLAG_TEMP_2
	addobject LOCALID_MTMOON_DANCE_DOLL
	addobject LOCALID_MTMOON_DANCER_1
	addobject LOCALID_MTMOON_DANCER_2
	addobject LOCALID_MTMOON_DANCER_3
	addobject LOCALID_MTMOON_DANCER_4
	addobject LOCALID_MTMOON_CLEFFA
	@ Player and Amy hide behind the two big trees, (38, 10) and (42, 10).
	hidefollower
	setobjectxyperm LOCALID_MTMOON_AMY, 41, 9
	setobjectxy LOCALID_MTMOON_AMY, 42, 10
	call_if_eq VAR_FACING, DIR_EAST, MoonDance_EventScript_HideFromWest
	call_if_eq VAR_FACING, DIR_WEST, MoonDance_EventScript_HideFromEast
	applymovement2 LOCALID_MTMOON_AMY, MoonDance_Movement_FaceUp
	waitmovement 0
	@ The whole circle in view, not only the lower half.
	special SpawnCameraObject
	applymovement2 LOCALID_CAMERA, MoonDance_Movement_CameraUp
	waitmovement LOCALID_CAMERA
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	delay 30
	call MoonDance_EventScript_Round
	call MoonDance_EventScript_Round
	delay 20
	playse SE_PIN
	applymovement2 LOCALID_MTMOON_DANCER_1, MoonDance_Movement_Startled
	applymovement2 LOCALID_MTMOON_DANCER_2, MoonDance_Movement_Startled
	applymovement2 LOCALID_MTMOON_DANCER_3, MoonDance_Movement_Startled
	applymovement2 LOCALID_MTMOON_DANCER_4, MoonDance_Movement_Startled
	waitmovement LOCALID_MTMOON_DANCER_4
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_ENCOUNTER
	delay 20
	playse SE_FLEE
	applymovement2 LOCALID_MTMOON_DANCER_1, MoonDance_Movement_FleeLeft
	applymovement2 LOCALID_MTMOON_DANCER_2, MoonDance_Movement_FleeRight
	applymovement2 LOCALID_MTMOON_DANCER_3, MoonDance_Movement_FleeRight
	applymovement2 LOCALID_MTMOON_DANCER_4, MoonDance_Movement_FleeLeft
	waitmovement LOCALID_MTMOON_DANCER_4
	removeobject LOCALID_MTMOON_DANCER_1
	removeobject LOCALID_MTMOON_DANCER_2
	removeobject LOCALID_MTMOON_DANCER_3
	removeobject LOCALID_MTMOON_DANCER_4
	delay 40
	@ Out from behind the trees, to (40, 9) and (41, 9).
	applymovement2 LOCALID_CAMERA, MoonDance_Movement_CameraDown
	applymovement2 OBJ_EVENT_ID_PLAYER, MoonDance_Movement_PlayerComesOut
	applymovement2 LOCALID_MTMOON_AMY, MoonDance_Movement_AmyComesOut
	waitmovement LOCALID_CAMERA
	waitmovement LOCALID_MTMOON_AMY
	waitmovement OBJ_EVENT_ID_PLAYER
	special RemoveCameraObject
	msgbox MoonDance_Text_Seen, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CLEFFA, CRY_MODE_NORMAL
	applymovement2 LOCALID_MTMOON_CLEFFA, MoonDance_Movement_CleffaComes
	waitmovement 0
	waitmoncry
MoonDance_EventScript_Prize::
	msgbox MoonDance_Text_Cleffa, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CLEFFA
	bufferspeciesname STR_VAR_1, SPECIES_CLEFFA
	setvar VAR_0x8005, SPECIES_CLEFFA
	setvar VAR_0x8006, 20
	special SideQuest_GiveStoryMon
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, MoonDance_EventScript_NoRoom
	copyvar VAR_0x8006, VAR_RESULT
	questlog QUEST_LOG_SET_STATE, QUEST_MOON_DANCE, QUEST_STATE_COMPLETED
	removeobject LOCALID_MTMOON_CLEFFA
	setflag FLAG_TEMP_2
	copyvar VAR_RESULT, VAR_0x8006
	call Common_EventScript_GiftMon
	goto MoonDance_EventScript_End

MoonDance_EventScript_NoRoom::
	msgbox MoonDance_Text_NoRoom, MSGBOX_DEFAULT
MoonDance_EventScript_End::
	closemessage
	removeobject LOCALID_MTMOON_DANCE_DOLL
	setflag FLAG_TEMP_1
	release
	end

MoonDance_EventScript_Done::
	msgbox MoonDance_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ CLEFFA itself, while it waits for some room.
MtMoon_Outside_EventScript_Cleffa::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFFA, CRY_MODE_NORMAL
	msgbox MoonDance_Text_CleffaCry, MSGBOX_DEFAULT
	waitmoncry
	goto SideDelivery_EventScript_End

@ She can only be talked to from (34, 13), or from (36, 13) in a game saved in
@ the clearing.
MoonDance_EventScript_HideFromWest::
	applymovement2 OBJ_EVENT_ID_PLAYER, MoonDance_Movement_HideFromWest
	waitmovement OBJ_EVENT_ID_PLAYER
	return

MoonDance_EventScript_HideFromEast::
	applymovement2 OBJ_EVENT_ID_PLAYER, MoonDance_Movement_HideFromEast
	waitmovement OBJ_EVENT_ID_PLAYER
	return

@ Once around the doll, each from its own corner and back to it.
MoonDance_EventScript_Round::
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	applymovement2 LOCALID_MTMOON_CLEFFA, MoonDance_Movement_CleffaHops
	applymovement2 LOCALID_MTMOON_DANCER_1, MoonDance_Movement_Circle1
	applymovement2 LOCALID_MTMOON_DANCER_2, MoonDance_Movement_Circle2
	applymovement2 LOCALID_MTMOON_DANCER_3, MoonDance_Movement_Circle3
	applymovement2 LOCALID_MTMOON_DANCER_4, MoonDance_Movement_Circle4
	waitmovement LOCALID_MTMOON_DANCER_4
	return

MoonDance_Movement_Circle1:
	jump_2_right
	jump_in_place_down
	jump_2_down
	jump_in_place_left
	jump_2_left
	jump_in_place_up
	jump_2_up
	jump_in_place_right
	step_end

MoonDance_Movement_Circle2:
	jump_2_down
	jump_in_place_left
	jump_2_left
	jump_in_place_up
	jump_2_up
	jump_in_place_right
	jump_2_right
	jump_in_place_down
	step_end

MoonDance_Movement_Circle3:
	jump_2_left
	jump_in_place_up
	jump_2_up
	jump_in_place_right
	jump_2_right
	jump_in_place_down
	jump_2_down
	jump_in_place_left
	step_end

MoonDance_Movement_Circle4:
	jump_2_up
	jump_in_place_right
	jump_2_right
	jump_in_place_down
	jump_2_down
	jump_in_place_left
	jump_2_left
	jump_in_place_up
	step_end

MoonDance_Movement_HideFromWest:
	walk_faster_right
	walk_faster_right
MoonDance_Movement_HideFromEast:
	walk_faster_right
	walk_faster_right
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

MoonDance_Movement_PlayerComesOut:
	walk_right
	walk_right
	walk_up
	face_right
	step_end

MoonDance_Movement_AmyComesOut:
	delay_16
	walk_left
	walk_up
	face_left
	step_end

@ From the player at (38, 10) to the middle of the clearing.
MoonDance_Movement_CameraUp:
	walk_faster_right
	walk_faster_right
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

MoonDance_Movement_CameraDown:
	walk_down
	walk_down
	step_end

MoonDance_Movement_CleffaHops:
	jump_in_place_down
	delay_16
	jump_in_place_left
	delay_16
	jump_in_place_right
	delay_16
	jump_in_place_down
	step_end

MoonDance_Movement_FaceUp:
	face_up
	step_end

MoonDance_Movement_Startled:
	face_down
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

@ Into the small trees around the clearing.
MoonDance_Movement_FleeLeft:
	face_left
	jump_left
	set_invisible
	step_end

MoonDance_Movement_FleeRight:
	face_right
	jump_right
	set_invisible
	step_end

MoonDance_Movement_CleffaComes:
	delay_16
	face_right
	emote_heart
	delay_16
	delay_16
	walk_slow_right
	jump_in_place_down
	step_end

MoonDance_Text_AmyName:
	.string "AMY$"

MoonDance_Text_Ask:
	.string "Hey, TRAINER! I need a hand.\p"
	.string "I'm AMY. I'm studying the dance of the\n"
	.string "CLEFAIRY under the full moon.\p"
	.string "It's a rare event. It doesn't happen\n"
	.string "at every full moon, and it usually\l"
	.string "follows a happy event of theirs.\p"
	.string "We've had the best results by giving\n"
	.string "them 1 POKé DOLL and 3 LEMONADES.\p"
	.string "My assistant isn't back with the\n"
	.string "supplies yet, and we don't know when\l"
	.string "they will dance again.\p"
	.string "Do you happen to have them?$"

MoonDance_Text_Refused:
	.string "Okay, no problem. It'll be for next\n"
	.string "month.$"

MoonDance_Text_Wait:
	.string "Do you have them, by any chance?\n"
	.string "I need 1 POKé DOLL and 3 LEMONADES.$"

MoonDance_Text_Day:
	.string "Come back at night.\n"
	.string "It's too early now!$"

MoonDance_Text_Thanks:
	.string "Okay, I'll go and set everything up.\n"
	.string "Remember: absolute silence!$"

MoonDance_Text_Seen:
	.string "That was really moving, wasn't it?$"

MoonDance_Text_Cleffa:
	.string "Look, a CLEFFA has left the group,\n"
	.string "and it seems to want to join you.\p"
	.string "It must have caught your scent, and\n"
	.string "it looks like it likes it a lot!$"

MoonDance_Text_NoRoom:
	.string "It looks like there's no room in your\n"
	.string "party or in the PC.\p"
	.string "I'll wait for you here with CLEFFA.\n"
	.string "Don't keep us waiting too long!$"

MoonDance_Text_Done:
	.string "We've collected a lot of data.\n"
	.string "How is CLEFFA doing?$"

MoonDance_Text_CleffaCry:
	.string "CLEFFA: Pii!$"

@ ---- Cinnabar Island: Rebuilding Cinnabar ----
@
@ Blaine used to leave the island for good after one talk. Now he comes back as
@ soon as the player walks in again (CinnabarIsland_OnTransition), and the DOJO's
@ Blaine is there all the same, for the rematch.

RebuildingCinnabar_EventScript_Island::
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_ACTIVE, RebuildingCinnabar_EventScript_Wait
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_READY, RebuildingCinnabar_EventScript_HandOver
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_REWARD, RebuildingCinnabar_EventScript_Prize
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_DONE, RebuildingCinnabar_EventScript_Done
	msgbox RebuildingCinnabar_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RebuildingCinnabar_EventScript_Refused
	msgbox RebuildingCinnabar_Text_Round1, MSGBOX_DEFAULT
	msgbox RebuildingCinnabar_Text_Rematch, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_DOJO_BLAINE
	call RebuildingCinnabar_EventScript_Accept
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_READY, RebuildingCinnabar_EventScript_HandOver
	goto SideDelivery_EventScript_End

RebuildingCinnabar_EventScript_Accept::
	questlog QUEST_LOG_SET_STATE, QUEST_CINNABAR, QUEST_STATE_ACTIVE
	questadded QUEST_CINNABAR
	return

RebuildingCinnabar_EventScript_Refused::
	msgbox RebuildingCinnabar_Text_Refused, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_CINNABAR_BLAINE
	clearflag FLAG_HIDE_DOJO_BLAINE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ At the DOJO, until the player says yes: a no goes on to the rematch.
RebuildingCinnabar_EventScript_Dojo::
	msgbox RebuildingCinnabar_Text_DojoAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_FightingDojoVIP_EventScript_BlaineRematch
	msgbox RebuildingCinnabar_Text_Round1, MSGBOX_DEFAULT
	msgbox RebuildingCinnabar_Text_DojoIsland, MSGBOX_DEFAULT
	call RebuildingCinnabar_EventScript_Accept
	goto SideDelivery_EventScript_End

RebuildingCinnabar_EventScript_Wait::
	msgbox RebuildingCinnabar_Text_Wait, MSGBOX_DEFAULT
	call RebuildingCinnabar_EventScript_SayRound
	goto SideDelivery_EventScript_End

@ What this round asks for.
RebuildingCinnabar_EventScript_SayRound::
	goto_if_unset FLAG_SQ_CINNABAR_WATER, RebuildingCinnabar_EventScript_SayRound1
	goto_if_unset FLAG_SQ_CINNABAR_POTIONS, RebuildingCinnabar_EventScript_SayRound2
	msgbox RebuildingCinnabar_Text_Round3, MSGBOX_DEFAULT
	return

RebuildingCinnabar_EventScript_SayRound1::
	msgbox RebuildingCinnabar_Text_Need1, MSGBOX_DEFAULT
	return

RebuildingCinnabar_EventScript_SayRound2::
	msgbox RebuildingCinnabar_Text_Round2, MSGBOX_DEFAULT
	return

RebuildingCinnabar_EventScript_HandOver::
	call SideDelivery_EventScript_HandOver
	goto_if_unset FLAG_SQ_CINNABAR_POTIONS, RebuildingCinnabar_EventScript_Given1
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_REWARD, RebuildingCinnabar_EventScript_Given3
	msgbox RebuildingCinnabar_Text_Given2, MSGBOX_DEFAULT
	goto RebuildingCinnabar_EventScript_NextRound

RebuildingCinnabar_EventScript_Given1::
	msgbox RebuildingCinnabar_Text_Given1, MSGBOX_DEFAULT
RebuildingCinnabar_EventScript_NextRound::
	call RebuildingCinnabar_EventScript_SayRound
	deliverygoto QUEST_CINNABAR, DELIVERY_STATE_READY, RebuildingCinnabar_EventScript_HandOver
	goto SideDelivery_EventScript_End

RebuildingCinnabar_EventScript_Given3::
	msgbox RebuildingCinnabar_Text_Given3, MSGBOX_DEFAULT
RebuildingCinnabar_EventScript_Prize::
	msgbox RebuildingCinnabar_Text_Egg, MSGBOX_DEFAULT
	setvar VAR_0x8005, SPECIES_SLUGMA
	special SideQuest_GiveStoryEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, RebuildingCinnabar_EventScript_NoRoom
	questlog QUEST_LOG_SET_STATE, QUEST_CINNABAR, QUEST_STATE_COMPLETED
	call SideDelivery_EventScript_EggReceived
	goto SideDelivery_EventScript_End

RebuildingCinnabar_EventScript_NoRoom::
	msgbox RebuildingCinnabar_Text_NoRoom, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RebuildingCinnabar_EventScript_Done::
	msgbox RebuildingCinnabar_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ VAR_RESULT: MON_GIVEN_TO_PARTY or _TO_PC.
SideDelivery_EventScript_EggReceived::
	copyvar VAR_0x8006, VAR_RESULT
	speakeroff
	playfanfare MUS_OBTAIN_ITEM
	message EliteFour_Text_EggReceived
	waitmessage
	waitfanfare
	call_if_eq VAR_0x8006, MON_GIVEN_TO_PC, EliteFour_EventScript_EggToPC
	speakeron
	return

RebuildingCinnabar_Text_Ask:
	.string "Hi, {PLAYER}! Still traveling?\p"
	.string "Do you know what I'm doing?\n"
	.string "That's right! I'm planning to rebuild\l"
	.string "my old GYM, and the whole island\l"
	.string "with it.\p"
	.string "Right now I'm still gathering\n"
	.string "materials.\p"
	.string "I need a few items, but I can't leave:\n"
	.string "the FIRE-type POKéMON near a volcano\l"
	.string "are very lively.\p"
	.string "Could you help me?$"

RebuildingCinnabar_Text_Refused:
	.string "Okay. If you change your mind, let me\n"
	.string "know.\p"
	.string "I'll be at the DOJO, talking to the\n"
	.string "other GYM LEADERS about the\l"
	.string "rebuilding.$"

RebuildingCinnabar_Text_Rematch:
	.string "And if you want a rematch, look for\n"
	.string "me at the FIGHTING DOJO in SAFFRON.$"

RebuildingCinnabar_Text_DojoAsk:
	.string "I'm gathering materials to rebuild\n"
	.string "CINNABAR GYM.\p"
	.string "Could you help me?$"

RebuildingCinnabar_Text_DojoIsland:
	.string "You'll find me on CINNABAR ISLAND!$"

RebuildingCinnabar_Text_Round1:
	.string "Perfect! To start, I need 7 bottles of\n"
	.string "FRESH WATER, for me and the POKéMON\l"
	.string "working with me.\p"
	.string "Bring them to me whenever you can.$"

RebuildingCinnabar_Text_Need1:
	.string "I need 7 bottles of FRESH WATER.$"

RebuildingCinnabar_Text_Given1:
	.string "Excellent, thank you!$"

RebuildingCinnabar_Text_Round2:
	.string "My POKéMON can't get burned, but they\n"
	.string "can get hurt.\p"
	.string "Could you bring me 6 MAX POTIONS?\n"
	.string "They should be enough.$"

RebuildingCinnabar_Text_Given2:
	.string "Thank you! Now my POKéMON won't fear\n"
	.string "any wound!$"

RebuildingCinnabar_Text_Round3:
	.string "There's a lot of rubble, and we often\n"
	.string "have to climb deep down.\p"
	.string "Would you have 5 ESCAPE ROPES?\p"
	.string "I have some, but I don't think they're\n"
	.string "enough to recover things and move\l"
	.string "the rubble.$"

RebuildingCinnabar_Text_Given3:
	.string "We've found many things that are dear\n"
	.string "to the people of CINNABAR ISLAND.\p"
	.string "I'll take them back in person.\n"
	.string "Thank you for all your work.$"

RebuildingCinnabar_Text_Wait:
	.string "Who has two thumbs and doesn't have\n"
	.string "what I need? You!\p"
	.string "Don't worry, the work will go on for\n"
	.string "a long time yet!$"

RebuildingCinnabar_Text_Egg:
	.string "While we were working, my MAGCARGO\n"
	.string "laid an EGG! It seems it has been busy,\l"
	.string "too! OH-OH-OH!\p"
	.string "Do you want it? It agrees that you\n"
	.string "should have it, as a thank-you.\p"
	.string "It wants its little one to see the\n"
	.string "world. Not just lava, that is.$"

RebuildingCinnabar_Text_NoRoom:
	.string "Okay, we'll keep it warm!$"

RebuildingCinnabar_Text_Done:
	.string "Well? Has the EGG hatched?\n"
	.string "I'm ready for the next challenge!$"
