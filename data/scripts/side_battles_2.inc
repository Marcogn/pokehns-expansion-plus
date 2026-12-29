@ Side quests 2 (docs/plans/side-quests-2.md): Living Fossils, The Raging Bull,
@ The Deadly Buzz, From Zero to 68. State and specials: src/side_deliveries.c;
@ the ones who run round a map: src/run_loop.c. Dialogues: written by the owner
@ of the project, in Italian; those he left out are marked "added".

@ ---- Living Fossils: Pewter City Museum ----
@ Every dialogue added, from his notes.

LivingFossils_EventScript_Scientist::
	lock
	faceplayer
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_ACTIVE, LivingFossils_EventScript_Wait
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_READY, LivingFossils_EventScript_ShowAll
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_REWARD, LivingFossils_EventScript_Prize
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_DONE, LivingFossils_EventScript_Done
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_LOCKED, LivingFossils_EventScript_Locked
	msgbox LivingFossils_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LivingFossils_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_LIVING_FOSSILS, QUEST_STATE_ACTIVE
	questadded QUEST_LIVING_FOSSILS
	@ Whoever already has some shows them at once.
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_READY, LivingFossils_EventScript_ShowAll
LivingFossils_EventScript_Wait::
	special Fossils_BufferMissing
	goto_if_eq VAR_RESULT, TRUE, LivingFossils_EventScript_WaitRandom
	msgbox LivingFossils_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

LivingFossils_EventScript_WaitRandom::
	msgbox LivingFossils_Text_Wait, MSGBOX_DEFAULT
	speakeroff
	msgbox LivingFossils_Text_RandomizerHint, MSGBOX_DEFAULT
	speakeron
	goto SideDelivery_EventScript_End

LivingFossils_EventScript_Locked::
	msgbox LivingFossils_Text_Locked, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

LivingFossils_EventScript_Refused::
	msgbox LivingFossils_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ One after the other, all those in the party he has not seen.
LivingFossils_EventScript_ShowAll::
	special Fossils_ShowNext
	goto_if_eq VAR_RESULT, FOSSIL_NONE, LivingFossils_EventScript_NoMore
	copyvar VAR_0x8007, VAR_RESULT
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	waitmoncry
	special Fossils_BufferMissing
	goto_if_eq VAR_RESULT, TRUE, LivingFossils_EventScript_ShowRandom
	call_if_eq VAR_0x8007, FOSSIL_OMANYTE, LivingFossils_EventScript_Omanyte
	call_if_eq VAR_0x8007, FOSSIL_KABUTO, LivingFossils_EventScript_Kabuto
	call_if_eq VAR_0x8007, FOSSIL_AERODACTYL, LivingFossils_EventScript_Aerodactyl
	call_if_eq VAR_0x8007, FOSSIL_LILEEP, LivingFossils_EventScript_Lileep
	call_if_eq VAR_0x8007, FOSSIL_ANORITH, LivingFossils_EventScript_Anorith
	goto LivingFossils_EventScript_ShowAll

@ With the randomizer it need not look like the fossil at all.
LivingFossils_EventScript_ShowRandom::
	msgbox LivingFossils_Text_Random, MSGBOX_DEFAULT
	goto LivingFossils_EventScript_ShowAll

LivingFossils_EventScript_NoMore::
	deliverygoto QUEST_LIVING_FOSSILS, DELIVERY_STATE_REWARD, LivingFossils_EventScript_Prize
	goto LivingFossils_EventScript_Wait

LivingFossils_EventScript_Omanyte::
	msgbox LivingFossils_Text_Omanyte, MSGBOX_DEFAULT
	return
LivingFossils_EventScript_Kabuto::
	msgbox LivingFossils_Text_Kabuto, MSGBOX_DEFAULT
	return
LivingFossils_EventScript_Aerodactyl::
	msgbox LivingFossils_Text_Aerodactyl, MSGBOX_DEFAULT
	return
LivingFossils_EventScript_Lileep::
	msgbox LivingFossils_Text_Lileep, MSGBOX_DEFAULT
	return
