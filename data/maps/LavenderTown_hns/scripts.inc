LavenderTown_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTown_EventScript_CityEnter
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavenderTown_OnFrame
	.byte 0

LavenderTown_EventScript_CityEnter::
	setflag FLAG_VISITED_LAVENDER_TOWN
	setflag FLAG_TEMP_ROCKET_HELPERS
	goto_if_set FLAG_ROCKET_INFILTRATORS_ACCEPTED, LavenderTown_EventScript_CityEnterOwed
	goto_if_unset FLAG_IS_CHAMPION, LavenderTown_EventScript_CityEnterEnd
	setvar VAR_TEMP_0, 1
LavenderTown_EventScript_CityEnterEnd::
	end

LavenderTown_EventScript_CityEnterOwed::
	special RocketInfiltrator_IsPrizeOwed
	goto_if_eq VAR_RESULT, FALSE, LavenderTown_EventScript_CityEnterEnd
	setvar VAR_TEMP_0, 2
	end

LavenderTown_OnFrame:
	map_script_2 VAR_TEMP_0, 1, LavenderTown_EventScript_LookerMission
	map_script_2 VAR_TEMP_0, 2, LavenderTown_EventScript_LookerOwesPrize
	.2byte 0

@ Looker's mission (docs/plans/rocket-infiltrators.md): he appears next to the player on arrival.
@ With no room for him nothing happens, and the next visit tries again.
LavenderTown_EventScript_LookerMission::
	lockall
	setvar VAR_TEMP_0, 0
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, LOCALID_LAVENDER_TOWN_LOOKER
	setvar VAR_TEMP_3, LOCALID_LAVENDER_TOWN_ABRA
	call RocketInfiltrator_EventScript_LookerArrives
	goto_if_eq VAR_TEMP_4, 0, LavenderTown_EventScript_LookerMissionEnd
	setspeaker SP_NAME_LOOKER
	msgbox LavenderTown_Text_LookerMission, MSGBOX_DEFAULT
	setflag FLAG_ROCKET_INFILTRATORS_ACCEPTED
	questadded QUEST_ROCKET_INFILTRATORS
	msgbox RocketInfiltrator_Text_LookerTeleports, MSGBOX_DEFAULT
	call RocketInfiltrator_EventScript_LookerLeaves
LavenderTown_EventScript_LookerMissionEnd::
	releaseall
	end

@ A prize Looker could not give (full bag, or no room for him next to the player): he pays
@ it here. Without this the prize of the fifteenth grunt would be lost, no grunt being left.
@ It starts only when an owed prize fits in the bag (RocketInfiltrator_IsPrizeOwed), so a
@ full bag does not bring him back at every entrance.
LavenderTown_EventScript_LookerOwesPrize::
	lockall
	setvar VAR_TEMP_0, 0
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, LOCALID_LAVENDER_TOWN_LOOKER
	setvar VAR_TEMP_3, LOCALID_LAVENDER_TOWN_ABRA
	call RocketInfiltrator_EventScript_LookerArrives
	goto_if_eq VAR_TEMP_4, 0, LavenderTown_EventScript_LookerMissionEnd
	setspeaker SP_NAME_LOOKER
	msgbox LavenderTown_Text_LookerOwesPrize, MSGBOX_DEFAULT
	call RocketInfiltrator_EventScript_PayPrizes
	call_if_eq VAR_TEMP_6, TRUE, LavenderTown_EventScript_LookerBagStillFull
	msgbox RocketInfiltrator_Text_LookerTeleports, MSGBOX_DEFAULT
	call RocketInfiltrator_EventScript_LookerLeaves
	releaseall
	end

@ Another tier is still owed but does not fit: this scene only starts when one fits.
LavenderTown_EventScript_LookerBagStillFull::
	msgbox LavenderTown_Text_LookerBagStillFull, MSGBOX_DEFAULT
	return

@ Placeholder text accepted by the user (10/12).
LavenderTown_Text_LookerBagStillFull:
	.string "Your BAG is full, there is\n"
	.string "more for you. Come back for it.$"

