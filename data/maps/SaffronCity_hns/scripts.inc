SaffronCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCity_EventScript_CityEnter
	.byte 0

SaffronCity_EventScript_CityEnter::
	setflag FLAG_VISITED_SAFFRON_CITY
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_8_HNS
	end

SaffronCity_Text_BaobaName:
	.string "BAOBA$"

SaffronCity_Text_Baoba:
	.string "WARDEN BAOBA: {PLAYER}!\p"
	.string "This is WARDEN BAOBA.\p"
	.string "I'm calling to tell you that the\n"
	.string "SAFARI ZONE has expanded again!\p"
	.string "Finally, my SAFARI ZONE has been\n"
	.string "fully realized!\p"
	.string "You remember where it is, right?\p"
	.string "Just west of CIANWOOD CITY!\n"
	.string "see you soon!$"

SaffronCity_EventScript_Lass1A::
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCity_EventScript_Lass1B
	msgbox SaffronCity_Text_Lass1, MSGBOX_NPC
	end

SaffronCity_EventScript_Lass1B::
	msgbox SaffronCity_Text_Lass1_ReturnedPart, MSGBOX_NPC
	end

SaffronCity_EventScript_Lass2::
	msgbox SaffronCity_Text_Lass2, MSGBOX_NPC
	end

SaffronCity_EventScript_PokefanM::
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCity_EventScript_PokefanM2
	msgbox SaffronCity_Text_PokefanM, MSGBOX_NPC
	end

SaffronCity_EventScript_PokefanM2::
	msgbox SaffronCity_Text_PokefanM_ReturnedPart, MSGBOX_NPC
	end

SaffronCity_EventScript_CooltrainerM::
	goto_if_set FLAG_IS_KANTO_CHAMPION, SaffronCity_EventScript_CooltrainerM_Champion
	msgbox SaffronCity_Text_CooltrainerM, MSGBOX_NPC
	end

SaffronCity_EventScript_CooltrainerF::
	msgbox SaffronCity_Text_CooltrainerF, MSGBOX_NPC
	end

SaffronCity_EventScript_Fisher::
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCity_EventScript_Fisher2
	msgbox SaffronCity_Text_Fisher, MSGBOX_NPC
	end

SaffronCity_EventScript_Fisher2::
	msgbox SaffronCity_Text_Fisher_ReturnedPart, MSGBOX_NPC
	end

SaffronCity_EventScript_Youngster1::
	msgbox SaffronCity_Text_Youngster1, MSGBOX_NPC
	end

SaffronCity_EventScript_Youngster2::
	msgbox SaffronCity_Text_Youngster2, MSGBOX_NPC
	end
SaffronCity_EventScript_CitySign::
	msgbox SaffronCity_Text_Sign, MSGBOX_SIGN
	end

SaffronCity_EventScript_GymSign::
	msgbox SaffronCity_Text_GymSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_DojoSign::
	msgbox SaffronCity_Text_FightingDojoSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_SilphCoSign::
	msgbox SaffronCity_Text_SilphCoSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_MrPsychicSign::
	msgbox SaffronCity_Text_MrPsychicHouseSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_MagnetTrainSign::
	msgbox SaffronCity_Text_MagnetTrainStationSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_Elli::
	msgbox SaffronCity_Text_Elli, MSGBOX_NPC
	end

SaffronCity_Text_Elli:
	.string "I love VULPIX! :D$"

SaffronCity_Text_Lass1:
	.string "A little girl who is an expert at\n"
	.string "mimicking people lives here.\p"
	.string "She even mimics the people she's\n"
	.string "conversing with. It's confusing.$"

SaffronCity_Text_Lass1_ReturnedPart:
	.string "The COPYCAT girl looked unhappy.\p"
	.string "She said she lost her favorite\n"
	.string "POKé DOLL--CLEFAIRY.$"

SaffronCity_Text_PokefanM:
	.string "You came out from JOHTO?\p"
	.string "You can zip back home if the\n"
	.string "MAGNET TRAIN's running.$"

SaffronCity_Text_PokefanM_ReturnedPart:
	.string "You came out from JOHTO?\p"
	.string "You can zip back home by hopping\n"
	.string "on the MAGNET TRAIN.$"

