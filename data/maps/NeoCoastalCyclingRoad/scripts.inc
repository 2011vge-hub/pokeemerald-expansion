NeoCoastalCyclingRoad_MapScripts::
	.byte 0

NeoCoastal_SlateportGate::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE06_GET, NeoCoastal_GateClosed
	goto_if_unset FLAG_NEO_FORTREE_REPORT, NeoCoastal_GateClosed
	goto_if_unset FLAG_VISITED_LILYCOVE_CITY, NeoCoastal_GateClosed
	checkitem ITEM_MACH_BIKE, 1
	goto_if_eq VAR_RESULT, TRUE, NeoCoastal_SlateportBikeReady
	checkitem ITEM_ACRO_BIKE, 1
	goto_if_ne VAR_RESULT, TRUE, NeoCoastal_NoBike
NeoCoastal_SlateportBikeReady:
	msgbox NeoCoastal_EnterQuestion, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoCoastal_GateCancel
	warp MAP_NEO_COASTAL_CYCLING_ROAD, 3, 5
	waitstate
	release
	end

NeoCoastal_LilycoveGate::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE06_GET, NeoCoastal_LegacyRetreat
	goto_if_unset FLAG_NEO_FORTREE_REPORT, NeoCoastal_GateClosed
	goto_if_unset FLAG_VISITED_LILYCOVE_CITY, NeoCoastal_GateClosed
	checkitem ITEM_MACH_BIKE, 1
	goto_if_eq VAR_RESULT, TRUE, NeoCoastal_LilycoveBikeReady
	checkitem ITEM_ACRO_BIKE, 1
	goto_if_ne VAR_RESULT, TRUE, NeoCoastal_NoBike
NeoCoastal_LilycoveBikeReady:
	msgbox NeoCoastal_EnterQuestion, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoCoastal_GateCancel
	warp MAP_NEO_COASTAL_CYCLING_ROAD, 68, 5
	waitstate
	release
	end

NeoCoastal_LegacyRetreat:
	msgbox NeoCoastal_LegacyRetreatText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoCoastal_GateCancel
	warp MAP_SLATEPORT_CITY, 23, 10
	waitstate
	release
	end

NeoCoastal_LegacyRetreatText:
	.string "The east is closed to RANGERS.\n"
	.string "Need a ride back to SLATEPORT?$"

NeoCoastal_GateClosed::
	msgbox NeoCoastal_GateClosedText, MSGBOX_DEFAULT
	release
	end
NeoCoastal_GateCancel::
	release
	end
NeoCoastal_GateClosedText:
	.string "Earn WALLY's BADGE, then visit\n"
	.string "FORTREE and LILYCOVE on foot.$"
NeoCoastal_EnterQuestion:
	.string "Enter the coastal cycling road?$"
NeoCoastal_ExitSlateport::
	lock
	faceplayer
	warp MAP_SLATEPORT_CITY, 23, 10
	waitstate
	release
	end
NeoCoastal_ExitLilycove::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE06_GET, NeoCoastal_GateClosed
	warp MAP_LILYCOVE_CITY, 18, 15
	waitstate
	release
	end
NeoCoastal_OldRoadRider::
	msgbox NeoCoastal_OldRoadRiderText, MSGBOX_NPC
	end
NeoCoastal_OldRoadRiderText:
	.string "The coastal bridge connects SLATEPORT\n"
	.string "and LILYCOVE now!$"

NeoCoastal_BattleJacob::
	trainerbattle_single TRAINER_JACOB, NeoCoastal_JacobIntro, NeoCoastal_JacobLoss
	msgbox NeoCoastal_JacobAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_JacobIntro:
	.string "The sea wind won't slow me down!$"
NeoCoastal_JacobLoss:
	.string "You left me in the dust!$"
NeoCoastal_JacobAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_BattleJasmine::
	trainerbattle_single TRAINER_JASMINE, NeoCoastal_JasmineIntro, NeoCoastal_JasmineLoss
	msgbox NeoCoastal_JasmineAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_JasmineIntro:
	.string "I train for the coastal sprint!$"
NeoCoastal_JasmineLoss:
	.string "You left me in the dust!$"
NeoCoastal_JasmineAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_BattleAnthony::
	trainerbattle_single TRAINER_ANTHONY, NeoCoastal_AnthonyIntro, NeoCoastal_AnthonyLoss
	msgbox NeoCoastal_AnthonyAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_AnthonyIntro:
	.string "My team has a shocking pace!$"
NeoCoastal_AnthonyLoss:
	.string "You left me in the dust!$"
NeoCoastal_AnthonyAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_BattleAbigail::
	trainerbattle_single TRAINER_ABIGAIL_1, NeoCoastal_AbigailIntro, NeoCoastal_AbigailLoss
	msgbox NeoCoastal_AbigailAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_AbigailIntro:
	.string "The waves set my rhythm!$"
NeoCoastal_AbigailLoss:
	.string "You left me in the dust!$"
NeoCoastal_AbigailAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_BattleBenjamin::
	trainerbattle_single TRAINER_BENJAMIN_1, NeoCoastal_BenjaminIntro, NeoCoastal_BenjaminLoss
	msgbox NeoCoastal_BenjaminAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_BenjaminIntro:
	.string "Endurance wins on this bridge!$"
NeoCoastal_BenjaminLoss:
	.string "You left me in the dust!$"
NeoCoastal_BenjaminAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_BattleAlyssa::
	trainerbattle_single TRAINER_ALYSSA, NeoCoastal_AlyssaIntro, NeoCoastal_AlyssaLoss
	msgbox NeoCoastal_AlyssaAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_AlyssaIntro:
	.string "Last stretch! Show me your speed!$"
NeoCoastal_AlyssaLoss:
	.string "You left me in the dust!$"
NeoCoastal_AlyssaAfter:
	.string "Ride safe out there, RANGER!$"

NeoCoastal_Rest::
	lock
	faceplayer
	msgbox NeoCoastal_RestText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoCoastal_GateCancel
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox NeoCoastal_RestDoneText, MSGBOX_DEFAULT
	release
	end

NeoCoastal_RestText:
	.string "Midpoint rest stop. Would your\n"
	.string "party like to take a break?$"

NeoCoastal_RestDoneText:
	.string "Your party is ready to ride.$"

NeoCoastal_NoBike:
	msgbox NeoCoastal_NoBikeText, MSGBOX_DEFAULT
	release
	end
NeoCoastal_NoBikeText:
	.string "Bring a bicycle from RYDEL's shop\n"
	.string "in MAUVILLE to use the coastal road.$"

NeoCoastal_BattleIsabel::
	trainerbattle_single TRAINER_ISABEL_1, NeoCoastal_IsabelIntro, NeoCoastal_IsabelLoss
	msgbox NeoCoastal_IsabelAfter, MSGBOX_AUTOCLOSE
	end
NeoCoastal_IsabelIntro:
	.string "Let's finish with a strong sprint!$"
NeoCoastal_IsabelLoss:
	.string "What a race!$"
NeoCoastal_IsabelAfter:
	.string "See you on the coastal road.$"
