ViridianCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_EventScript_CityEnter
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ViridianCity_OnFrame
	.byte 0

ViridianCity_EventScript_CityEnter::
	setflag FLAG_VISITED_VIRIDIAN_CITY
	@ The scene is over (or the Capsule came from elsewhere): the coord triggers
	@ at the west entrance stay quiet.
	goto_if_set FLAG_POKERIDE_CAPSULE_GIVEN, ViridianCity_EventScript_PokeRideDone
	end

ViridianCity_EventScript_PokeRideDone::
	setvar VAR_TEMP_0, 1
	end

@ PokeRide (docs/plans/pokeride.md): Samson Oak and an aide, on their way from
@ PALLET TOWN to VERMILION CITY for the boat to ALOLA, meet the Champion at the
@ west entrance of town and hand over the Ride Capsule. Walking in from Route 22
@ starts the scene; whoever arrives from Route 1 or 2 finds them in the plaza
@ and talks to them. Same hand-over either way.
ViridianCity_EventScript_PokeRideTrigger::
	lockall
	applymovement LOCALID_PLAYER, ViridianCity_Movement_PokeRideApproach
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VIRIDIAN_SAMSON, Common_Movement_ExclamationMark
	waitmovement 0
	@ The approach stops the player at x=15, west of them (x=16): beside
	@ them from y=29-30, a row off from the other trigger rows.
	turnobject LOCALID_VIRIDIAN_SAMSON, DIR_WEST
	turnobject LOCALID_VIRIDIAN_AIDE, DIR_WEST
	goto ViridianCity_EventScript_PokeRideScene

ViridianCity_EventScript_PokeRideSamson::
	lockall
	faceplayer
	goto ViridianCity_EventScript_PokeRideScene

ViridianCity_EventScript_PokeRideAide::
	lockall
	faceplayer
	goto ViridianCity_EventScript_PokeRideScene

@ Facing is set by the caller: the trigger turns both west, talking to one
@ of them runs faceplayer on it.
ViridianCity_EventScript_PokeRideScene::
	msgbox ViridianCity_Text_PokeRideMeet, MSGBOX_DEFAULT
	@ In the Bag only through the debug menu: skip the hand-over, keep the rest.
	checkitem ITEM_RIDE_CAPSULE
	goto_if_eq VAR_RESULT, TRUE, ViridianCity_EventScript_PokeRideExplain
	msgbox ViridianCity_Text_PokeRideGift, MSGBOX_DEFAULT
	giveitem ITEM_RIDE_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_EventScript_PokeRideNoRoom
ViridianCity_EventScript_PokeRideExplain::
	msgbox ViridianCity_Text_PokeRideHowItWorks, MSGBOX_DEFAULT
	msgbox ViridianCity_Text_PokeRideBadges, MSGBOX_DEFAULT
	msgbox ViridianCity_Text_PokeRideFarewell, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_POKERIDE_CAPSULE_GIVEN
	setvar VAR_TEMP_0, 1
	@ They leave away from the player: it can stand east of them (talked to
	@ from that side), and a walk into it would only be blocked.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8004, 17, ViridianCity_EventScript_PokeRideLeaveWest
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveEast
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveEast
	waitmovement 0
	goto ViridianCity_EventScript_PokeRideGone

ViridianCity_EventScript_PokeRideLeaveWest::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveWest
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveWest
	waitmovement 0
ViridianCity_EventScript_PokeRideGone::
	removeobject LOCALID_VIRIDIAN_SAMSON
	removeobject LOCALID_VIRIDIAN_AIDE
	releaseall
	end

@ Key Items pocket full: they wait, and the flag stays clear. The triggers
@ are quiet until the map is entered again, or walking back west to Route 22
@ would run the scene and push the player east every time.
ViridianCity_EventScript_PokeRideNoRoom::
	msgbox ViridianCity_Text_PokeRideNoRoom, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_0, 1
	releaseall
	end