SaffronCity_Text_CooltrainerM:
	.string "I went to the GYM, raring for\n"
	.string "battles against trainers…\p"
	.string "It turns out, I stumbled into the\n"
	.string "unused GYM next door.\p"
	.string "Boy, I was pretty embarrassed.$"

SaffronCity_Text_CooltrainerF:
	.string "This is SILPH CO., famous for\n"
	.string "POKéMON merchandise.\p"
	.string "In the past, TEAM ROCKET wanted\n"
	.string "the company because of that.$"

SaffronCity_Text_Fisher:
	.string "Chew… Chew…\p"
	.string "I hear there's big trouble brewing\n"
	.string "at the POWER PLANT.\p"
	.string "Chew… Chew…$"

SaffronCity_Text_Fisher_ReturnedPart:
	.string "Chew… Chew…\p"
	.string "I hear there was big trouble at the\n"
	.string "POWER PLANT.\p"
	.string "Chew… Chew… Haaah, I'm full!$"

SaffronCity_Text_Youngster1:
	.string "Going into an alley for the first\n"
	.string "time makes me sorta anxious.$"

SaffronCity_Text_Youngster2:
	.string "There's a place called the CONTEST\n"
	.string "HALL in VIRIDIAN where trainers\l"
	.string "gather from all over the place.$"

SaffronCity_Text_Lass2:
	.string "Our city was featured on a radio\n"
	.string "program.\p"
	.string "It's nice to hear praise for your\n"
	.string "city, but it's a bit embarrassing\l"
	.string "too.$"

SaffronCity_Text_Sign:
	.string "SAFFRON CITY\p"
	.string "Shining, Golden Land of Commerce$"

SaffronCity_Text_GymSign:
	.string "SAFFRON CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: SABRINA\p"
	.string "The Master of Psychic POKéMON!$"

SaffronCity_Text_FightingDojoSign:
	.string "Everyone Welcome!\n"
	.string "FIGHTING DOJO$"

SaffronCity_Text_SilphCoSign:
	.string "SILPH CO.\n"
	.string "OFFICE BUILDING$"

SaffronCity_Text_MrPsychicHouseSign:
	.string "MR.PSYCHIC'S\n"
	.string "HOUSE$"

SaffronCity_Text_MagnetTrainStationSign:
	.string "SAFFRON CITY\n"
	.string "MAGNET TRAIN STATION$"

@ Side quest J, Hyper Training, then the IV/EV editor (docs/plans/side-quests.md,
@ docs/plans/ev-editor.md). Flags FLAG_SQ_HYPER_*; the state is read on every
@ talk, PLAYER IVs included (ev-editor D6). Texts: the user's (plan D1, 28/11);
@ the editor ones are the session's, in the same voice.
SaffronCity_EventScript_HyperTrainer::
	lock
	faceplayer
SaffronCity_EventScript_HyperRoute::
	special Hyper_GetScriptState
	switch VAR_RESULT
	case HYPER_STATE_NEW, SaffronCity_EventScript_HyperIntro
	case HYPER_STATE_ACTIVE, SaffronCity_EventScript_HyperReminder
	case HYPER_STATE_DONE, SaffronCity_EventScript_HyperDoneOffer
	case HYPER_STATE_PAY, SaffronCity_EventScript_HyperPayOffer
	case HYPER_STATE_EDITOR, SaffronCity_EventScript_HyperEditorFull
	case HYPER_STATE_EDITOR_EV, SaffronCity_EventScript_HyperEditorEv
	case HYPER_STATE_LATE, SaffronCity_EventScript_HyperEditorLate
	closemessage
	release
	end

@ Editor. Paid, free for good. The Hyper Training is gone for good too (D4).
SaffronCity_EventScript_HyperEditorFull::
	msgbox SaffronCity_Text_HyperEditorWho, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperEditorChoose

SaffronCity_EventScript_HyperEditorEv::
	special Hyper_CanEditAnything
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperEditorLocked
	msgbox SaffronCity_Text_HyperEditorWhoEv, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperEditorChoose

