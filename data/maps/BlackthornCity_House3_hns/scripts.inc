BlackthornCity_House3_hns_MapScripts::
	.byte 0

BlackthornCity_MoveDeletersHouse_EventScript_MoveDeleter::
	lockall
	applymovement LOCALID_MOVE_DELETER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox BlackthornCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, BlackthornCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget
	case NO, BlackthornCity_MoveDeletersHouse_EventScript_ComeAgain
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget::
	msgbox BlackthornCity_MoveDeletersHouse_Text_WhichMonShouldForget, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, BlackthornCity_MoveDeletersHouse_EventScript_ComeAgain
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, BlackthornCity_MoveDeletersHouse_EventScript_EggCantForgetMoves
	special GetNumMovesSelectedMonHas
	goto_if_eq VAR_RESULT, 1, BlackthornCity_MoveDeletersHouse_EventScript_MonOnlyKnowsOneMove
	msgbox BlackthornCity_MoveDeletersHouse_Text_WhichMoveShouldBeForgotten, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, BlackthornCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget
	special BufferMoveDeleterNicknameAndMove
	msgbox BlackthornCity_MoveDeletersHouse_Text_MonsMoveShouldBeForgotten, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, BlackthornCity_MoveDeletersHouse_EventScript_TryForgetMove
	case NO, BlackthornCity_MoveDeletersHouse_EventScript_ComeAgain
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_TryForgetMove::
	special IsLastMonThatKnowsSurf
	goto_if_eq VAR_RESULT, TRUE, BlackthornCity_MoveDeletersHouse_EventScript_LastMonWithSurf
	special MoveDeleterForgetMove
	playfanfare MUS_MOVE_DELETED
	waitfanfare
	msgbox BlackthornCity_MoveDeletersHouse_Text_MonHasForgottenMove, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_MonOnlyKnowsOneMove::
	special BufferMoveDeleterNicknameAndMove
	msgbox BlackthornCity_MoveDeletersHouse_Text_MonOnlyKnowsOneMove, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_EggCantForgetMoves::
	msgbox BlackthornCity_MoveDeletersHouse_Text_EggCantForgetMoves, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_ComeAgain::
	msgbox BlackthornCity_MoveDeletersHouse_Text_ComeAgain, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveDeletersHouse_EventScript_LastMonWithSurf::
	special BufferMoveDeleterNicknameAndMove
	msgbox BlackthornCity_MoveDeletersHouse_Text_CantForgetSurf, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove:
	.string "Uh…\n"
	.string "Oh, yes, I'm the MOVE DELETER.\p"
	.string "I can make POKéMON forget their moves.\p"
	.string "Would you like me to do that?$"

BlackthornCity_MoveDeletersHouse_Text_WhichMonShouldForget:
	.string "Which POKéMON should forget a move?$"

BlackthornCity_MoveDeletersHouse_Text_WhichMoveShouldBeForgotten:
	.string "Which move should be forgotten?$"

BlackthornCity_MoveDeletersHouse_Text_MonOnlyKnowsOneMove:
	.string "{STR_VAR_1} knows only one move\n"
	.string "so it can't be forgotten…$"

BlackthornCity_MoveDeletersHouse_Text_MonsMoveShouldBeForgotten:
	.string "Hm! {STR_VAR_1}'s {STR_VAR_2}?\n"
	.string "That move should be forgotten?$"

BlackthornCity_MoveDeletersHouse_Text_MonHasForgottenMove:
	.string "It worked to perfection!\p"
	.string "{STR_VAR_1} has forgotten\n"
	.string "{STR_VAR_2} completely.$"

BlackthornCity_MoveDeletersHouse_Text_ComeAgain:
	.string "Come again if there are moves that\n"
	.string "need to be forgotten.$"

BlackthornCity_MoveDeletersHouse_Text_EggCantForgetMoves:
	.string "What?\n"
	.string "No EGG should know any moves.$"

BlackthornCity_MoveDeletersHouse_Text_CantForgetSurf:
	.string "Hm!\p"
	.string "Your {STR_VAR_1} doesn't seem willing\n"
	.string "to forget SURF.$"