LivingFossils_EventScript_Anorith::
	msgbox LivingFossils_Text_Anorith, MSGBOX_DEFAULT
	return

LivingFossils_EventScript_Prize::
	msgbox LivingFossils_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_LIVING_FOSSILS, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

LivingFossils_EventScript_Done::
	msgbox LivingFossils_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

LivingFossils_Text_Locked:
	.string "To understand fossils, you have to\n"
	.string "understand rocks first.\p"
	.string "Nobody here knows them better than\n"
	.string "BROCK. Take on his GYM, then come\l"
	.string "and talk to me!$"

LivingFossils_Text_Ask:
	.string "Forty years I've spent with these\n"
	.string "bones. I know every one by heart.\p"
	.string "But bones don't breathe. They\n"
	.string "don't look back at you.\p"
	.string "My colleague at the machine over\n"
	.string "there can bring fossils back to\l"
	.string "life, and I've never seen one!\p"
	.string "Would you revive them, and show\n"
	.string "them to me? All five?$"

LivingFossils_Text_Refused:
	.string "I see… Well, I've waited for\n"
	.string "forty years. I'm good at it.$"

LivingFossils_Text_Wait:
	.string "I still have {STR_VAR_1} to see!\p"
	.string "Three of the fossils sleep under\n"
	.string "the puzzles of the RUINS OF ALPH.\p"
	.string "The other two lie on the counter\n"
	.string "in the next room. My colleague\l"
	.string "will do the rest.$"

LivingFossils_Text_RandomizerHint:
	.string "Fossils revive as random POKéMON:\n"
	.string "WATER, FLYING, GRASS and BUG types\l"
	.string "will do for the missing ones.$"

LivingFossils_Text_Random:
	.string "THAT was inside the rock?!\p"
	.string "It's nothing like my drawings!\n"
	.string "Forty years, and I had it wrong!\l"
	.string "Marvelous!$"

LivingFossils_Text_Omanyte:
	.string "An OMANYTE! Look at that shell!\p"
	.string "I've drawn that spiral a thousand\n"
	.string "times. I always got it wrong.$"

LivingFossils_Text_Kabuto:
	.string "KABUTO! Those little eyes…\p"
	.string "They glow! No fossil in the world\n"
	.string "could have told us that!$"

LivingFossils_Text_Aerodactyl:
	.string "AERODACTYL! The real thing!\p"
	.string "Magnificent! And… could you hold\n"
	.string "it a little further away?\l"
	.string "I know those teeth very well.$"

LivingFossils_Text_Lileep:
	.string "Everyone took LILEEP for a plant.\p"
	.string "“It's an animal,” I kept saying.\n"
	.string "And there it is, looking at me!$"

LivingFossils_Text_Anorith:
	.string "ANORITH! See how it moves those\n"
	.string "claws! So that's how they bend!\p"
	.string "I have three chapters to rewrite.\n"
	.string "What joy!$"

LivingFossils_Text_Prize:
	.string "All five of them. Alive.\p"
	.string "I've dreamed of this for my whole\n"
	.string "life, and you made it come true.\p"
	.string "Please, take this. My way of\n"
	.string "saying thank you.$"

LivingFossils_Text_Done:
	.string "Five POKéMON came back to us from\n"
	.string "the rock.\p"
	.string "Who knows what else is still down\n"
	.string "there, waiting…$"

@ ---- The Raging Bull: Route 39 ----
@ The farmhand stands in the barn, with the Miltank of the pasture around him
@ until the Tauros is gone. FLAG_TEMP_*: the maps' OnTransition.

RagingBull_EventScript_Farmhand::
	lock
	faceplayer
	setspeaker RagingBull_Text_FarmhandName
	deliverygoto QUEST_RAGING_BULL, DELIVERY_STATE_ACTIVE, RagingBull_EventScript_Wait
	deliverygoto QUEST_RAGING_BULL, DELIVERY_STATE_REWARD, RagingBull_EventScript_Prize
	deliverygoto QUEST_RAGING_BULL, DELIVERY_STATE_DONE, RagingBull_EventScript_Done
	msgbox RagingBull_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RagingBull_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_RAGING_BULL, QUEST_STATE_ACTIVE
	questadded QUEST_RAGING_BULL
	goto SideDelivery_EventScript_End

