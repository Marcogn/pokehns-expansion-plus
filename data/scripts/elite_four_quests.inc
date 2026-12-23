@ The quests of the old Elite Four (docs/plans/elite-four-quests.md): somebody
@ tells a story, somebody else has a keepsake, and its owner waits for it with
@ the team of the first League and an Egg. State and conditions:
@ src/elite_four_quests.c. The scripts of the maps jump here with e4questgoto,
@ with the player already locked and the speaker facing them; every script below
@ ends the conversation itself.

EliteFour_EventScript_End::
	closemessage
	release
	end

EliteFour_EventScript_NoRoomForItem::
	msgbox EliteFour_Text_NoRoomForItem, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

@ VAR_0x8004: the keepsake, taken from the Bag.
EliteFour_EventScript_HandOver::
	speakeroff
	call Common_EventScript_PlayerHandedOverTheItem
	speakeron
	return

@ VAR_0x8004: the quest. VAR_RESULT: MON_CANT_GIVE if there was no room.
EliteFour_EventScript_GiveEgg::
	special EliteFour_GiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, EliteFour_EventScript_GiveEggEnd
	copyvar VAR_0x8006, VAR_RESULT
	speakeroff
	playfanfare MUS_OBTAIN_ITEM
	message EliteFour_Text_EggReceived
	waitmessage
	waitfanfare
	call_if_eq VAR_0x8006, MON_GIVEN_TO_PC, EliteFour_EventScript_EggToPC
	speakeron
	copyvar VAR_RESULT, VAR_0x8006
EliteFour_EventScript_GiveEggEnd::
	return

EliteFour_EventScript_EggToPC::
	msgbox EliteFour_Text_EggToPC, MSGBOX_DEFAULT
	return

@ ---- Who tells the story ----

FuchsiaCity_EventScript_EliteFourFisherman::
	lock
	faceplayer
	e4questgoto E4_LORELEI, E4_STATE_LOCKED, EliteFour_EventScript_FishermanBefore
	e4questgoto E4_LORELEI, E4_STATE_DONE, EliteFour_EventScript_FishermanDone
	e4questgoto E4_LORELEI, E4_STATE_NEW, EliteFour_EventScript_FishermanStory
	msgbox EliteFour_Text_FishermanAfter, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_FishermanBefore::
	msgbox EliteFour_Text_FishermanBefore, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_FishermanDone::
	msgbox EliteFour_Text_FishermanDone, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_FishermanStory::
	msgbox EliteFour_Text_FishermanStory, MSGBOX_DEFAULT
	setflag FLAG_E4_STARTED(E4_LORELEI)
	questadded QUEST_E4_LORELEI
	goto EliteFour_EventScript_End

EliteFour_EventScript_OakStory::
	setspeaker SP_NAME_OAK
	msgbox EliteFour_Text_OakStory, MSGBOX_DEFAULT
	setflag FLAG_E4_STARTED(E4_AGATHA)
	questadded QUEST_E4_AGATHA
	goto EliteFour_EventScript_End

SaffronCity_FightingDojo_EventScript_EliteFourMaster::
	lock
	faceplayer
	setspeaker EliteFour_Text_DojoMasterName
	e4questgoto E4_BRUNO, E4_STATE_LOCKED, EliteFour_EventScript_MasterBefore
	e4questgoto E4_BRUNO, E4_STATE_NEW, EliteFour_EventScript_MasterStory
	e4questgoto E4_BRUNO, E4_STATE_STARTED, EliteFour_EventScript_MasterAfter
	e4questgoto E4_BRUNO, E4_STATE_DONE, EliteFour_EventScript_MasterDone
	msgbox EliteFour_Text_MasterItem, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_MasterBefore::
	msgbox EliteFour_Text_MasterBefore, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_MasterAfter::
	msgbox EliteFour_Text_MasterAfter, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_MasterDone::
	msgbox EliteFour_Text_MasterDone, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_MasterStory::
	msgbox EliteFour_Text_MasterStory, MSGBOX_DEFAULT
	setflag FLAG_E4_STARTED(E4_BRUNO)
	questadded QUEST_E4_BRUNO
	goto EliteFour_EventScript_End