SaffronCity_EventScript_HyperEditorLate::
	special Hyper_AreEvsLocked
	goto_if_eq VAR_RESULT, TRUE, SaffronCity_EventScript_HyperEditorLateNoEvs
	msgbox SaffronCity_Text_HyperEditorWhoLate, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperEditorChoose

@ Late, PLAYER EVs = NO before Red: only a Lv. 100 can be edited (IVs).
SaffronCity_EventScript_HyperEditorLateNoEvs::
	msgbox SaffronCity_Text_HyperEditorWhoLateNoEvs, MSGBOX_DEFAULT
SaffronCity_EventScript_HyperEditorChoose::
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, SaffronCity_EventScript_HyperLeave
	special Hyper_TryUnlockIvs
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperEditorOpen
	msgbox SaffronCity_Text_HyperIvsUnlocked, MSGBOX_DEFAULT
SaffronCity_EventScript_HyperEditorOpen::
	special Hyper_PrepareEditor
	goto_if_eq VAR_RESULT, HYPER_EDITOR_EGG, SaffronCity_EventScript_HyperEditorEgg
	goto_if_eq VAR_RESULT, HYPER_EDITOR_LOCKED, SaffronCity_EventScript_HyperEditorLocked
	special OpenStatEditor
	waitstate
	msgbox SaffronCity_Text_HyperEditorBye, MSGBOX_DEFAULT
	closemessage
	release
	end

@ PLAYER EVs = NO before Red, with the IVs locked too: nothing to edit. In
@ the late branch that means a Pokémon below Lv. 100 was chosen.
SaffronCity_EventScript_HyperEditorLocked::
	special Hyper_GetScriptState
	goto_if_eq VAR_RESULT, HYPER_STATE_LATE, SaffronCity_EventScript_HyperNotLevel100
	msgbox SaffronCity_Text_HyperEditorLocked, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperEditorEgg::
	msgbox SaffronCity_Text_HyperEditorEgg, MSGBOX_DEFAULT
	closemessage
	release
	end

@ Not paid, PLAYER IVs active: the editor is offered at once, EVs only. The
@ first time it is also the intro of the quest.
SaffronCity_EventScript_HyperPayOffer::
	special Hyper_CanEditAnything
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperPayLocked
	goto_if_set FLAG_SQ_HYPER_ACCEPTED, SaffronCity_EventScript_HyperPayAsk
	msgbox SaffronCity_Text_HyperPayIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_EventScript_HyperDeclined
	special Hyper_Accept
	questadded QUEST_HYPER
	goto SaffronCity_EventScript_HyperTryPay

@ PLAYER IVs on and PLAYER EVs = NO before Red: the EV-only editor could do
@ nothing, so he does not sell it yet (and the quest is not added).
SaffronCity_EventScript_HyperPayLocked::
	msgbox SaffronCity_Text_HyperPayLocked, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperPayAsk::
	msgbox SaffronCity_Text_HyperPayAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_EventScript_HyperDeclined
	goto SaffronCity_EventScript_HyperTryPay

@ Cap given, not paid, PLAYER IVs normal: the Hyper Training as before, or the
@ editor for good. No is the old service.
SaffronCity_EventScript_HyperDoneOffer::
	msgbox SaffronCity_Text_HyperDoneOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_EventScript_HyperService

SaffronCity_EventScript_HyperTryPay::
	checkmoney HYPER_EDITOR_PRICE
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperNoMoney
	showmoneybox 0, 0
	removemoney HYPER_EDITOR_PRICE
	updatemoneybox
	playse SE_SHOP
	waitse
	special Hyper_MarkPaid
	hidemoneybox
	msgbox SaffronCity_Text_HyperPaid, MSGBOX_DEFAULT
	special Hyper_GetScriptState
	goto_if_eq VAR_RESULT, HYPER_STATE_EDITOR, SaffronCity_EventScript_HyperPaidCaps
	goto SaffronCity_EventScript_HyperRoute

@ Only said when the editor handles the IVs too (D9). Prices: the sale value
@ is half of the price (item.c GetItemSellPrice).
SaffronCity_EventScript_HyperPaidCaps::
	msgbox SaffronCity_Text_HyperCaps, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperRoute

