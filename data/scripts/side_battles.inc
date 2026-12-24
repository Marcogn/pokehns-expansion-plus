@ Side quests with a scene or a battle against one Pokémon (docs/plans/
@ side-quests-2.md): Help Wanted, Shadow on the Tower, Flickering Lights. State:
@ src/side_deliveries.c. Dialogues: written by the owner of the project, in
@ Italian; those he left out are marked "added".

@ ---- Help Wanted: Fuchsia City Pokémon Center ----
@ The Center heals nobody until the nurse has been given a Chansey. LOCKED (One
@ Type without Normal): a Center like any other.

FuchsiaCity_PokemonCenter_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_NURSE
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_LOCKED, HelpWanted_EventScript_UsualNurse
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_DONE, HelpWanted_EventScript_Welcome
	lock
	faceplayer
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_ACTIVE, HelpWanted_EventScript_Closed
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_READY, HelpWanted_EventScript_Offer
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_REWARD, HelpWanted_EventScript_Prize
	msgbox HelpWanted_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HelpWanted_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_HELP_WANTED, QUEST_STATE_ACTIVE
	questadded QUEST_HELP_WANTED
	setvar VAR_0x8005, QUEST_HELP_WANTED
	call SideShow_EventScript_RandomizerHint
	@ Whoever already has one can give it at once.
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_READY, HelpWanted_EventScript_Offer
	goto SideDelivery_EventScript_End

HelpWanted_EventScript_Refused::
	msgbox HelpWanted_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HelpWanted_EventScript_Closed::
	msgbox HelpWanted_Text_Closed, MSGBOX_DEFAULT
	setvar VAR_0x8005, QUEST_HELP_WANTED
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

HelpWanted_EventScript_Offer::
	msgbox HelpWanted_Text_Sure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HelpWanted_EventScript_Closed
	special HelpWanted_FindOnlyOne
	call_if_eq VAR_RESULT, FALSE, HelpWanted_EventScript_Choose
	special HelpWanted_CheckChosen
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, HelpWanted_EventScript_Closed
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, HelpWanted_EventScript_Closed
	goto_if_eq VAR_RESULT, SIDE_SHOW_LAST_ABLE, HelpWanted_EventScript_LastAble
	goto_if_eq VAR_RESULT, SIDE_SHOW_HAS_ITEM, HelpWanted_EventScript_HasItem
	closemessage
	@ From here to the end of the script: her balloon would be under the mark.
	callnative SideQuestMarks_Hide
	special HelpWanted_TakeMon
	speakeroff
	playfanfare MUS_OBTAIN_TMHM
	message HelpWanted_Text_HandedOver
	waitmessage
	waitfanfare
	speakeron
	msgbox HelpWanted_Text_Thanks, MSGBOX_DEFAULT
	closemessage
	setrespawn HEAL_LOCATION_FUCHSIA_CITY_HNS
	call HelpWanted_EventScript_Lesson
HelpWanted_EventScript_Prize::
	msgbox HelpWanted_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG
	goto_if_eq VAR_RESULT, FALSE, HelpWanted_EventScript_NoRoom
	questlog QUEST_LOG_SET_STATE, QUEST_HELP_WANTED, QUEST_STATE_COMPLETED
HelpWanted_EventScript_NoRoom::
	msgbox HelpWanted_Text_Agreed, MSGBOX_DEFAULT
	@ Faster Joy and the Pokémon Center challenge have their own way to go on.
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, HelpWanted_EventScript_UsualNurse
	goto_if_set FLAG_EVEN_FASTER_JOY, EventScript_PkmnCenterNurse_HealPkmnFast
	msgbox HelpWanted_Text_WantToHeal, MSGBOX_YESNO
	goto HelpWanted_EventScript_YesNo

HelpWanted_EventScript_Choose::
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	waitstate
	lock
	return

HelpWanted_EventScript_LastAble::
	msgbox HelpWanted_Text_LastAble, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

HelpWanted_EventScript_HasItem::
	msgbox HelpWanted_Text_HasItem, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ The nurse explains, Chansey listens. The box stays until the scene is over:
