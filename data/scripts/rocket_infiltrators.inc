@ Looker's mission in Kanto (docs/plans/rocket-infiltrators.md, .claude/rules/rocket_infiltrators.md).
@
@ The scene works on VAR_TEMP_1..6 because the specials it calls clobber VAR_0x8004-7:
@   VAR_TEMP_1  local id of the grunt (0 = none)
@   VAR_TEMP_2  local id of Looker      VAR_TEMP_3  local id of his Abra
@   VAR_TEMP_4  how many of them found room next to the player (0, 1 or 2)
@   VAR_TEMP_5  grunts beaten (PayPrizes)   VAR_TEMP_6  TRUE if a prize did not fit in the bag

@ Looker (and the Abra, if there is room) appear next to the player.
RocketInfiltrator_EventScript_LookerArrives::
	special RocketInfiltrator_FindFreeTiles
	copyvar VAR_TEMP_4, VAR_RESULT
	goto_if_eq VAR_TEMP_4, 0, RocketInfiltrator_EventScript_ArriveEnd
	clearflag FLAG_TEMP_ROCKET_HELPERS
	setobjectxyperm VAR_TEMP_2, VAR_0x8004, VAR_0x8005
	playse SE_WARP_IN
	addobject VAR_TEMP_2
	goto_if_eq VAR_TEMP_4, 2, RocketInfiltrator_EventScript_ArriveAbra
	goto RocketInfiltrator_EventScript_ArriveFace

@ Only with a second tile: with one, VAR_0x8006/7 hold no position.
RocketInfiltrator_EventScript_ArriveAbra::
	setobjectxyperm VAR_TEMP_3, VAR_0x8006, VAR_0x8007
	addobject VAR_TEMP_3
RocketInfiltrator_EventScript_ArriveFace::
	copyvar VAR_0x8004, VAR_TEMP_2
	special RocketInfiltrator_TurnToward
	goto_if_ne VAR_TEMP_4, 2, RocketInfiltrator_EventScript_ArriveWait
	copyvar VAR_0x8004, VAR_TEMP_3
	special RocketInfiltrator_TurnToward
RocketInfiltrator_EventScript_ArriveWait::
	delay 30
RocketInfiltrator_EventScript_ArriveEnd::
	return

@ Looker, the Abra and the grunt (if any) spin and vanish: the Abra's Teleport.
RocketInfiltrator_EventScript_LookerLeaves::
	closemessage
	goto_if_eq VAR_TEMP_4, 0, RocketInfiltrator_EventScript_LeaveEnd
	playse SE_WARP_OUT
	applymovement VAR_TEMP_2, RocketInfiltrator_Movement_Spin
	goto_if_ne VAR_TEMP_4, 2, RocketInfiltrator_EventScript_LeaveGrunt
	applymovement VAR_TEMP_3, RocketInfiltrator_Movement_Spin
RocketInfiltrator_EventScript_LeaveGrunt::
	goto_if_eq VAR_TEMP_1, 0, RocketInfiltrator_EventScript_LeaveWait
	applymovement VAR_TEMP_1, RocketInfiltrator_Movement_Spin
RocketInfiltrator_EventScript_LeaveWait::
	waitmovementall
	removeobject VAR_TEMP_2
	goto_if_ne VAR_TEMP_4, 2, RocketInfiltrator_EventScript_LeaveRemoveGrunt
	removeobject VAR_TEMP_3
RocketInfiltrator_EventScript_LeaveRemoveGrunt::
	goto_if_eq VAR_TEMP_1, 0, RocketInfiltrator_EventScript_LeaveEnd
	removeobject VAR_TEMP_1
RocketInfiltrator_EventScript_LeaveEnd::
	return

RocketInfiltrator_Movement_Spin:
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	step_end

@ After the battle: Looker steps in, hands out the prizes of 5/10/15 and takes the grunt away.
@ Without room for him the grunt just vanishes: the prizes wait for the next grunt, or for
@ Looker in Lavender Town (LavenderTown_EventScript_LookerOwesPrize), the only place left
@ to pay them once the fifteenth is beaten.
RocketInfiltrator_EventScript_Beaten::
	call RocketInfiltrator_EventScript_LookerArrives
	goto_if_eq VAR_TEMP_4, 0, RocketInfiltrator_EventScript_BeatenNoLooker
	msgbox RocketInfiltrator_Text_LookerTakesGrunt, MSGBOX_DEFAULT
	call RocketInfiltrator_EventScript_TellCount
	call RocketInfiltrator_EventScript_PayPrizes
	call_if_eq VAR_TEMP_6, TRUE, RocketInfiltrator_EventScript_BagFullAfterGrunt
	msgbox RocketInfiltrator_Text_LookerTeleports, MSGBOX_DEFAULT
	call RocketInfiltrator_EventScript_LookerLeaves
	release
	end

@ Looker's running count of the fifty agents (RocketInfiltrator_BufferCounts).
RocketInfiltrator_EventScript_TellCount::
	special RocketInfiltrator_BufferCounts
	goto_if_eq VAR_RESULT, 0, RocketInfiltrator_EventScript_TellLast
	goto_if_eq VAR_RESULT, 1, RocketInfiltrator_EventScript_TellOneLeft
	msgbox RocketInfiltrator_Text_Count, MSGBOX_DEFAULT
	return
RocketInfiltrator_EventScript_TellOneLeft::
	msgbox RocketInfiltrator_Text_CountOneLeft, MSGBOX_DEFAULT
	return
RocketInfiltrator_EventScript_TellLast::
	msgbox RocketInfiltrator_Text_CountLast, MSGBOX_DEFAULT
	return

