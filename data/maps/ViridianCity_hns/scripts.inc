ViridianCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_EventScript_CityEnter
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ViridianCity_OnFrame
	.byte 0

ViridianCity_EventScript_CityEnter::
	setflag FLAG_VISITED_VIRIDIAN_CITY
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_3_HNS
	@ PokeRide: SAMSON and the aide are hidden until the scene adds them.
	setflag FLAG_TEMP_3
	goto_if_set FLAG_POKERIDE_CAPSULE_GIVEN, ViridianCity_EventScript_PokeRideDone
	@ Only for a player who walked in from Route 1, 2 or 22: after Fly, a door
	@ or any other warp the entrance triggers stay quiet (user's choice, 10/12),
	@ or they would fire on the way out of town.
	specialvar VAR_RESULT, PokeRide_EnteredOnFoot
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_EventScript_PokeRideDone
	end

ViridianCity_EventScript_PokeRideDone::
	setvar VAR_TEMP_0, 1
	end

@ PokeRide (docs/plans/pokeride.md): SAMSON OAK and an aide, on their way from
@ PALLET TOWN to VERMILION CITY for the boat to ALOLA, meet the Champion who
@ walks into town. "ALOLA!" first, with nobody on screen; then they walk in,
@ stop in front of the player, give the Ride Capsule and leave north, towards
@ Viridian Forest. They spawn 8 tiles away along the player's line (off
@ screen) on tiles chosen from the layout, see the plan for the map check.
@ VAR_0x8008: 0 from Route 22 (west), 1 from Route 1 (south), 2 from Route 2
@ (north).
ViridianCity_EventScript_PokeRideFromWest::
	setvar VAR_0x8008, 0
	goto ViridianCity_EventScript_PokeRideScene

ViridianCity_EventScript_PokeRideFromSouth::
	setvar VAR_0x8008, 1
	goto ViridianCity_EventScript_PokeRideScene

ViridianCity_EventScript_PokeRideFromNorth::
	setvar VAR_0x8008, 2
	goto ViridianCity_EventScript_PokeRideScene

ViridianCity_EventScript_PokeRideScene::
	lockall
	setvar VAR_TEMP_0, 1
	msgbox ViridianCity_Text_PokeRideAlola, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	copyvar VAR_0x8000, VAR_0x8004
	copyvar VAR_0x8001, VAR_0x8005
	copyvar VAR_0x8002, VAR_0x8004
	copyvar VAR_0x8003, VAR_0x8005
	call_if_eq VAR_0x8008, 0, ViridianCity_EventScript_PokeRidePlaceWest
	call_if_eq VAR_0x8008, 1, ViridianCity_EventScript_PokeRidePlaceSouth
	call_if_eq VAR_0x8008, 2, ViridianCity_EventScript_PokeRidePlaceNorth
	setobjectxyperm LOCALID_VIRIDIAN_SAMSON, VAR_0x8000, VAR_0x8001
	setobjectxyperm LOCALID_VIRIDIAN_AIDE, VAR_0x8002, VAR_0x8003
	clearflag FLAG_TEMP_3
	addobject LOCALID_VIRIDIAN_SAMSON
	addobject LOCALID_VIRIDIAN_AIDE
	call_if_eq VAR_0x8008, 0, ViridianCity_EventScript_PokeRideApproachWest
	call_if_eq VAR_0x8008, 1, ViridianCity_EventScript_PokeRideApproachSouth
	call_if_eq VAR_0x8008, 2, ViridianCity_EventScript_PokeRideApproachNorth
	playse SE_PIN
	applymovement LOCALID_VIRIDIAN_SAMSON, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_SAMSON
	msgbox ViridianCity_Text_PokeRideMeet, MSGBOX_DEFAULT
	@ In the Bag only through the debug menu: skip the hand-over, keep the rest.
	checkitem ITEM_RIDE_CAPSULE
	goto_if_eq VAR_RESULT, TRUE, ViridianCity_EventScript_PokeRideExplain
	msgbox ViridianCity_Text_PokeRideGift, MSGBOX_DEFAULT
	giveitem ITEM_RIDE_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_EventScript_PokeRideNoRoom
ViridianCity_EventScript_PokeRideExplain::
	setspeaker SP_NAME_AIDE
	msgbox ViridianCity_Text_PokeRideHowItWorks, MSGBOX_DEFAULT
	setspeaker SP_NAME_SAMSON
	msgbox ViridianCity_Text_PokeRideBadges, MSGBOX_DEFAULT
	msgbox ViridianCity_Text_PokeRideFarewell, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_POKERIDE_CAPSULE_GIVEN
	goto ViridianCity_EventScript_PokeRideLeave

@ Key Items pocket full (about 25 key items exist in HnS for 60 slots, so it is
@ a safeguard): they leave all the same, the flag stays clear, and the scene
@ runs again the next time the player walks into town.
ViridianCity_EventScript_PokeRideNoRoom::
	setspeaker SP_NAME_AIDE
	msgbox ViridianCity_Text_PokeRideNoRoom, MSGBOX_DEFAULT
	closemessage
