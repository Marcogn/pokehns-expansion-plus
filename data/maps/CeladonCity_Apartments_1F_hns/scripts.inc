CeladonCity_Apartments_1F_hns_MapScripts::
	.byte 0

@ Side quest C, Eevee in the Sun (docs/plans/side-quests.md). She is only the
@ manager until Red's Path is complete (Eevee_GetState). Texts: the user's
@ (plan D1, 28/11).
CeladonCity_Apartments_1F_EventScript_Manager::
	lock
	faceplayer
	special Eevee_GetScriptState
	switch VAR_RESULT
	case EEVEE_STATE_NEW, CeladonCity_Apartments_1F_EventScript_EeveeStory
	case EEVEE_STATE_ACTIVE, CeladonCity_Apartments_1F_EventScript_EeveeReminder
	case EEVEE_STATE_DONE, CeladonCity_Apartments_1F_EventScript_EeveeAfter
	msgbox CeladonMansion_Text_Manager, MSGBOX_DEFAULT
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeStory::
	msgbox CeladonMansion_Text_EeveeStory, MSGBOX_DEFAULT
	special Eevee_Accept
	closemessage
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeReminder::
	msgbox CeladonMansion_Text_EeveeReminder, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, CeladonCity_Apartments_1F_EventScript_EeveeLeave
	special Eevee_IsUmbreonChosen
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Apartments_1F_EventScript_EeveeNotUmbreon
	msgbox CeladonMansion_Text_EeveeThanks, MSGBOX_DEFAULT
	special Eevee_Give
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, CeladonCity_Apartments_1F_EventScript_EeveeNoRoom
	playfanfare MUS_OBTAIN_ITEM
	msgbox CeladonMansion_Text_EeveeReceived, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeNotUmbreon::
	msgbox CeladonMansion_Text_EeveeNotUmbreon, MSGBOX_DEFAULT
	closemessage
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeNoRoom::
	msgbox CeladonMansion_Text_EeveeNoRoom, MSGBOX_DEFAULT
	closemessage
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeLeave::
	closemessage
	release
	end

CeladonCity_Apartments_1F_EventScript_EeveeAfter::
	msgbox CeladonMansion_Text_EeveeAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CeladonMansion_Text_EeveeStory:
	.string "Some time ago I gave a promising\n"
	.string "TRAINER an EEVEE, hoping it would\l"
	.string "see the world.\p"
	.string "I was already old then, but I\n"
	.string "wanted my little EEVEE to see\l"
	.string "the world.\p"
	.string "Not long after, I received a photo\n"
	.string "of an ESPEON! The TRAINER cared for\l"
	.string "it so much that it evolved!\p"
	.string "I'm so happy for them, but I miss\n"
	.string "them.\p"
	.string "Could you show me an UMBREON?\n"
	.string "I'd like to see one before I\l"
	.string "go…$"

CeladonMansion_Text_EeveeReminder:
	.string "Did you bring it?\n"
	.string "I'm not sure how much time\l"
	.string "I have left…$"

CeladonMansion_Text_EeveeNotUmbreon:
	.string "Oh, that isn't an UMBREON,\n"
	.string "dear.$"

CeladonMansion_Text_EeveeThanks:
	.string "Oh, how lovely!! Thank you, thank\n"
	.string "you, thank you!\p"
	.string "As a reward, I want to give you my\n"
	.string "very last EEVEE.\p"
	.string "I want it to live and see the\n"
	.string "world with you, too.\p"
	.string "Thank you again!$"

CeladonMansion_Text_EeveeReceived:
	.string "{PLAYER} received an EEVEE!$"

CeladonMansion_Text_EeveeNoRoom:
	.string "Oh dear, you have no room for it.\p"
	.string "Make some room and come back, dear.$"

CeladonMansion_Text_EeveeAfter:
	.string "How is my EEVEE? As for me,\n"
	.string "I feel much better, thank you!$"

CeladonCity_Apartments_1F_EventScript_Sign::
	msgbox CeladonMansion_Text_ManagersSuiteSign, MSGBOX_SIGN
	end

CeladonMansion_Text_Manager:
	.string "My dear POKéMON keep me company,\n"
	.string "so I don't ever feel lonely.\p"
	.string "MEOWTH even brings money home.$"

CeladonMansion_Text_ManagersSuiteSign:
	.string "CELADON MANSION MANAGER'S SUITE$"
