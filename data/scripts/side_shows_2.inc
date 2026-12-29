@ Side quests 2 (docs/plans/side-quests-2.md): A Shining Memory, Stubborn
@ Magikarp, A Mighty Flash (GuidingLight_* here), Contest Star. "Show me a Pokémon"
@ with a condition of their own (CheckShownMon, src/side_deliveries.c). Dialogues:
@ the owner of the project's, in Italian, but for those marked "added".

@ ---- A Shining Memory: National Park ----

ShiningMemory_EventScript_Photographer::
	lock
	faceplayer
	setspeaker ShiningMemory_Text_Name
	deliverygoto QUEST_SHINING_MEMORY, DELIVERY_STATE_ACTIVE, ShiningMemory_EventScript_Wait
	deliverygoto QUEST_SHINING_MEMORY, DELIVERY_STATE_READY, ShiningMemory_EventScript_Wait
	deliverygoto QUEST_SHINING_MEMORY, DELIVERY_STATE_REWARD, ShiningMemory_EventScript_Prize
	deliverygoto QUEST_SHINING_MEMORY, DELIVERY_STATE_DONE, ShiningMemory_EventScript_Done
	msgbox ShiningMemory_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ShiningMemory_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_SHINING_MEMORY, QUEST_STATE_ACTIVE
	questadded QUEST_SHINING_MEMORY
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_Refused::
	msgbox ShiningMemory_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_Wait::
	msgbox ShiningMemory_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	setvar VAR_0x8005, QUEST_SHINING_MEMORY
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, ShiningMemory_EventScript_Plain
	goto_if_eq VAR_RESULT, SIDE_SHOW_GYARADOS, ShiningMemory_EventScript_Gyarados
	goto_if_eq VAR_RESULT, SIDE_SHOW_NOT_CAUGHT, ShiningMemory_EventScript_NotCaught
	msgbox ShiningMemory_Text_Pose, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	fadescreen FADE_TO_WHITE
	delay 10
	fadescreen FADE_FROM_WHITE
	msgbox ShiningMemory_Text_Shot, MSGBOX_DEFAULT
ShiningMemory_EventScript_Prize::
	msgbox ShiningMemory_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_SHINING_MEMORY, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_Plain::
	msgbox ShiningMemory_Text_Plain, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_Gyarados::
	msgbox ShiningMemory_Text_Gyarados, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_NotCaught::
	msgbox ShiningMemory_Text_NotCaught, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ShiningMemory_EventScript_Done::
	msgbox ShiningMemory_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ShiningMemory_Text_Name:
	.string "PHOTOGRAPHER$"

ShiningMemory_Text_Ask:
	.string "Hi, TRAINER! I'm trying to take the\n"
	.string "most important photo of my life.\p"
	.string "I'm looking for a shiny POKéMON!\n"
	.string "Have you ever caught one?\p"
	.string "If it's in your party, would you let\n"
	.string "me take its picture?\p"
	.string "As long as it isn't a GYARADOS:\n"
	.string "I already have that one! So?$"

ShiningMemory_Text_Refused:
	.string "Oh, okay. Never mind.$"

ShiningMemory_Text_Wait:
	.string "I'm ready! If you find a shiny one,\n"
	.string "come straight to me!\p"
	.string "Do you have one with you?$"

ShiningMemory_Text_Plain:
	.string "It's a really beautiful POKéMON,\n"
	.string "but it's not shiny!$"

@ Added.
ShiningMemory_Text_Gyarados:
	.string "Whoa, what a color!\p"
	.string "…But it's a GYARADOS. I was at the\n"
	.string "LAKE OF RAGE too, you know?\p"
	.string "I have a whole album of that one.\n"
	.string "Show me another!$"

@ Added.
ShiningMemory_Text_NotCaught:
	.string "How it shines!\p"
	.string "But you didn't catch this one: it\n"
	.string "came to you as an Egg or a gift.\p"
	.string "I want the photo to tell of the\n"
	.string "moment you met it in the wild, when\l"
	.string "you couldn't believe your eyes!$"

@ Added.
ShiningMemory_Text_Pose:
	.string "…It's real. It's really shiny!\p"
	.string "Nobody move! Look over here…\n"
	.string "Three… two… one…$"

@ Added.
ShiningMemory_Text_Shot:
	.string "Got it! Look at that light!\p"
	.string "This is it. This is the photo I've\n"
	.string "been chasing all my life.$"

@ Added.
ShiningMemory_Text_Prize:
	.string "Take this: it shines too, even if\n"
	.string "not as much as your POKéMON!$"