ViridianCity_EventScript_PokeRideLeave::
	call_if_eq VAR_0x8008, 0, ViridianCity_EventScript_PokeRideLeaveWest
	call_if_eq VAR_0x8008, 1, ViridianCity_EventScript_PokeRideLeaveSouth
	call_if_eq VAR_0x8008, 2, ViridianCity_EventScript_PokeRideLeaveNorth
	removeobject LOCALID_VIRIDIAN_SAMSON
	removeobject LOCALID_VIRIDIAN_AIDE
	setflag FLAG_TEMP_3
	releaseall
	end

@ West: the player stands at x=12 (rows 28-33), facing east. They come along
@ the same row from x+8/x+9 and stop at x+1/x+2.
ViridianCity_EventScript_PokeRidePlaceWest::
	addvar VAR_0x8000, 8
	addvar VAR_0x8002, 9
	return

@ South: the player stands at y=46 (x=24-27), facing north. They come down
@ the same column from y-8/y-9 and stop at y-1/y-2. Column x=27 is closed at
@ y=40, so there they come down x=26 and step across at the end.
ViridianCity_EventScript_PokeRidePlaceSouth::
	subvar VAR_0x8001, 8
	subvar VAR_0x8003, 9
	goto_if_ne VAR_0x8004, 27, ViridianCity_EventScript_PokeRideReturn
	subvar VAR_0x8000, 1
	subvar VAR_0x8002, 1
ViridianCity_EventScript_PokeRideReturn::
	return

@ North: the player stands at y=3 in one of the lanes (x=19, 23-26, 30),
@ facing south. They come up the same lane from y+8/y+9 and stop at y+1/y+2.
ViridianCity_EventScript_PokeRidePlaceNorth::
	addvar VAR_0x8001, 8
	addvar VAR_0x8003, 9
	return

ViridianCity_EventScript_PokeRideApproachWest::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideWalkLeft7
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideWalkLeft7
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideApproachSouth::
	goto_if_eq VAR_0x8004, 27, ViridianCity_EventScript_PokeRideApproachSouthEdge
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideWalkDown7
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideWalkDown7
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideApproachSouthEdge::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideApproachSouthEdge
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideApproachSouthEdge
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideApproachNorth::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideWalkUp7
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideWalkUp7
	waitmovement 0
	return

@ Every exit goes north, towards Viridian Forest, until off screen. West: east
@ to the free column x=19, then up it.
ViridianCity_EventScript_PokeRideLeaveWest::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveWestSamson
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveWestAide
	waitmovement 0
	return

@ South: straight up the column they came down (x=26 for the player at x=27).
ViridianCity_EventScript_PokeRideLeaveSouth::
	goto_if_eq VAR_0x8004, 27, ViridianCity_EventScript_PokeRideLeaveSouthEdge
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideWalkUp7
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideWalkUp7
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideLeaveSouthEdge::
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveNorthLeftShort
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveNorthLeftShort
	waitmovement 0
	return

@ North: the player blocks the lane they must take. In the wide lane
@ (x=23-26) they step into the next column. The one-tile lanes (x=19, x=30)
@ have walls on both sides and Route 2 is closed above them, so there the
@ player steps back to the open row y=1 and into the wide lane (y=2), and they
@ go up to y=1 and across to x=22 or x=27, then north.
ViridianCity_EventScript_PokeRideLeaveNorth::
	goto_if_eq VAR_0x8004, 19, ViridianCity_EventScript_PokeRideLeaveNorthNarrow
	goto_if_eq VAR_0x8004, 30, ViridianCity_EventScript_PokeRideLeaveNorthNarrow
	goto_if_eq VAR_0x8004, 23, ViridianCity_EventScript_PokeRideLeaveNorthRight
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveNorthLeft
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveNorthLeft
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideLeaveNorthRight::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveNorthRight
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveNorthRight
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideLeaveNorthNarrow::
	hidefollower
	call_if_eq VAR_0x8004, 19, ViridianCity_EventScript_PokeRideStepAsideRight
	call_if_eq VAR_0x8004, 30, ViridianCity_EventScript_PokeRideStepAsideLeft
	call_if_eq VAR_0x8004, 19, ViridianCity_EventScript_PokeRideLeaveNarrowRight
	call_if_eq VAR_0x8004, 30, ViridianCity_EventScript_PokeRideLeaveNarrowLeft
	return

ViridianCity_EventScript_PokeRideLeaveNarrowRight::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveNarrowRightSamson
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveNarrowRightAide
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideLeaveNarrowLeft::
	applymovement LOCALID_VIRIDIAN_SAMSON, ViridianCity_Movement_PokeRideLeaveNarrowLeftSamson
	applymovement LOCALID_VIRIDIAN_AIDE, ViridianCity_Movement_PokeRideLeaveNarrowLeftAide
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideStepAsideRight::
	applymovement LOCALID_PLAYER, ViridianCity_Movement_PokeRideStepAsideRight
	waitmovement 0
	return