@ "message" does not wait for a button, "waitbuttonpress" comes after it.
HelpWanted_EventScript_Lesson::
	clearflag FLAG_TEMP_3
	playse SE_BALL_OPEN
	addobject LOCALID_FUCHSIAPOKECENTER_CHANSEY
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	delay 30
	turnobject LOCALID_NURSE, DIR_EAST
	turnobject LOCALID_FUCHSIAPOKECENTER_CHANSEY, DIR_WEST
	waitmoncry
	msgbox HelpWanted_Text_Explain, MSGBOX_DEFAULT
	closemessage
	speakeroff
	message HelpWanted_Text_Lesson
	call HelpWanted_EventScript_Explain
	call HelpWanted_EventScript_Explain
	setvar VAR_0x8005, LOCALID_FUCHSIAPOKECENTER_CHANSEY
	setvar VAR_0x8006, SIDE_EMOTE_LOVE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	waitmessage
	turnobject LOCALID_NURSE, DIR_SOUTH
	turnobject LOCALID_FUCHSIAPOKECENTER_CHANSEY, DIR_SOUTH
	waitbuttonpress
	closemessage
	speakeron
	return

HelpWanted_EventScript_Explain::
	setvar VAR_0x8006, SIDE_EMOTE_THINKING
	setvar VAR_0x8005, LOCALID_NURSE
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	setvar VAR_0x8005, LOCALID_FUCHSIAPOKECENTER_CHANSEY
	special SideQuest_Emote
	waitfieldeffect FLDEFF_EMOTE
	return

@ Open again: the greeting is hers, the rest is the usual nurse, who also has
@ the Gold Card, Faster Joy and the Pokémon Center challenge.
HelpWanted_EventScript_Welcome::
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, HelpWanted_EventScript_UsualNurse
	specialvar VAR_RESULT, CountPlayerTrainerStars
	goto_if_eq VAR_RESULT, 4, HelpWanted_EventScript_UsualNurse
	goto_if_set FLAG_EVEN_FASTER_JOY, HelpWanted_EventScript_UsualNurse
	lock
	faceplayer
	msgbox HelpWanted_Text_Welcome, MSGBOX_YESNO
HelpWanted_EventScript_YesNo::
	setvar VAR_0x8004, 0
	goto_if_eq VAR_RESULT, NO, EventScript_PkmnCenterNurse_Goodbye
	call EventScript_PkmnCenterNurse_HealPkmn
	goto HelpWanted_EventScript_NurseReturned

HelpWanted_EventScript_UsualNurse::
	call Common_EventScript_PkmnCenterNurse
@ She ends the script herself but for the one time she explains the Pokérus:
@ there she returns with her message still on the screen.
HelpWanted_EventScript_NurseReturned::
	waitmessage
	waitbuttonpress
	release
	end

FuchsiaCity_PokemonCenter_EventScript_Chansey::
	deliverygoto QUEST_HELP_WANTED, DELIVERY_STATE_LOCKED, CherryGrove_Pokecenter_Chansey
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox HelpWanted_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	goto SideDelivery_EventScript_End

HelpWanted_Text_Ask:
	.string "Oh, a TRAINER at last!\n"
	.string "I need help!\p"
	.string "Our CHANSEY got hurt, and until it's\n"
	.string "back on its feet we can't heal any\l"
	.string "POKéMON!\p"
	.string "Would you help me find a stand-in?\p"
	.string "Any CHANSEY will do. They're gentle,\n"
	.string "and I'll try to explain everything\l"
	.string "to it. Just bring it to me.\p"
	.string "I can't leave, because I have to look\n"
	.string "after our CHANSEY…\p"
	.string "Will you help me?$"

HelpWanted_Text_Refused:
	.string "Okay… That's all right. I hope\n"
	.string "another TRAINER comes by, then…$"

HelpWanted_Text_Closed:
	.string "I'm sorry, but until we find a\n"
	.string "CHANSEY, I can't heal any POKéMON.$"

