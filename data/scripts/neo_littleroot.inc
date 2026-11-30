NeoArchive_SouthGate::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_NORTH, NeoArchive_GatePass
	goto_if_unset FLAG_BADGE01_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE02_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE03_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE04_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE05_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE06_GET, NeoArchive_GateWait
	goto_if_unset FLAG_NEO_NORMAN_MEMORIAL, NeoArchive_GateWait
NeoArchive_GatePass:
	end

NeoArchive_GateWait:
	lockall
	msgbox NeoArchive_GateText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

NeoArchive_TownOnLoad:
	setmetatile 5, 8, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 14, 8, METATILE_General_RockWall_RockBase, TRUE
	end

NeoArchive_Cabinet::
	setflag FLAG_NEO_ARCHIVE_CABINET
	msgbox NeoArchive_CabinetText, MSGBOX_SIGN
	end

NeoArchive_Journal::
	setflag FLAG_NEO_ARCHIVE_JOURNAL
	msgbox NeoArchive_JournalText, MSGBOX_SIGN
	end

NeoArchive_Recorder::
	setflag FLAG_NEO_ARCHIVE_RECORDER
	msgbox NeoArchive_RecorderText, MSGBOX_SIGN
	end

NeoArchive_PowerOff::
	msgbox NeoArchive_PowerOffText, MSGBOX_SIGN
	end

NeoArchive_Kleavor::
	lockall
	goto_if_set FLAG_NEO_KLEAVOR_RESOLVED, NeoArchive_ClearingSettled
	goto_if_unset FLAG_NEO_ARCHIVE_CABINET, NeoArchive_ClearingWait
	goto_if_unset FLAG_NEO_ARCHIVE_JOURNAL, NeoArchive_ClearingWait
	goto_if_unset FLAG_NEO_ARCHIVE_RECORDER, NeoArchive_ClearingWait
	msgbox NeoArchive_KleavorText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoArchive_ClearEnd
	setwildbattle SPECIES_KLEAVOR, 55
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, NeoArchive_KleavorResolved
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, NeoArchive_KleavorResolved
	goto NeoArchive_ClearEnd

NeoArchive_KleavorResolved:
	setflag FLAG_NEO_KLEAVOR_RESOLVED
NeoArchive_ClearingSettled:
	msgbox NeoArchive_KleavorResolvedText, MSGBOX_DEFAULT
	goto NeoArchive_ClearEnd

NeoArchive_ClearingWait:
	msgbox NeoArchive_ClearingText, MSGBOX_DEFAULT
NeoArchive_ClearEnd:
	releaseall
	end

NeoArchive_Report::
	goto_if_set FLAG_NEO_ARCHIVE_REPORTED, NeoArchive_Log
	goto_if_unset FLAG_NEO_KLEAVOR_RESOLVED, NeoArchive_Log
	goto_if_unset FLAG_NEO_ARCHIVE_CABINET, NeoArchive_Log
	goto_if_unset FLAG_NEO_ARCHIVE_JOURNAL, NeoArchive_Log
	goto_if_unset FLAG_NEO_ARCHIVE_RECORDER, NeoArchive_Log
	setflag FLAG_NEO_ARCHIVE_REPORTED
	call NeoOffice_MissionCredit
	msgbox NeoArchive_ReportText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoArchive_Log::
	goto_if_set FLAG_NEO_ARCHIVE_REPORTED, NeoArchive_LogFiled
	goto_if_set FLAG_NEO_KLEAVOR_RESOLVED, NeoArchive_LogReport
	goto_if_unset FLAG_NEO_ARCHIVE_CABINET, NeoArchive_LogLab
	goto_if_unset FLAG_NEO_ARCHIVE_JOURNAL, NeoArchive_LogLab
	goto_if_unset FLAG_NEO_ARCHIVE_RECORDER, NeoArchive_LogLab
	msgbox NeoArchive_LogClearingText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogFiled:
	msgbox NeoArchive_ReportText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogReport:
	msgbox NeoArchive_KleavorResolvedText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogLab:
	msgbox NeoArchive_LogLabText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoArchive_GateText:
	.string "The trail to LITTLEROOT is closed.\p"
	.string "Earn six BADGES and check\n"
	.string "NORMAN's marker in PETALBURG.$"
NeoArchive_CabinetText:
	.string "Old RANGER intake forms.\p"
	.string "MAY is listed as a field trainee\n"
	.string "under Professor BIRCH.$"
NeoArchive_JournalText:
	.string "MAY marked the last page.\p"
	.string "“Equipment went through\n"
	.string "LILYCOVE. Check the harbor log.”$"
NeoArchive_RecorderText:
	.string "A damaged recording plays.\p"
	.string "“The first shape… the origin…\n"
	.string "We need more evidence.”$"
NeoArchive_PowerOffText:
	.string "The lab has no power.$"
NeoArchive_KleavorText:
	.string "Fresh cuts mark the timber.\p"
	.string "A wild KLEAVOR stirs behind it.\n"
	.string "Approach the clearing?$"
NeoArchive_ClearingText:
	.string "Something cut through this timber.\n"
	.string "Search BIRCH's lab before going in.$"
NeoArchive_KleavorResolvedText:
	.string "The clearing is quiet.\n"
	.string "Call HALE to file your findings.$"
NeoArchive_ReportText:
	.string "HALE: I've logged BIRCH's records.\p"
	.string "We can trace the harbor shipment\n"
	.string "without disturbing the archive.$"
NeoArchive_LogLabText:
	.string "Search BIRCH's abandoned lab in\n"
	.string "LITTLEROOT. Follow ROUTE 101.$"
NeoArchive_LogClearingText:
	.string "Lab evidence collected.\n"
	.string "Check the clearing east of the lab.$"