@ Added.
ShiningMemory_Text_Done:
	.string "I hung the photo over my desk.\p"
	.string "Every time I look at it I want to go\n"
	.string "out and wait in the tall grass\l"
	.string "again. Thank you, {PLAYER}!$"

@ ---- Stubborn Magikarp: Lake of Rage ----

StubbornMagikarp_EventScript_Fisherman::
	lock
	faceplayer
	deliverygoto QUEST_MAGIKARP, DELIVERY_STATE_ACTIVE, StubbornMagikarp_EventScript_Wait
	deliverygoto QUEST_MAGIKARP, DELIVERY_STATE_READY, StubbornMagikarp_EventScript_Wait
	deliverygoto QUEST_MAGIKARP, DELIVERY_STATE_REWARD, StubbornMagikarp_EventScript_Prize
	deliverygoto QUEST_MAGIKARP, DELIVERY_STATE_DONE, StubbornMagikarp_EventScript_Done
	msgbox StubbornMagikarp_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StubbornMagikarp_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_MAGIKARP, QUEST_STATE_ACTIVE
	questadded QUEST_MAGIKARP
	setvar VAR_0x8005, QUEST_MAGIKARP
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

StubbornMagikarp_EventScript_Refused::
	msgbox StubbornMagikarp_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

StubbornMagikarp_EventScript_Wait::
	setvar VAR_0x8005, QUEST_MAGIKARP
	call SideShow_EventScript_RandomizerHint
	msgbox StubbornMagikarp_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	setvar VAR_0x8005, QUEST_MAGIKARP
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, StubbornMagikarp_EventScript_Wrong
	goto_if_eq VAR_RESULT, SIDE_SHOW_LOW_LEVEL, StubbornMagikarp_EventScript_Small
	msgbox StubbornMagikarp_Text_Thanks, MSGBOX_DEFAULT
StubbornMagikarp_EventScript_Prize::
	msgbox StubbornMagikarp_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_MAGIKARP, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

StubbornMagikarp_EventScript_Wrong::
	msgbox StubbornMagikarp_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

StubbornMagikarp_EventScript_Small::
	msgbox StubbornMagikarp_Text_Small, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

StubbornMagikarp_EventScript_Done::
	msgbox StubbornMagikarp_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ Added.
StubbornMagikarp_Text_Ask:
	.string "Everybody comes to this lake for\n"
	.string "the GYARADOS. GYARADOS here,\l"
	.string "GYARADOS there…\p"
	.string "And MAGIKARP? “It only splashes”,\n"
	.string "they say, and they laugh!\p"
	.string "But I say that a MAGIKARP can become\n"
	.string "strong and still be a MAGIKARP.\l"
	.string "All it takes is being stubborn!\p"
	.string "Show me one at Lv. 50 or more that\n"
	.string "never evolved. Will you?$"

@ Added.
StubbornMagikarp_Text_Refused:
	.string "You too, huh? Go on, laugh.\n"
	.string "MAGIKARP and I are used to it.$"

@ Added.
StubbornMagikarp_Text_Wait:
	.string "Remember: Lv. 50 or more, and still\n"
	.string "a MAGIKARP. Don't give in at Lv. 20!\p"
	.string "Is it here with you?$"

@ Added.
StubbornMagikarp_Text_Wrong:
	.string "Hmm, no. That's not a MAGIKARP.\n"
	.string "Believe me, I'd know one anywhere.$"

@ Added.
StubbornMagikarp_Text_Small:
	.string "Ah, what a splash! But it's not at\n"
	.string "Lv. 50 yet.\p"
	.string "Don't stop now. It has a stubborn\n"
	.string "look in its eyes: I like it!$"

@ Added.
StubbornMagikarp_Text_Thanks:
	.string "Look at those scales! Look at that\n"
	.string "stare!\p"
	.string "It could have become a GYARADOS who\n"
	.string "knows how many times, and every time\l"
	.string "it said no!$"

@ Added.
StubbornMagikarp_Text_Prize:
	.string "I've kept these for a champion like\n"
	.string "this one. You've both earned them!$"

@ Added.
StubbornMagikarp_Text_Done:
	.string "I told the others about your\n"
	.string "MAGIKARP. Nobody's laughing now.\p"
	.string "Mine is at Lv. 12. We're in no\n"
	.string "hurry!$"

@ ---- Guiding Light: Olivine Lighthouse, once Amphy is well ----