HelpWanted_Text_Sure:
	.string "Oh! A CHANSEY!\p"
	.string "Are you sure you want to give it to\n"
	.string "me? I won't be able to give it back,\l"
	.string "because we'll be very busy.$"

HelpWanted_Text_LastAble:
	.string "It looks like the only POKéMON on your\n"
	.string "team that can battle.\p"
	.string "I can't let you leave without a team.\n"
	.string "Come back to me as soon as you have\l"
	.string "another POKéMON with you.$"

@ Added.
HelpWanted_Text_HasItem:
	.string "Wait, it's holding something!\p"
	.string "Take its item back first, or you'd\n"
	.string "lose it for good.$"

HelpWanted_Text_HandedOver:
	.string "{PLAYER} handed over {STR_VAR_1}.$"

HelpWanted_Text_Thanks:
	.string "Thank you so much, on behalf of all\n"
	.string "the nurses in KANTO. Thank you!$"

HelpWanted_Text_Explain:
	.string "CHANSEY, now I have to explain a few\n"
	.string "things to you, okay?\p"
	.string "I'm a nurse, and…$"

HelpWanted_Text_Lesson:
	.string "(CHANSEY listens carefully, nods and\n"
	.string "shakes the nurse's hand.)$"

@ Added.
HelpWanted_Text_Prize:
	.string "Please take this. It's from all of us\n"
	.string "at the CENTER.$"

HelpWanted_Text_Agreed:
	.string "Here we are! CHANSEY has agreed to\n"
	.string "help us until its colleague is well\l"
	.string "again! Isn't that wonderful?$"

HelpWanted_Text_WantToHeal:
	.string "Would you like us to heal your\n"
	.string "POKéMON?$"

@ Added.
HelpWanted_Text_Welcome:
	.string "Welcome back! CHANSEY is a natural:\n"
	.string "our patients adore it.\p"
	.string "Shall we heal your POKéMON?$"

@ Added.
HelpWanted_Text_Chansey:
	.string "CHANSEY: Chaaansey!\p"
	.string "It looks proud of its new job.$"

@ ---- Shadow on the Tower: Sprout Tower ----
@ VAR_TEMP_1 on the top floor: 1 and 2 the line on the way in (night, day), 3
@ the shadow waits for the player to come up to the wall, 4 nothing more until
@ the player comes back.

TowerShadow_EventScript_Start::
	deliverygoto QUEST_TOWER_SHADOW, DELIVERY_STATE_ACTIVE, TowerShadow_EventScript_Wait
	deliverygoto QUEST_TOWER_SHADOW, DELIVERY_STATE_DONE, TowerShadow_EventScript_Done
	msgbox TowerShadow_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TowerShadow_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_TOWER_SHADOW, QUEST_STATE_ACTIVE
	questadded QUEST_TOWER_SHADOW
	goto SideDelivery_EventScript_End

TowerShadow_EventScript_Refused::
	msgbox TowerShadow_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

TowerShadow_EventScript_Wait::
	msgbox TowerShadow_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

TowerShadow_EventScript_Done::
	msgbox TowerShadow_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ FLAG_TEMP_4 hides the monks of this floor: at night they are too scared.
SproutTower_3F_OnTransition_Shadow::
	setvar VAR_TEMP_1, 2
	goto_if_set FLAG_NIGHT_POKEMON, SproutTower_3F_OnTransition_End
	setvar VAR_TEMP_1, 1
	setflag FLAG_TEMP_4
SproutTower_3F_OnTransition_End::
	end

