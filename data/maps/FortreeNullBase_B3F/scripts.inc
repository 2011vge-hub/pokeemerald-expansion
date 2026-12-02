@ Detention staging. Rescue, Stan's battle and debrief are not activated yet.
FortreeNullBase_B3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeNullBase_B3F_Transition
	map_script MAP_SCRIPT_ON_LOAD, FortreeNullBase_B3F_Restore
	map_script MAP_SCRIPT_ON_RESUME, FortreeNullBase_B3F_Restore
	.byte 0

FortreeNullBase_B3F_Transition:
	setvar VAR_TEMP_1, 0
	setflag FLAG_TEMP_HIDE_FOLLOWER
	end

FortreeNullBase_B3F_Restore:
	call_if_set FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_OpenCells
	end

FortreeNullBase_B3F_OpenCells:
	setvar VAR_TEMP_1, 1
	setmetatile 4, 7, 0x210, FALSE
	setmetatile 12, 7, 0x210, FALSE
	return

FortreeNullBase_B3F_BIRCH::
	msgbox FortreeNullBase_B3F_BirchText, MSGBOX_NPC
	end

FortreeNullBase_B3F_STAN::
	msgbox FortreeNullBase_B3F_StanText, MSGBOX_NPC
	end

FortreeNullBase_B3F_BirchText:
	.string "A RANGER? Thank goodness.\pWe need to get a message out.$"
FortreeNullBase_B3F_StanText:
	.string "MENACE STAN: I demand to know\nwhat I'm being detained for!$"

FortreeNullBase_B3F_Release:
	releaseall
	end

FortreeNullBase_B3F_TooFew:
	msgbox FortreeNullBase_B3F_NeedTwo, MSGBOX_DEFAULT
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_NeedTwo:
	.string "Two healthy POKéMON are required.\nRetreat if you must.$"

FortreeNullBase_B3F_GUARD::
	lockall
	goto_if_set FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, FortreeNullBase_B3F_TooFew
	cleartrainerflag TRAINER_NEO_NULL_B3F_GUARD
	trainerbattle LOCALID_FORTREE_NULL_B3F_GUARD, TRAINER_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_GUARDIntro, FortreeNullBase_B3F_GUARDLoss, FortreeNullBase_B3F_GUARDVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, FortreeNullBase_B3F_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_GUARDVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	setflag FLAG_NEO_NULL_B3F_GUARD
	call FortreeNullBase_B3F_OpenCells
	special DrawWholeMapView
	removeobject LOCALID_FORTREE_NULL_B3F_GUARD
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_GUARDIntro:
	.string "The prisoners are under NULL custody.\nYou are not taking them.$"

FortreeNullBase_B3F_GUARDLoss:
	.string "The detention locks... breached...$"