RocketInfiltrator_EventScript_BeatenNoLooker::
	setvar VAR_TEMP_4, 0
	playse SE_WARP_OUT
	removeobject VAR_TEMP_1
	release
	end

@ Pays every tier reached and not paid yet. A tier is paid only if the bag has room: if it
@ is full the flag stays clear, the other tiers are still tried, and VAR_TEMP_6 = TRUE tells
@ the caller to say so (each caller has its own text). The next grunt, or the next visit to
@ Lavender Town, tries again. Uses VAR_TEMP_5 for the count.
RocketInfiltrator_EventScript_PayPrizes::
	setvar VAR_TEMP_6, FALSE
	special RocketInfiltrator_CountBeaten
	copyvar VAR_TEMP_5, VAR_RESULT
	goto_if_unset FLAG_ROCKET_INFILTRATORS_PRIZE_5, RocketInfiltrator_EventScript_TryPrize5
RocketInfiltrator_EventScript_AfterPrize5::
	goto_if_unset FLAG_ROCKET_INFILTRATORS_PRIZE_10, RocketInfiltrator_EventScript_TryPrize10
RocketInfiltrator_EventScript_AfterPrize10::
	goto_if_unset FLAG_ROCKET_INFILTRATORS_PRIZE_15, RocketInfiltrator_EventScript_TryPrize15
RocketInfiltrator_EventScript_AfterPrize15::
	return

RocketInfiltrator_EventScript_TryPrize5::
	goto_if_lt VAR_TEMP_5, 5, RocketInfiltrator_EventScript_AfterPrize5
	setvar VAR_0x8000, ITEM_NUGGET
	setvar VAR_0x8001, 2
	special RocketInfiltrator_CheckPrizeSpace
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	goto_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_AfterPrize5
	msgbox RocketInfiltrator_Text_LookerPrize, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 2
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	call_if_eq VAR_RESULT, TRUE, RocketInfiltrator_EventScript_SetPrize5
	goto RocketInfiltrator_EventScript_AfterPrize5

RocketInfiltrator_EventScript_TryPrize10::
	goto_if_lt VAR_TEMP_5, 10, RocketInfiltrator_EventScript_AfterPrize10
	setvar VAR_0x8000, ITEM_NUGGET
	setvar VAR_0x8001, 3
	special RocketInfiltrator_CheckPrizeSpace
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	goto_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_AfterPrize10
	msgbox RocketInfiltrator_Text_LookerPrize, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET, 3
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	call_if_eq VAR_RESULT, TRUE, RocketInfiltrator_EventScript_SetPrize10
	goto RocketInfiltrator_EventScript_AfterPrize10

RocketInfiltrator_EventScript_TryPrize15::
	goto_if_lt VAR_TEMP_5, 15, RocketInfiltrator_EventScript_AfterPrize15
	setvar VAR_0x8000, ITEM_BIG_NUGGET
	setvar VAR_0x8001, 2
	special RocketInfiltrator_CheckPrizeSpace
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	goto_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_AfterPrize15
	msgbox RocketInfiltrator_Text_LookerPrize, MSGBOX_DEFAULT
	giveitem ITEM_BIG_NUGGET, 2
	call_if_eq VAR_RESULT, FALSE, RocketInfiltrator_EventScript_PrizeBagFull
	call_if_eq VAR_RESULT, TRUE, RocketInfiltrator_EventScript_SetPrize15
	goto RocketInfiltrator_EventScript_AfterPrize15

@ Set only once giveitem said the item is in the bag (a safety net: the room was
@ checked for the item giveitem really gives, randomizer included).
RocketInfiltrator_EventScript_SetPrize5::
	setflag FLAG_ROCKET_INFILTRATORS_PRIZE_5
	return

RocketInfiltrator_EventScript_SetPrize10::
	setflag FLAG_ROCKET_INFILTRATORS_PRIZE_10
	return

RocketInfiltrator_EventScript_SetPrize15::
	setflag FLAG_ROCKET_INFILTRATORS_PRIZE_15
	return

RocketInfiltrator_EventScript_PrizeBagFull::
	setvar VAR_TEMP_6, TRUE
	return

RocketInfiltrator_EventScript_BagFullAfterGrunt::
	msgbox RocketInfiltrator_Text_BagFull, MSGBOX_DEFAULT
	return

@ Looker's texts: written by the user (10/12), translated by the session.
RocketInfiltrator_Text_LookerTakesGrunt:
	.string "LOOKER: Excellent work.\n"
	.string "We'll take it from here. Thanks.$"

RocketInfiltrator_Text_Count:
	.string "You've caught {STR_VAR_1}, I've caught {STR_VAR_2}.\n"
	.string "{STR_VAR_3} agents are still at large.$"

RocketInfiltrator_Text_CountOneLeft:
	.string "You've caught {STR_VAR_1}, I've caught {STR_VAR_2}.\n"
	.string "Just one agent left!$"

RocketInfiltrator_Text_CountLast:
	.string "That was the fiftieth! The last\n"
	.string "agent of the report!\p"
	.string "TEAM ROCKET's plan is over.\n"
	.string "KANTO owes you, {PLAYER}.$"

RocketInfiltrator_Text_LookerPrize:
	.string "LOOKER: Take this as thanks.$"

RocketInfiltrator_Text_BagFull:
	.string "LOOKER: Your BAG is full. I'll give\n"
	.string "it to you next time.\p"
	.string "You can also find me in\n"
	.string "LAVENDER TOWN.$"

RocketInfiltrator_Text_LookerTeleports:
	.string "LOOKER: ABRA, TELEPORT!$"