SproutTower_3F_EventScript_EnterNight::
	lockall
	setvar VAR_TEMP_1, 3
	speakeroff
	msgbox TowerShadow_Text_Watched, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SproutTower_3F_EventScript_EnterDay::
	lockall
	setvar VAR_TEMP_1, 4
	speakeroff
	msgbox TowerShadow_Text_Day, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SproutTower_3F_EventScript_Shadow::
	lockall
	setvar VAR_TEMP_1, 4
	speakeroff
	getplayerxy VAR_0x8008, VAR_0x8009
	setwildbattle SPECIES_GENGAR, 25
	special SideBattle_GetEnemy
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	setobjectxyperm LOCALID_SPROUT_TOWER_GENGAR, VAR_0x8008, 2
	addobject LOCALID_SPROUT_TOWER_GENGAR
	applymovement2 LOCALID_SPROUT_TOWER_GENGAR, TowerShadow_Movement_Appear
	waitmovement 0
	msgbox TowerShadow_Text_Grin, MSGBOX_DEFAULT
	closemessage
	playmoncry VAR_0x8006, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	msgbox TowerShadow_Text_Attack, MSGBOX_DEFAULT
	closemessage
	applymovement2 LOCALID_SPROUT_TOWER_GENGAR, TowerShadow_Movement_Attack
	waitmovement 0
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_0x8007, VAR_RESULT
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SPROUT_TOWER_GENGAR
	getplayerxy VAR_0x8008, VAR_0x8009
	@ Two monks side by side, one of them in line with the player.
	call_if_eq VAR_0x8008, 17, TowerShadow_EventScript_KeepOffWall
	setobjectxyperm LOCALID_SPROUT_TOWER_WITNESS1, VAR_0x8008, 7
	addvar VAR_0x8008, 1
	setobjectxyperm LOCALID_SPROUT_TOWER_WITNESS2, VAR_0x8008, 7
	addobject LOCALID_SPROUT_TOWER_WITNESS1
	addobject LOCALID_SPROUT_TOWER_WITNESS2
	fadescreen FADE_FROM_BLACK
	applymovement2 LOCALID_SPROUT_TOWER_WITNESS1, TowerShadow_Movement_Witness
	applymovement2 LOCALID_SPROUT_TOWER_WITNESS2, TowerShadow_Movement_Witness
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	speakeron
	setspeaker TowerShadow_Text_Monk
	msgbox TowerShadow_Text_Followed, MSGBOX_DEFAULT
	setspeaker TowerShadow_Text_Monk
	switch VAR_0x8007
	case B_OUTCOME_CAUGHT, TowerShadow_EventScript_Caught
	case B_OUTCOME_WON, TowerShadow_EventScript_Beaten
	msgbox TowerShadow_Text_Fled, MSGBOX_DEFAULT
TowerShadow_EventScript_MonksLeave::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SPROUT_TOWER_WITNESS1
	removeobject LOCALID_SPROUT_TOWER_WITNESS2
	fadescreen FADE_FROM_BLACK
	releaseall
	end

TowerShadow_EventScript_KeepOffWall::
	setvar VAR_0x8008, 16
	return

TowerShadow_EventScript_Caught::
	msgbox TowerShadow_Text_Caught, MSGBOX_DEFAULT
	questlog QUEST_LOG_SET_STATE, QUEST_TOWER_SHADOW, QUEST_STATE_COMPLETED
	goto TowerShadow_EventScript_MonksLeave

TowerShadow_EventScript_Beaten::
	msgbox TowerShadow_Text_Beaten, MSGBOX_DEFAULT
	questlog QUEST_LOG_SET_STATE, QUEST_TOWER_SHADOW, QUEST_STATE_COMPLETED
	goto TowerShadow_EventScript_MonksLeave

@ On the wall, in and out of the dark.
TowerShadow_Movement_Appear:
	set_visible
	delay_2
	set_invisible
	delay_8
	set_visible
	delay_4
	set_invisible
	delay_8
	set_visible
	delay_16
	step_end

TowerShadow_Movement_Attack:
	walk_fast_down
	step_end

TowerShadow_Movement_Witness:
	walk_up
	step_end

TowerShadow_Text_Monk:
	.string "SAGE$"

TowerShadow_Text_Ask:
	.string "Oh, TRAINER! We heard that you beat\n"
	.string "FALKNER, so you must be strong!\p"
	.string "We need a hand. Could you help us?\p"
	.string "At night we can't meditate: from the\n"
	.string "top of the tower we keep hearing\l"
	.string "noises and laughter.\p"
	.string "We're too scared to go up there, and\n"
	.string "by day there's nothing at all…\p"
	.string "Will you help us?$"

