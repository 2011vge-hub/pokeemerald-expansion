@ Persistent B2F security corridor; no automatic healing.
FortreeNullBase_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeNullBase_B2F_Transition
	map_script MAP_SCRIPT_ON_LOAD, FortreeNullBase_B2F_Restore
	map_script MAP_SCRIPT_ON_RESUME, FortreeNullBase_B2F_Restore
	.byte 0

FortreeNullBase_B2F_Transition:
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_3, 0
	setflag FLAG_TEMP_HIDE_FOLLOWER
	end

FortreeNullBase_B2F_Restore:
	@ Green directory screen on the original wall by the return stair.
	setmetatile 7, 1, 0x2D6, TRUE
	call_if_unset FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_CloseGate
	call_if_set FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_OpenGate
	call_if_set FLAG_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_Wave1Done
	call_if_set FLAG_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_Wave2Done
	call FortreeNullBase_B2F_UpdateStair
	end

FortreeNullBase_B2F_Gate::
	lockall
	goto_if_set FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_Release
	goto_if_unset FLAG_NEO_NULL_B2F_KEY, FortreeNullBase_B2F_Locked
	setflag FLAG_NEO_NULL_B2F_DOOR
	call FortreeNullBase_B2F_OpenGate
	playse SE_PIN
	special DrawWholeMapView
	msgbox FortreeNullBase_B2F_OpenText, MSGBOX_DEFAULT
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_Locked:
	msgbox FortreeNullBase_B2F_LockedText, MSGBOX_DEFAULT
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_CloseGate:
	@ Verified native B2F block (8,5): 0x36C7.
	setmetatile 8, 5, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setvar VAR_TEMP_1, 0
	return

FortreeNullBase_B2F_OpenGate:
	setmetatile 8, 5, 0x210, FALSE
	setvar VAR_TEMP_1, 1
	return

FortreeNullBase_B2F_Wave1Done:
	setvar VAR_TEMP_2, 1
	return

FortreeNullBase_B2F_Wave2Done:
	setvar VAR_TEMP_3, 1
	return

FortreeNullBase_B2F_UpdateStair:
	goto_if_unset FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_CloseStair
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_CloseStair
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_CloseStair
	setmetatile 8, 10, 0x2F8, FALSE
	setmetatile 9, 9, 0x2D6, TRUE
	return

FortreeNullBase_B2F_CloseStair:
	setmetatile 8, 10, 0x2F8, TRUE
	setmetatile 9, 9, 0x2D7, TRUE
	return

FortreeNullBase_B2F_LockedText:
	.string "B2F SECURITY LOCKED.\nCLEARANCE REQUIRED.$"
FortreeNullBase_B2F_OpenText:
	.string "B2F KEYCARD accepted.$"
FortreeNullBase_B2F_CardText:
	.string "The grunt dropped a B2F KEYCARD.\pClearance registered in the RANGER NAV.$"

FortreeNullBase_B2F_Release:
	releaseall
	end

FortreeNullBase_B2F_TooFew:
	msgbox FortreeNullBase_B2F_NeedTwo, MSGBOX_DEFAULT
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_NeedTwo:
	.string "Two healthy POKéMON are required.\nRetreat if you must.$"

FortreeNullBase_B2F_SCOUT::
	@ Let the moving patrol finish its current step before the battle lock.
	lock
	goto_if_set FLAG_NEO_NULL_B2F_SCOUT, FortreeNullBase_B2F_Release
	cleartrainerflag TRAINER_NEO_NULL_B2F_SCOUT
	trainerbattle LOCALID_FORTREE_NULL_B2F_SCOUT, TRAINER_NEO_NULL_B2F_SCOUT, FortreeNullBase_B2F_SCOUTIntro, FortreeNullBase_B2F_SCOUTLoss, FortreeNullBase_B2F_SCOUTVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_SCOUTVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B2F_SCOUT, FortreeNullBase_B2F_Release
	setflag FLAG_NEO_NULL_B2F_SCOUT
	removeobject LOCALID_FORTREE_NULL_B2F_SCOUT
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_SCOUTIntro:
	.string "You got through the upper floor?\nThat ends here.$"

FortreeNullBase_B2F_SCOUTLoss:
	.string "The security line has fallen...$"

FortreeNullBase_B2F_PATROL::
	@ Let the moving patrol finish its current step before the battle lock.
	lock
	goto_if_set FLAG_NEO_NULL_B2F_PATROL, FortreeNullBase_B2F_Release
	cleartrainerflag TRAINER_NEO_NULL_B2F_PATROL
	trainerbattle LOCALID_FORTREE_NULL_B2F_PATROL, TRAINER_NEO_NULL_B2F_PATROL, FortreeNullBase_B2F_PATROLIntro, FortreeNullBase_B2F_PATROLLoss, FortreeNullBase_B2F_PATROLVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_PATROLVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B2F_PATROL, FortreeNullBase_B2F_Release
	setflag FLAG_NEO_NULL_B2F_PATROL
	removeobject LOCALID_FORTREE_NULL_B2F_PATROL
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_PATROLIntro:
	.string "The detention level is off limits.$"

