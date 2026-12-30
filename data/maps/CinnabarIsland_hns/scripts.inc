CinnabarIsland_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIsland_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0
	
CinnabarIsland_OnTransition:
	setflag FLAG_VISITED_CINNABAR_ISLAND
	call_if_unset FLAG_HIDE_DOJO_BLAINE, CinnabarIsland_EventScript_ShowBlaine
	callnative SetTimeBasedEncounters
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_10_HNS
	call HotTracks_EventScript_PrepareIsland
	end

CinnabarIsland_EventScript_Blaine::
    lock
    faceplayer
	e4questgoto E4_LORELEI, E4_STATE_STARTED, EliteFour_EventScript_BlaineIce
	goto RebuildingCinnabar_EventScript_Island

@ Whoever has already sent him to the DOJO finds him here too.
CinnabarIsland_EventScript_ShowBlaine:
	clearflag FLAG_HIDE_CINNABAR_BLAINE
	return

CinnabarIsland_EventScript_Blue::
	lock
	faceplayer
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_ACTIVE, BlueTea_EventScript_BlueCinnabar
	goto_if_eq VAR_NUM_BADGES, 15, CinnabarIsland_EventScript_BlueActive
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_REWARD, BlueTea_EventScript_BlueKnowsYou
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_DONE, BlueTea_EventScript_BlueKnowsYou
	msgbox CinnabarIsland_Text_BlueBefore, MSGBOX_NPC
	release
	end

CinnabarIsland_EventScript_BlueActive::
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_REWARD, CinnabarIsland_EventScript_BlueKnowsYou
	deliverygoto QUEST_BLUE_TEA, DELIVERY_STATE_DONE, CinnabarIsland_EventScript_BlueKnowsYou
	msgbox CinnabarIsland_Text_Blue, MSGBOX_NPC
	goto CinnabarIsland_EventScript_BlueLeaves

CinnabarIsland_EventScript_BlueKnowsYou::
	msgbox BlueTea_Text_ComeToGym, MSGBOX_NPC
CinnabarIsland_EventScript_BlueLeaves::
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_CINNABAR_BLUE
	removeobject LOCALID_CINNABAR_BLUE
	clearflag FLAG_HIDE_VIRIDIAN_BLUE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end


CinnabarIsland_Text_BlueBefore:
	.string "Who are you?\p"
	.string "Well, it's plain to see that you're\n"
	.string "a trainer…\p"
	.string "My name's BLUE.\p"
	.string "I was once the CHAMPION, although\n"
	.string "it was for only a short time…\p"
	.string "That meddling RED did me in…\p"
	.string "Anyway, what do you want? You want\n"
	.string "to challenge me or something?\p"
	.string "…I hate to say it, but I'm not in\n"
	.string "the mood for a battle now.\p"
	.string "Take a good look around you…\p"
	.string "A volcano erupts, and just like\n"
	.string "that, a whole town disappears.\p"
	.string "We can go on winning and losing in\n"
	.string "POKéMON. But if nature so much as\l"
	.string "twitches, we can lose in a second.\p"
	.string "…\p"
	.string "That's the way it is…\p"
	.string "But, anyway, I'm still a trainer.\p"
	.string "If I see a strong opponent, it\n"
	.string "makes me want to battle.\p"
	.string "If you want to battle me, you'll\n"
	.string "need 15 badges first.\p"
	.string "I'll take you on then.$"

CinnabarIsland_Text_Blue:
	.string "Who are you?\p"
	.string "Well, it's plain to see that you're\n"
	.string "a trainer…\p"
	.string "My name's BLUE.\p"
	.string "I was once the CHAMPION, although\n"
	.string "it was for only a short time…\p"
	.string "That meddling RED did me in…\p"
	.string "Anyway, what do you want? You want\n"
	.string "to challenge me or something?\p"
	.string "…I hate to say it, but I'm not in\n"
	.string "the mood for a battle now.\p"
	.string "Take a good look around you…\p"
	.string "A volcano erupts, and just like\n"
	.string "that, a whole town disappears.\p"
	.string "We can go on winning and losing in\n"
	.string "POKéMON. But if nature so much as\l"
	.string "twitches, we can lose in a second.\p"
	.string "…\p"
	.string "That's the way it is…\p"
	.string "But, anyway, I'm still a trainer.\p"
	.string "If I see a strong opponent, it\n"
	.string "makes me want to battle.\p"
	.string "If you want to battle me, come to\n"
	.string "the VIRIDIAN GYM.\p"
	.string "I'll take you on then.$"

CinnabarIsland_EventScript_Sign::
	msgbox CinnabarIsland_Text_Sign, MSGBOX_SIGN
	end

CinnabarIsland_EventScript_GymSign::
	msgbox CinnabarIsland_Text_GymSign, MSGBOX_SIGN
	end

CinnabarIsland_Text_GymSign:
	.string "There's a notice here…\p"
	.string "CINNABAR GYM has relocated to\n"
	.string "SEAFOAM ISLANDS.\p"
	.string "BLAINE$"

CinnabarIsland_Text_Sign:
	.string "CINNABAR ISLAND\p"
	.string "The Fiery Town of Burning Desire$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
CinnabarIsland_EventScript_RocketInfiltrator10::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_10_HNS, LOCALID_CINNABAR_ISLAND_ROCKET_INFILTRATOR, LOCALID_CINNABAR_ISLAND_LOOKER, LOCALID_CINNABAR_ISLAND_ABRA, CinnabarIsland_Text_RocketInfiltrator10Claim, CinnabarIsland_Text_RocketInfiltrator10Unmask, CinnabarIsland_Text_RocketInfiltrator10Beaten

@ Rocket grunt 10: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
CinnabarIsland_Text_RocketInfiltrator10Claim:
	.string "Tomorrow I'll take on BLAINE at\n"
	.string "the GYM right here on the island.$"

CinnabarIsland_Text_RocketInfiltrator10Unmask:
	.string "...The GYM moved to SEAFOAM?\n"
	.string "Nobody told me! Tch!$"

CinnabarIsland_Text_RocketInfiltrator10Beaten:
	.string "My cover sank like this island...$"
