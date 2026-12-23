NewBarkTown_House1_hns_MapScripts::
	.byte 0

NewBarkTown_House1_EventScript_Mother::
	lock
	faceplayer
	msgbox NewBarkTown_House1_Text_Neighbor, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_House1_EventScript_Daughter::
	goto_if_set FLAG_IS_CHAMPION, NewBarkTown_House1_EventScript_Daughter_Champion
	lock
	faceplayer
	msgbox NewBarkTown_House1_Text_NeighborsDaughter, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_House1_Text_NeighborsDaughter:
	.string "PIKACHU is an evolved POKéMON.\p"
	.string "I was amazed by PROF.ELM's\n"
	.string "findings.\p"
	.string "He's so famous for his research\n"
	.string "on POKéMON evolution.\p"
	.string "…sigh…\p"
	.string "I wish I could be a researcher\n"
	.string "like him…$"


NewBarkTown_House1_Text_Neighbor:
	.string "My daughter is adamant about\n"
	.string "becoming PROF.ELM's assistant.\p"
	.string "She really loves POKéMON!\p"
	.string "But then, so do I!$"


NewBarkTown_House1_EventScript_Daughter_Champion::
	msgbox NewBarkTown_House1_Text_Daughter_Champion, MSGBOX_NPC
	end

NewBarkTown_House1_Text_Daughter_Champion:
	.string "PROF.ELM talks about you all day.\p"
	.string "The CHAMPION's first POKéMON came\n"
	.string "from his LAB!\p"
	.string "…sigh… Now I have to work even\n"
	.string "harder to become his assistant.$"