SaffronCity_EventScript_HyperNoMoney::
	msgbox SaffronCity_Text_HyperNoMoney, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperIntro::
	msgbox SaffronCity_Text_HyperIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_EventScript_HyperDeclined
	special Hyper_Accept
	msgbox SaffronCity_Text_HyperAccepted, MSGBOX_DEFAULT
	questadded QUEST_HYPER
	closemessage
	release
	end

SaffronCity_EventScript_HyperDeclined::
	msgbox SaffronCity_Text_HyperDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperReminder::
	msgbox SaffronCity_Text_HyperReminder, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, SaffronCity_EventScript_HyperLeave
	special Hyper_IsLevel100Chosen
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperNotLevel100
	msgbox SaffronCity_Text_HyperPrize, MSGBOX_DEFAULT
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special Hyper_MarkDone
	closemessage
	release
	end

SaffronCity_EventScript_HyperNotLevel100::
	msgbox SaffronCity_Text_HyperNotLevel100, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperLeave::
	closemessage
	release
	end

@ The service (user, 28/11): the first time is free and trains every stat;
@ after that a BOTTLE CAP trains one stat and a GOLD BOTTLE CAP all of them.
@ He sells no caps. Lv. 100 only, and a cap is never taken for nothing.
SaffronCity_EventScript_HyperService::
	msgbox SaffronCity_Text_HyperWho, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, SaffronCity_EventScript_HyperLeave
	special Hyper_IsLevel100Chosen
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperNotLevel100
	special Hyper_CanTrainAny
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperAllMaxed
	goto_if_unset FLAG_SQ_HYPER_FREE_USED, SaffronCity_EventScript_HyperFree
	checkitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, TRUE, SaffronCity_EventScript_HyperWhichCap
	checkitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, TRUE, SaffronCity_EventScript_HyperWhichCap
	msgbox SaffronCity_Text_HyperNoCaps, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperLeave

SaffronCity_EventScript_HyperFree::
	msgbox SaffronCity_Text_HyperFree, MSGBOX_DEFAULT
	special Hyper_TrainAll
	setflag FLAG_SQ_HYPER_FREE_USED
	goto SaffronCity_EventScript_HyperDone

SaffronCity_EventScript_HyperWhichCap::
	msgbox SaffronCity_Text_HyperWhichCap, MSGBOX_DEFAULT
	multichoice 13, 0, MULTI_HYPER_CAPS_HNS, FALSE
	switch VAR_RESULT
	case 0, SaffronCity_EventScript_HyperSilverCap
	case 1, SaffronCity_EventScript_HyperGoldCap
	goto SaffronCity_EventScript_HyperLeave

SaffronCity_EventScript_HyperGoldCap::
	checkitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperNoSuchCap
	special Hyper_TrainAll
	removeitem ITEM_GOLD_BOTTLE_CAP
	goto SaffronCity_EventScript_HyperDone

SaffronCity_EventScript_HyperSilverCap::
	checkitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperNoSuchCap
	msgbox SaffronCity_Text_HyperWhichStat, MSGBOX_DEFAULT
	multichoice 20, 0, MULTI_STATS_HNS, FALSE
	@ The multichoice is in STAT_* order (HP, ATK, DEF, SPEED, SPATK, SPDEF).
	switch VAR_RESULT
	case 0, SaffronCity_EventScript_HyperStat0
	case 1, SaffronCity_EventScript_HyperStat1
	case 2, SaffronCity_EventScript_HyperStat2
	case 3, SaffronCity_EventScript_HyperStat3
	case 4, SaffronCity_EventScript_HyperStat4
	case 5, SaffronCity_EventScript_HyperStat5
	goto SaffronCity_EventScript_HyperLeave

	.macro HyperStatCase stat:req
	canhypertrain \stat, VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_EventScript_HyperStatMaxed
	hypertrain \stat, VAR_0x8004
	removeitem ITEM_BOTTLE_CAP
	goto SaffronCity_EventScript_HyperDone
	.endm

SaffronCity_EventScript_HyperStat0::
	HyperStatCase 0
