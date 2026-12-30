LavenderTown_SoulHouse_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTown_SoulHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavenderTown_SoulHouse_OnFrame
	.byte 0

LavenderTown_SoulHouse_OnTransition::
	setvar VAR_0x8004, E4_AGATHA
	special EliteFour_UpdateNpc
	call Marowak_EventScript_PrepareSoulHouse
	end

LavenderTown_SoulHouse_OnFrame:
	map_script_2 VAR_TEMP_7, MAROWAK_SCENE_GRAVE, Marowak_EventScript_AtTheGrave
	.2byte 0

LavenderTownSoulHouse_EventScript_MrFuji::
	lock
	faceplayer
	setspeaker SP_NAME_FUJI
	@ Before Agatha's: this is told once, hers can wait on the player for long.
	special Marowak_GetScriptStage
	goto_if_eq VAR_RESULT, MAROWAK_STAGE_FUJI, Marowak_EventScript_FujiStory
	e4questgoto E4_AGATHA, E4_STATE_STARTED, EliteFour_EventScript_FujiStory
	e4questgoto E4_AGATHA, E4_STATE_ASKED, EliteFour_EventScript_FujiWait
	e4questgoto E4_AGATHA, E4_STATE_ITEM, EliteFour_EventScript_FujiItem
	msgbox MrFuji_Text_Main, MSGBOX_DEFAULT
	release
	end
LavenderTownSoulHouse_EventScript_Lass::
	msgbox SoulHouse_Text_Lass, MSGBOX_NPC
	end
LavenderTownSoulHouse_EventScript_Teacher::
	msgbox SoulHouse_Text_Teacher, MSGBOX_NPC
	end
LavenderTownSoulHouse_EventScript_Granny::
	msgbox SoulHouse_Text_Granny, MSGBOX_NPC
	end

MrFuji_Text_Main:
	.string "Welcome.\p"
	.string "Hmm… You appear to be raising\n"
	.string "your POKéMON in a kind and\l"
	.string "loving manner.\p"
	.string "POKéMON lovers come here to pay\n"
	.string "their respects to departed\l"
	.string "POKéMON.\p"
	.string "Please offer condolences for the\n"
	.string "souls of the departed POKéMON.\p"
	.string "I'm sure that will make them\n"
	.string "happy.$"

SoulHouse_Text_Teacher:
	.string "There are other graves of POKéMON\n"
	.string "here, I think.\p"
	.string "There are many chambers that only\n"
	.string "MR.FUJI may enter.$"

SoulHouse_Text_Lass:
	.string "I came with my mom to visit\n"
	.string "POKéMON graves…$"

SoulHouse_Text_Granny:
	.string "The POKéMON that lived with me…\p"
	.string "I loved them like my\n"
	.string "grandchildren…$"
