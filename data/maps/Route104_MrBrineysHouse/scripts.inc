Route104_MrBrineysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route104_MrBrineysHouse_OnTransition
	.byte 0

Route104_MrBrineysHouse_OnTransition:
	setflag FLAG_LANDMARK_MR_BRINEY_HOUSE
	goto_if_set FLAG_NEO_C1_FLIGHT_RUSTBORO, Route104_MrBrineysHouse_NeoHomeTransition
	call_if_eq VAR_BRINEY_HOUSE_STATE, 1, Route104_MrBrineysHouse_EventScript_SetBrineyPeekoPos
	call_if_set FLAG_RECEIVED_POKENAV, Route104_MrBrineysHouse_EventScript_HideRustboroRival
	end

@ Neo Chapter 2 has no vanilla Peeko rescue to reveal the cottage NPCs.
@ Restore visibility on map entry, including existing saves, but do not
@ duplicate Briney during departure or while his boat is at Dewford.
Route104_MrBrineysHouse_NeoHomeTransition:
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, Route104_MrBrineysHouse_NeoNormalHome
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, Route104_MrBrineysHouse_NeoNormalHome
	goto_if_unset FLAG_BADGE07_GET, Route104_MrBrineysHouse_NeoNormalHome
	goto_if_set FLAG_BADGE08_GET, Route104_MrBrineysHouse_NeoShowHome
Route104_MrBrineysHouse_NeoNormalHome:
	goto_if_eq VAR_BOARD_BRINEY_BOAT_STATE, 1, Route104_MrBrineysHouse_NeoHomeDone
	goto_if_eq VAR_BOARD_BRINEY_BOAT_STATE, 2, Route104_MrBrineysHouse_NeoShowHome
	goto_if_set FLAG_VISITED_DEWFORD_TOWN, Route104_MrBrineysHouse_NeoHomeDone
Route104_MrBrineysHouse_NeoShowHome:
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
Route104_MrBrineysHouse_NeoHomeDone:
	end

Route104_MrBrineysHouse_EventScript_HideRustboroRival::
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	return

Route104_MrBrineysHouse_EventScript_SetBrineyPeekoPos::
	setobjectxyperm LOCALID_BRINEYS_HOUSE_BRINEY, 9, 3
	setobjectmovementtype LOCALID_BRINEYS_HOUSE_BRINEY, MOVEMENT_TYPE_WALK_SEQUENCE_DOWN_LEFT_UP_RIGHT
	setobjectxyperm LOCALID_BRINEYS_HOUSE_PEEKO, 9, 6
	setobjectmovementtype LOCALID_BRINEYS_HOUSE_PEEKO, MOVEMENT_TYPE_WALK_SEQUENCE_LEFT_UP_RIGHT_DOWN
	return

Route104_MrBrineysHouse_EventScript_Briney::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, Route104_MrBrineysHouse_NeoEarlyBriney
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, Route104_MrBrineysHouse_NeoEarlyBriney
	goto_if_unset FLAG_BADGE07_GET, Route104_MrBrineysHouse_NeoEarlyBriney
	goto_if_unset FLAG_BADGE08_GET, Route104_MrBrineysHouse_NeoEarlyBriney
	goto_if_set FLAG_NEO_BRINEY_FINAL_GEAR, Route104_MrBrineysHouse_NeoRetired
	goto Route104_MrBrineysHouse_NeoFinalGear
Route104_MrBrineysHouse_NeoEarlyBriney:
	goto_if_eq VAR_NEO_CH3_STEP, 9, Route104_MrBrineysHouse_NeoDewfordOffer
	goto_if_set FLAG_NEO_C2_AQUA_DONE, Route104_MrBrineysHouse_EventScript_C2BrineyReport
	goto_if_set FLAG_NEO_C1_FLIGHT_RUSTBORO, Route104_MrBrineysHouse_EventScript_C2BeforeRelief
	call_if_unset FLAG_MR_BRINEY_SAILING_INTRO, Route104_MrBrineysHouse_EventScript_SailingIntro
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, Route104_MrBrineysHouse_EventScript_SailBothDeliveries
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, Route104_MrBrineysHouse_EventScript_SailDeliverPackage
	goto Route104_MrBrineysHouse_EventScript_WhereAreWeBound
	end

@ In Neo Emerald Briney's house is a Chapter 2 evidence stop, not a forced ferry.
Route104_MrBrineysHouse_EventScript_C2BeforeRelief:
	msgbox Route104_MrBrineysHouse_Text_C2BeforeRelief, MSGBOX_DEFAULT
	release
	end
