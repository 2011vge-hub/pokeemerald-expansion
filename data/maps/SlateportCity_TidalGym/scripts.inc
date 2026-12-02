SlateportCity_TidalGym_MapScripts::
	.byte 0

TidalGym_DeckWatch::
	msgbox TidalGym_DeckWatchText, MSGBOX_NPC
	end

TidalGym_DeckWatchText:
	.string "Feel the deck shift? Both tanks\n"
	.string "fill on the same tide as the beach.\p"
	.string "STERN stands on the center pier\n"
	.string "to judge WATER-type battles.$"

TidalGym_Stern::
	lock
	faceplayer
	goto TidalGym_SternChallenge

TidalGym_SternFallback::
	lock
TidalGym_SternChallenge:
	goto_if_set FLAG_BADGE04_GET, TidalGym_SternReward
	goto_if_unset FLAG_BADGE03_GET, TidalGym_SternWait
	msgbox TidalGym_SternChallengeText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NEO_STERN, TidalGym_SternDefeatText
	setflag FLAG_BADGE04_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	message TidalGym_SternBadgeText
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
TidalGym_SternReward:
	goto_if_set FLAG_NEO_RECEIVED_TM_SCALD, TidalGym_SternAfter
	giveitem ITEM_TM_SCALD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_NEO_RECEIVED_TM_SCALD
TidalGym_SternAfter:
	msgbox TidalGym_SternAfterText, MSGBOX_DEFAULT
	release
	end

TidalGym_SternWait:
	msgbox TidalGym_SternWaitText, MSGBOX_DEFAULT
	release
	end

TidalGym_SternDirectionsText:
	.string "STERN: Take the door onto the\n"
	.string "tidal deck. I'll meet you there.$"

TidalGym_SternWaitText:
	.string "STERN: The tide's rising, RANGER.\p"
	.string "Come back with the HEAT BADGE\n"
	.string "when LAVARIDGE has settled.$"

TidalGym_SternChallengeText:
	.string "STERN: We pulled the last crew\n"
	.string "off the breakwater at dawn.\p"
	.string "NEO AQUA took samples from water\n"
	.string "that shouldn't be this warm.\p"
	.string "WATTSON needs those readings.\n"
	.string "Something is changing offshore.\p"
	.string "I've sailed through storms that\n"
	.string "would swallow this whole harbor.\p"
	.string "Never fight the tide. Read it,\n"
	.string "change course, and ride it out.\p"
	.string "Show me you can do the same!$"

TidalGym_SternDefeatText:
	.string "You read the tide well, RANGER.\n"
	.string "That was a worthy voyage.$"

TidalGym_SternBadgeText:
	.string "Received the TIDE BADGE!$"

TidalGym_SternAfterText:
	.string "STERN: I sent the crew's readings\n"
	.string "to WATTSON. Head to MAUVILLE.$"
