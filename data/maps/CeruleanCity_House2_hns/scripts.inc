CeruleanCity_House2_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CatBurglars_EventScript_PrepareHouse
	.byte 0

CeruleanCity_House2_EventScript_Woman::
	lock
	faceplayer
	catburglars_witness BURGLARS_WITNESS_WOMAN, CatBurglars_Text_Woman
	msgbox CeruleanPolice_Text_PokefanF, MSGBOX_DEFAULT
	closemessage
	release
	end

CeruleanCity_House2_EventScript_Man::
	lock
	faceplayer
	goto CatBurglars_EventScript_Man

CeruleanCity_House2_EventScript_Diglett::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DIGLETT, CRY_MODE_NORMAL
	msgbox CeruleanPolice_Text_Diglett, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CeruleanPolice_Text_FishingGuru::
	.string "I heard that some shady character\n"
	.string "is skulking about.\p"
	.string "I won't stand for it if he turns out\n"
	.string "to be a thief.$"

CeruleanPolice_Text_PokefanF:
	.string "We were held up by robbers before.$"

CeruleanPolice_Text_Diglett:
	.string "DIGLETT: Dug dug.$"
