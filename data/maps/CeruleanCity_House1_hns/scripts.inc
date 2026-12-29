CeruleanCity_House1_hns_MapScripts::
	.byte 0

CeruleanCity_House1_EventScript_BadgeMan::
	lock
	faceplayer
	catburglars_witness BURGLARS_WITNESS_HIKER, CatBurglars_Text_Hiker
	msgbox CeruleanHouse1_Text_PokefanM, MSGBOX_DEFAULT
	closemessage
	release
	end

CeruleanHouse1_Text_PokefanM:
	.string "Are you collecting KANTO GYM\n"
	.string "BADGES?$"
