@ Detention rescue. Stan is optional and remains in his cell.
FortreeNullBase_B3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeNullBase_B3F_Transition
	map_script MAP_SCRIPT_ON_LOAD, FortreeNullBase_B3F_Restore
	map_script MAP_SCRIPT_ON_RESUME, FortreeNullBase_B3F_Restore
	.byte 0

FortreeNullBase_B3F_Transition:
	setvar VAR_TEMP_1, 0
	setflag FLAG_TEMP_HIDE_FOLLOWER
	call_if_set FLAG_NEO_NULL_STAN_CLEAR, FortreeNullBase_B3F_StanRestorePosition
	end

@ A new entry reloads map templates, so restore Stan's cleared position.
FortreeNullBase_B3F_StanRestorePosition:
	setobjectxyperm LOCALID_FORTREE_NULL_B3F_STAN, 12, 10
	return

FortreeNullBase_B3F_Restore:
	@ Dedicated detention furniture, on existing blocked prop positions.
	setmetatile 10, 8, 0x2FA, TRUE
	setmetatile 14, 8, 0x2FB, TRUE
	setmetatile 10, 10, 0x2FC, TRUE
	@ Directory and cell-identification displays on original wall blocks.
	setmetatile 7, 1, 0x2D6, TRUE
	setmetatile 3, 5, 0x2D7, TRUE
	setmetatile 13, 5, 0x2D7, TRUE
	call_if_unset FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_CloseCells
	call_if_set FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_OpenCells
	end

FortreeNullBase_B3F_CloseCells:
	@ Native detention locks at (4,7) and (12,7) are 0x36C7.
	setvar VAR_TEMP_1, 0
	setmetatile 4, 7, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 12, 7, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	return

FortreeNullBase_B3F_OpenCells:
	setvar VAR_TEMP_1, 1
	setmetatile 4, 7, 0x210, FALSE
	setmetatile 12, 7, 0x210, FALSE
	return

FortreeNullBase_B3F_BIRCH::
	lockall
	faceplayer
	goto_if_unset FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	goto_if_set FLAG_NEO_NULL_BIRCH_RESCUED, FortreeNullBase_B3F_Release
	msgbox FortreeNullBase_B3F_BirchText, MSGBOX_DEFAULT
	playse SE_PIN
	msgbox FortreeNullBase_B3F_Emergency, MSGBOX_DEFAULT
	msgbox FortreeNullBase_B3F_HaleReply, MSGBOX_DEFAULT
	msgbox FortreeNullBase_B3F_ExtractAsk, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, FortreeNullBase_B3F_Release
	closemessage
	setflag FLAG_NEO_NULL_BIRCH_RESCUED
	removeobject LOCALID_FORTREE_NULL_B3F_BIRCH
	playse SE_WARP_OUT
	fadescreen FADE_TO_BLACK
	warp MAP_MOSSDEEP_CITY_RANGER_BASE_2F, 7, 7
	waitstate
	end

FortreeNullBase_B3F_STAN::
	lockall
	faceplayer
	goto_if_unset FLAG_NEO_NULL_B3F_GUARD, FortreeNullBase_B3F_Release
	goto_if_set FLAG_NEO_NULL_STAN_CLEAR, FortreeNullBase_B3F_StanAfter
	msgbox FortreeNullBase_B3F_StanOffer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, FortreeNullBase_B3F_Release
	cleartrainerflag TRAINER_NEO_MENACE_STAN
	trainerbattle LOCALID_FORTREE_NULL_B3F_STAN, TRAINER_NEO_MENACE_STAN, FortreeNullBase_B3F_StanText, FortreeNullBase_B3F_StanLoss, FortreeNullBase_B3F_StanVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_StanVictory:
	goto_if_not_defeated TRAINER_NEO_MENACE_STAN, FortreeNullBase_B3F_Release
	setflag FLAG_NEO_NULL_STAN_CLEAR
	msgbox FortreeNullBase_B3F_StanAfterText, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 12, FortreeNullBase_B3F_StanReturn
	goto_if_eq VAR_0x8005, 10, FortreeNullBase_B3F_StanClearReturnTile
FortreeNullBase_B3F_StanReturn:
	applymovement LOCALID_FORTREE_NULL_B3F_STAN, FortreeNullBase_B3F_StanBack
	waitmovement 0
	copyobjectxytoperm LOCALID_FORTREE_NULL_B3F_STAN
	goto FortreeNullBase_B3F_Release