SaffronCity_EventScript_HyperStat1::
	HyperStatCase 1
SaffronCity_EventScript_HyperStat2::
	HyperStatCase 2
SaffronCity_EventScript_HyperStat3::
	HyperStatCase 3
SaffronCity_EventScript_HyperStat4::
	HyperStatCase 4
SaffronCity_EventScript_HyperStat5::
	HyperStatCase 5

SaffronCity_EventScript_HyperNoSuchCap::
	msgbox SaffronCity_Text_HyperNoSuchCap, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperLeave

SaffronCity_EventScript_HyperAllMaxed::
	msgbox SaffronCity_Text_HyperAllMaxed, MSGBOX_DEFAULT
	goto SaffronCity_EventScript_HyperLeave

SaffronCity_EventScript_HyperStatMaxed::
	msgbox SaffronCity_Text_HyperStatMaxed, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_EventScript_HyperDone::
	msgbox SaffronCity_Text_HyperDone, MSGBOX_DEFAULT
	closemessage
	release
	end

SaffronCity_Text_HyperIntro:
	.string "Hu-ah! TRAINER!\n"
	.string "I can lend you my services for\l"
	.string "HYPER TRAINING! Hu-ah!\p"
	.string "In return I want to see a POKéMON\n"
	.string "at full strength! Hu-ah!\p"
	.string "At LV. 100! So?$"

SaffronCity_Text_HyperAccepted:
	.string "Hu-ah! I'll be waiting!$"

SaffronCity_Text_HyperDeclined:
	.string "Hu-ah! Come back when you're ready!$"

SaffronCity_Text_HyperPayIntro:
	.string "Hu-ah! TRAINER!\n"
	.string "I can reshape the EFFORT of your\l"
	.string "POKéMON, point by point! Hu-ah!\p"
	.string "Your IVs are already decided by\n"
	.string "your challenge, so EVs only.\p"
	.string "The price is 100,000, once, and\n"
	.string "then forever. So?$"

SaffronCity_Text_HyperPayAsk:
	.string "Hu-ah! The EV training!\n"
	.string "100,000, once, and then forever.\p"
	.string "Do you want it?$"

SaffronCity_Text_HyperDoneOffer:
	.string "Hu-ah! My HYPER TRAINING is yours\n"
	.string "as before, but I can do more!\p"
	.string "For 100,000, once, I edit the IVs\n"
	.string "and EVs of your POKéMON, forever!\p"
	.string "The HYPER TRAINING ends, though.\n"
	.string "Do you want the editor?$"

SaffronCity_Text_HyperNoMoney:
	.string "Hu-ah! You don't have 100,000!\n"
	.string "Come back when you do!$"

SaffronCity_Text_HyperPaid:
	.string "Hu-ah! A deal is a deal!\n"
	.string "My training is yours, forever!$"

SaffronCity_Text_HyperCaps:
	.string "Hu-ah! You don't need BOTTLE CAPs\n"
	.string "anymore! Sell them!\p"
	.string "10,000 each, 30,000 for the\n"
	.string "GOLD ones! Hu-ah!$"

SaffronCity_Text_HyperEditorWho:
	.string "Hu-ah! Here I am, TRAINER.\n"
	.string "Whose IVs and EVs do we edit?$"

SaffronCity_Text_HyperEditorWhoEv:
	.string "Hu-ah! Here I am, TRAINER.\n"
	.string "Whose EVs do we edit?\p"
	.string "The IVs are your challenge's!$"

SaffronCity_Text_HyperEditorWhoLate:
	.string "Hu-ah! Your IVs are no longer\n"
	.string "decided by the challenge!\p"
	.string "Show me a POKéMON at LV. 100 and I\n"
	.string "edit the IVs too! EVs, for any!$"

SaffronCity_Text_HyperIvsUnlocked:
	.string "Hu-ah! At full strength!\n"
	.string "The IVs are open to you, forever!\p"
	.string "You don't need BOTTLE CAPs\n"
	.string "anymore! Sell them!\p"
	.string "10,000 each, 30,000 for the\n"
	.string "GOLD ones! Hu-ah!$"

