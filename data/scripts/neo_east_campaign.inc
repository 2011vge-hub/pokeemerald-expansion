NeoEast_IncomingDispatch::
	goto_if_set FLAG_NEO_EAST_DISPATCH, Common_EventScript_NopReturn
	setflag FLAG_NEO_EAST_DISPATCH
	playse SE_PIN
	msgbox NeoEast_DispatchText, MSGBOX_DEFAULT
	return

NeoEast_FortreeWitness::
	lock
	faceplayer
	goto_if_set FLAG_NEO_FORTREE_REPORT, NeoEast_FortreeRepeat
	msgbox NeoEast_FortreeEvidence, MSGBOX_DEFAULT
	call_if_defeated TRAINER_FABIAN, NeoEast_FortreeScout
	setflag FLAG_NEO_FORTREE_REPORT
	call NeoOffice_MissionCredit
NeoEast_FortreeRepeat:
	msgbox NeoEast_FortreeNext, MSGBOX_DEFAULT
	release
	end

NeoEast_FortreeScout:
	msgbox NeoEast_ScoutText, MSGBOX_DEFAULT
	return

NeoEast_LilycoveWitness::
	lock
	faceplayer
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoEast_LilycoveRepeat
	msgbox NeoEast_LilycoveEvidence, MSGBOX_DEFAULT
	call_if_defeated TRAINER_LEONEL, NeoEast_LilycoveScout
	setflag FLAG_NEO_LILYCOVE_REPORT
	call NeoOffice_MissionCredit
NeoEast_LilycoveRepeat:
	msgbox NeoEast_LilycoveNext, MSGBOX_DEFAULT
	release
	end

NeoEast_LilycoveScout:
	msgbox NeoEast_RelayText, MSGBOX_DEFAULT
	return

NeoEast_WallyWait::
	msgbox NeoEast_WallyWaitText, MSGBOX_DEFAULT
	release
	end

NeoEast_NormanMemorial::
	lock
	goto_if_unset FLAG_BADGE06_GET, NeoEast_MemorialInscription
	goto_if_set FLAG_NEO_NORMAN_MEMORIAL, NeoEast_MemorialInscription
	msgbox NeoEast_MemorialWallyText, MSGBOX_DEFAULT
	setflag FLAG_NEO_NORMAN_MEMORIAL
NeoEast_MemorialInscription:
	msgbox NeoEast_MemorialText, MSGBOX_DEFAULT
	release
	end

NeoEast_BridgeSign::
	msgbox NeoEast_BridgeText, MSGBOX_SIGN
	end

NeoEast_Log:
	goto_if_set FLAG_NEO_NORMAN_MEMORIAL, NeoEast_LogMemorial
	goto_if_set FLAG_BADGE06_GET, NeoEast_LogWallyWon
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoEast_LogWally
	goto_if_set FLAG_NEO_FORTREE_REPORT, NeoEast_LogLilycove
	msgbox NeoEast_DispatchText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoEast_LogLilycove:
	msgbox NeoEast_FortreeNext, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoEast_LogWally:
	msgbox NeoEast_LilycoveNext, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoEast_LogWallyWon:
	msgbox NeoEast_MemorialHintText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoEast_LogMemorial:
	msgbox NeoEast_MemorialText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoEast_DispatchText:
	.string "HALE: Fortree's patrol is overdue.\p"
	.string "Use the bridge east of MAUVILLE.\n"
	.string "Ask around near FORTREE's MART.$"
NeoEast_FortreeEvidence:
	.string "Two RANGERS left their patrol tags\n"
	.string "with me before heading east.\p"
	.string "Their last note names TEAM NULL.$"
NeoEast_ScoutText:
	.string "That scout you drove off was\n"
	.string "watching this path all morning.$"
NeoEast_FortreeNext:
	.string "The tags list a relay contact\n"
	.string "near LILYCOVE's west entrance.$"
NeoEast_LilycoveEvidence:
	.string "The patrol hid a message here.\p"
	.string "It says to tell WALLY the missing\n"
	.string "crew were taken inland.\p"
	.string "I'll send a copy to HALE.$"
NeoEast_RelayText:
	.string "The scout you stopped was trying\n"
	.string "to seize this relay.$"
NeoEast_LilycoveNext:
	.string "Report to WALLY at PETALBURG GYM.\n"
	.string "The coastal road can take you west.$"
NeoEast_WallyWaitText:
	.string "WALLY: Find the missing patrol's\n"
	.string "relay contact in LILYCOVE first.$"
NeoEast_MemorialWallyText:
	.string "A note in WALLY's handwriting…\p"
	.string "I keep the Gym the way he taught\n"
	.string "me. If NORMAN comes home, he'll\l"
	.string "know where to find me.$"
NeoEast_MemorialHintText:
	.string "BALANCE BADGE earned.\n"
	.string "Visit NORMAN's PETALBURG marker.$"
NeoEast_MemorialText:
	.string "For NORMAN of PETALBURG.\n"
	.string "Until you find your way home.$"
NeoEast_BridgeText:
	.string "ROUTE 118 FOOTBRIDGE\n"
	.string "East to FORTREE via ROUTE 119.$"
