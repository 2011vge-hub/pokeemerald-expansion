NeoEast_IncomingDispatch::
	goto_if_set FLAG_NEO_EAST_DISPATCH, Common_EventScript_NopReturn
	setflag FLAG_NEO_EAST_DISPATCH
	pokenavcall NeoEast_DispatchText
	waitmessage
	closemessage
	return

NeoEast_FortreeWitness::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE06_GET, NeoEast_WallyWait
	goto_if_set FLAG_NEO_FORTREE_REPORT, NeoEast_FortreeRepeat
	goto_if_not_defeated TRAINER_FABIAN, NeoEast_FortreeScoutPending
	msgbox NeoEast_FortreeEvidence, MSGBOX_DEFAULT
	call_if_defeated TRAINER_FABIAN, NeoEast_FortreeScout
	setflag FLAG_NEO_FORTREE_REPORT
	call NeoOffice_MissionCredit
	closemessage
	pokenavcall NeoEast_HalePatrolCallText
	waitmessage
	closemessage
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
	goto_if_unset FLAG_BADGE06_GET, NeoEast_WallyWait
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoEast_LilycoveRepeat
	goto_if_unset FLAG_NEO_FORTREE_REPORT, NeoEast_LilycovePatrolPending
	goto_if_not_defeated TRAINER_LEONEL, NeoEast_LilycoveScoutPending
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

NeoEast_FortreeScoutPending:
	msgbox NeoEast_FortreeScoutPendingText, MSGBOX_DEFAULT
	release
	end

NeoEast_LilycovePatrolPending:
	msgbox NeoEast_FortreeFirstText, MSGBOX_DEFAULT
	release
	end

NeoEast_LilycoveScoutPending:
	msgbox NeoEast_LilycoveScoutPendingText, MSGBOX_DEFAULT
	release
	end

NeoEast_WallyWait::
	msgbox NeoEast_WallyWaitText, MSGBOX_DEFAULT
	release
	end

NeoEast_NormanMemorial::
	lockall
	goto_if_unset FLAG_BADGE06_GET, NeoEast_MemorialInscription
	goto_if_set FLAG_NEO_NORMAN_MEMORIAL, NeoEast_MemorialInscription
	msgbox NeoEast_MemorialWallyText, MSGBOX_DEFAULT
	setflag FLAG_NEO_NORMAN_MEMORIAL
NeoEast_MemorialInscription:
	msgbox NeoEast_MemorialText, MSGBOX_DEFAULT
	releaseall
	end

NeoEast_BridgeSign::
	msgbox NeoEast_BridgeText, MSGBOX_SIGN
	end

NeoEast_Log:
	goto_if_set FLAG_BADGE06_GET, NeoEast_LogAfterWally
	msgbox NeoEast_DispatchText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoEast_LogAfterWally:
	goto_if_set FLAG_NEO_NORMAN_MEMORIAL, NeoEast_LogMemorial
	goto NeoEast_LogWallyWon
NeoEast_LogAfterArchive::
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoEast_LogWally
	goto_if_set FLAG_NEO_FORTREE_REPORT, NeoEast_LogLilycove
	msgbox NeoEast_FortreeDispatchText, MSGBOX_DEFAULT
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
	goto NeoArchive_Log

NeoEast_DispatchText:
	.string "HALE: Well done at MAUVILLE.\p"
	.string "Your next assignment: PETALBURG.\n"
	.string "Earn WALLY's sixth GYM BADGE.$"

NeoEast_FortreeDispatchText:
	.string "HALE: FORTREE's patrol is overdue.\p"
	.string "Use the bridge east of MAUVILLE.\n"
	.string "Find WINONA in the evacuated town.$"

NeoEast_FortreeScoutPendingText:
	.string "WINONA: A scout in black is\n"
	.string "watching ROUTE 119.\p"
	.string "Drive that scout off before I\n"
	.string "hand you the patrol's report.\p"
	.string "Bring two POKéMON ready to battle.$"
NeoEast_FortreeFirstText:
	.string "Speak to the patrol contact in\n"
	.string "FORTREE before coming here.$"
NeoEast_LilycoveScoutPendingText:
	.string "A NULL scout is on ROUTE 120.\p"
	.string "I can't risk sending the relay\n"
	.string "while they're watching us.\p"
	.string "Bring two POKéMON ready to battle.$"

NeoEast_FortreeEvidence:
	.string "WINONA: Two RANGERS left their\n"
	.string "patrol tags with me.\p"
	.string "They were investigating signals\n"
	.string "from a restricted RANGER channel.\p"
	.string "Their last note names TEAM NULL.\n"
	.string "I haven't heard from them since.$"

NeoEast_ScoutText:
	.string "That scout you drove off was\n"
	.string "watching this path all morning.$"

NeoEast_FortreeNext:
	.string "Find the girl in LILYCOVE, west\n"
	.string "of the POKéMON CENTER.\p"
	.string "She is our relay contact.$"

NeoEast_LilycoveEvidence:
	.string "The patrol hid a message here.\p"
	.string "Someone was tracking their calls.\n"
	.string "They stopped using the radio.\p"
	.string "Their last note says the missing\n"
	.string "crew were taken inland.\p"
	.string "I'll send a copy to HALE.\n"
	.string "Please find out what happened.$"

NeoEast_RelayText:
	.string "The scout you stopped was trying\n"
	.string "to seize this relay.$"

NeoEast_LilycoveNext:
	.string "Report to the former FORTREE GYM.\n"
	.string "Keep your RANGER gear ready.$"

NeoEast_WallyWaitText:
	.string "HALE: Earn WALLY's sixth BADGE\n"
	.string "in PETALBURG before heading east.$"

NeoEast_MemorialWallyText:
	.string "A note in WALLY's handwriting…\p"
	.string "I keep the Gym the way he taught\n"
	.string "me. If NORMAN comes home, he'll\l"
	.string "know where to find me.$"

NeoEast_MemorialHintText:
	.string "BALANCE BADGE earned.\n"
	.string "Read NORMAN's PETALBURG tribute.\p"
	.string "Ask the boy southwest of the GYM\n"
	.string "if you cannot see the marker.$"

NeoEast_MemorialText:
	.string "For NORMAN of PETALBURG.\n"
	.string "Until you find your way home.$"

NeoEast_BridgeText:
	.string "ROUTE 118 FOOTBRIDGE\n"
	.string "East to FORTREE via ROUTE 119.$"

NeoEast_HalePatrolCallText:
	.string "HALE: Good work finding the tags.\p"
	.string "Find the girl west of LILYCOVE's\n"
	.string "POKéMON CENTER.\p"
	.string "Watch for scouts on ROUTE 120.$"
