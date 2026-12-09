Route5_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route5_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

Route5_OnTransition: 
	callnative SetTimeBasedEncounters
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_12_HNS
	end

Route5_EventScript_UndergroundPathSign::
	msgbox Route5_Text_UndergroundPathSign, MSGBOX_SIGN
	end

Route5_Text_UndergroundPathSign:
	.string "UNDERGROUND PATH\p"
	.string "CERULEAN CITY - VERMILION CITY$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
Route5_EventScript_RocketInfiltrator12::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_12_HNS, LOCALID_ROUTE5_ROCKET_INFILTRATOR, LOCALID_ROUTE5_LOOKER, LOCALID_ROUTE5_ABRA, Route5_Text_RocketInfiltrator12Seen, Route5_Text_RocketInfiltrator12Beaten

@ TODO(dialoghi): placeholder texts, to be written by the user (plan D10).
@ Disguise: a beauty waiting by the DAY CARE.
Route5_Text_RocketInfiltrator12Seen:
	.string "Hmm? I'm just a normal person,\n"
	.string "nothing to see here...\p"
	.string "...You've seen through me?!\n"
	.string "Fine, let's battle!$"

Route5_Text_RocketInfiltrator12Beaten:
	.string "I lost... Looker will find me.$"