EliteFour_EventScript_ClairStory::
	setspeaker SP_NAME_CLAIR
	msgbox EliteFour_Text_ClairStory, MSGBOX_DEFAULT
	setflag FLAG_E4_STARTED(E4_LANCE)
	questadded QUEST_E4_LANCE
	goto EliteFour_EventScript_End

@ ---- Who has the keepsake ----

EliteFour_EventScript_FujiStory::
	msgbox EliteFour_Text_FujiStory, MSGBOX_DEFAULT
	setflag FLAG_E4_AGATHA_ASKED
	goto EliteFour_EventScript_End

EliteFour_EventScript_FujiWait::
	msgbox EliteFour_Text_FujiWait, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_FujiItem::
	msgbox EliteFour_Text_FujiItem, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_BlaineIce::
	setspeaker SP_NAME_BLAINE
	msgbox EliteFour_Text_BlaineIce, MSGBOX_DEFAULT
	giveitem ITEM_UNMELTING_ICE
	goto_if_eq VAR_RESULT, FALSE, EliteFour_EventScript_NoRoomForItem
	setflag FLAG_E4_ITEM(E4_LORELEI)
	msgbox EliteFour_Text_BlaineIceAfter, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_GrampsTag::
	msgbox EliteFour_Text_GrampsTag, MSGBOX_DEFAULT
	giveitem ITEM_GRAVE_TAG
	goto_if_eq VAR_RESULT, FALSE, EliteFour_EventScript_NoRoomForItem
	setflag FLAG_E4_ITEM(E4_AGATHA)
	goto EliteFour_EventScript_End

EliteFour_EventScript_ChuckBelt::
	setspeaker SP_NAME_CHUCK
	msgbox EliteFour_Text_ChuckBelt, MSGBOX_DEFAULT
	giveitem ITEM_WORN_BELT
	goto_if_eq VAR_RESULT, FALSE, EliteFour_EventScript_NoRoomForItem
	setflag FLAG_E4_ITEM(E4_BRUNO)
	goto EliteFour_EventScript_End

EliteFour_EventScript_ElderScale::
	setspeaker DragonsDen_Shrine_Text_ElderName
	msgbox EliteFour_Text_ElderScale, MSGBOX_DEFAULT
	giveitem ITEM_ELDERS_SCALE
	goto_if_eq VAR_RESULT, FALSE, EliteFour_EventScript_NoRoomForItem
	setflag FLAG_E4_ITEM(E4_LANCE)
	msgbox EliteFour_Text_ElderAfter, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_ElderAfter::
	setspeaker DragonsDen_Shrine_Text_ElderName
	msgbox EliteFour_Text_ElderAfter, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

@ ---- Who waits for it ----

SeafoamIslands_B1F_EventScript_Lorelei::
	lock
	faceplayer
	setspeaker SP_NAME_LORELEI
	e4questgoto E4_LORELEI, E4_STATE_WON, EliteFour_EventScript_LoreleiEgg
	e4questgoto E4_LORELEI, E4_STATE_DELIVERED, EliteFour_EventScript_LoreleiAsk
	e4questgoto E4_LORELEI, E4_STATE_DONE, EliteFour_EventScript_LoreleiDone
	msgbox EliteFour_Text_LoreleiMeet, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_UNMELTING_ICE
	call EliteFour_EventScript_HandOver
	setflag FLAG_E4_DELIVERED(E4_LORELEI)
	msgbox EliteFour_Text_LoreleiStory, MSGBOX_DEFAULT
EliteFour_EventScript_LoreleiAsk::
	msgbox EliteFour_Text_LoreleiAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EliteFour_EventScript_LoreleiNo
	closemessage
	trainerbattle_no_intro TRAINER_LORELEI_QUEST_HNS, EliteFour_Text_LoreleiDefeat
	setspeaker SP_NAME_LORELEI
EliteFour_EventScript_LoreleiEgg::
	msgbox EliteFour_Text_LoreleiEgg, MSGBOX_DEFAULT
	setvar VAR_0x8004, E4_LORELEI
	call EliteFour_EventScript_GiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, EliteFour_EventScript_LoreleiNoRoom