@ Added.
TowerShadow_Text_Refused:
	.string "I understand… We will try to pray a\n"
	.string "little louder, then.$"

TowerShadow_Text_Wait:
	.string "Remember us when you have a moment.\n"
	.string "Our prayers can't make themselves\l"
	.string "heard over that wicked laughter!$"

TowerShadow_Text_Done:
	.string "Thank you, TRAINER. Now our prayers\n"
	.string "are free to rise to the heavens!$"

@ Added.
TowerShadow_Text_Day:
	.string "All is quiet up here. Whatever was\n"
	.string "laughing is waiting for the night…$"

TowerShadow_Text_Watched:
	.string "You sense a shadow watching you…$"

TowerShadow_Text_Grin:
	.string "A huge grin has appeared on the wall!$"

TowerShadow_Text_Attack:
	.string "The shadow attacks you!$"

TowerShadow_Text_Followed:
	.string "TRAINER! We watched the battle.\p"
	.string "Knowing that you were here gave us\n"
	.string "courage, so we followed you.$"

TowerShadow_Text_Caught:
	.string "We're glad that you managed to catch\n"
	.string "that POKéMON.$"

TowerShadow_Text_Beaten:
	.string "It's a pity that the shadow went back\n"
	.string "to the shadows.\p"
	.string "In good hands, it could have been a\n"
	.string "great help to you.$"

TowerShadow_Text_Fled:
	.string "Was that POKéMON too strong, maybe?\n"
	.string "Please, help us!$"

@ ---- Flickering Lights: Power Plant ----
@ VAR_TEMP_1 in the entrance hall: 1 something is running among the generators,
@ 2 it was met on this visit, 3 the player got away from it.

FlickeringLights_EventScript_Start::
	lock
	faceplayer
	deliverygoto QUEST_FLICKERING_LIGHTS, DELIVERY_STATE_ACTIVE, FlickeringLights_EventScript_Wait
	deliverygoto QUEST_FLICKERING_LIGHTS, DELIVERY_STATE_REWARD, FlickeringLights_EventScript_Report
	deliverygoto QUEST_FLICKERING_LIGHTS, DELIVERY_STATE_DONE, FlickeringLights_EventScript_Done
	msgbox FlickeringLights_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FlickeringLights_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_FLICKERING_LIGHTS, QUEST_STATE_ACTIVE
	setvar VAR_TEMP_1, 1
	questadded QUEST_FLICKERING_LIGHTS
	msgbox FlickeringLights_Text_Where, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FlickeringLights_EventScript_Refused::
	msgbox FlickeringLights_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

FlickeringLights_EventScript_Wait::
	goto_if_eq VAR_TEMP_1, 3, FlickeringLights_EventScript_Fled
	msgbox FlickeringLights_Text_Wait, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ It is there again.
FlickeringLights_EventScript_Fled::
	msgbox FlickeringLights_Text_Fled, MSGBOX_DEFAULT
	setvar VAR_TEMP_1, 1
	goto SideDelivery_EventScript_End

FlickeringLights_EventScript_Report::
	special SideBattle_BufferManectric
	call_if_set FLAG_SQ_FLICKERING_CAUGHT, FlickeringLights_EventScript_Caught
	call_if_unset FLAG_SQ_FLICKERING_CAUGHT, FlickeringLights_EventScript_Beaten
	questlog QUEST_LOG_SET_STATE, QUEST_FLICKERING_LIGHTS, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

FlickeringLights_EventScript_Caught::
	msgbox FlickeringLights_Text_Caught, MSGBOX_DEFAULT
	return

FlickeringLights_EventScript_Beaten::
	msgbox FlickeringLights_Text_Beaten, MSGBOX_DEFAULT
	return

FlickeringLights_EventScript_Done::
	msgbox FlickeringLights_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Route10_PowerPlantEntrance_OnTransition_Surge::
	setvar VAR_TEMP_1, 1
	end