@ Placeholder text accepted by the user (10/12).
LavenderTown_Text_LookerOwesPrize:
	.string "There you are! I still\n"
	.string "owe you something.$"

@ Written by the user (10/12), translated by the session. "Eight" is sLookerCaught[0].
LavenderTown_Text_LookerMission:
	.string "Psst... Hey... Trainer!\n"
	.string "Listen to me.\p"
	.string "You're {PLAYER}, aren't you?\n"
	.string "The reigning CHAMPION?\p"
	.string "LANCE told me about you.\p"
	.string "The POKéMON LEAGUE and the\n"
	.string "International Police need you.\p"
	.string "We got a report. TEAM ROCKET has\n"
	.string "slipped a special unit into KANTO.\p"
	.string "They want to bring KANTO down\n"
	.string "from the inside. We can't allow it.\p"
	.string "They blend in with ordinary\n"
	.string "people, in towns and on routes.\p"
	.string "If you accept, I'll tell you how\n"
	.string "to unmask them. It's not hard.\p"
	.string "Talk to people and listen.\p"
	.string "An infiltrator always gets some\n"
	.string "detail of the place wrong.\p"
	.string "Once unmasked, though, they\n"
	.string "may challenge you to a battle.\p"
	.string "The report speaks of about fifty\n"
	.string "agents. I've already caught eight.\p"
	.string "Work with me, and we'll get\n"
	.string "every last one of them.\p"
	.string "Look closely at everyone you\n"
	.string "meet, and talk to them.\p"
	.string "I'll meet you each time you find\n"
	.string "one. With ABRA I travel fast.\p"
	.string "Thank you, and be careful!$"

LavenderTown_EventScript_PokefanM::
	msgbox LavenderTown_Text_PokefanM, MSGBOX_NPC
	end

LavenderTown_EventScript_Teacher::
	msgbox LavenderTown_Text_Teacher, MSGBOX_NPC
	end

LavenderTown_EventScript_Gramps::
	lock
	faceplayer
	e4questgoto E4_AGATHA, E4_STATE_ASKED, EliteFour_EventScript_GrampsTag
	msgbox LavenderTown_Text_Gramps, MSGBOX_DEFAULT
	release
	end

LavenderTown_EventScript_Youngster::
	msgbox LavenderTown_Text_Youngster, MSGBOX_NPC
	end

LavenderTown_EventScript_TownSign::
	msgbox LavenderTown_Text_Sign, MSGBOX_SIGN
	end

LavenderTown_EventScript_RadioTowerSign::
	msgbox LavenderTown_Text_KantoRadioStationSign, MSGBOX_SIGN
	end

LavenderTown_EventScript_VolunteerSign::
	msgbox LavenderTown_Text_VolunteerPokemonHouseSign, MSGBOX_SIGN
	end

LavenderTown_EventScript_SoulHouseSign::
	msgbox LavenderTown_Text_SoulHouseSign, MSGBOX_SIGN
	end

LavenderTown_Text_PokefanM:
	.string "That's quite some building, eh?\p"
	.string "It's KANTO's RADIO TOWER.$"

LavenderTown_Text_Teacher:
	.string "KANTO has many good radio shows.$"

LavenderTown_Text_Gramps:
	.string "People come from all over to pay\n"
	.string "their respects to the departed\l"
	.string "souls of POKéMON.$"

LavenderTown_Text_Youngster:
	.string "You need a POKé FLUTE to wake\n"
	.string "sleeping POKéMON.\p"
	.string "Every trainer has to know that!$"

LavenderTown_Text_Sign:
	.string "LAVENDER TOWN\p"
	.string "The Noble Purple Town$"

LavenderTown_Text_KantoRadioStationSign:
	.string "KANTO RADIO STATION\p"
	.string "Your Favorite Programs On-Air\n"
	.string "Around the Clock!$"

LavenderTown_Text_VolunteerPokemonHouseSign:
	.string "LAVENDER VOLUNTEER POKéMON\n"
	.string "HOUSE$"

LavenderTown_Text_SoulHouseSign:
	.string "SOUL HOUSE\p"
	.string "May the Souls of POKéMON Rest\n"
	.string "Easy$"
