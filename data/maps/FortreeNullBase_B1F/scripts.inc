@ Fortree Null B1F. Gym entrance remains sealed until lower floors are ready.
FortreeNullBase_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeNullBase_B1F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, FortreeNullBase_B1F_ApplyCircuits
	map_script MAP_SCRIPT_ON_RESUME, FortreeNullBase_B1F_ApplyCircuits
	.byte 0

FortreeNullBase_B1F_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_5, 0
	end

FortreeNullBase_B1F_ApplyCircuits:
	@ Wall-mounted directory at verified native block (30,33).
	setmetatile 30, 33, 0x2D6, TRUE
	call_if_unset FLAG_NEO_NULL_B1F_BLUE, FortreeNullBase_B1F_CloseBlue
	call_if_set FLAG_NEO_NULL_B1F_BLUE, FortreeNullBase_B1F_OpenBlue
	call_if_unset FLAG_NEO_NULL_B1F_GREEN, FortreeNullBase_B1F_CloseGreen
	call_if_set FLAG_NEO_NULL_B1F_GREEN, FortreeNullBase_B1F_OpenGreen
	call_if_unset FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_CloseGate
	call_if_set FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_OpenGate
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_5, 0
	call_if_set FLAG_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_Wave1Done
	call_if_set FLAG_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_Wave2Done
	call FortreeNullBase_B1F_UpdateStair
	end

FortreeNullBase_B1F_EventScript_BlueButton::
	lockall
	setflag FLAG_NEO_NULL_B1F_BLUE
	setvar VAR_TEMP_1, 1
	playse SE_PIN
	call FortreeNullBase_B1F_OpenBlue
	special DrawWholeMapView
	releaseall
	end

FortreeNullBase_B1F_EventScript_GreenButton::
	lockall
	setflag FLAG_NEO_NULL_B1F_GREEN
	setvar VAR_TEMP_2, 1
	playse SE_PIN
	call FortreeNullBase_B1F_OpenGreen
	special DrawWholeMapView
	releaseall
	end

FortreeNullBase_B1F_CloseBlue:
	setvar VAR_TEMP_1, 0
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 23, 37, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 19, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Blue_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Blue_TopMid, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	setmetatile 10, 3, METATILE_BikeShop_Barrier_Blue_Bottom, TRUE
	setmetatile 6, 11, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Blue, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Blue, FALSE
	return

FortreeNullBase_B1F_OpenBlue:
	setvar VAR_TEMP_1, 1
	setmetatile 23, 34, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 23, 35, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 23, 36, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 23, 37, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 16, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 17, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 18, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 19, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 0, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 1, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 2, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 3, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 6, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 13, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 16, 22, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 4, 26, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 30, 38, METATILE_BikeShop_Button_Pressed, FALSE
	return

FortreeNullBase_B1F_CloseGreen:
	setvar VAR_TEMP_2, 0
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 37, 36, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 28, 25, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 10, 27, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Green_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Green_TopMid, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Barrier_Green_BottomMid, TRUE
	setmetatile 21, 5, METATILE_BikeShop_Barrier_Green_Bottom, TRUE
	setmetatile 2, 11, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Green, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Green, FALSE
	return

FortreeNullBase_B1F_OpenGreen:
	setvar VAR_TEMP_2, 1
	setmetatile 37, 33, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 37, 34, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 37, 35, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 37, 36, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 28, 22, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 28, 23, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 28, 24, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 28, 25, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 10, 24, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 10, 25, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 10, 26, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 10, 27, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 21, 2, METATILE_BikeShop_Barrier_Hidden_Top, TRUE
	setmetatile 21, 3, METATILE_BikeShop_Barrier_Hidden_Bottom, TRUE
	setmetatile 21, 4, METATILE_BikeShop_Floor_Shadow_Top, FALSE
	setmetatile 21, 5, METATILE_BikeShop_Wall_Edge_Top, FALSE
	setmetatile 2, 11, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 17, 10, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 25, 18, METATILE_BikeShop_Button_Pressed, FALSE
	setmetatile 18, 36, METATILE_BikeShop_Button_Pressed, FALSE
	return

FortreeNullBase_B1F_CloseGate:
	setvar VAR_TEMP_3, 0
	setmetatile 30, 5, METATILE_BikeShop_Barrier_Blue_BottomMid, TRUE
	return

FortreeNullBase_B1F_OpenGate:
	setmetatile 30, 5, 0x210, FALSE
	setvar VAR_TEMP_3, 1
	return

