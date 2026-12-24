@ "Show me a Pokémon" quests (docs/plans/side-quests-2.md): the player picks one
@ from the party and keeps it. State and species: src/side_deliveries.c.
@ Dialogues: the owner of the project's, in Italian, or written from his notes.

@ VAR_0x8005: the quest; it survives the party menu. VAR_RESULT: SIDE_SHOW_*.
SideShow_EventScript_Choose::
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	waitstate
	lock
	special SideShow_CheckChosen
	goto_if_ne VAR_RESULT, SIDE_SHOW_OK, SideShow_EventScript_ChooseEnd
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_RESULT, SIDE_SHOW_OK
SideShow_EventScript_ChooseEnd::
	return

@ VAR_0x8005: the quest. Wild Pokémon are random: say which type will do.
SideShow_EventScript_RandomizerHint::
	special SideShow_GetRandomizerType
	goto_if_eq VAR_RESULT, FALSE, SideShow_EventScript_RandomizerHintEnd
	speakeroff
	msgbox SideShow_Text_RandomizerHint, MSGBOX_DEFAULT
	speakeron
SideShow_EventScript_RandomizerHintEnd::
	return

SideShow_Text_RandomizerHint:
	.string "Wild POKéMON are random: any\n"
	.string "{STR_VAR_1}-type POKéMON will do.$"

@ ---- Contest lobby, Viridian City ----

ContestLobby_EventScript_SnubbullFan::
	lock
	faceplayer
NewContestant_EventScript_Start::
	deliverygoto QUEST_CONTESTANT, DELIVERY_STATE_ACTIVE, NewContestant_EventScript_Wait
	deliverygoto QUEST_CONTESTANT, DELIVERY_STATE_READY, NewContestant_EventScript_Wait
	deliverygoto QUEST_CONTESTANT, DELIVERY_STATE_REWARD, NewContestant_EventScript_Prize
	deliverygoto QUEST_CONTESTANT, DELIVERY_STATE_DONE, NewContestant_EventScript_Done
	msgbox NewContestant_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NewContestant_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_CONTESTANT, QUEST_STATE_ACTIVE
	questadded QUEST_CONTESTANT
	setvar VAR_0x8005, QUEST_CONTESTANT
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

NewContestant_EventScript_Refused::
	msgbox NewContestant_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

NewContestant_EventScript_Wait::
	setvar VAR_0x8005, QUEST_CONTESTANT
	call SideShow_EventScript_RandomizerHint
	msgbox NewContestant_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, NewContestant_EventScript_Wrong
	msgbox NewContestant_Text_Thanks, MSGBOX_DEFAULT
NewContestant_EventScript_Prize::
	msgbox NewContestant_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_PINK_SCARF
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_CONTESTANT, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

NewContestant_EventScript_Wrong::
	msgbox NewContestant_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

NewContestant_EventScript_Done::
	msgbox NewContestant_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

NewContestant_Text_Ask:
	.string "Hey, TRAINER! You look like somebody\n"
	.string "who travels a lot.\p"
	.string "Have you ever met a SNUBBULL?\p"
	.string "Everybody says it's ugly, but I find it\n"
	.string "adorable!\p"
	.string "I want to show them all by catching\n"
	.string "one and winning every CONTEST!\p"
	.string "Could you show me one, so I can work\n"
	.string "out how to catch it?$"

NewContestant_Text_Refused:
	.string "Okay, no problem.$"

NewContestant_Text_Wait:
	.string "I already bought a ribbon for my\n"
	.string "SNUBBULL! Now I only need the\l"
	.string "SNUBBULL…\p"
	.string "Do you have one with you?$"

NewContestant_Text_Wrong:
	.string "Hmm… Is that a SNUBBULL?\p"
	.string "It's cute, but I was told about a\n"
	.string "grumpy little face. No, that's not it.$"

NewContestant_Text_Thanks:
	.string "Is… Is that… a SNUBBULL?\n"
	.string "Is that what it looks like?\p"
	.string "…\n"
	.string "…\p"
	.string "It's BEAUTIFUL!\p"
	.string "I'd only heard about it, but it's\n"
	.string "adorable!\p"
	.string "So… Um… Okay! I've got it!$"

NewContestant_Text_Prize:
	.string "Here's a prize for you!$"

NewContestant_Text_Done:
	.string "I found one that's even prettier than\n"
	.string "yours!\p"
	.string "The CONTESTS are going so-so, but\n"
	.string "it's the most beautiful thing I have!$"