@ To the Miltank, not to the player.
RagingBull_EventScript_Refused::
	turnobject LOCALID_R39_BARN_FARMHAND, DIR_WEST
	msgbox RagingBull_Text_Refused, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MILTANK, CRY_MODE_WEAK
	waitmoncry
	goto SideDelivery_EventScript_End

RagingBull_EventScript_Wait::
	goto_if_set FLAG_SQ_TAUROS_FOUGHT, RagingBull_EventScript_Fled
	msgbox RagingBull_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RagingBull_EventScript_Fled::
	msgbox RagingBull_Text_Fled, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RagingBull_EventScript_Prize::
	call_if_set FLAG_SQ_TAUROS_CAUGHT, RagingBull_EventScript_Caught
	call_if_unset FLAG_SQ_TAUROS_CAUGHT, RagingBull_EventScript_Beaten
	giveitem ITEM_MOOMOO_MILK, 3
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_RAGING_BULL, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

RagingBull_EventScript_Caught::
	msgbox RagingBull_Text_Caught, MSGBOX_DEFAULT
	return

RagingBull_EventScript_Beaten::
	msgbox RagingBull_Text_Beaten, MSGBOX_DEFAULT
	return

RagingBull_EventScript_Done::
	msgbox RagingBull_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ The farmer in the house, who sells the milk.
RagingBull_EventScript_SeeTheBarn::
	msgbox RagingBull_Text_SeeTheBarn, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RagingBull_EventScript_NoMilk::
	msgbox RagingBull_Text_NoMilk, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RagingBull_EventScript_Miltank::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MILTANK, CRY_MODE_WEAK
	msgbox RagingBull_Text_Miltank, MSGBOX_DEFAULT
	waitmoncry
	goto SideDelivery_EventScript_End

@ Started by RunLoop_Update (src/run_loop.c) with the Tauros as the selected
@ object: "lock" lets it end its step.
Route39_EventScript_TaurosCharge::
	lock
	setflag FLAG_SQ_TAUROS_FOUGHT
	hidefollower
	speakeroff
	setwildbattle SPECIES_TAUROS, 30
	special SideBattle_GetEnemy
	setvar VAR_0x8005, LOCALID_R39_TAUROS
	playse SE_M_DIG
	special SideBattle_Paw
	waitmovement LOCALID_R39_TAUROS
	msgbox RagingBull_Text_Paws, MSGBOX_DEFAULT
	closemessage
	playmoncry VAR_0x8006, CRY_MODE_ENCOUNTER
	delay 30
	special SideBattle_Charge
	waitmovement LOCALID_R39_TAUROS
	msgbox RagingBull_Text_Attack, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	special SideBattle_MakeAlpha
	dowildbattle
	removeobject LOCALID_R39_TAUROS
	specialvar VAR_RESULT, GetBattleOutcome
	switch VAR_RESULT
	case B_OUTCOME_CAUGHT, RagingBull_EventScript_BattleCaught
	case B_OUTCOME_WON, RagingBull_EventScript_BattleWon
	releaseall
	end

RagingBull_EventScript_BattleCaught::
	setflag FLAG_SQ_TAUROS_CAUGHT
RagingBull_EventScript_BattleWon::
	questlog QUEST_LOG_SET_STATE, QUEST_RAGING_BULL, QUEST_STATE_REWARD
	releaseall
	end

RagingBull_Text_FarmhandName:
	.string "FARMHAND$"

RagingBull_Text_Ask:
	.string "'Scuse me, ain't you a TRAINER?\n"
	.string "We need help somethin' awful!\p"
	.string "Our MILTANK are scared stiff, and\n"
	.string "they ain't givin' milk no more!\p"
	.string "There's a giant TAUROS out there\n"
	.string "chargin' everythin' that moves,\l"
	.string "and we just can't stop it!\p"
	.string "But you'll manage, I reckon!\n"
	.string "Will ya help us?$"

