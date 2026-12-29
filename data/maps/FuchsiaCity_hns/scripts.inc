FuchsiaCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FuchsiaCity_EventScript_CityEnter
	.byte 0

FuchsiaCity_EventScript_CityEnter::
	setflag FLAG_VISITED_FUCHSIA_CITY
	rocket_infiltrator_transition TRAINER_ROCKET_INFILTRATOR_9_HNS
	end

FuchsiaCity_EventScript_BaobaCall::
	lock
	setspeaker FuchsiaCity_Text_BaobaName
	pokenavcall FuchsiaCity_Text_Baoba
	waitmessage
	delay 30
	setvar VAR_BAOBA_QUEST_STATE, 1
	setvar VAR_FUCHSIA_CITY_STATE, 1
	questadded QUEST_BAOBA
	release
	end

FuchsiaCity_Text_BaobaName:
	.string "BAOBA$"

FuchsiaCity_Text_Baoba:
	.string "WARDEN BAOBA: {PLAYER}!\p"
	.string "This is WARDEN BAOBA.\p"
	.string "Something awful has happened!\n"
	.string "My old SAFARI ZONE in FUCHSIA CITY\l"
	.string "was bought out and reopened!\p"
	.string "And apparently it has exotic new\n"
	.string "POKéMON!\p"
	.string "It's hurting my business!\p"
	.string "{PLAYER}, you must venture into the\n"
	.string "new SAFARI ZONE and catch a POKéMON\l"
	.string "to show me. I must know about these\l"
	.string "'exotic' POKéMON.\p"
	.string "Please {PLAYER}, my business depends\n"
	.string "on you!$"

FuchsiaCity_EventScript_Dratini::
	lock
	showmonpic SPECIES_DRATINI, 10, 3
	delay 60
	hidemonpic
	release
	end
FuchsiaCity_EventScript_Kangaskhan::
	lock
	showmonpic SPECIES_KANGASKHAN, 10, 3
	delay 60
	hidemonpic
	release
	end
FuchsiaCity_EventScript_Cubone::
	lock
	showmonpic SPECIES_CUBONE, 10, 3
	delay 60
	hidemonpic
	release
	end
FuchsiaCity_EventScript_Omanyte::
	lock
	showmonpic SPECIES_OMANYTE, 10, 3
	delay 60
	hidemonpic
	release
	end
FuchsiaCity_EventScript_Kabuto::
	lock
	showmonpic SPECIES_KABUTO, 10, 3
	delay 60
	hidemonpic
	release
	end

FuchsiaCity_EventScript_Youngster::
	msgbox FuchsiaCity_Text_Youngster, MSGBOX_NPC
	end

FuchsiaCity_EventScript_PokefanM::
	goto_if_set FLAG_IS_KANTO_CHAMPION, FuchsiaCity_EventScript_PokefanM_Champion
	msgbox FuchsiaCity_Text_PokefanM, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Teacher::
	msgbox FuchsiaCity_Text_Teacher, MSGBOX_NPC
	end

FuchsiaCity_EventScript_CitySign::
	msgbox FuchsiaCity_Text_Sign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_GymSign::
	msgbox FuchsiaCity_Text_GymSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_SafariZone::
	msgbox FuchsiaCity_Text_SafariZone, MSGBOX_NPC
	end

FuchsiaCity_Text_Youngster:
	.string "One of the ELITE FOUR used to be\n"
	.string "the LEADER of FUCHSIA's GYM.$"

FuchsiaCity_Text_PokefanM:
	.string "KOGA's daughter succeeded him as\n"
	.string "the GYM LEADER after he joined the\l"
	.string "ELITE FOUR.$"

FuchsiaCity_Text_Teacher:
	.string "The SAFARI ZONE is under new\n"
	.string "management.\p"
	.string "And it has tons of new POKéMON!$"

FuchsiaCity_Text_Sign:
	.string "FUCHSIA CITY\p"
	.string "Behold! It's Passion Pink!$"

FuchsiaCity_Text_GymSign:
	.string "FUCHSIA CITY POKéMON GYM\n"
	.string "LEADER: JANINE\p"
	.string "The Poisonous Ninja Master$"

FuchsiaCity_Text_SafariZoneOfficeSign:
	.string "There's a notice here…\p"
	.string "SAFARI ZONE OFFICE is closed until\n"
	.string "further notice.$"

FuchsiaCity_Text_SafariZone:
	.string "SAFARI ZONE\n"
	.string "NOW OWNED BY\l"
	.string "DEVON CORP.$"

FuchsiaCity_Text_SafariZoneClosedSign:
	.string "The WARDEN is traveling abroad.\p"
	.string "Therefore, the SAFARI ZONE is\n"
	.string "closed.$"

FuchsiaCity_Text_NoLitteringSign:
	.string "No littering.\p"
	.string "Please take your waste with you.$"