SaffronCity_Text_HyperEditorBye:
	.string "Hu-ah! Come back any time!$"

SaffronCity_Text_HyperEditorWhoLateNoEvs:
	.string "Hu-ah! Your IVs are no longer\n"
	.string "decided by the challenge!\p"
	.string "Show me a POKéMON at LV. 100 and I\n"
	.string "edit the IVs! EVs wait for RED!$"

SaffronCity_Text_HyperPayLocked:
	.string "Hu-ah! TRAINER! I could reshape the\n"
	.string "EFFORT of your POKéMON...\p"
	.string "But your challenge forbids it until\n"
	.string "you beat RED! Come back then!$"

SaffronCity_Text_HyperEditorLocked:
	.string "Hu-ah! Your challenge forbids\n"
	.string "EV training until you beat RED!\p"
	.string "And the IVs aren't mine to touch.\n"
	.string "Nothing to train for now!$"

SaffronCity_Text_HyperEditorEgg:
	.string "Hu-ah! That is an EGG!\n"
	.string "Nothing to train yet!$"

SaffronCity_Text_HyperReminder:
	.string "Hu-ah! Where is the POKéMON at\n"
	.string "full strength?\p"
	.string "If you want my HYPER TRAINING,\n"
	.string "I have to see it!$"

SaffronCity_Text_HyperNotLevel100:
	.string "Hu-ah! That one isn't at LV. 100!$"

SaffronCity_Text_HyperPrize:
	.string "Hu-ah! There it is!\n"
	.string "Here, a little prize!$"

SaffronCity_Text_HyperWho:
	.string "Hu-ah! Here I am, TRAINER.\n"
	.string "Who do you want to train?$"

SaffronCity_Text_HyperWhichStat:
	.string "Which stat?$"

SaffronCity_Text_HyperStatMaxed:
	.string "Hu-ah! That stat can't be pushed\n"
	.string "any further!$"

SaffronCity_Text_HyperDone:
	.string "Huuuuuu-ah! Done!$"

SaffronCity_Text_HyperFree:
	.string "Hu-ah! The first time is on me!\n"
	.string "All the stats at once!$"

SaffronCity_Text_HyperWhichCap:
	.string "Hu-ah! Which cap will you give me?\n"
	.string "SILVER for one stat, GOLD for all!$"

SaffronCity_Text_HyperNoCaps:
	.string "Hu-ah! Bring me a BOTTLE CAP for one\n"
	.string "stat, or a GOLD one for all of them!$"

SaffronCity_Text_HyperNoSuchCap:
	.string "Hu-ah! You don't have that one!$"

SaffronCity_Text_HyperAllMaxed:
	.string "Hu-ah! This one is already at its\n"
	.string "peak in every stat!$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
SaffronCity_EventScript_RocketInfiltrator8::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_8_HNS, LOCALID_SAFFRON_CITY_ROCKET_INFILTRATOR, LOCALID_SAFFRON_CITY_LOOKER, LOCALID_SAFFRON_CITY_ABRA, SaffronCity_Text_RocketInfiltrator8Claim, SaffronCity_Text_RocketInfiltrator8Unmask, SaffronCity_Text_RocketInfiltrator8Beaten

@ Rocket grunt 8: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
SaffronCity_Text_RocketInfiltrator8Claim:
	.string "I'm queueing for SILPH CO.\n"
	.string "Such a quiet place.\p"
	.string "Nothing has ever happened in\n"
	.string "there. Nothing at all.$"

SaffronCity_Text_RocketInfiltrator8Unmask:
	.string "...Stop looking at me like that!\n"
	.string "All right, you got me!$"

SaffronCity_Text_RocketInfiltrator8Beaten:
	.string "SILPH CO. again? Not like this...$"

SaffronCity_EventScript_CooltrainerM_Champion::
	msgbox SaffronCity_Text_CooltrainerM_Champion, MSGBOX_NPC
	end

SaffronCity_Text_CooltrainerM_Champion:
	.string "I walked into the wrong GYM\n"
	.string "again.\p"
	.string "The LEADERS who train there now\n"
	.string "all asked me if I had seen you!$"