EliteFour_EventScript_LoreleiDone::
	msgbox EliteFour_Text_LoreleiDone, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_LoreleiNo::
	msgbox EliteFour_Text_LoreleiNo, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_LoreleiNoRoom::
	msgbox EliteFour_Text_LoreleiNoRoom, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

LavenderTown_SoulHouse_EventScript_Agatha::
	lock
	faceplayer
	setspeaker SP_NAME_AGATHA
	e4questgoto E4_AGATHA, E4_STATE_WON, EliteFour_EventScript_AgathaEgg
	e4questgoto E4_AGATHA, E4_STATE_DELIVERED, EliteFour_EventScript_AgathaAsk
	e4questgoto E4_AGATHA, E4_STATE_DONE, EliteFour_EventScript_AgathaDone
	msgbox EliteFour_Text_AgathaMeet, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_GRAVE_TAG
	call EliteFour_EventScript_HandOver
	setflag FLAG_E4_DELIVERED(E4_AGATHA)
	msgbox EliteFour_Text_AgathaStory, MSGBOX_DEFAULT
EliteFour_EventScript_AgathaAsk::
	msgbox EliteFour_Text_AgathaAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EliteFour_EventScript_AgathaNo
	closemessage
	trainerbattle_no_intro TRAINER_AGATHA_QUEST_HNS, EliteFour_Text_AgathaDefeat
	setspeaker SP_NAME_AGATHA
EliteFour_EventScript_AgathaEgg::
	msgbox EliteFour_Text_AgathaEgg, MSGBOX_DEFAULT
	setvar VAR_0x8004, E4_AGATHA
	call EliteFour_EventScript_GiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, EliteFour_EventScript_AgathaNoRoom
EliteFour_EventScript_AgathaDone::
	msgbox EliteFour_Text_AgathaDone, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_AgathaNo::
	msgbox EliteFour_Text_AgathaNo, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_AgathaNoRoom::
	msgbox EliteFour_Text_AgathaNoRoom, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

SaffronCity_FightingDojo_EventScript_Bruno::
	lock
	faceplayer
	setspeaker SP_NAME_BRUNO
	e4questgoto E4_BRUNO, E4_STATE_WON, EliteFour_EventScript_BrunoEgg
	e4questgoto E4_BRUNO, E4_STATE_DELIVERED, EliteFour_EventScript_BrunoAsk
	msgbox EliteFour_Text_BrunoMeet, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_WORN_BELT
	call EliteFour_EventScript_HandOver
	setflag FLAG_E4_DELIVERED(E4_BRUNO)
	msgbox EliteFour_Text_BrunoStory, MSGBOX_DEFAULT
EliteFour_EventScript_BrunoAsk::
	msgbox EliteFour_Text_BrunoAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EliteFour_EventScript_BrunoNo
	closemessage
	trainerbattle_no_intro TRAINER_BRUNO_QUEST_HNS, EliteFour_Text_BrunoDefeat
	setspeaker SP_NAME_BRUNO
EliteFour_EventScript_BrunoEgg::
	msgbox EliteFour_Text_BrunoEgg, MSGBOX_DEFAULT
	setvar VAR_0x8004, E4_BRUNO
	call EliteFour_EventScript_GiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, EliteFour_EventScript_BrunoNoRoom
	msgbox EliteFour_Text_BrunoLeaves, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_ELITE_FOUR_QUEST
	removeobject LOCALID_FIGHTING_DOJO_BRUNO
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

EliteFour_EventScript_BrunoNo::
	msgbox EliteFour_Text_BrunoNo, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_BrunoNoRoom::
	msgbox EliteFour_Text_BrunoNoRoom, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

DragonsDen_Cavern_EventScript_Lance::
	lock
	faceplayer
	setspeaker SP_NAME_LANCE
	e4questgoto E4_LANCE, E4_STATE_WON, EliteFour_EventScript_LanceEgg
	e4questgoto E4_LANCE, E4_STATE_DELIVERED, EliteFour_EventScript_LanceAsk
	msgbox EliteFour_Text_LanceMeet, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_ELDERS_SCALE
	call EliteFour_EventScript_HandOver
	setflag FLAG_E4_DELIVERED(E4_LANCE)
	msgbox EliteFour_Text_LanceStory, MSGBOX_DEFAULT
	speakeroff
	msgbox EliteFour_Text_LanceThrow, MSGBOX_DEFAULT
	speakeron