GuidingLight_EventScript_Start::
	deliverygoto QUEST_GUIDING_LIGHT, DELIVERY_STATE_ACTIVE, GuidingLight_EventScript_Wait
	deliverygoto QUEST_GUIDING_LIGHT, DELIVERY_STATE_READY, GuidingLight_EventScript_Wait
	deliverygoto QUEST_GUIDING_LIGHT, DELIVERY_STATE_REWARD, GuidingLight_EventScript_Prize
	deliverygoto QUEST_GUIDING_LIGHT, DELIVERY_STATE_DONE, GuidingLight_EventScript_Done
	msgbox GuidingLight_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GuidingLight_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_GUIDING_LIGHT, QUEST_STATE_ACTIVE
	questadded QUEST_GUIDING_LIGHT
	setvar VAR_0x8005, QUEST_GUIDING_LIGHT
	call SideShow_EventScript_RandomizerHint
	goto SideDelivery_EventScript_End

GuidingLight_EventScript_Refused::
	msgbox GuidingLight_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

GuidingLight_EventScript_Wait::
	setvar VAR_0x8005, QUEST_GUIDING_LIGHT
	call SideShow_EventScript_RandomizerHint
	msgbox GuidingLight_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	setvar VAR_0x8005, QUEST_GUIDING_LIGHT
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, GuidingLight_EventScript_Wrong
	goto_if_eq VAR_RESULT, SIDE_SHOW_NOT_RAISED, GuidingLight_EventScript_NotRaised
	msgbox GuidingLight_Text_Show, MSGBOX_DEFAULT
	closemessage
	@ It comes out next to him, and lights up the whole room.
	hidefollower
	special SideShow_PrepareFlash
	setobjectxyperm LOCALID_LIGHTHOUSE_SHOWN_MON, VAR_0x8008, VAR_0x8009
	clearflag FLAG_TEMP_1
	playse SE_BALL_OPEN
	addobject LOCALID_LIGHTHOUSE_SHOWN_MON
	delay 20
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	applymovement2 LOCALID_LIGHTHOUSE_SHOWN_MON, GuidingLight_Movement_Charges
	waitmovement LOCALID_LIGHTHOUSE_SHOWN_MON
	waitmoncry
	playse SE_M_THUNDERBOLT2
	fadescreen FADE_TO_WHITE
	delay 10
	fadescreen FADE_FROM_WHITE
	waitse
	msgbox GuidingLight_Text_Thanks, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_LIGHTHOUSE_SHOWN_MON
	delay 20
GuidingLight_EventScript_Prize::
	msgbox GuidingLight_Text_Prize, MSGBOX_DEFAULT
	giveitem ITEM_MAGNET
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_GUIDING_LIGHT, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

GuidingLight_EventScript_Wrong::
	msgbox GuidingLight_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

GuidingLight_EventScript_NotRaised::
	msgbox GuidingLight_Text_NotRaised, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

GuidingLight_EventScript_Done::
	msgbox GuidingLight_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

GuidingLight_Movement_Charges:
	jump_in_place_down
	jump_in_place_down
	face_down
	delay_16
	step_end

GuidingLight_Text_Ask:
	.string "Hey TRAINER, got a moment? Things\n"
	.string "got really rough with AMPHY sick.\p"
	.string "I want to know if an AMPHAROS raised\n"
	.string "from a MAREEP can shine as bright\l"
	.string "as our AMPHY.\p"
	.string "Feel like giving me a hand? Just so\n"
	.string "we have a spare light bulb. Ha ha\l"
	.string "ha ha!$"

GuidingLight_Text_Refused:
	.string "Oh, okay. I'll look for somebody\n"
	.string "else willing to help us.$"

@ The last line is added: this box asks yes or no.
GuidingLight_Text_Wait:
	.string "I want to see a MAREEP that evolved\n"
	.string "into AMPHAROS.\p"
	.string "Not an AMPHAROS caught as one! Only\n"
	.string "one that evolved from a FLAAFFY you\l"
	.string "caught, or from a MAREEP. Got it?\p"
	.string "So, have you got one with you?$"

GuidingLight_Text_Wrong:
	.string "No, that POKéMON could never make as\n"
	.string "much light as AMPHY.$"

GuidingLight_Text_NotRaised:
	.string "I want to see a MAREEP that evolved\n"
	.string "into AMPHAROS.\p"
	.string "Not an AMPHAROS caught as an\n"
	.string "AMPHAROS. Got it?$"

GuidingLight_Text_Show:
	.string "There, that's just what I meant!\n"
	.string "Shall we see?$"

GuidingLight_Text_Thanks:
	.string "Yes, that's plenty of light.\p"
	.string "Now we know what to do, and we can\n"
	.string "give our AMPHY some rest.$"