@ Side quest B, Ninja School (docs/plans/side-quests.md). The count is in
@ VAR_SQ_NINJA, kept by the Ninja_* specials (src/side_quests.c); a battle
@ counts when it starts from touching a wild Pokémon that had not noticed the
@ player (StartWildBattleWithOWE). Texts: the user's (plan D1, 28/11).
FuchsiaCity_EventScript_NinjaStudent::
	lock
	faceplayer
	special Ninja_GetScriptState
	switch VAR_RESULT
	case NINJA_STATE_NEW, FuchsiaCity_EventScript_NinjaIntro
	case NINJA_STATE_LOCKED, FuchsiaCity_EventScript_NinjaLocked
	case NINJA_STATE_REWARD, FuchsiaCity_EventScript_NinjaPrize
	case NINJA_STATE_DONE, FuchsiaCity_EventScript_NinjaAfter
	special Ninja_BufferCount
	msgbox FuchsiaCity_Text_NinjaReminder, MSGBOX_DEFAULT
	closemessage
	release
	end

FuchsiaCity_EventScript_NinjaIntro::
	msgbox FuchsiaCity_Text_NinjaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_EventScript_NinjaDeclined
	special Ninja_Accept
	msgbox FuchsiaCity_Text_NinjaAccepted, MSGBOX_DEFAULT
	questadded QUEST_NINJA
	closemessage
	release
	end

FuchsiaCity_EventScript_NinjaLocked::
	msgbox FuchsiaCity_Text_NinjaLocked, MSGBOX_DEFAULT
	closemessage
	release
	end

FuchsiaCity_EventScript_NinjaDeclined::
	msgbox FuchsiaCity_Text_NinjaDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

FuchsiaCity_EventScript_NinjaPrize::
	msgbox FuchsiaCity_Text_NinjaDone, MSGBOX_DEFAULT
	giveitem ITEM_FOCUS_SASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special Ninja_MarkRewardGiven
	closemessage
	release
	end

FuchsiaCity_EventScript_NinjaAfter::
	msgbox FuchsiaCity_Text_NinjaAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

@ Added.
FuchsiaCity_Text_NinjaLocked:
	.string "I have a challenge for TRAINERS, but\n"
	.string "JANINE is strict: only for those who\l"
	.string "have the SOULBADGE.$"

FuchsiaCity_Text_NinjaIntro:
	.string "Hey, TRAINER! Want to take part in\n"
	.string "a POKéMON LEAGUE challenge?\p"
	.string "The rules are simple: start 5\n"
	.string "battles by sneaking up on a POKéMON\l"
	.string "without being noticed.\p"
	.string "It's a challenge on your honor,\n"
	.string "so no cheating! Well? Are you in?\p"
	.string "What? The prize?\n"
	.string "It's a FOCUS SASH!$"

FuchsiaCity_Text_NinjaAccepted:
	.string "Perfect! Come back when you've\n"
	.string "done it.$"

FuchsiaCity_Text_NinjaDeclined:
	.string "Suit yourself. Come back whenever\n"
	.string "you like.$"

FuchsiaCity_Text_NinjaReminder:
	.string "So? {STR_VAR_1} more to go!\n"
	.string "Come on, you can do it!$"

FuchsiaCity_Text_NinjaDone:
	.string "Finished? Well done! Here's your\n"
	.string "prize!\p"
	.string "From the POKéMON LEAGUE,\n"
	.string "congratulations!$"

FuchsiaCity_Text_NinjaAfter:
	.string "Until the next challenge!$"

@ Looker's mission: a Rocket grunt in disguise (docs/plans/rocket-infiltrators.md).
FuchsiaCity_EventScript_RocketInfiltrator9::
	rocket_infiltrator_npc TRAINER_ROCKET_INFILTRATOR_9_HNS, LOCALID_FUCHSIA_CITY_ROCKET_INFILTRATOR, LOCALID_FUCHSIA_CITY_LOOKER, LOCALID_FUCHSIA_CITY_ABRA, FuchsiaCity_Text_RocketInfiltrator9Claim, FuchsiaCity_Text_RocketInfiltrator9Unmask, FuchsiaCity_Text_RocketInfiltrator9Beaten

@ Rocket grunt 9: a claim about the place that sounds right and is not, then the
@ unmasking and the defeat line (proposed by the session, approved by the user 10/12).
FuchsiaCity_Text_RocketInfiltrator9Claim:
	.string "I'm off to challenge KOGA, the\n"
	.string "toughest GYM LEADER in KANTO!$"

FuchsiaCity_Text_RocketInfiltrator9Unmask:
	.string "...JANINE? Since when? Argh,\n"
	.string "you've seen through me!$"

FuchsiaCity_Text_RocketInfiltrator9Beaten:
	.string "Even KOGA couldn't save me now.$"

FuchsiaCity_EventScript_PokefanM_Champion::
	msgbox FuchsiaCity_Text_PokefanM_Champion, MSGBOX_NPC
	end

FuchsiaCity_Text_PokefanM_Champion:
	.string "You beat JANINE, and then you\n"
	.string "beat KOGA?\p"
	.string "That must be a quiet dinner\n"
	.string "table.$"