EliteFour_EventScript_LanceAsk::
	msgbox EliteFour_Text_LanceAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EliteFour_EventScript_LanceNo
	closemessage
	trainerbattle_no_intro TRAINER_LANCE_QUEST_HNS, EliteFour_Text_LanceDefeat
	setspeaker SP_NAME_LANCE
EliteFour_EventScript_LanceEgg::
	msgbox EliteFour_Text_LanceEgg, MSGBOX_DEFAULT
	setvar VAR_0x8004, E4_LANCE
	call EliteFour_EventScript_GiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, EliteFour_EventScript_LanceNoRoom
	msgbox EliteFour_Text_LanceLeaves, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEMP_ELITE_FOUR_QUEST
	removeobject LOCALID_DRAGONS_DEN_LANCE_QUEST
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

EliteFour_EventScript_LanceNo::
	msgbox EliteFour_Text_LanceNo, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_EventScript_LanceNoRoom::
	msgbox EliteFour_Text_LanceNoRoom, MSGBOX_DEFAULT
	goto EliteFour_EventScript_End

EliteFour_Text_DojoMasterName:
	.string "DOJO MASTER$"

EliteFour_Text_EggReceived:
	.string "{PLAYER} received an EGG!$"

EliteFour_Text_EggToPC:
	.string "There was no room in the party.\n"
	.string "The EGG was sent to the PC.$"

EliteFour_Text_NoRoomForItem:
	.string "Your BAG is full. Make some room\n"
	.string "and come back.$"

EliteFour_Text_FishermanBefore:
	.string "The sea south of here is colder\n"
	.string "than it used to be. Good for fish,\l"
	.string "bad for fingers.$"

EliteFour_Text_FishermanStory:
	.string "All those BADGES! Then you can\n"
	.string "hear a fisherman's story and not\l"
	.string "laugh.\p"
	.string "When I fish at night, I see a\n"
	.string "woman out at sea, all alone.\p"
	.string "She breaks the ice around the\n"
	.string "SEAFOAM ISLANDS, one block after\l"
	.string "another, and drops it in the\l"
	.string "water.\p"
	.string "I asked her why. She only said:\n"
	.string "“They can't find their way home.”\p"
	.string "BLAINE went quiet when I told him.\n"
	.string "Ask him who she is.\p"
	.string "If he isn't on CINNABAR ISLAND,\n"
	.string "he's at the FIGHTING DOJO in\l"
	.string "SAFFRON.$"

EliteFour_Text_FishermanAfter:
	.string "She was out there again last\n"
	.string "night. BLAINE knows who she is. I\l"
	.string "could tell by his face.$"

EliteFour_Text_FishermanDone:
	.string "I heard singing out at sea last\n"
	.string "night. I put my rod down and just\l"
	.string "listened.$"

EliteFour_Text_BlaineIce:
	.string "A woman breaking ice at SEAFOAM?\n"
	.string "So she's still at it…\p"
	.string "That's LORELEI! She was in the\n"
	.string "ELITE FOUR, and nobody was better\l"
	.string "with ICE-type POKéMON!\p"
	.string "When my volcano erupted, it warmed\n"
	.string "the sea. The LAPRAS of SEAFOAM all\l"
	.string "fled.\p"
	.string "She left the LEAGUE to bring them\n"
	.string "back.\p"
	.string "Take her this. It was in the\n"
	.string "crater, and no fire of mine ever\l"
	.string "melted it!\p"
	.string "My volcano owes her that much.$"

EliteFour_Text_BlaineIceAfter:
	.string "She'll be down in the caves of the\n"
	.string "SEAFOAM ISLANDS, where the water\l"
	.string "is deepest.$"

EliteFour_Text_LoreleiMeet:
	.string "Stop there. The ice is thin, and\n"
	.string "you're loud.\p"
	.string "BLAINE sent you? What is that\n"
	.string "you're holding?$"