ViridianCity_EventScript_PokeRideStepAsideLeft::
	applymovement LOCALID_PLAYER, ViridianCity_Movement_PokeRideStepAsideLeft
	waitmovement 0
	return

ViridianCity_Movement_PokeRideWalkLeft7:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

ViridianCity_Movement_PokeRideWalkDown7:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

ViridianCity_Movement_PokeRideWalkUp7:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Player at x=27: down x=26, then across and one more step down.
ViridianCity_Movement_PokeRideApproachSouthEdge:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_down
	step_end

ViridianCity_Movement_PokeRideLeaveNorthLeftShort:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ From x=13 and x=14 to the column x=19, then 8 up (off screen).
ViridianCity_Movement_PokeRideLeaveWestSamson:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ViridianCity_Movement_PokeRideLeaveWestAide:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Up past the player at y=3 to y=-5 and -4, off screen on Route 2.
ViridianCity_Movement_PokeRideLeaveNorthLeft:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ViridianCity_Movement_PokeRideLeaveNorthRight:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ From the lane at y=3 back to the open row y=1, then into the wide lane at
@ (23,2) or (26,2), out of their way.
ViridianCity_Movement_PokeRideStepAsideRight:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_left
	step_end

ViridianCity_Movement_PokeRideStepAsideLeft:
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	face_right
	step_end

@ From (19,4) and (19,5) up to y=1, across to x=22, then up to y=-5 and -4
@ on Route 2.
ViridianCity_Movement_PokeRideLeaveNarrowRightSamson:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ViridianCity_Movement_PokeRideLeaveNarrowRightAide:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ The same from x=30, across to x=27.
ViridianCity_Movement_PokeRideLeaveNarrowLeftSamson:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ViridianCity_Movement_PokeRideLeaveNarrowLeftAide:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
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
	goto_if_set FLAG_IS_KANTO_CHAMPION, ViridianCity_EventScript_Youngster_Champion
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

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
ViridianCity_EventScript_RocketInfiltrator3::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_3_HNS, LOCALID_VIRIDIAN_CITY_ROCKET_INFILTRATOR, LOCALID_VIRIDIAN_CITY_LOOKER, LOCALID_VIRIDIAN_CITY_ABRA, ViridianCity_Text_RocketInfiltrator3Claim, ViridianCity_Text_RocketInfiltrator3Unmask, ViridianCity_Text_RocketInfiltrator3Beaten

@ Rocket grunt 3: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
ViridianCity_Text_RocketInfiltrator3Claim:
	.string "Every week I stop by the GYM to\n"
	.string "greet the LEADER, Mr. GIOVANNI.\p"
	.string "Such a refined gentleman.$"

ViridianCity_Text_RocketInfiltrator3Unmask:
	.string "...BLUE is the LEADER now? Hmph.\n"
	.string "The BOSS will be back, you'll see!$"

ViridianCity_Text_RocketInfiltrator3Beaten:
	.string "Sorry, BOSS... I failed you.$"
ViridianCity_Text_PokeRideAlola:
	.string "ALOLA!$"

ViridianCity_Text_PokeRideMeet:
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
	.string "PROF. OAK and I talked a lot about\n"
	.string "you, and we decided to give you\l"
	.string "a souvenir from the ALOLA ISLES!\p"
	.string "Here, take it from my AIDE.\p"
	.string "AIDE: Here! Please take this.$"

ViridianCity_Text_PokeRideHowItWorks:
	.string "It's a RIDE CAPSULE.\p"
	.string "In ALOLA, people travel on the backs\n"
	.string "of POKéMON. Use it from your BAG and\l"
	.string "you will ride one from your party.\p"
	.string "The faster the POKéMON, the faster\n"
	.string "you go. Press L or R to change your\l"
	.string "mount.$"

ViridianCity_Text_PokeRideBadges:
	.string "And the more you travel in\n"
	.string "KANTO, the more your mounts can do!\p"
	.string "The CAPSULE's capabilities are\n"
	.string "unlocked with KANTO BADGES.\p"
	.string "With 2 KANTO BADGES, those built for\n"
	.string "it will climb up small ledges.\p"
	.string "With 4, they will swim across water.\p"
	.string "And with 8, the winged ones will take\n"
	.string "to the air when you press B!\p"
	.string "It will unlock new potential\n"
	.string "automatically, so check it out often!$"

ViridianCity_Text_PokeRideFarewell:
	.string "Do come and see us in the ALOLA ISLES\n"
	.string "one day, CHAMPION!\p"
	.string "ALOLA, and safe travels!$"

ViridianCity_Text_PokeRideNoRoom:
	.string "Oh, your KEY ITEMS pocket is\n"
	.string "full! Make some room, and we will\l"
	.string "find you again in VIRIDIAN CITY.$"

ViridianCity_EventScript_Youngster_Champion::
	msgbox ViridianCity_Text_Youngster_Champion, MSGBOX_NPC
	end

ViridianCity_Text_Youngster_Champion:
	.string "You beat BLUE? Nobody beats BLUE!\p"
	.string "Well… He says there was one\n"
	.string "other.$"