ViridianCity_Movement_PokeRideApproach:
	walk_right
	walk_right
	walk_right
	step_end

ViridianCity_Movement_PokeRideLeaveEast:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

ViridianCity_Movement_PokeRideLeaveWest:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

ViridianCity_OnFrame::
	map_script_2 VAR_OAK_MT_SILVER_CALL, 1, ViridianCity_EventScript_OakCall
	.2byte 0

ViridianCity_EventScript_OakCall::
	lock
	setspeaker ViridianCity_Text_OakName
	pokenavcall ViridianCity_Text_OakCall
	waitmessage
	delay 30
	setvar VAR_OAK_MT_SILVER_CALL, 2
	release
	end

ViridianCity_Text_OakName:
	.string "OAK$"

ViridianCity_Text_OakCall:
	.string "OAK: Ah, {PLAYER}!\p"
	.string "Come and see my at my\n"
	.string "LAB in PALLET TOWN\l"
	.string "when you get the chance.$"

ViridianCity_EventScript_Gramps::
	lock
	faceplayer
	msgbox ViridianCity_Text_CoffeeGramps_Question, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_EventScript_GrampsDoubted
	msgbox ViridianCity_Text_CoffeeGramps_Believed, MSGBOX_DEFAULT
	closemessage
	release
	end

ViridianCity_EventScript_GrampsDoubted::
	msgbox ViridianCity_Text_CoffeeGramps_Doubted, MSGBOX_DEFAULT
	closemessage
	release
	end

VirianCity_EventScript_GymGramps::
	goto_if_set FLAG_HIDE_CINNABAR_BLUE, VirianCity_EventScript_GymGrampsBlue
	msgbox ViridianCity_Text_GrampsNearGym, MSGBOX_NPC
	end

VirianCity_EventScript_GymGrampsBlue::
	msgbox ViridianCity_Text_GrampsNearGym_BlueReturned, MSGBOX_NPC
	end

ViridianCity_EventScript_Fisher::
	goto_if_set FLAG_GOT_VIRIDIAN_TM_DREAM_EATER, ViridianCity_EventScript_FisherAfter
	msgbox ViridianCity_Text_DreamEaterFisher, MSGBOX_NPC
	giveitem ITEM_TM_DREAM_EATER
	setflag FLAG_GOT_VIRIDIAN_TM_DREAM_EATER
	end

ViridianCity_EventScript_FisherAfter::
	msgbox ViridianCity_Text_DreamEaterFisher_GotTM, MSGBOX_NPC
	end

ViridianCity_EventScript_Youngster::
	msgbox ViridianCity_Text_Youngster, MSGBOX_NPC
	end

ViridianCity_EventScript_CitySign::
	msgbox ViridianCity_Text_WelcomeSign, MSGBOX_SIGN
	end

ViridianCity_EventScript_CitySign2::
	msgbox ViridianCity_Text_Sign, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymSign::
	msgbox ViridianCity_Text_GymSign, MSGBOX_SIGN
	end

ViridianCity_Text_CoffeeGramps_Question:
	.string "Hey, kid! I just had a double shot\n"
	.string "of espresso, and I am wired!\p"
	.string "I need to talk to someone, so you'll\n"
	.string "have to do!\p"
	.string "I might not look like much now, but\n"
	.string "I was an expert at catching POKéMON.\p"
	.string "Do you believe me?$"

ViridianCity_Text_CoffeeGramps_Believed:
	.string "Good, good. Yes, I was something\n"
	.string "out of the ordinary, let me tell\l"
	.string "you!$"

ViridianCity_Text_CoffeeGramps_Doubted:
	.string "What? You little whelp!\p"
	.string "If I were just a bit younger, I'd\n"
	.string "show you a thing or two. Humph!$"

ViridianCity_Text_GrampsNearGym:
	.string "This GYM didn't have a LEADER\n"
	.string "until recently.\p"
	.string "A young man from PALLET became\n"
	.string "the LEADER, but he's often away.$"