EliteFour_Text_LoreleiStory:
	.string "It doesn't melt. Not even in my\n"
	.string "hand. With this I can keep the\l"
	.string "whole cave cold.\p"
	.string "I'm LORELEI. People say I must\n"
	.string "have lost, to leave the ELITE\l"
	.string "FOUR. I didn't.\p"
	.string "The sea turned warm and the LAPRAS\n"
	.string "left. Somebody had to cool the\l"
	.string "water and call them, every night.\p"
	.string "This week the first one answered.\n"
	.string "You can see it over there.\p"
	.string "It doesn't trust weak TRAINERS.\n"
	.string "Neither do I.$"

EliteFour_Text_LoreleiAsk:
	.string "Show me what won you all those\n"
	.string "BADGES. Shall we begin?$"

EliteFour_Text_LoreleiNo:
	.string "Take your time. Ice has plenty of\n"
	.string "it.$"

EliteFour_Text_LoreleiDefeat:
	.string "LORELEI: So that is how it feels\n"
	.string "to thaw.$"

EliteFour_Text_LoreleiEgg:
	.string "You didn't hurry. I like that.\p"
	.string "The LAPRAS laid this EGG here, the\n"
	.string "first one since they came home.\p"
	.string "The ones born after the eruption\n"
	.string "have shells of another color. I\l"
	.string "don't know why. The sea doesn't\l"
	.string "explain itself.\p"
	.string "This one should see more than a\n"
	.string "cave. Will you show it the world?$"

EliteFour_Text_LoreleiNoRoom:
	.string "You have no room for the EGG. I'll\n"
	.string "keep it cool until you do.$"

EliteFour_Text_LoreleiDone:
	.string "Two more came in last night. If\n"
	.string "you stay quiet, you can hear them\l"
	.string "sing.$"

EliteFour_Text_OakStory:
	.string "{PLAYER}, have you been to\n"
	.string "LAVENDER TOWN lately?\p"
	.string "An old rival of mine lives there\n"
	.string "now. AGATHA, once of the ELITE\l"
	.string "FOUR.\p"
	.string "We were young together. She was\n"
	.string "tough, and… ahem. Rather\l"
	.string "good-looking.\p"
	.string "She hasn't spoken to me in years.\n"
	.string "She says the POKéDEX made me soft.\p"
	.string "They say she spends her evenings\n"
	.string "at the SOUL HOUSE. MR.FUJI would\l"
	.string "know.\p"
	.string "If you see her, tell her… No.\n"
	.string "Don't say I asked.$"

EliteFour_Text_FujiStory:
	.string "You are looking for AGATHA? She\n"
	.string "comes after dark, when the others\l"
	.string "have gone home.\p"
	.string "She sits by a grave that has no\n"
	.string "name. Nobody else has ever visited\l"
	.string "it.\p"
	.string "The wind took the tag that hung on\n"
	.string "it. She won't admit it, but it\l"
	.string "troubles her.\p"
	.string "An old man here in town picks up\n"
	.string "whatever the wind leaves. Would\l"
	.string "you ask him?$"

EliteFour_Text_FujiWait:
	.string "An old man in town picks up\n"
	.string "whatever the wind leaves. He may\l"
	.string "have found the tag.$"

EliteFour_Text_FujiItem:
	.string "You found it. AGATHA comes here\n"
	.string "after dark. I think you should\l"
	.string "give it to her yourself.$"

EliteFour_Text_GrampsTag:
	.string "This tag? I found it by the fence,\n"
	.string "after a windy night.\p"
	.string "There's no name on it, but I\n"
	.string "couldn't throw it away. It felt as\l"
	.string "if somebody was watching me.\p"
	.string "It's from the SOUL HOUSE? Then\n"
	.string "please, take it back.$"

EliteFour_Text_AgathaMeet:
	.string "A child, at this hour? Hah! And\n"
	.string "not even shaking.\p"
	.string "What's that in your hand?$"