Route104_MrBrineysHouse_EventScript_C2BrineyReport:
	goto_if_set FLAG_NEO_C2_BRINEY_REPORTED, Route104_MrBrineysHouse_EventScript_C2AfterReport
	msgbox Route104_MrBrineysHouse_Text_C2BrineyReport, MSGBOX_DEFAULT
	setflag FLAG_NEO_C2_BRINEY_REPORTED
	release
	end
Route104_MrBrineysHouse_EventScript_C2AfterReport:
	msgbox Route104_MrBrineysHouse_Text_C2AfterReport, MSGBOX_DEFAULT
	release
	end
Route104_MrBrineysHouse_Text_C2BeforeRelief:
	.string "BRINEY: I'm 104 and still\n"
	.string "have a nose for trouble!\p"
	.string "Help the relief crew.\n"
	.string "PEEKO and I will be fine.$"
Route104_MrBrineysHouse_Text_C2BrineyReport:
	.string "BRINEY: Fine work, young RANGER!\p"
	.string "I'm 104 years old, but PEEKO\nis still my WINGULL!\p"
	.string "Look at the ship's manifest.\nGauge M-17. Tell HALE about it.$"
Route104_MrBrineysHouse_Text_C2AfterReport:
	.string "BRINEY: Report the strange\n"
	.string "signal to COMMANDER HALE.\p"
	.string "PEEKO and I will be fine.$"

Route104_MrBrineysHouse_EventScript_SailingIntro::
	setflag FLAG_MR_BRINEY_SAILING_INTRO
	msgbox Route104_MrBrineysHouse_Text_WaitUpPeeko, MSGBOX_DEFAULT
	msgbox Route104_MrBrineysHouse_Text_ItsYouLetsSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_WhereAreWeBound::
	message Route104_MrBrineysHouse_Text_WhereAreWeBound
	waitmessage
	multichoicedefault 20, 8, MULTI_BRINEY_OFF_DEWFORD, 1, FALSE
	switch VAR_RESULT
	case 0, Route104_MrBrineysHouse_EventScript_SailToDewford
	case 1, Route104_MrBrineysHouse_EventScript_DeclineSailing
	case MULTI_B_PRESSED, Route104_MrBrineysHouse_EventScript_DeclineSailing
	end

Route104_MrBrineysHouse_EventScript_SailBothDeliveries::
	msgbox Route104_MrBrineysHouse_Text_NeedToMakeDeliveriesSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_SailDeliverPackage::
	msgbox Route104_MrBrineysHouse_Text_NeedToDeliverPackageSailToDewford, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing
	goto Route104_MrBrineysHouse_EventScript_SailToDewford
	end

Route104_MrBrineysHouse_EventScript_DeclineDeliverySailing::
	msgbox Route104_MrBrineysHouse_Text_DeclineDeliverySail, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_EventScript_DeclineSailing::
	msgbox Route104_MrBrineysHouse_Text_TellMeWheneverYouWantToSail, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_EventScript_SailToDewford::
	msgbox Route104_MrBrineysHouse_Text_SetSailForDewford, MSGBOX_DEFAULT
	call EventScript_BackupMrBrineyLocation
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 1
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setflag FLAG_HIDE_ROUTE_104_RIVAL
	warp MAP_ROUTE104, 13, 51
	waitstate
	releaseall
	end

Route104_MrBrineysHouse_EventScript_Peeko::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Route104_MrBrineysHouse_Text_Peeko, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route104_MrBrineysHouse_Text_WaitUpPeeko:
	.string "MR. BRINEY: Hold on, lass!\n"
	.string "Wait up, PEEKO!$"

Route104_MrBrineysHouse_Text_ItsYouLetsSailToDewford:
	.string "Hm? You're {PLAYER}{KUN}!\n"
	.string "You saved my darling PEEKO!\l"
	.string "We owe so much to you!\p"
	.string "What's that?\n"
	.string "You want to sail with me?\p"
	.string "Hmhm…\p"
	.string "You have a LETTER bound for DEWFORD\n"
	.string "and a package for SLATEPORT, then?\p"
	.string "Quite the busy life you must lead!\p"
	.string "But, certainly, what you're asking is\n"
	.string "no problem at all.\p"
	.string "You've come to the right man!\n"
	.string "We'll set sail for DEWFORD.$"

Route104_MrBrineysHouse_Text_SetSailForDewford:
	.string "MR. BRINEY: DEWFORD it is, then!\p"
	.string "Anchors aweigh!\n"
	.string "PEEKO, we're setting sail, my darling!$"

