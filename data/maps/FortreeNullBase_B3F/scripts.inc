@ Fortree detention: optional Stan encounter and independent Birch extraction.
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
	lockall
	faceplayer
	goto_if_unset FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	goto_if_set FLAG_NEO_NULL_BIRCH_SAFE, FortreeNullBase_B3F_Release
	msgbox FortreeNullBase_B3F_BirchRescueText, MSGBOX_DEFAULT
	msgbox FortreeNullBase_B3F_BirchCallText, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	msgbox FortreeNullBase_B3F_EmergencyCallText, MSGBOX_DEFAULT
	msgbox FortreeNullBase_B3F_HaleExtractionText, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NEO_NULL_BIRCH_SAFE
	removeobject LOCALID_FORTREE_NULL_B3F_BIRCH
	playse SE_WARP_OUT
	fadescreen FADE_TO_BLACK
	warp MAP_MOSSDEEP_CITY_RANGER_BASE_2F, 7, 8
	waitstate
	end

FortreeNullBase_B3F_STAN::
	lockall
	faceplayer
	goto_if_unset FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	goto_if_set FLAG_NEO_NULL_STAN_CLEAR, FortreeNullBase_B3F_StanRepeat
	msgbox FortreeNullBase_B3F_StanIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, FortreeNullBase_B3F_Release
	cleartrainerflag TRAINER_NEO_MENACE_STAN
	trainerbattle LOCALID_FORTREE_NULL_B3F_STAN, TRAINER_NEO_MENACE_STAN, FortreeNullBase_B3F_StanBattleIntro, FortreeNullBase_B3F_StanLoss, FortreeNullBase_B3F_StanVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_StanVictory:
	goto_if_not_defeated TRAINER_NEO_MENACE_STAN, FortreeNullBase_B3F_Release
	setflag FLAG_NEO_NULL_STAN_CLEAR
	msgbox FortreeNullBase_B3F_StanAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FORTREE_NULL_B3F_STAN, FortreeNullBase_B3F_StanTurnAway
	waitmovement 0
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_StanRepeat:
	msgbox FortreeNullBase_B3F_StanAfter, MSGBOX_DEFAULT
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_StanTurnAway:
	face_up
	step_end

FortreeNullBase_B3F_StanIntro:
	.string "MENACE STAN: There are no laws\n"
	.string "against the POKéMON on my team!\p"
	.string "I'm entitled to a fair battle.\n"
	.string "Care to challenge me?$"
FortreeNullBase_B3F_StanBattleIntro:
	.string "STAN: You'll see! My POKéMON\n"
	.string "and I understand one another!$"
FortreeNullBase_B3F_StanLoss:
	.string "What? They wouldn't listen!$"
FortreeNullBase_B3F_StanAfter:
	.string "STAN: Fine! I'll stay in my cell.\p"
	.string "I'd like to file a complaint.$"

FortreeNullBase_B3F_BirchRescueText:
	.string "BIRCH: A RANGER! Thank goodness.\p"
	.string "They've held me here for so long.\n"
	.string "We must get my research to safety.$"
FortreeNullBase_B3F_BirchCallText:
	.string "BIRCH: Call Commander HALE on\n"
	.string "your RANGER NAV. Now, please!$"
FortreeNullBase_B3F_EmergencyCallText:
	.string "RANGER NAV - EMERGENCY CALL\p"
	.string "{PLAYER}: Professor BIRCH found.\n"
	.string "Requesting immediate extraction.$"
FortreeNullBase_B3F_HaleExtractionText:
	.string "HALE: Understood. Excellent work.\p"
	.string "Emergency clearance granted.\n"
	.string "I'm arranging your extraction.\p"
	.string "Bring BIRCH directly to MOSSDEEP.\n"
	.string "We need a secure briefing.$"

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

FortreeNullBase_B3F_BirchBed::
	msgbox FortreeNullBase_B3F_BirchBedText, MSGBOX_SIGN
	end
FortreeNullBase_B3F_BirchBedText:
	.string "A narrow cot. The blanket is worn.$"

FortreeNullBase_B3F_Bed::
	msgbox FortreeNullBase_B3F_BedText, MSGBOX_SIGN
	end
FortreeNullBase_B3F_BedText:
	.string "A narrow bed with a rumpled blanket.$"

FortreeNullBase_B3F_Trash::
	msgbox FortreeNullBase_B3F_TrashText, MSGBOX_SIGN
	end
FortreeNullBase_B3F_TrashText:
	.string "A trash can. Best left unopened.$"

FortreeNullBase_B3F_Tray::
	msgbox FortreeNullBase_B3F_TrayText, MSGBOX_SIGN
	end
FortreeNullBase_B3F_TrayText:
	.string "A cold meal sits on the food tray.$"

FortreeNullBase_B3F_Wall::
	msgbox FortreeNullBase_B3F_WallText, MSGBOX_SIGN
	end
FortreeNullBase_B3F_WallText:
	.string "The wall feels oddly sticky.\p"
	.string "You decide not to investigate.$"

FortreeNullBase_B3F_Doll::
	msgbox FortreeNullBase_B3F_DollText, MSGBOX_NPC
	end
FortreeNullBase_B3F_DollText:
	.string "A well-worn POKé DOLL.\p"
	.string "It has seen better days.$"
