Route5_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route5_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

Route5_OnTransition: 
	callnative SetTimeBasedEncounters
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_12_HNS
	call CatBurglars_EventScript_PrepareRoute5
	end

Route5_EventScript_UndergroundPathSign::
	msgbox Route5_Text_UndergroundPathSign, MSGBOX_SIGN
	end

Route5_Text_UndergroundPathSign:
	.string "UNDERGROUND PATH\p"
	.string "CERULEAN CITY - VERMILION CITY$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
Route5_EventScript_RocketInfiltrator12::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_12_HNS, LOCALID_ROUTE5_ROCKET_INFILTRATOR, LOCALID_ROUTE5_LOOKER, LOCALID_ROUTE5_ABRA, Route5_Text_RocketInfiltrator12Claim, Route5_Text_RocketInfiltrator12Unmask, Route5_Text_RocketInfiltrator12Beaten

@ Rocket grunt 12: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
Route5_Text_RocketInfiltrator12Claim:
	.string "SABRINA told me her PSYCHIC\n"
	.string "POKéMON fear POISON moves.\p"
	.string "Isn't that cute?$"

Route5_Text_RocketInfiltrator12Unmask:
	.string "...Wait, it's the other way round?\n"
	.string "Oh, whatever. Battle me!$"

Route5_Text_RocketInfiltrator12Beaten:
	.string "My type chart was all wrong...$"