RagingBull_Text_Refused:
	.string "Well… Sorry, girls. I reckon we\n"
	.string "gotta find us another TRAINER!$"

RagingBull_Text_Wait:
	.string "Did ya sort it out? How'd ya do\n"
	.string "it?\p"
	.string "…It's still out there?!?$"

RagingBull_Text_Paws:
	.string "TAUROS paws the ground, as if it\n"
	.string "were about to charge you.$"

RagingBull_Text_Attack:
	.string "TAUROS attacks!$"

RagingBull_Text_Caught:
	.string "Well, I'll be! That TAUROS is\n"
	.string "gonna be mighty useful to ya,\l"
	.string "strong as it is!$"

RagingBull_Text_Beaten:
	.string "Well done! Maybe it coulda been\n"
	.string "useful to ya, but never mind!$"

RagingBull_Text_Fled:
	.string "Gives ya the creeps too, huh?\p"
	.string "Go get it! We know ya can do it!$"

RagingBull_Text_Done:
	.string "That was a close one, but now\n"
	.string "they're givin' even more milk!$"

@ Added.
RagingBull_Text_SeeTheBarn:
	.string "No milk for sale today.\p"
	.string "Somethin' scared my MILTANK, and\n"
	.string "they ain't givin' a drop.\p"
	.string "Go have a look in the barn, will\n"
	.string "ya? Maybe you can lend a hand.$"

RagingBull_Text_NoMilk:
	.string "No milk for sale today.\p"
	.string "That there TAUROS scared my\n"
	.string "MILTANK dry. Nobody's gettin' a\l"
	.string "drop till it's gone, I reckon.$"

@ Added.
RagingBull_Text_Miltank:
	.string "MILTANK: …Moo…\p"
	.string "It's trembling.$"

@ ---- The Deadly Buzz: National Park ----
@ The boy runs round the park with the "!" over his head until the swarm is
@ gone, then he stops by the lake. The three battles are fought on the spot,
@ with no rest in between; only the last Beedrill, an alpha, can be caught.
@ Running away starts it all again.

@ From the map's OnTransition too.
DeadlyBuzz_EventScript_PlaceAtRest::
	setobjectxyperm LOCALID_PARK_RUNNER, 16, 26
	setobjectmovementtype LOCALID_PARK_RUNNER, MOVEMENT_TYPE_FACE_LEFT
	return

DeadlyBuzz_EventScript_Runner::
	lock
	faceplayer
	deliverygoto QUEST_DEADLY_BUZZ, DELIVERY_STATE_REWARD, DeadlyBuzz_EventScript_PrizeLater
	deliverygoto QUEST_DEADLY_BUZZ, DELIVERY_STATE_DONE, DeadlyBuzz_EventScript_Done
	msgbox DeadlyBuzz_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DeadlyBuzz_EventScript_Refused
	deliverygoto QUEST_DEADLY_BUZZ, DELIVERY_STATE_ACTIVE, DeadlyBuzz_EventScript_Swarm
	questlog QUEST_LOG_SET_STATE, QUEST_DEADLY_BUZZ, QUEST_STATE_ACTIVE
	questadded QUEST_DEADLY_BUZZ
DeadlyBuzz_EventScript_Swarm::
	closemessage
	hidefollower
	speakeroff
	playse SE_M_RAZOR_WIND2
	msgbox DeadlyBuzz_Text_Buzz, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8005, LOCALID_PARK_BEEDRILL
	setvar VAR_0x8006, 0
	call DeadlyBuzz_EventScript_FlyIn
	msgbox DeadlyBuzz_Text_First, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_BEEDRILL, 16
	call DeadlyBuzz_EventScript_NoCatchBattle
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, DeadlyBuzz_EventScript_Fled
	msgbox DeadlyBuzz_Text_Second, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8005, LOCALID_PARK_BEEDRILL
	setvar VAR_0x8006, 1
	call DeadlyBuzz_EventScript_FlyIn
	setwildbattle SPECIES_BEEDRILL, 17
	call DeadlyBuzz_EventScript_NoCatchBattle
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, DeadlyBuzz_EventScript_Fled
	setvar VAR_0x8005, LOCALID_PARK_ALPHA_BEEDRILL
	setvar VAR_0x8006, 2
	call DeadlyBuzz_EventScript_FlyIn
	msgbox DeadlyBuzz_Text_Third, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_BEEDRILL, 19
	special SideBattle_MakeAlpha
	dowildbattle
	removeobject LOCALID_PARK_ALPHA_BEEDRILL
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, DeadlyBuzz_EventScript_Saved
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, DeadlyBuzz_EventScript_Saved
DeadlyBuzz_EventScript_Fled::
	call DeadlyBuzz_EventScript_FaceRunner
	speakeron
	msgbox DeadlyBuzz_Text_Fled, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