@ ---- Pokémon Fan Club, Vermilion City (after the Copycat's doll) ----

RealClefairy_EventScript_Start::
	deliverygoto QUEST_REAL_CLEFAIRY, DELIVERY_STATE_ACTIVE, RealClefairy_EventScript_Wait
	deliverygoto QUEST_REAL_CLEFAIRY, DELIVERY_STATE_READY, RealClefairy_EventScript_Wait
	deliverygoto QUEST_REAL_CLEFAIRY, DELIVERY_STATE_REWARD, RealClefairy_EventScript_Prize
	deliverygoto QUEST_REAL_CLEFAIRY, DELIVERY_STATE_DONE, RealClefairy_EventScript_Done
	msgbox RealClefairy_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RealClefairy_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_REAL_CLEFAIRY, QUEST_STATE_ACTIVE
	questadded QUEST_REAL_CLEFAIRY
	setvar VAR_0x8005, QUEST_REAL_CLEFAIRY
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

RealClefairy_EventScript_Refused::
	msgbox RealClefairy_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RealClefairy_EventScript_Wait::
	setvar VAR_0x8005, QUEST_REAL_CLEFAIRY
	call SideShow_EventScript_RandomizerHint
	msgbox RealClefairy_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, RealClefairy_EventScript_Wrong
	msgbox RealClefairy_Text_Thanks, MSGBOX_DEFAULT
RealClefairy_EventScript_Prize::
	msgbox RealClefairy_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_REAL_CLEFAIRY, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

RealClefairy_EventScript_Wrong::
	msgbox RealClefairy_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RealClefairy_EventScript_Done::
	msgbox RealClefairy_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

RealClefairy_Text_Ask:
	.string "Oh… It's you…\p"
	.string "The POKé DOLL is back with its owner…\n"
	.string "That's good… Really…\p"
	.string "It's just… so quiet here without it…\p"
	.string "I love CLEFAIRY more than anything…\n"
	.string "But I've never seen a real one…\l"
	.string "Not even once…\p"
	.string "Would you… show me one…?$"

RealClefairy_Text_Refused:
	.string "Okay… I'm used to being alone by now…$"

RealClefairy_Text_Wait:
	.string "I hear a noise, and I turn around…\n"
	.string "But it's never a CLEFAIRY…\p"
	.string "Do you… have one with you…?$"

RealClefairy_Text_Wrong:
	.string "Is that…?! Could it really be…?!\p"
	.string "…Oh…\p"
	.string "No… It isn't a CLEFAIRY…$"

RealClefairy_Text_Thanks:
	.string "It's… It's…\p"
	.string "It's a CLEFAIRY! A REAL one!\p"
	.string "It's waggling its finger!\n"
	.string "Just like I always dreamed!\p"
	.string "I'm not crying! …Yes, I am!\n"
	.string "I'm so happy that I can't stop!$"

RealClefairy_Text_Prize:
	.string "Please, take this! I kept it for the\n"
	.string "day I'd meet one!$"

RealClefairy_Text_Done:
	.string "Hi, hi! What a wonderful day!\p"
	.string "I'm getting ready for MT. MOON!\p"
	.string "I'm going to make friends with a\n"
	.string "CLEFAIRY, and this time I know that\l"
	.string "I can do it!$"

@ ---- Mahogany Town ----

MahoganyTown_House1_EventScript_Boy::
	lock
	faceplayer
Presents_EventScript_Start::
	deliverygoto QUEST_PRESENTS, DELIVERY_STATE_ACTIVE, Presents_EventScript_Wait
	deliverygoto QUEST_PRESENTS, DELIVERY_STATE_READY, Presents_EventScript_Wait
	deliverygoto QUEST_PRESENTS, DELIVERY_STATE_REWARD, Presents_EventScript_Prize
	deliverygoto QUEST_PRESENTS, DELIVERY_STATE_DONE, Presents_EventScript_Done
	msgbox Presents_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Presents_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_PRESENTS, QUEST_STATE_ACTIVE
	questadded QUEST_PRESENTS
	setvar VAR_0x8005, QUEST_PRESENTS
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

Presents_EventScript_Refused::
	msgbox Presents_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Presents_EventScript_Wait::
	setvar VAR_0x8005, QUEST_PRESENTS
	call SideShow_EventScript_RandomizerHint
	msgbox Presents_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, Presents_EventScript_Wrong
	msgbox Presents_Text_Thanks, MSGBOX_DEFAULT
Presents_EventScript_Prize::
	msgbox Presents_Text_Prize, MSGBOX_DEFAULT
	giveegg SPECIES_SMOOCHUM
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Presents_EventScript_NoRoom
	questlog QUEST_LOG_SET_STATE, QUEST_PRESENTS, QUEST_STATE_COMPLETED
	call SideDelivery_EventScript_EggReceived
	goto SideDelivery_EventScript_End

Presents_EventScript_NoRoom::
	msgbox Presents_Text_NoRoom, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Presents_EventScript_Wrong::
	msgbox Presents_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Presents_EventScript_Done::
	msgbox Presents_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

Presents_Text_Ask:
	.string "Hi! I wrote a letter!\p"
	.string "To DELIBIRD! I want a present!\p"
	.string "But DELIBIRD didn't come.\n"
	.string "Maybe it got lost in the ICE PATH.\p"
	.string "It's dark there at night.\n"
	.string "I can't go. I'm little.\p"
	.string "Can you bring DELIBIRD here?$"

Presents_Text_Refused:
	.string "Oh… Okay…$"

Presents_Text_Wait:
	.string "I'm waiting right here.\n"
	.string "DELIBIRD will come. I know it.\p"
	.string "Is it with you?$"

Presents_Text_Wrong:
	.string "No. That's not DELIBIRD.\p"
	.string "DELIBIRD has a bag. For presents.\n"
	.string "That one has no presents…$"

Presents_Text_Thanks:
	.string "DELIBIRD! DELIBIRD! It came!\n"
	.string "It has the bag! Look! Look!\p"
	.string "It's giving me something!\n"
	.string "Two presents! One is for me…\p"
	.string "…And one is for you!$"

Presents_Text_Prize:
	.string "This one is yours! It's an EGG!\n"
	.string "It's moving a little!$"

Presents_Text_NoRoom:
	.string "No room? That's okay!\n"
	.string "I'll keep it warm for you!$"

Presents_Text_Done:
	.string "Best day ever!\p"
	.string "I'm writing a new letter!\n"
	.string "It says “Thank you, DELIBIRD!”$"

@ ---- The Copycat, Saffron City (after her doll) ----
@
@ She speaks as the player in every line but the request and the prize. The old
@ mimicking (SaffronCity_CopyCatsHouse_2F) comes first, then the request.

OriginalCopy_EventScript_Ask::
	lock
	faceplayer
	msgbox OriginalCopy_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OriginalCopy_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_ORIGINAL_COPY, QUEST_STATE_ACTIVE
	questadded QUEST_ORIGINAL_COPY
	setvar VAR_0x8005, QUEST_ORIGINAL_COPY
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

OriginalCopy_EventScript_Refused::
	closemessage
	call OriginalCopy_EventScript_BecomePlayer
	msgbox OriginalCopy_Text_Refused, MSGBOX_DEFAULT
	goto OriginalCopy_EventScript_End

OriginalCopy_EventScript_Wait::
	setvar VAR_0x8005, QUEST_ORIGINAL_COPY
	call SideShow_EventScript_RandomizerHint
	closemessage
	call OriginalCopy_EventScript_BecomePlayer
	msgbox OriginalCopy_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OriginalCopy_EventScript_End
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, OriginalCopy_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, OriginalCopy_EventScript_Wrong
	call OriginalCopy_EventScript_BecomeCopycat
	call OriginalCopy_EventScript_Scene
	msgbox OriginalCopy_Text_Thanks, MSGBOX_DEFAULT
OriginalCopy_EventScript_Prize::
	msgbox OriginalCopy_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_POWDER
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_ORIGINAL_COPY, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

OriginalCopy_EventScript_Wrong::
	msgbox OriginalCopy_Text_Wrong, MSGBOX_DEFAULT
OriginalCopy_EventScript_End::
	closemessage
	call OriginalCopy_EventScript_BecomeCopycat
	release
	end

OriginalCopy_EventScript_Done::
	call OriginalCopy_EventScript_BecomePlayer
	msgbox OriginalCopy_Text_Done, MSGBOX_DEFAULT
	goto OriginalCopy_EventScript_End

@ The DITTO comes out next to her. She turns into the player and it into the
@ player's POKéMON; everybody looks around, puzzled, and then back to normal.
OriginalCopy_EventScript_Scene::
	special SideShow_PrepareCopycat
	setobjectxyperm LOCALID_COPYCAT_DITTO, VAR_0x8008, VAR_0x8009
	setobjectxyperm LOCALID_COPYCAT_DITTO_COPY, VAR_0x8008, VAR_0x8009
	playse SE_BALL_OPEN
	clearflag FLAG_TEMP_4
	addobject LOCALID_COPYCAT_DITTO
	playmoncry SPECIES_DITTO, CRY_MODE_NORMAL
	waitmoncry
	applymovement2 LOCALID_COPYCAT, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	applymovement2 LOCALID_COPYCAT_DITTO, GoldenrodCity_RadioTower_5F_Movement_Spin
	call OriginalCopy_EventScript_BecomePlayer
	waitmovement LOCALID_COPYCAT_DITTO
	playse SE_M_MINIMIZE
	removeobject LOCALID_COPYCAT_DITTO
	clearflag FLAG_TEMP_5
	addobject LOCALID_COPYCAT_DITTO_COPY
	delay 40
	applymovement2 OBJ_EVENT_ID_PLAYER, OriginalCopy_Movement_Puzzled
	applymovement2 LOCALID_GOLD, OriginalCopy_Movement_Puzzled
	applymovement2 LOCALID_KRIS, OriginalCopy_Movement_Puzzled
	applymovement2 OBJ_EVENT_ID_FOLLOWER, OriginalCopy_Movement_Puzzled
	applymovement2 LOCALID_COPYCAT_DITTO_COPY, OriginalCopy_Movement_Puzzled
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_COPYCAT_DITTO_COPY
	call SideDelivery_EventScript_RestoreFacing
	delay 30
	applymovement2 LOCALID_COPYCAT_DITTO_COPY, GoldenrodCity_RadioTower_5F_Movement_Spin
	call OriginalCopy_EventScript_BecomeCopycat
	waitmovement LOCALID_COPYCAT_DITTO_COPY
	playse SE_M_MINIMIZE
	removeobject LOCALID_COPYCAT_DITTO_COPY
	clearflag FLAG_TEMP_4
	addobject LOCALID_COPYCAT_DITTO
	delay 40
	playse SE_BALL_OPEN
	removeobject LOCALID_COPYCAT_DITTO
	delay 20
	return

@ applymovement2: the plain one sends the follower back into its Ball.
OriginalCopy_EventScript_BecomePlayer::
	applymovement2 LOCALID_COPYCAT, GoldenrodCity_RadioTower_5F_Movement_Spin
	waitmovement LOCALID_COPYCAT
	removeobject LOCALID_COPYCAT
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, OriginalCopy_EventScript_BecomeKris
	clearflag FLAG_TEMP_3
	addobject LOCALID_GOLD
	applymovement2 LOCALID_GOLD, OriginalCopy_Movement_SpinToPlayer
	waitmovement LOCALID_GOLD
	return

OriginalCopy_EventScript_BecomeKris::
	clearflag FLAG_TEMP_2
	addobject LOCALID_KRIS
	applymovement2 LOCALID_KRIS, OriginalCopy_Movement_SpinToPlayer
	waitmovement LOCALID_KRIS
	return

OriginalCopy_EventScript_BecomeCopycat::
	applymovement2 LOCALID_GOLD, GoldenrodCity_RadioTower_5F_Movement_Spin
	applymovement2 LOCALID_KRIS, GoldenrodCity_RadioTower_5F_Movement_Spin
	waitmovement LOCALID_GOLD
	waitmovement LOCALID_KRIS
	removeobject LOCALID_GOLD
	removeobject LOCALID_KRIS
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	clearflag FLAG_TEMP_1
	addobject LOCALID_COPYCAT
	applymovement2 LOCALID_COPYCAT, OriginalCopy_Movement_SpinToPlayer
	waitmovement LOCALID_COPYCAT
	return

OriginalCopy_Movement_SpinToPlayer:
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	face_player
	step_end

OriginalCopy_Movement_Puzzled:
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_down
	emote_question_mark
	delay_16
	delay_16
	delay_16
	step_end

OriginalCopy_Text_Ask:
	.string "Hey! I can copy anyone!\n"
	.string "Nobody in KANTO is better than me!\p"
	.string "But people keep talking about a\n"
	.string "POKéMON called DITTO…\p"
	.string "They say that it can copy ANYTHING.\n"
	.string "Is it better than ME?!\p"
	.string "I have to see it with my own eyes!\n"
	.string "Will you show me one?$"

OriginalCopy_Text_Refused:
	.string "{PLAYER}: No, sorry! I'm way too busy\n"
	.string "being {PLAYER}!$"

OriginalCopy_Text_Wait:
	.string "{PLAYER}: Don't worry, COPYCAT!\n"
	.string "I'll show you a DITTO in no time!\p"
	.string "{PLAYER}: Do I have one with me?\n"
	.string "Let me check…$"

OriginalCopy_Text_Wrong:
	.string "{PLAYER}: Ta-da! Here's my DITTO!\p"
	.string "{PLAYER}: …Huh? That's not a DITTO?\n"
	.string "Oops!$"

OriginalCopy_Text_Thanks:
	.string "…Wow! It copied everything, even the\n"
	.string "puzzled look!\p"
	.string "Okay, I admit it: DITTO is good.\n"
	.string "But I do the voice, too!$"

OriginalCopy_Text_Prize:
	.string "This is for your DITTO.\n"
	.string "It'll be even quicker now!$"

OriginalCopy_Text_Done:
	.string "{PLAYER}: Thanks for showing me DITTO!\n"
	.string "I learned so much!\p"
	.string "{PLAYER}: From now on I'll practice\n"
	.string "even harder! Just you wait!$"