FortreeNullBase_B1F_Gate::
	lockall
	goto_if_set FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_Release
	goto_if_unset FLAG_NEO_NULL_B1F_BLUE, FortreeNullBase_B1F_CircuitPending
	goto_if_unset FLAG_NEO_NULL_B1F_GREEN, FortreeNullBase_B1F_CircuitPending
	goto_if_unset FLAG_NEO_NULL_B1F_KEY, FortreeNullBase_B1F_Locked
	setflag FLAG_NEO_NULL_B1F_DOOR
	call FortreeNullBase_B1F_OpenGate
	playse SE_PIN
	special DrawWholeMapView
	msgbox FortreeNullBase_B1F_GateOpenText, MSGBOX_DEFAULT
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_CircuitPending:
	msgbox FortreeNullBase_B1F_CircuitPendingText, MSGBOX_DEFAULT
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_Locked:
	msgbox FortreeNullBase_B1F_LockedText, MSGBOX_DEFAULT
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_Wave1Done:
	setvar VAR_TEMP_4, 1
	return

FortreeNullBase_B1F_Wave2Done:
	setvar VAR_TEMP_5, 1
	return

FortreeNullBase_B1F_UpdateStair:
	goto_if_unset FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_CloseStair
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_CloseStair
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_CloseStair
	setmetatile 38, 4, 0x2F8, FALSE
	setmetatile 36, 4, 0x2D6, TRUE
	return

FortreeNullBase_B1F_CloseStair:
	setmetatile 38, 4, 0x2F8, TRUE
	setmetatile 36, 4, 0x2D7, TRUE
	return

FortreeNullBase_B1F_Release:
	releaseall
	end

FortreeNullBase_B1F_StairSign::
	goto_if_unset FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_DownLocked
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_DownLocked
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_DownLocked
	msgbox FortreeNullBase_B1F_StairText, MSGBOX_SIGN
	end

FortreeNullBase_B1F_DownLocked:
	msgbox FortreeNullBase_B1F_DownLockedText, MSGBOX_SIGN
	end

FortreeNullBase_B1F_UpSign::
	msgbox FortreeNullBase_B1F_UpText, MSGBOX_SIGN
	end

FortreeNullBase_B1F_CircuitPendingText:
	.string "SECURITY LOCKED.\p"
	.string "Activate the blue and green\n"
	.string "circuits before using the card.$"

FortreeNullBase_B1F_LockedText:
	.string "SECURITY LOCKED.\nB1F KEYCARD REQUIRED.$"

FortreeNullBase_B1F_GateOpenText:
	.string "B1F KEYCARD accepted.\nSecurity barrier released.$"

FortreeNullBase_B1F_StairText:
	.string "DOWN: B2F - SECURITY\nClearance confirmed.$"

FortreeNullBase_B1F_NeedTwo:
	.string "Two healthy POKéMON are required.\nRetreat if you must.$"

FortreeNullBase_B1F_SCOUT::
	@ Let the moving patrol finish its current step before the battle lock.
	lock
	goto_if_set FLAG_NEO_NULL_B1F_SCOUT_CLEAR, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	cleartrainerflag TRAINER_NEO_NULL_B1F_SCOUT
	trainerbattle LOCALID_FORTREE_NULL_B1F_SCOUT, TRAINER_NEO_NULL_B1F_SCOUT, FortreeNullBase_B1F_SCOUTIntro, FortreeNullBase_B1F_SCOUTLoss, FortreeNullBase_B1F_SCOUTVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_SCOUTVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_SCOUT, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_SCOUT_CLEAR
	removeobject LOCALID_FORTREE_NULL_B1F_SCOUT
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_SCOUTIntro:
	.string "You won't get past our patrol.$"

FortreeNullBase_B1F_SCOUTLoss:
	.string "I've failed the perimeter...$"

FortreeNullBase_B1F_PATROL::
	@ Let the moving patrol finish its current step before the battle lock.
	lock
	goto_if_set FLAG_NEO_NULL_B1F_PATROL_CLEAR, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	cleartrainerflag TRAINER_NEO_NULL_B1F_PATROL
	trainerbattle LOCALID_FORTREE_NULL_B1F_PATROL, TRAINER_NEO_NULL_B1F_PATROL, FortreeNullBase_B1F_PATROLIntro, FortreeNullBase_B1F_PATROLLoss, FortreeNullBase_B1F_PATROLVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_PATROLVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_PATROL, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_PATROL_CLEAR
	removeobject LOCALID_FORTREE_NULL_B1F_PATROL
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_PATROLIntro:
	.string "You picked the wrong corridor,\nRANGER.$"

FortreeNullBase_B1F_PATROLLoss:
	.string "Our formation broke...$"

