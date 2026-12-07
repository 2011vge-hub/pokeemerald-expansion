@ Interactive coordinate events must use a real variable, never TRIGGER_RUN_IMMEDIATELY.
NeoArchive_RockBarrier::
	msgbox NeoArchive_GateText, MSGBOX_NPC
	end

NeoArchive_SouthGate::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_NORTH, NeoArchive_GatePass
	goto_if_unset FLAG_BADGE01_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE02_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE03_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE04_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE05_GET, NeoArchive_GateWait
	goto_if_unset FLAG_BADGE06_GET, NeoArchive_GateWait
	goto_if_unset FLAG_NEO_NORMAN_MEMORIAL, NeoArchive_GateMemorialWait
NeoArchive_GatePass:
	end

NeoArchive_GateWait:
	lockall
	msgbox NeoArchive_GateText, MSGBOX_DEFAULT
	goto NeoArchive_GateStepBack

NeoArchive_GateMemorialWait:
	lockall
	msgbox NeoArchive_GateMemorialText, MSGBOX_DEFAULT
NeoArchive_GateStepBack:
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

@ Called by north approach coordinate events only, after field load is complete.
NeoArchive_TownOnFrame::
	goto_if_unset FLAG_BADGE01_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_BADGE02_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_BADGE03_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_BADGE04_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_BADGE05_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_BADGE06_GET, NeoArchive_TownDenied
	goto_if_unset FLAG_NEO_NORMAN_MEMORIAL, NeoArchive_TownDenied
	goto_if_set FLAG_NEO_ARCHIVE_ARRIVAL, NeoArchive_GatePass
	goto_if_set FLAG_NEO_ARCHIVE_REPORTED, NeoArchive_ArrivalComplete
	lockall
	msgbox NeoArchive_ArrivalText, MSGBOX_DEFAULT
	msgbox NeoArchive_ArrivalLeadText, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NEO_ARCHIVE_ARRIVAL
	releaseall
	end

NeoArchive_ArrivalComplete:
	setflag FLAG_NEO_ARCHIVE_ARRIVAL
	end

NeoArchive_TownDenied:
	lockall
	msgbox NeoArchive_TownDeniedText, MSGBOX_DEFAULT
	closemessage
	warp MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 7, 6
	waitstate
	releaseall
	end

@ House closures are baked into the native layout, not a load script.
NeoArchive_TownOnLoad:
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
	removeobject LOCALID_NEO_ARCHIVE_KLEAVOR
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
	goto NeoEast_LogAfterArchive

NeoArchive_Log::
	goto_if_set FLAG_NEO_ARCHIVE_REPORTED, NeoArchive_LogFiled
	goto_if_unset FLAG_NEO_ARCHIVE_CABINET, NeoArchive_LogCabinet
	goto_if_unset FLAG_NEO_ARCHIVE_JOURNAL, NeoArchive_LogJournal
	goto_if_unset FLAG_NEO_ARCHIVE_RECORDER, NeoArchive_LogRecorder
	goto_if_set FLAG_NEO_KLEAVOR_RESOLVED, NeoArchive_LogReport
	msgbox NeoArchive_LogClearingText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogFiled:
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoArchive_NullDebriefLog
	goto_if_set FLAG_NEO_NULL_BIRCH_RESCUED, NeoArchive_NullHQLog
	goto NeoEast_LogAfterArchive
NeoArchive_LogReport:
	msgbox NeoArchive_KleavorResolvedText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogLab:
	msgbox NeoArchive_LogLabText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoArchive_GateText:
	.string "RANGER RESTRICTION:\n"
	.string "LITTLEROOT is unsafe.\p"
	.string "Earn six GYM BADGES before\n"
	.string "entering the abandoned town.$"

NeoArchive_GateMemorialText:
	.string "Your rank meets the requirement.\p"
	.string "Check NORMAN's memorial in\n"
	.string "PETALBURG before proceeding.$"

NeoArchive_TownDeniedText:
	.string "Restricted RANGER area.\p"
	.string "Six BADGES and NORMAN's memorial\n"
	.string "are required for this mission.\p"
	.string "Return to the OLDALE checkpoint.$"

NeoArchive_ArrivalText:
	.string "LITTLEROOT…\p"
	.string "The old settlement is silent.\n"
	.string "The forest has reclaimed the roads.\p"
	.string "Fresh cuts in the timber break\n"
	.string "through years of overgrowth.$"

NeoArchive_ArrivalLeadText:
	.string "RANGER FIELD OBJECTIVE:\n"
	.string "Search Professor BIRCH's lab.\p"
	.string "Inspect the records and recorder.\n"
	.string "Then investigate the clearing.$"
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
	.string "We can trace the harbor shipment.\p"
	.string "Head east and check in with WINONA.$"
NeoArchive_LogLabText:
	.string "Search BIRCH's abandoned lab in\n"
	.string "LITTLEROOT. Follow ROUTE 101.$"
NeoArchive_LogClearingText:
	.string "Lab evidence collected.\n"
	.string "Check the clearing east of the lab.$"

NeoArchive_ArrivalMarker::
	goto_if_unset FLAG_NEO_ARCHIVE_ARRIVAL, NeoArchive_TownOnFrame
	msgbox NeoArchive_ArrivalLeadText, MSGBOX_SIGN
	end

@ A brief, non-revealing encounter. May's allegiance remains secret.
NeoArchive_May::
	lockall
	faceplayer
	goto_if_set FLAG_NEO_ARCHIVE_MAY_MET, NeoArchive_MayEnd
	msgbox NeoArchive_MayText, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NEO_ARCHIVE_MAY_MET
	removeobject LOCALID_NEO_ARCHIVE_MAY
NeoArchive_MayEnd:
	releaseall
	end