EliteFour_Text_AgathaStory:
	.string "So it came back.\p"
	.string "There's no name on it because\n"
	.string "nobody remembers it. That's why I\l"
	.string "come.\p"
	.string "I'm AGATHA. They say I got too old\n"
	.string "for the LEAGUE. Nonsense!\p"
	.string "I told KAREN: beat my GENGAR, and\n"
	.string "my seat is yours. It took her\l"
	.string "eleven tries.\p"
	.string "I was never so pleased to lose.\p"
	.string "OAK sent you, didn't he? That old\n"
	.string "duff could come himself.$"

EliteFour_Text_AgathaAsk:
	.string "My GENGAR hasn't had a good fright\n"
	.string "in ages. Care to give it one?$"

EliteFour_Text_AgathaNo:
	.string "Afraid of the dark after all? Come\n"
	.string "back when you are bored of it.$"

EliteFour_Text_AgathaDefeat:
	.string "AGATHA: Hah! Now that was a proper\n"
	.string "fright!$"

EliteFour_Text_AgathaEgg:
	.string "KAREN had that same look the night\n"
	.string "she won.\p"
	.string "Here. This EGG turned up among the\n"
	.string "graves one night. No nest, no\l"
	.string "parents.\p"
	.string "A GHOST born of nobody has a color\n"
	.string "of its own. All it needs is\l"
	.string "someone who will remember its\l"
	.string "name.\p"
	.string "That's you, child.$"

EliteFour_Text_AgathaNoRoom:
	.string "No room for one little EGG? Then\n"
	.string "make some. It has waited longer\l"
	.string "than you have.$"

EliteFour_Text_AgathaDone:
	.string "Visit the ones who have nobody. It\n"
	.string "costs you nothing.\p"
	.string "And tell OAK I'm still tougher\n"
	.string "than he is.$"

EliteFour_Text_MasterBefore:
	.string "Bow when you come in, bow when you\n"
	.string "leave. What you do in between is\l"
	.string "up to you.$"

EliteFour_Text_MasterStory:
	.string "You have every BADGE there is.\n"
	.string "Then you will understand this\l"
	.string "story.\p"
	.string "Years ago a boy came to this DOJO\n"
	.string "and lost his first trial in ten\l"
	.string "seconds.\p"
	.string "He was back the next morning, and\n"
	.string "lost. And the next, and the next.\p"
	.string "On the hundredth day he won. He\n"
	.string "bowed and left.\p"
	.string "That boy was BRUNO of the ELITE\n"
	.string "FOUR.\p"
	.string "He trained here with CHUCK of\n"
	.string "CIANWOOD. They swapped belts when\l"
	.string "they parted.\p"
	.string "If BRUNO's belt came back to this\n"
	.string "DOJO, I believe that he would,\l"
	.string "too.$"

EliteFour_Text_MasterAfter:
	.string "CHUCK still has BRUNO's belt, in\n"
	.string "CIANWOOD. He would never throw it\l"
	.string "away.$"

EliteFour_Text_MasterItem:
	.string "That is the belt. And look who is\n"
	.string "standing on our floor.$"

EliteFour_Text_MasterDone:
	.string "He lost again, and he left\n"
	.string "smiling. That is the whole lesson.$"

EliteFour_Text_ChuckBelt:
	.string "WAHAHAH! BRUNO's old belt? Of\n"
	.string "course I have it!\p"
	.string "We swapped them when we left the\n"
	.string "DOJO. He told me: “Give it to\l"
	.string "someone who knows how to lose.”\p"
	.string "You don't lose much, do you? Never\n"
	.string "mind! Someone has to teach him!\p"
	.string "Take it to the DOJO in SAFFRON!$"

EliteFour_Text_BrunoMeet:
	.string "My master said that somebody would\n"
	.string "come.\p"
	.string "That belt…$"

EliteFour_Text_BrunoStory:
	.string "CHUCK kept it all this time.\p"
	.string "At the LEAGUE I am BRUNO of the\n"
	.string "ELITE FOUR. Here I am the boy who\l"
	.string "lost.\p"
	.string "I come back so that I don't forget\n"
	.string "him. Strength that forgets where\l"
	.string "it began is only weight.$"

EliteFour_Text_BrunoAsk:
	.string "This floor has seen me lose\n"
	.string "ninety-nine times. Will you try to\l"
	.string "make it a hundred?$"

EliteFour_Text_BrunoNo:
	.string "Then breathe. I will be here.$"