@ The southern approach occupies Stan's destination. Move the player onto
@ the adjacent clear floor before his return, rather than skipping it.
FortreeNullBase_B3F_StanClearReturnTile:
	applymovement LOCALID_PLAYER, FortreeNullBase_B3F_StanPlayerStepAside
	waitmovement 0
	goto FortreeNullBase_B3F_StanReturn

FortreeNullBase_B3F_StanPlayerStepAside:
	walk_left
	face_right
	step_end

FortreeNullBase_B3F_StanAfter:
	msgbox FortreeNullBase_B3F_StanAfterText, MSGBOX_DEFAULT
	goto FortreeNullBase_B3F_Release

FortreeNullBase_B3F_StanBack:
	walk_down
	face_down
	step_end

FortreeNullBase_B3F_BirchText:
	.string "BIRCH: A RANGER? Thank goodness.\p"
	.string "There's no time to explain here.\n"
	.string "Call Commander HALE immediately.$"
FortreeNullBase_B3F_Emergency:
	.string "RANGER NAV: Emergency channel.\p"
	.string "{PLAYER}: Professor BIRCH located.\n"
	.string "Detention level secured.$"
FortreeNullBase_B3F_HaleReply:
	.string "HALE: BIRCH is alive? Understood.\p"
	.string "I'm authorizing emergency extraction.\n"
	.string "Report to MOSSDEEP HQ.$"
FortreeNullBase_B3F_ExtractAsk:
	.string "Extract with BIRCH now?$"
FortreeNullBase_B3F_StanOffer:
	.string "MENACE STAN: Let me out, man.\p"
	.string "Hear him out and battle?$"
FortreeNullBase_B3F_StanText:
	.string "Look man, I don't even get why\n"
	.string "I'm down here. They're MY POKéMON,\p"
	.string "and last I checked there aren't\n"
	.string "technically any rules against them\l"
	.string "or laws about this sort of thing.$"
FortreeNullBase_B3F_StanLoss:
	.string "I'm just... Gonna go back to jail.$"
FortreeNullBase_B3F_StanAfterText:
	.string "STAN: I'm just going to stay here.$"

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

FortreeNullBase_B3F_Trash::
	lockall
	msgbox FortreeNullBase_B3F_TrashText, MSGBOX_DEFAULT
	releaseall
	end
FortreeNullBase_B3F_TrashText:
	.string "…Gross. Why is it so sticky?!$"

FortreeNullBase_B3F_Bed::
	lockall
	msgbox FortreeNullBase_B3F_BedText, MSGBOX_DEFAULT
	releaseall
	end
FortreeNullBase_B3F_BedText:
	.string "…Even the blanket is sticky.$"

FortreeNullBase_B3F_Doll::
	lockall
	msgbox FortreeNullBase_B3F_DollText, MSGBOX_DEFAULT
	releaseall
	end
FortreeNullBase_B3F_DollText:
	.string "It's sticky, too. …Never mind.$"

FortreeNullBase_B3F_Tray::
	lockall
	msgbox FortreeNullBase_B3F_TrayText, MSGBOX_DEFAULT
	releaseall
	end
FortreeNullBase_B3F_TrayText:
	.string "Why is the underside sticky?$"

FortreeNullBase_B3F_Wall::
	lockall
	msgbox FortreeNullBase_B3F_WallText, MSGBOX_DEFAULT
	releaseall
	end
FortreeNullBase_B3F_WallText:
	.string "…How is the WALL sticky?$"

FortreeNullBase_B3F_UpSign::
	msgbox FortreeNullBase_B3F_UpText, MSGBOX_SIGN
	end

FortreeNullBase_B3F_CellWestSign::
	msgbox FortreeNullBase_B3F_CellWestText, MSGBOX_SIGN
	end

FortreeNullBase_B3F_CellEastSign::
	msgbox FortreeNullBase_B3F_CellEastText, MSGBOX_SIGN
	end

FortreeNullBase_B3F_UpText:
	.string "NULL BASE B3F - DETENTION\n"
	.string "UP: B2F - SECURITY$"

FortreeNullBase_B3F_CellWestText:
	.string "DETENTION - CELL 01\n"
	.string "WEST WING$"

FortreeNullBase_B3F_CellEastText:
	.string "DETENTION - CELL 02\n"
	.string "EAST WING$"
