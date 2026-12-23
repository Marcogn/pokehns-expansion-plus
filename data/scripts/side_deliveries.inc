@ Delivery quests (docs/plans/side-quests-2.md): somebody asks for some items and
@ pays with a prize. State, items and amounts: src/side_deliveries.c. The prize
@ is here. Dialogues: written by the owner of the project, in Italian.

SideDelivery_EventScript_End::
	closemessage
	release
	end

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
	.string "{STR_VAR_1} {STR_VAR_2}.$"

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
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_End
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
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_End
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
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_End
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