@ Added.
GuidingLight_Text_Prize:
	.string "Here, a gift from us sailors. It\n"
	.string "used to sit next to our compass…\l"
	.string "We kept ending up in the wrong port!$"

GuidingLight_Text_Done:
	.string "Now we can all rest easier. Even\n"
	.string "JASMINE and AMPHY!$"

@ ---- Contest Star: Contest lobby, Viridian City ----
@ The scarf is that of the category the ribbon is from (VAR_0x8008).

ContestStar_EventScript_Judge::
	lock
	faceplayer
	setspeaker ContestStar_Text_Name
	deliverygoto QUEST_CONTEST_STAR, DELIVERY_STATE_ACTIVE, ContestStar_EventScript_Wait
	deliverygoto QUEST_CONTEST_STAR, DELIVERY_STATE_READY, ContestStar_EventScript_Wait
	deliverygoto QUEST_CONTEST_STAR, DELIVERY_STATE_DONE, ContestStar_EventScript_Done
	deliverygoto QUEST_CONTEST_STAR, DELIVERY_STATE_LOCKED, ContestStar_EventScript_Locked
	msgbox ContestStar_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ContestStar_EventScript_Refused
	questlog QUEST_LOG_SET_STATE, QUEST_CONTEST_STAR, QUEST_STATE_ACTIVE
	questadded QUEST_CONTEST_STAR
	goto SideDelivery_EventScript_End

ContestStar_EventScript_Locked::
	msgbox ContestStar_Text_Locked, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ContestStar_EventScript_Refused::
	msgbox ContestStar_Text_Refused, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ContestStar_EventScript_Wait::
	msgbox ContestStar_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SideDelivery_EventScript_End
	setvar VAR_0x8005, QUEST_CONTEST_STAR
	call SideShow_EventScript_Choose
	goto_if_eq VAR_RESULT, SIDE_SHOW_CANCELED, SideDelivery_EventScript_End
	goto_if_eq VAR_RESULT, SIDE_SHOW_WRONG, ContestStar_EventScript_Wrong
	msgbox ContestStar_Text_Thanks, MSGBOX_DEFAULT
ContestStar_EventScript_Prize::
	msgbox ContestStar_Text_Prize, MSGBOX_DEFAULT
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, SideDelivery_EventScript_BagFull
	questlog QUEST_LOG_SET_STATE, QUEST_CONTEST_STAR, QUEST_STATE_COMPLETED
	goto SideDelivery_EventScript_End

ContestStar_EventScript_Wrong::
	msgbox ContestStar_Text_Wrong, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

ContestStar_EventScript_Done::
	msgbox ContestStar_Text_Done, MSGBOX_DEFAULT
	goto SideDelivery_EventScript_End

@ Added.
ContestStar_Text_Name:
	.string "JUDGE$"

@ Added.
ContestStar_Text_Locked:
	.string "Good day. I judge the CONTESTS held\n"
	.string "in this hall.\p"
	.string "There's a lady here who doesn't know\n"
	.string "how to start. Lend her a hand, then\l"
	.string "we'll talk about stars.$"

@ Added.
ContestStar_Text_Ask:
	.string "Good day. I judge the CONTESTS held\n"
	.string "in this hall.\p"
	.string "I've seen hundreds of POKéMON on that\n"
	.string "stage. Do you know how many I still\l"
	.string "remember? The stars. Only those.\p"
	.string "I'm looking for the next one: a\n"
	.string "POKéMON with a ribbon won right here,\l"
	.string "in a CONTEST.\p"
	.string "Do you think you can show me one?$"

@ Added.
ContestStar_Text_Refused:
	.string "A pity. The stage is always open,\n"
	.string "should you change your mind.$"

@ Added.
ContestStar_Text_Wait:
	.string "Any category and any rank will do,\n"
	.string "as long as the ribbon was won in a\l"
	.string "CONTEST.\p"
	.string "Is your star here with you?$"

@ Added.
ContestStar_Text_Wrong:
	.string "Charming. But I see no CONTEST ribbon\n"
	.string "on it.\p"
	.string "Sign up at the counter, and let the\n"
	.string "audience decide!$"

@ Added.
ContestStar_Text_Thanks:
	.string "That ribbon… And look how it carries\n"
	.string "itself!\p"
	.string "Yes. This one I will remember.$"

@ Added.
ContestStar_Text_Prize:
	.string "A star needs the right costume. This\n"
	.string "is the SCARF for its category.$"

@ Added.
ContestStar_Text_Done:
	.string "I wrote down your POKéMON's name in\n"
	.string "my notebook.\p"
	.string "It's a very short list, you know.$"