FortreeNullBase_B2F_PATROLLoss:
	.string "The security line has fallen...$"

FortreeNullBase_B2F_KEY::
	lockall
	goto_if_set FLAG_NEO_NULL_B2F_KEY, FortreeNullBase_B2F_Release
	cleartrainerflag TRAINER_NEO_NULL_B2F_KEY
	trainerbattle LOCALID_FORTREE_NULL_B2F_KEY, TRAINER_NEO_NULL_B2F_KEY, FortreeNullBase_B2F_KEYIntro, FortreeNullBase_B2F_KEYLoss, FortreeNullBase_B2F_KEYVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_KEYVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B2F_KEY, FortreeNullBase_B2F_Release
	setflag FLAG_NEO_NULL_B2F_KEY
	msgbox FortreeNullBase_B2F_CardText, MSGBOX_DEFAULT
	removeobject LOCALID_FORTREE_NULL_B2F_KEY
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_KEYIntro:
	.string "You want my clearance card?\nEarn it.$"

FortreeNullBase_B2F_KEYLoss:
	.string "The security line has fallen...$"

FortreeNullBase_B2F_WAVE1::
	lockall
	goto_if_set FLAG_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_Release
	goto_if_unset FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_Release
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, FortreeNullBase_B2F_TooFew
	cleartrainerflag TRAINER_NEO_NULL_B2F_WAVE1
	trainerbattle LOCALID_FORTREE_NULL_B2F_WAVE1, TRAINER_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_WAVE1Intro, FortreeNullBase_B2F_WAVE1Loss, FortreeNullBase_B2F_WAVE1Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, FortreeNullBase_B2F_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_WAVE1Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_Release
	setflag FLAG_NEO_NULL_B2F_WAVE1
	call FortreeNullBase_B2F_Wave1Done
	removeobject LOCALID_FORTREE_NULL_B2F_WAVE1
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_WAVE1Intro:
	.string "Containment team! Double formation!$"

FortreeNullBase_B2F_WAVE1Loss:
	.string "The security line has fallen...$"

FortreeNullBase_B2F_WAVE2::
	lockall
	goto_if_set FLAG_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_Release
	goto_if_unset FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_Release
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_Release
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, FortreeNullBase_B2F_TooFew
	cleartrainerflag TRAINER_NEO_NULL_B2F_WAVE2
	trainerbattle LOCALID_FORTREE_NULL_B2F_WAVE2, TRAINER_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_WAVE2Intro, FortreeNullBase_B2F_WAVE2Loss, FortreeNullBase_B2F_WAVE2Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, FortreeNullBase_B2F_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_WAVE2Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_Release
	setflag FLAG_NEO_NULL_B2F_WAVE2
	call FortreeNullBase_B2F_Wave2Done
	call FortreeNullBase_B2F_UpdateStair
	special DrawWholeMapView
	removeobject LOCALID_FORTREE_NULL_B2F_WAVE2
	goto FortreeNullBase_B2F_Release

FortreeNullBase_B2F_WAVE2Intro:
	.string "You are not reaching the prisoners!$"

FortreeNullBase_B2F_WAVE2Loss:
	.string "The security line has fallen...$"

@ Wall-mounted directional consoles adjacent to native stair metatiles.
FortreeNullBase_B2F_UpSign::
	msgbox FortreeNullBase_B2F_UpText, MSGBOX_SIGN
	end

FortreeNullBase_B2F_DownSign::
	goto_if_unset FLAG_NEO_NULL_B2F_DOOR, FortreeNullBase_B2F_DownLocked
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE1, FortreeNullBase_B2F_DownLocked
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE2, FortreeNullBase_B2F_DownLocked
	msgbox FortreeNullBase_B2F_DownText, MSGBOX_SIGN
	end

FortreeNullBase_B2F_DownLocked:
	msgbox FortreeNullBase_B2F_DownLockedText, MSGBOX_SIGN
	end

FortreeNullBase_B2F_UpText:
	.string "NULL BASE B2F\n"
	.string "UP: B1F - SECURITY CIRCUITS\p"
	.string "DOWN: B3F - DETENTION$"

FortreeNullBase_B2F_DownText:
	.string "DOWN: B3F - DETENTION\n"
	.string "Clearance confirmed.$"

FortreeNullBase_B2F_DownLockedText:
	.string "DOWN: B3F - DETENTION\p"
	.string "B2F KEYCARD and both battle\n"
	.string "checkpoints required.$"
