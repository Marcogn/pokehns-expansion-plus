@ The questadded macro (asm/macros/event.inc). Closes the message box, shows the
@ banner (QuestLog_ShowAddedBanner, src/quest_log.c) with a short fanfare and
@ waits for A or B.
Common_EventScript_QuestAdded::
	closemessage
	callnative QuestLog_ShowAddedBanner, requests_effects=1
	playfanfare MUS_OBTAIN_BERRY
	waitfanfare
	waitbuttonpress
	callnative QuestLog_HideAddedBanner, requests_effects=1
	return