ViridianCity_Text_GrampsNearGym_BlueReturned:
	.string "Are you going to battle the\n"
	.string "LEADER?\p"
	.string "Good luck to you. You'll need it.$"

ViridianCity_Text_DreamEaterFisherNew:
	.string "…Zzzzz…\p" 
	.string "Yawn!\p"
	.string "I must have dozed off in the sun.\p"
	.string "What? I remind you of somebody?\p"
	.string "I don't know, here, have this.$"


ViridianCity_Text_DreamEaterFisher_GotTM::
	.string "…Zzzzz…$"

ViridianCity_Text_DreamEaterFisher:
	.string "Yawn!\p"
	.string "I must have dozed off in the sun.\p"
	.string "…I had this dream about a DROWZEE\n"
	.string "eating my dream. Weird, huh?\p"
	.string "Huh? What's this?\p"
	.string "Where did this TM come from?\p"
	.string "This is spooky! Here, you can have\n"
	.string "this TM.$"

ViridianCity_Text_DreamEaterFisher_GotDreamEater:
	.string "TM42 contains DREAM EATER…\p"
	.string "…Zzzzz…$"

ViridianCity_Text_Youngster:
	.string "I heard that there are many items\n"
	.string "on the ground in VIRIDIAN FOREST.$"

ViridianCity_Text_Sign:
	.string "VIRIDIAN CITY\p"
	.string "The Eternally Green Paradise$"

ViridianCity_Text_GymSign:
	.string "VIRIDIAN CITY POKéMON GYM\n"
	.string "LEADER: …\p"
	.string "The rest of the text is illegible…$"

ViridianCity_Text_WelcomeSign:
	.string "WELCOME TO VIRIDIAN CITY,\p"
	.string "THE GATEWAY TO INDIGO PLATEAU$"

ViridianCity_Text_TrainerHouseSign:
	.string "TRAINER HOUSE\p"
	.string "The Club for Top Trainer Battles$"

ViridianCity_Text_PokeRideMeet:
	.string "ALOLA!\p"
	.string "Hm? Wait a moment… That face…\n"
	.string "You are the new CHAMPION of JOHTO,\l"
	.string "aren't you?\p"
	.string "What a stroke of luck! I'm SAMSON OAK.\n"
	.string "We have just come from PALLET TOWN,\l"
	.string "where I greeted my cousin, PROF. OAK.\p"
	.string "Now we are headed for VERMILION CITY,\n"
	.string "to catch the boat back to the ALOLA\l"
	.string "ISLES.$"

ViridianCity_Text_PokeRideGift:
	.string "A CHAMPION should not leave without\n"
	.string "a souvenir from the ALOLA ISLES!\p"
	.string "Go on, my aide has it ready.\p"
	.string "AIDE: Here! Please take this.$"

ViridianCity_Text_PokeRideHowItWorks:
	.string "AIDE: It's a RIDE CAPSULE.\p"
	.string "In ALOLA, people travel on the backs\n"
	.string "of POKéMON. Use it from your BAG and\l"
	.string "you will ride one from your party.\p"
	.string "The faster the POKéMON, the faster\n"
	.string "you go. Press L or R to change your\l"
	.string "mount.$"

ViridianCity_Text_PokeRideBadges:
	.string "SAMSON: And the more you travel in\n"
	.string "KANTO, the more your mounts can do!\p"
	.string "With 2 KANTO BADGES, those built for it\n"
	.string "will climb up ledges.\p"
	.string "With 4, they will swim across water.\p"
	.string "And with 8, the winged ones will take\n"
	.string "to the air when you press B!$"

ViridianCity_Text_PokeRideFarewell:
	.string "Do come and see us in the ALOLA ISLES\n"
	.string "one day, CHAMPION!\p"
	.string "ALOLA, and safe travels!$"

ViridianCity_Text_PokeRideNoRoom:
	.string "AIDE: Oh, your KEY ITEMS pocket is\n"
	.string "full! Make some room and come back\l"
	.string "to talk to us.$"