NeoArchive_MayText:
	.string "MAY: So HALE sent you here.\p"
	.string "I remember these streets before\n"
	.string "the forest took them back.\p"
	.string "Some things are worth protecting.\n"
	.string "Even when nobody else understands.\p"
	.string "Be careful around the old lab.\n"
	.string "Not everything here is abandoned.$"

NeoArchive_ArchiveScout::
	trainerbattle_single TRAINER_NEO_ARCHIVE_SCOUT, NeoArchive_ArchiveScoutIntro, NeoArchive_ArchiveScoutDefeat
	msgbox NeoArchive_ArchiveScoutAfter, MSGBOX_AUTOCLOSE
	end
NeoArchive_ArchiveScoutIntro:
	.string "You don't belong in the archive.\p"
	.string "Turn back while you still can!$"
NeoArchive_ArchiveScoutDefeat:
	.string "You got past my patrol...$"
NeoArchive_ArchiveScoutAfter:
	.string "The records are not yours to take.$"

NeoArchive_ArchiveGuard::
	trainerbattle_double TRAINER_NEO_ARCHIVE_GUARD, NeoArchive_ArchiveGuardIntro, NeoArchive_ArchiveGuardDefeat, NeoArchive_ArchiveGuardNeedTwo
	msgbox NeoArchive_ArchiveGuardAfter, MSGBOX_AUTOCLOSE
	end
NeoArchive_ArchiveGuardIntro:
	.string "A RANGER? You're persistent.\p"
	.string "Let's see how well you coordinate.$"
NeoArchive_ArchiveGuardDefeat:
	.string "Your partners worked well together.$"
NeoArchive_ArchiveGuardAfter:
	.string "We won't abandon our objective.$"
NeoArchive_ArchiveGuardNeedTwo:
	.string "Bring two POKéMON that can battle.$"

NeoArchive_NullHQLog:
	msgbox NeoArchive_NullHQText, MSGBOX_DEFAULT
	goto NeoLog_Close
@ Read-only, newest earned milestone first. Never award field gear here.
NeoArchive_NullDebriefLog:
	goto_if_set FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, NeoArchive_DewfordProgress
	goto_if_set FLAG_NEO_SKY_BELL_TAKEN, NeoArchive_ReturnPyre
	goto_if_set FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, NeoArchive_SkyAssignment
	msgbox NeoArchive_NullDebriefText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_DewfordProgress:
	goto_if_set FLAG_BADGE07_GET, NeoArchive_DeepwaterProgress
	msgbox NeoArchive_BrawlyAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_DeepwaterProgress:
	goto_if_set FLAG_BADGE08_GET, NeoArchive_CoralProgress
	goto_if_set FLAG_NEO_DEEPWATER_CERTIFIED, NeoArchive_CoralAssignment
	msgbox NeoArchive_DeepwaterAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_CoralAssignment:
	msgbox NeoArchive_CoralAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_CoralProgress:
	goto_if_set FLAG_NEO_BRINEY_FINAL_GEAR, NeoArchive_LeagueAssignment
	msgbox NeoArchive_BrineyAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LeagueAssignment:
	goto_if_set FLAG_SYS_GAME_CLEAR, NeoArchive_LeagueComplete
	msgbox NeoArchive_LeagueAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LeagueComplete:
	msgbox NeoArchive_LeagueCompleteText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_SkyAssignment:
	msgbox NeoArchive_SkyAssignmentText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_ReturnPyre:
	msgbox NeoArchive_ReturnPyreText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_ReturnPyreText:
	.string "MAY took the WATER BELL.\n"
	.string "Return to PHOEBE at MT. PYRE.$"
NeoArchive_SkyAssignmentText:
	.string "PHOEBE says the WATER BELL is at\n"
	.string "SKY PILLAR. Investigate the summit.$"

NeoArchive_BrawlyAssignmentText:
	.string "HALE cleared you for DEWFORD GYM.\n"
	.string "Challenge BRAWLY for badge seven.$"
NeoArchive_DeepwaterAssignmentText:
	.string "Badge seven earned. See TECH REMY\n"
	.string "at MOSSDEEP RANGER HQ, floor 2.$"
NeoArchive_CoralAssignmentText:
	.string "DEEPWATER SUIT active. Your next\n"
	.string "GYM is CORAL's in PACIFIDLOG.$"
NeoArchive_BrineyAssignmentText:
	.string "Badge eight earned. Visit BRINEY\n"
	.string "at his cottage on ROUTE 104.$"
NeoArchive_LeagueAssignmentText:
	.string "Field gear complete. Head for the\n"
	.string "POKéMON LEAGUE at EVER GRANDE.$"
NeoArchive_LeagueCompleteText:
	.string "LEAGUE challenge complete.\n"
	.string "Your field certifications remain.$"
NeoArchive_NullHQText:
	.string "BIRCH rescued. Report to MOSSDEEP\nRANGER HQ for the briefing.$"
NeoArchive_NullDebriefText:
	.string "BIRCH is safe. Meet PHOEBE on the\n"
	.string "summit of MT. PYRE.$"

NeoArchive_LogCabinet:
	msgbox NeoArchive_LogCabinetText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogJournal:
	msgbox NeoArchive_LogJournalText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogRecorder:
	msgbox NeoArchive_LogRecorderText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoArchive_LogCabinetText:
	.string "LITTLEROOT: Search the cabinet\n"
	.string "inside BIRCH's old lab.$"
NeoArchive_LogJournalText:
	.string "LITTLEROOT: Read the journal\n"
	.string "inside BIRCH's old lab.$"
NeoArchive_LogRecorderText:
	.string "LITTLEROOT: Check the recorder\n"
	.string "inside BIRCH's old lab.$"