@ The two ways into the southern aisle: it comes from the other end.
Route10_PowerPlantEntrance_Trigger_SurgeWest::
	lockall
	call FlickeringLights_EventScript_Charge
	setobjectxyperm LOCALID_POWERPLANT_MANECTRIC, 20, 18
	addobject LOCALID_POWERPLANT_MANECTRIC
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement2 LOCALID_POWERPLANT_MANECTRIC, FlickeringLights_Movement_RunLeft
	goto FlickeringLights_EventScript_Battle

Route10_PowerPlantEntrance_Trigger_SurgeEast::
	lockall
	call FlickeringLights_EventScript_Charge
	setobjectxyperm LOCALID_POWERPLANT_MANECTRIC, 14, 18
	addobject LOCALID_POWERPLANT_MANECTRIC
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement2 LOCALID_POWERPLANT_MANECTRIC, FlickeringLights_Movement_RunRight
	goto FlickeringLights_EventScript_Battle

FlickeringLights_EventScript_Charge::
	speakeroff
	msgbox FlickeringLights_Text_Charged, MSGBOX_DEFAULT
	msgbox FlickeringLights_Text_Rushing, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_MANECTRIC, 55
	special SideBattle_GetEnemy
	return

@ A "totem": every stat one stage up, and Electric Terrain for the whole battle.
FlickeringLights_EventScript_Battle::
	waitmovement 0
	playmoncry VAR_0x8006, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 1, 1, 1
	setstartingstatus STARTING_STATUS_ELECTRIC_TERRAIN
	dowildbattle
	removeobject LOCALID_POWERPLANT_MANECTRIC
	setvar VAR_TEMP_1, 2
	specialvar VAR_RESULT, GetBattleOutcome
	switch VAR_RESULT
	case B_OUTCOME_CAUGHT, FlickeringLights_EventScript_BattleCaught
	case B_OUTCOME_WON, FlickeringLights_EventScript_BattleWon
	setvar VAR_TEMP_1, 3
	releaseall
	end

FlickeringLights_EventScript_BattleCaught::
	setflag FLAG_SQ_FLICKERING_CAUGHT
FlickeringLights_EventScript_BattleWon::
	questlog QUEST_LOG_SET_STATE, QUEST_FLICKERING_LIGHTS, QUEST_STATE_REWARD
	releaseall
	end

FlickeringLights_Movement_RunLeft:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	step_end

FlickeringLights_Movement_RunRight:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

FlickeringLights_Text_Ask:
	.string "Hey, you! You're the one who fixed the\n"
	.string "generator, right? Who found the part?\p"
	.string "We have a problem: the power comes in\n"
	.string "fits and starts, and we don't know\l"
	.string "what's causing it.\p"
	.string "We sent technicians, but they always\n"
	.string "came back empty-handed.\p"
	.string "As if something, or someone, were too\n"
	.string "fast to be seen.\p"
	.string "Will you help us?$"

@ Added: where to look.
FlickeringLights_Text_Where:
	.string "They heard footsteps among the\n"
	.string "generators, in the room to the east.$"

FlickeringLights_Text_Refused:
	.string "Okay, don't worry. We understand…$"

FlickeringLights_Text_Wait:
	.string "The power keeps coming and going.\p"
	.string "Did you get to the bottom of it?\n"
	.string "We didn't!$"

FlickeringLights_Text_Charged:
	.string "It feels as if the air were charged\n"
	.string "with electricity!$"

FlickeringLights_Text_Rushing:
	.string "Something is rushing towards you!$"

FlickeringLights_Text_Caught:
	.string "A {STR_VAR_1}? And how did it get\n"
	.string "in there?\p"
	.string "And you caught it? Well done!$"

FlickeringLights_Text_Beaten:
	.string "A {STR_VAR_1}? And how did it get\n"
	.string "in there?\p"
	.string "It's a pity for you that it got away!$"

FlickeringLights_Text_Fled:
	.string "It was too fast, huh?$"

FlickeringLights_Text_Done:
	.string "Now the power is steady at last,\n"
	.string "thanks to you!$"