@ Hasep: the old Heart Scale move tutor. Level-up moves are relearned for free from the
@ summary (START on the moves page), so selling them for a Heart Scale made no sense;
@ he now only explains where the moves are (user's decision, 04/12).
BlackthornCity_MoveRelearnersHouse_EventScript_MoveRelearner::
	lockall
	faceplayer
	msgbox BlackthornCity_MoveRelearnersHouse_Text_RelearnFromSummary, MSGBOX_DEFAULT
	releaseall
	end

BlackthornCity_MoveRelearnersHouse_Text_RelearnFromSummary:
	.string "I used to tutor POKéMON moves for\n"
	.string "a HEART SCALE. Not anymore!\p"
	.string "Your POKéMON can remember them\n"
	.string "on their own, free of charge.\p"
	.string "Open a POKéMON's SUMMARY, go to\n"
	.string "its moves and press START.\p"
	.string "Moves it learned by leveling up\n"
	.string "and the TMs in your BAG are there.\p"
	.string "EGG moves are another story: ask\n"
	.string "the EGG MOVE MASTER over there.$"




@ Egg Move Master, ported from Soulgold (same flow and texts). The fee is
@ half of Soulgold's (44,444 instead of 88,888), halved again once the player is Johto
@ Champion (FLAG_IS_CHAMPION). FLAG_EGG_MOVES_UNLOCKED is 0 in old saves, so the
@ moves start closed (overworld-catch plan, D10).
BlackthornCity_EggMoveMaster_EventScript_Master::
	lock
	faceplayer
	goto_if_set FLAG_EGG_MOVES_UNLOCKED, BlackthornCity_EggMoveMaster_EventScript_Master_Known
	call BlackthornCity_EggMoveMaster_EventScript_Master_BufferFee
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_Intro
	showmoneybox 0, 0
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BlackthornCity_EggMoveMaster_EventScript_Master_TryPay
	hidemoneybox
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_Declined
	release
	end

BlackthornCity_EggMoveMaster_EventScript_Master_Known:
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_HowTo
	release
	end

BlackthornCity_EggMoveMaster_EventScript_Master_BufferFee:
	bufferstring STR_VAR_1, BlackthornCity_EggMoveMaster_EventScript_Master_Text_Fee
	goto_if_unset FLAG_IS_CHAMPION, BlackthornCity_EggMoveMaster_EventScript_Master_BufferFeeEnd
	bufferstring STR_VAR_1, BlackthornCity_EggMoveMaster_EventScript_Master_Text_FeeChampion
BlackthornCity_EggMoveMaster_EventScript_Master_BufferFeeEnd:
	return

BlackthornCity_EggMoveMaster_EventScript_Master_TryPay:
	goto_if_set FLAG_IS_CHAMPION, BlackthornCity_EggMoveMaster_EventScript_Master_TryPayChampion
	checkmoney 44444
	goto_if_eq VAR_RESULT, FALSE, BlackthornCity_EggMoveMaster_EventScript_Master_NoMoney
	removemoney 44444
	goto BlackthornCity_EggMoveMaster_EventScript_Master_Paid

BlackthornCity_EggMoveMaster_EventScript_Master_TryPayChampion:
	checkmoney 22222
	goto_if_eq VAR_RESULT, FALSE, BlackthornCity_EggMoveMaster_EventScript_Master_NoMoney
	removemoney 22222
BlackthornCity_EggMoveMaster_EventScript_Master_Paid:
	updatemoneybox
	playse SE_SHOP
	waitse
	setflag FLAG_EGG_MOVES_UNLOCKED
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_Thanks
	hidemoneybox
	closemessage
	fadescreen FADE_TO_BLACK
	delay 60
	fadescreen FADE_FROM_BLACK
	delay 20
	playfanfare MUS_OBTAIN_ITEM
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_Learned
	waitfanfare
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_HowTo
	release
	end

BlackthornCity_EggMoveMaster_EventScript_Master_NoMoney:
	msgbox BlackthornCity_EggMoveMaster_EventScript_Master_Text_NoMoney
	hidemoneybox
	release
	end

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Fee:
	.string "44,444$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_FeeChampion:
	.string "22,222$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_HowTo:
	.string "You can teach Egg Moves by\n"
	.string "pressing Start on the Battle Moves\l"
	.string "page of the Summary Screen and\l"
	.string "switching to the Egg Moves page.$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Intro:
	.string "I'm the Egg Move Master.\p"
	.string "I know all there is to know about Egg\n"
	.string "Moves.\p"
	.string "If you wish, I can teach you all that I \n"
	.string "know for a one-time fee of ¥{STR_VAR_1}.$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Ask:
	.string "What do you say? Do you wish to learn\n"
	.string "everything about Egg Moves?$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_NoMoney:
	.string "It seems you do not have the money\n"
	.string "to learn. A pity.$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Thanks:
	.string "Thank you for the business!\p"
	.string "Now let me teach you the grand\n"
	.string "secrets of the Egg Moves.$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Learned:
	.string "You can now teach Egg Moves to\n"
	.string "your Pokémon!$"

BlackthornCity_EggMoveMaster_EventScript_Master_Text_Declined:
	.string "I see.$"