FortreeNullBase_B1F_TECH::
	@ Stationary sight-triggered trainer: retain selected-object lock pending runtime qualification.
	lock
	goto_if_set FLAG_NEO_NULL_B1F_TECH_CLEAR, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	cleartrainerflag TRAINER_NEO_NULL_B1F_TECH
	trainerbattle LOCALID_FORTREE_NULL_B1F_TECH, TRAINER_NEO_NULL_B1F_TECH, FortreeNullBase_B1F_TECHIntro, FortreeNullBase_B1F_TECHLoss, FortreeNullBase_B1F_TECHVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_TECHVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_TECH, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_TECH_CLEAR
	removeobject LOCALID_FORTREE_NULL_B1F_TECH
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_TECHIntro:
	.string "Security breach! I'll stop you here.$"

FortreeNullBase_B1F_TECHLoss:
	.string "The circuit's compromised...$"

FortreeNullBase_B1F_KEY::
	@ Match selected-object locking used by the preceding patrol encounters.
	lock
	goto_if_set FLAG_NEO_NULL_B1F_KEY, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	cleartrainerflag TRAINER_NEO_NULL_B1F_KEY
	trainerbattle LOCALID_FORTREE_NULL_B1F_KEY, TRAINER_NEO_NULL_B1F_KEY, FortreeNullBase_B1F_KEYIntro, FortreeNullBase_B1F_KEYLoss, FortreeNullBase_B1F_KEYVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_KEYVictory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_KEY, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_KEY
	msgbox FortreeNullBase_B1F_CardText, MSGBOX_DEFAULT
	removeobject LOCALID_FORTREE_NULL_B1F_KEY
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_KEYIntro:
	.string "You want my clearance?\nCome and take it.$"

FortreeNullBase_B1F_KEYLoss:
	.string "Take the card. It won't save you.$"

FortreeNullBase_B1F_WAVE1::
	lock
	goto_if_set FLAG_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_Release
	goto_if_unset FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, FortreeNullBase_B1F_TooFew
	cleartrainerflag TRAINER_NEO_NULL_B1F_WAVE1
	trainerbattle LOCALID_FORTREE_NULL_B1F_WAVE1, TRAINER_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_WAVE1Intro, FortreeNullBase_B1F_WAVE1Loss, FortreeNullBase_B1F_WAVE1Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, FortreeNullBase_B1F_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_WAVE1Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_WAVE1
	call FortreeNullBase_B1F_Wave1Done
	removeobject LOCALID_FORTREE_NULL_B1F_WAVE1
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_WAVE1Intro:
	.string "First security checkpoint.\nBoth partners, now!$"

FortreeNullBase_B1F_WAVE1Loss:
	.string "First checkpoint lost...$"

FortreeNullBase_B1F_WAVE2::
	lock
	goto_if_set FLAG_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_Release
	goto_if_unset FLAG_NEO_NULL_B1F_DOOR, FortreeNullBase_B1F_Release
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE1, FortreeNullBase_B1F_Release
	@ Independent clear flag defeats stale legacy Gym trainer flags.
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, FortreeNullBase_B1F_TooFew
	cleartrainerflag TRAINER_NEO_NULL_B1F_WAVE2
	trainerbattle LOCALID_FORTREE_NULL_B1F_WAVE2, TRAINER_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_WAVE2Intro, FortreeNullBase_B1F_WAVE2Loss, FortreeNullBase_B1F_WAVE2Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, FortreeNullBase_B1F_NeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_WAVE2Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_B1F_WAVE2, FortreeNullBase_B1F_Release
	setflag FLAG_NEO_NULL_B1F_WAVE2
	call FortreeNullBase_B1F_Wave2Done
	call FortreeNullBase_B1F_UpdateStair
	special DrawWholeMapView
	removeobject LOCALID_FORTREE_NULL_B1F_WAVE2
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_WAVE2Intro:
	.string "Second checkpoint.\nNo one reaches the lower floor!$"

FortreeNullBase_B1F_WAVE2Loss:
	.string "The lower floor is breached...$"

FortreeNullBase_B1F_CardText:
	.string "The grunt dropped a B1F KEYCARD.\pAccess registered in the RANGER NAV.$"

FortreeNullBase_B1F_TooFew:
	msgbox FortreeNullBase_B1F_NeedTwo, MSGBOX_DEFAULT
	goto FortreeNullBase_B1F_Release

FortreeNullBase_B1F_DownLockedText:
	.string "DOWN: B2F - SECURITY\p"
	.string "Activate both circuits, obtain\n"
	.string "the keycard and clear both waves.$"

FortreeNullBase_B1F_UpText:
	.string "NULL BASE B1F\n"
	.string "UP: FORMER FORTREE GYM\p"
	.string "DOWN: B2F - SECURITY$"