EliteFour_Text_BrunoDefeat:
	.string "BRUNO: One hundred. HOO HAH!$"

EliteFour_Text_BrunoEgg:
	.string "Good. I needed that.\p"
	.string "This EGG is from my MACHAMP's\n"
	.string "family. Once in a generation, one\l"
	.string "is born with skin of another\l"
	.string "color.\p"
	.string "We never keep it. It goes to the\n"
	.string "one who won.\p"
	.string "Train it well. And let it lose,\n"
	.string "sometimes.$"

EliteFour_Text_BrunoNoRoom:
	.string "You have no room for the EGG. Go\n"
	.string "and make some. I am used to\l"
	.string "waiting.$"

EliteFour_Text_BrunoLeaves:
	.string "I return to the LEAGUE. We will\n"
	.string "meet there, too.$"

EliteFour_Text_ClairStory:
	.string "You again. Fine. I'll tell you\n"
	.string "something, and you'll forget who\l"
	.string "said it.\p"
	.string "As children, LANCE and I battled\n"
	.string "every day by the lake in the\l"
	.string "DRAGON'S DEN. I never won. Not\l"
	.string "once.\p"
	.string "People said it was in his blood.\n"
	.string "We have the same blood! He just\l"
	.string "never stopped training.\p"
	.string "These days he goes to the DEN\n"
	.string "alone, and he won't say why.\p"
	.string "Our grandfather knows. He's at the\n"
	.string "SHRINE. Go and ask him. I\l"
	.string "certainly won't.$"

EliteFour_Text_ElderScale:
	.string "LANCE? Yes, he comes to the lake.\n"
	.string "A CHAMPION has nobody to ask, so\l"
	.string "he asks the water.\p"
	.string "When one of our DRAGONS sheds its\n"
	.string "first scale, we give it back to\l"
	.string "the lake.\p"
	.string "This one is from his DRATINI. He\n"
	.string "was ten. He told me that he had\l"
	.string "lost it.\p"
	.string "He had hidden it, of course. I\n"
	.string "found it that same night.\p"
	.string "Take it to him. It's time he gave\n"
	.string "it back himself.$"

EliteFour_Text_ElderAfter:
	.string "He is by the lake, near the\n"
	.string "entrance of the DEN. Give him the\l"
	.string "scale.$"

EliteFour_Text_LanceMeet:
	.string "{PLAYER}! I didn't expect to see\n"
	.string "you here.\p"
	.string "Wait. That scale…$"

EliteFour_Text_LanceThrow:
	.string "LANCE let the scale go. It sank\n"
	.string "without a sound.$"

EliteFour_Text_LanceStory:
	.string "So my grandfather knew all along.\p"
	.string "I told him that I'd lost it. I was\n"
	.string "afraid that DRATINI would belong\l"
	.string "to the lake, and not to me.\p"
	.string "Everyone else sees the CHAMPION's\n"
	.string "cape. Here I'm the elder's\l"
	.string "grandson, who told a lie.$"

EliteFour_Text_LanceAsk:
	.string "I have nothing left to hide. Will\n"
	.string "you battle me, with the team I had\l"
	.string "when I joined the ELITE FOUR?$"

EliteFour_Text_LanceNo:
	.string "Of course. The lake isn't going\n"
	.string "anywhere, and today neither am I.$"

EliteFour_Text_LanceDefeat:
	.string "LANCE: I lost… and I feel lighter\n"
	.string "for it.$"

EliteFour_Text_LanceEgg:
	.string "Our clan says that a DRATINI of\n"
	.string "this color isn't for the one who\l"
	.string "leads, but for the one who is\l"
	.string "chosen.\p"
	.string "Mine was born blue. I know which\n"
	.string "of the two I am.\p"
	.string "I think that you're the other.\n"
	.string "Please, take this EGG.$"

EliteFour_Text_LanceNoRoom:
	.string "You have no room for the EGG. Go\n"
	.string "and make some. I'll wait here.$"

EliteFour_Text_LanceLeaves:
	.string "I should get back to the LEAGUE.\n"
	.string "Come and see me there, with\l"
	.string "everything you have!$"