DeadlyBuzz_EventScript_FlyIn::
	playmoncry SPECIES_BEEDRILL, CRY_MODE_ENCOUNTER
	copyvar VAR_0x8007, VAR_0x8005
	special SideBattle_FlyIn
	waitmovement VAR_0x8007
	waitmoncry
	return

@ Set after setwildbattle: with it, level scaling would leave these two behind
@ the third. A defeat clears it too (EventScript_WhiteOut).
DeadlyBuzz_EventScript_NoCatchBattle::
	setflag FLAG_NO_WILD_CATCHING
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	removeobject LOCALID_PARK_BEEDRILL
	specialvar VAR_RESULT, GetBattleOutcome
	return

@ The player turned to the swarm; VAR_FACING is still where the boy is.
DeadlyBuzz_EventScript_FaceRunner::
	goto SideDelivery_EventScript_RestoreFacing

DeadlyBuzz_EventScript_Saved::
	questlog QUEST_LOG_SET_STATE, QUEST_DEADLY_BUZZ, QUEST_STATE_REWARD
	callnative SideQuestMarks_Hide @ the "!" was for the danger
	call DeadlyBuzz_EventScript_FaceRunner
	speakeron
	call DeadlyBuzz_EventScript_Prize
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PARK_RUNNER
	call DeadlyBuzz_EventScript_PlaceAtRest
	addobject LOCALID_PARK_RUNNER
	fadescreen FADE_FROM_BLACK
	releaseall
	end

DeadlyBuzz_EventScript_PrizeLater::
	call DeadlyBuzz_EventScript_Prize
	goto SideDelivery_EventScript_End

DeadlyBuzz_EventScript_Prize::
	msgbox DeadlyBuzz_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_POISON_BARB
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_SayBagFull
	questlog QUEST_LOG_SET_STATE, QUEST_DEADLY_BUZZ, QUEST_STATE_COMPLETED
	return

DeadlyBuzz_EventScript_Refused::
	msgbox DeadlyBuzz_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

DeadlyBuzz_EventScript_Done::
	msgbox DeadlyBuzz_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

DeadlyBuzz_Text_Ask:
	.string "HEEEELP! A TRAINER!!! Help me!\p"
	.string "There's a swarm of furious\n"
	.string "BEEDRILL after me!$"

DeadlyBuzz_Text_Refused:
	.string "What do you mean, “no”?!?\n"
	.string "And what am I supposed to do?!$"

DeadlyBuzz_Text_Buzz:
	.string "A very loud buzzing is getting\n"
	.string "closer, and fast!$"

DeadlyBuzz_Text_First:
	.string "A BEEDRILL attacks!$"

DeadlyBuzz_Text_Second:
	.string "A second BEEDRILL is coming!$"

DeadlyBuzz_Text_Third:
	.string "It's not over, and this one looks\n"
	.string "really big!$"

@ Added.
DeadlyBuzz_Text_Fled:
	.string "You're running away too? Oh, I\n"
	.string "understand you perfectly!\p"
	.string "But they're ALL coming back now!\n"
	.string "AAAAAH!$"

DeadlyBuzz_Text_Prize:
	.string "Phew… That was a close one, huh!\p"
	.string "Who'd have thought the thing I\n"
	.string "knocked down with stones was\l"
	.string "their nest!\p"
	.string "Anyway, here's a little something\n"
	.string "to thank you!$"

