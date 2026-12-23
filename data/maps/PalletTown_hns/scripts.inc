PalletTown_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_EventScript_CityEnter
	.byte 0

PalletTown_EventScript_CityEnter::
	setflag FLAG_VISITED_PALLET_TOWN
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_2_HNS
	end

PalletTown_EventScript_Woman::
	goto_if_set FLAG_DEFEATED_RED, PalletTown_EventScript_Woman_Red
	msgbox PalletTown_Text_Teacher, MSGBOX_NPC
	end
PalletTown_EventScript_Fatman::
	goto_if_set FLAG_DEFEATED_RED, PalletTown_EventScript_Fatman_Red
	msgbox PalletTown_Text_Fisher, MSGBOX_NPC
	end
PalletTown_EventScript_TownSign::
	msgbox PalletTown_Text_Sign, MSGBOX_SIGN
	end	
PalletTown_EventScript_RedsHouseSign::
	msgbox PalletTown_Text_RedsHouseSign, MSGBOX_SIGN
	end
PalletTown_EventScript_BluesHouseSign::
	msgbox PalletTown_Text_BluesHouseSign, MSGBOX_SIGN
	end	
PalletTown_EventScript_OaksLabSign::
	msgbox PalletTown_Text_OaksLabSign, MSGBOX_SIGN
	end	

PalletTown_Text_Teacher:
	.string "I'm raising POKéMON too.\p"
	.string "They serve as my private\n"
	.string "guards.$"

PalletTown_Text_Fisher:
	.string "Technology is incredible!\p"
	.string "You can now trade POKéMON\n"
	.string "across time like e-mail.$"

PalletTown_Text_Sign:
	.string "PALLET TOWN\p"
	.string "A Tranquil Setting of Peace\n"
	.string "& Purity$"

PalletTown_Text_RedsHouseSign:
	.string "RED'S HOUSE$"

PalletTown_Text_OaksLabSign:
	.string "OAK POKéMON\n"
	.string "RESEARCH LAB$"

PalletTown_Text_BluesHouseSign:
	.string "BLUE'S HOUSE$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
PalletTown_EventScript_RocketInfiltrator2::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_2_HNS, LOCALID_PALLET_TOWN_ROCKET_INFILTRATOR, LOCALID_PALLET_TOWN_LOOKER, LOCALID_PALLET_TOWN_ABRA, PalletTown_Text_RocketInfiltrator2Claim, PalletTown_Text_RocketInfiltrator2Unmask, PalletTown_Text_RocketInfiltrator2Beaten

@ Rocket grunt 2: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
PalletTown_Text_RocketInfiltrator2Claim:
	.string "I came all the way here to see\n"
	.string "PROF. ELM's lab.\p"
	.string "They say it's the most famous lab\n"
	.string "in all of KANTO!$"

PalletTown_Text_RocketInfiltrator2Unmask:
	.string "...ELM's lab is in JOHTO? Tch.\n"
	.string "So much for my cover!$"

PalletTown_Text_RocketInfiltrator2Beaten:
	.string "I should have studied the map...$"

PalletTown_EventScript_Woman_Red::
	msgbox PalletTown_Text_Woman_Red, MSGBOX_NPC
	end

PalletTown_Text_Woman_Red:
	.string "RED's mother has been smiling all\n"
	.string "day.\p"
	.string "Somebody climbed the mountain and\n"
	.string "told her that he's well.$"

PalletTown_EventScript_Fatman_Red::
	msgbox PalletTown_Text_Fatman_Red, MSGBOX_NPC
	end

PalletTown_Text_Fatman_Red:
	.string "BLUE came by the other day.\p"
	.string "Someone told him that RED had\n"
	.string "lost a battle.\p"
	.string "He laughed so hard that he had to\n"
	.string "sit down.$"