Route104_MrBrineysHouse_Text_DeclineDeliverySail:
	.string "MR. BRINEY: Is that so?\n"
	.string "Your deliveries can wait?\p"
	.string "You just go on and tell me whenever\n"
	.string "you want to set sail!$"

Route104_MrBrineysHouse_Text_NeedToMakeDeliveriesSailToDewford:
	.string "MR. BRINEY: Ahoy!\n"
	.string "I know exactly what you want to say!\p"
	.string "You're to deliver a LETTER to DEWFORD\n"
	.string "and a package to SLATEPORT.\p"
	.string "What you need me to do is no problem\n"
	.string "at all--I'm the man for the job!\p"
	.string "First, we'll set sail for DEWFORD.$"

Route104_MrBrineysHouse_Text_NeedToDeliverPackageSailToDewford:
	.string "MR. BRINEY: Ahoy!\n"
	.string "I know exactly what you want to say!\p"
	.string "You're to deliver a package to\n"
	.string "CAPT. STERN in SLATEPORT.\p"
	.string "What you need me to do is no problem\n"
	.string "at all--I'm the man for the job!\p"
	.string "First, we'll set sail for DEWFORD.$"

Route104_MrBrineysHouse_Text_WhereAreWeBound:
	.string "MR. BRINEY: Ahoy!\n"
	.string "For you, I'll go out to sea anytime!\p"
	.string "Now, my friend, where are we bound?$"

Route104_MrBrineysHouse_Text_TellMeWheneverYouWantToSail:
	.string "MR. BRINEY: Is that so?\n"
	.string "Well, PEEKO owes her life to you.\p"
	.string "You just go on and tell me whenever\n"
	.string "you want to set sail!$"

Route104_MrBrineysHouse_Text_Peeko:
	.string "PEEKO: Pii piihyoro!$"


@ Native boat sequence, initiated by a confirmed Neo assignment; no legacy delivery flags.
Route104_MrBrineysHouse_NeoDewfordOffer:
	msgbox Route104_MrBrineysHouse_NeoDewfordText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Route104_MrBrineysHouse_NeoDeclineSailing
	msgbox Route104_MrBrineysHouse_Text_SetSailForDewford, MSGBOX_DEFAULT
	call EventScript_BackupMrBrineyLocation
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 1
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setflag FLAG_HIDE_ROUTE_104_RIVAL
	warp MAP_ROUTE104, 13, 51
	waitstate
	releaseall
	end
Route104_MrBrineysHouse_NeoDewfordText:
	.string "BRINEY: HALE sent word!\p"
	.string "Ready to sail to DEWFORD?$"

Route104_MrBrineysHouse_NeoDeclineSailing:
	msgbox Route104_MrBrineysHouse_NeoDeclineText, MSGBOX_DEFAULT
	release
	end
Route104_MrBrineysHouse_NeoDeclineText:
	.string "BRINEY: Take your time, RANGER.\p"
	.string "PEEKO and I will be right here.$"

Route104_MrBrineysHouse_NeoFinalGear:
	msgbox Route104_MrBrineysHouse_Text_FinalGearBrief, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox Route104_MrBrineysHouse_Text_FinalGearIssued, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_NEO_BRINEY_FINAL_GEAR
	msgbox Route104_MrBrineysHouse_Text_FinalGearUse, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_NeoRetired:
	msgbox Route104_MrBrineysHouse_Text_Retired, MSGBOX_DEFAULT
	msgbox Route104_MrBrineysHouse_Text_FinalGearUse, MSGBOX_DEFAULT
	release
	end

Route104_MrBrineysHouse_Text_FinalGearBrief:
	.string "BRINEY: All eight BADGES, eh?\n"
	.string "PEEKO and I have earned our rest.\p"
	.string "The sea still needs a watchful eye.\n"
	.string "Take my last pieces of equipment.$"

Route104_MrBrineysHouse_Text_FinalGearIssued:
	.string "{PLAYER} received the HYDRO\n"
	.string "BOOSTER and RANGER FLOODLIGHT!$"

Route104_MrBrineysHouse_Text_FinalGearUse:
	.string "Surf to the base of a waterfall.\n"
	.string "Face north and press A to use\l"
	.string "the HYDRO BOOSTER.\p"
	.string "In a dark cave, face an empty\n"
	.string "spot and press A for the\l"
	.string "RANGER FLOODLIGHT.\p"
	.string "No POKéMON needs to learn\n"
	.string "a move for either one.$"

Route104_MrBrineysHouse_Text_Retired:
	.string "BRINEY: The sea is in your hands\n"
	.string "now, RANGER. Keep her safe.$"