DeadlyBuzz_Text_Done:
	.string "I think I saw something interesting\n"
	.string "hanging up there…\p"
	.string "I've half a mind to knock it down\n"
	.string "and see what it is…$"

@ ---- From Zero to 68: Indigo Plateau Pokémon Center ----

FromZero_EventScript_Veteran::
	lock
	faceplayer
	setspeaker FromZero_Text_VeteranName
	deliverygoto QUEST_FROM_ZERO, DELIVERY_STATE_ACTIVE, FromZero_EventScript_Wait
	deliverygoto QUEST_FROM_ZERO, DELIVERY_STATE_READY, FromZero_EventScript_Wait
	deliverygoto QUEST_FROM_ZERO, DELIVERY_STATE_REWARD, FromZero_EventScript_Prize
	deliverygoto QUEST_FROM_ZERO, DELIVERY_STATE_DONE, FromZero_EventScript_Done
	msgbox FromZero_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FromZero_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_FROM_ZERO, QUEST_STATE_ACTIVE
	questadded QUEST_FROM_ZERO
	goto SideDelivery_EventScript_End

FromZero_EventScript_Refused::
	msgbox FromZero_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FromZero_EventScript_Wait::
	msgbox FromZero_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	waitstate
	lock
	setspeaker FromZero_Text_VeteranName
	special FromZero_CheckChosen
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, FromZero_EventScript_MetLate
	goto_if_eq VAR_RESULT, SIDE_SHOW_LOW_LEVEL, FromZero_EventScript_LowLevel
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	waitmoncry
FromZero_EventScript_Prize::
	msgbox FromZero_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_FROM_ZERO, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

FromZero_EventScript_MetLate::
	msgbox FromZero_Text_MetLate, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FromZero_EventScript_LowLevel::
	msgbox FromZero_Text_LowLevel, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FromZero_EventScript_Done::
	msgbox FromZero_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FromZero_EventScript_Pidgeot::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	msgbox FromZero_Text_Pidgeot, MSGBOX_DEFAULT
	waitmoncry
	goto SideDelivery_EventScript_End

FromZero_Text_VeteranName:
	.string "VETERAN$"

FromZero_Text_Ask:
	.string "Hey, you! You're a TRAINER, right?\p"
	.string "I've seen plenty like you, with\n"
	.string "maxed out, competitive POKéMON,\l"
	.string "maybe even obtained that way.\l"
	.string "“Ready to use”. Yuck.\p"
	.string "POKéMON must be raised and loved.\p"
	.string "Bring me one you caught young, at\n"
	.string "Lv. 10 or below, and show it to me\l"
	.string "now that it's at… let's say…\l"
	.string "Lv. 68 or more.\p"
	.string "There's a prize in it for you.\n"
	.string "Are you in?$"

FromZero_Text_Refused:
	.string "So you want them ready-made, too?\n"
	.string "As if they were nothing but bytes?$"

FromZero_Text_Wait:
	.string "It takes patience with POKéMON.\p"
	.string "Do you have one to show me?$"

FromZero_Text_LowLevel:
	.string "I see it's growing up strong, but\n"
	.string "it's not at the level I asked for\l"
	.string "yet.\p"
	.string "Keep working together, and you'll\n"
	.string "see: you two will make it!$"

@ Added.
FromZero_Text_MetLate:
	.string "Strong, I don't doubt it. But it\n"
	.string "was already grown when you met.\p"
	.string "That's not what I asked you for.\n"
	.string "I want to see one that you raised\l"
	.string "from the very beginning.$"

FromZero_Text_Prize:
	.string "This is exactly what I meant.\n"
	.string "Well done, you two!\p"
	.string "Here's your prize.$"

FromZero_Text_Done:
	.string "My PIDGEOT and I have known each\n"
	.string "other since it was an Egg.\p"
	.string "The bond with them means\n"
	.string "everything to us, and ours means\l"
	.string "everything to them.$"

@ Added.
FromZero_Text_Pidgeot:
	.string "PIDGEOT: Pidgeooo!$"
