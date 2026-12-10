Route2_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route2_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

Route2_OnTransition: 
	callnative SetTimeBasedEncounters
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_11_HNS
	end

Route2_EventScript_Sign::
	msgbox Route2_Text_Sign, MSGBOX_SIGN
	end

Route2_EventScript_CaveSign::
	msgbox Route2_Text_DiglettsCaveSign, MSGBOX_SIGN
	end

Route2_EventScript_Carbos::
    finditem ITEM_CARBOS
    end

Route2_EventScript_Nugget::
    finditem ITEM_NUGGET
    end

Route2_Text_RobRegister:
	.string "Let me get your number!$"

Route2_Text_RobRematchIntro:
	.string "I've caught even more bugs!\n"
	.string "Check them out!$"

Route2_Text_RobRematchDefeat:
	.string "I need better bugs!$"

Route2_Text_RobPostRematch:
	.string "I caught every bug in VIRIDIAN.\n"
	.string "Is there a better FOREST somewhere?$"

Route2_Text_BugCatcherRob_Seen:
	.string "My bug POKéMON are tough. Prepare to\n"
	.string "lose!$"

Route2_Text_BugCatcherRob_Beaten:
	.string "I was whipped…$"

Route2_Text_BugCatcherRob_AfterBattle:
	.string "I'm going to look for stronger bug\n"
	.string "POKéMON.$"

Route2_Text_BugCatcherEd_Seen:
	.string "If you walk in tall grass wearing\n"
	.string "shorts, do you get nicks and cuts?$"

Route2_Text_BugCatcherEd_Beaten:
	.string "Ouch, ouch, ouch!$"

Route2_Text_BugCatcherEd_AfterBattle:
	.string "They'll really sting when you take a\n"
	.string "bath.$"

Route2_Text_BugCatcherDoug_Seen:
	.string "Why don't girls like bug POKéMON?$"

Route2_Text_BugCatcherDoug_Beaten:
	.string "No good!$"

Route2_Text_BugCatcherDoug_AfterBattle:
	.string "Bug POKéMON squish like plush toys\n"
	.string "when you squeeze their bellies.\p"
	.string "I love how they feel!$"

Route2_Text_Sign:
	.string "ROUTE 2\p"
	.string "VIRIDIAN CITY - PEWTER CITY$"

Route2_Text_DiglettsCaveSign:
	.string "DIGLETT'S CAVE$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
Route2_EventScript_RocketInfiltrator11::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_11_HNS, LOCALID_ROUTE2_ROCKET_INFILTRATOR, LOCALID_ROUTE2_LOOKER, LOCALID_ROUTE2_ABRA, Route2_Text_RocketInfiltrator11Claim, Route2_Text_RocketInfiltrator11Unmask, Route2_Text_RocketInfiltrator11Beaten

@ Rocket grunt 11: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
Route2_Text_RocketInfiltrator11Claim:
	.string "I'm heading into VIRIDIAN FOREST,\n"
	.string "the one with CELEBI's shrine.$"

Route2_Text_RocketInfiltrator11Unmask:
	.string "...ILEX FOREST? In JOHTO?\n"
	.string "Forget it. Let's battle!$"

Route2_Text_RocketInfiltrator11Beaten:
	.string "Lost in the forest, and in battle.$"
