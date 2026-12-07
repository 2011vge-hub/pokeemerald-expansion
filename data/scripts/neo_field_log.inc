NeoRanger_FieldLog::
	lockall
	goto_if_set FLAG_NEO_MAUVILLE_BRIEFED, NeoLog_Summit
	goto_if_set FLAG_NEO_RELIC_BADGE, Relicrest_LogBadge
	goto_if_set FLAG_NEO_RELICREST_CLEARANCE, Relicrest_LogProgress
	goto_if_set FLAG_NEO_C4_STERN_REVIEWED, NeoLog_SternReviewed
	goto_if_set FLAG_NEO_C4_REPORTED, NeoLog_Filed
	goto_if_set FLAG_NEO_C4_SURVEY, NeoLog_ReturnReport
	goto_if_set FLAG_NEO_C4_BRIEF, NeoLog_RefugeTravel
	goto_if_eq VAR_NEO_CH3_STEP, 9, NeoLog_Dewford
	goto_if_eq VAR_NEO_CH3_STEP, 8, NeoLog_RelayReport
	goto_if_eq VAR_NEO_CH3_STEP, 12, NeoLog_Copy
	goto_if_eq VAR_NEO_CH3_STEP, 11, NeoLog_Guard
	goto_if_eq VAR_NEO_CH3_STEP, 7, NeoLog_Crew
	goto_if_eq VAR_NEO_CH3_STEP, 6, NeoLog_Cutter
	goto_if_set FLAG_NEO_C2_DEBRIEF_DONE, NeoLog_Badge
	goto_if_set FLAG_NEO_C2_BRINEY_REPORTED, NeoLog_Liaison
	goto_if_set FLAG_NEO_C2_AQUA_DONE, NeoLog_Briney
	goto_if_set FLAG_NEO_C2_CUTTER_DEMO, NeoLog_Cargo
	goto_if_set FLAG_NEO_C2_MAGMA_DONE, NeoLog_Demo
	goto_if_set FLAG_NEO_C2_RIVAL_MET, NeoLog_Woods
	goto_if_set FLAG_NEO_C1_FLIGHT_RUSTBORO, NeoLog_Rival
	goto_if_ge VAR_NEO_FERRY_DISPATCH, 5, NeoLog_Hale
	goto_if_eq VAR_NEO_FERRY_DISPATCH, 4, NeoLog_Dock
	goto_if_eq VAR_NEO_FERRY_DISPATCH, 3, NeoLog_Rescue
	goto_if_eq VAR_NEO_FERRY_DISPATCH, 2, NeoLog_Sailor
	msgbox NeoLog_OrientationText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_SternReviewed:
	goto_if_set FLAG_NEO_C4_REPORTED, NeoLog_InlandPending
	msgbox NeoLog_MeetSlateportHaleText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_InlandPending:
	msgbox NeoLog_InlandPendingText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_InlandPendingText:
	.string "Dewford and Slateport reports filed.\p"
	.string "Confirm inland clearance with HALE\n"
	.string "at the shipyard research room.$"
NeoLog_Filed:
	msgbox NeoLog_FiledText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_ReturnReport:
	goto_if_eq VAR_BOARD_BRINEY_BOAT_STATE, 2, NeoLog_HaleReport
NeoLog_SailHome:
	msgbox NeoLog_SailHomeText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_HaleReport:
	msgbox NeoLog_HaleReportText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_RefugeTravel:
	goto_if_eq VAR_BOARD_BRINEY_BOAT_STATE, 2, NeoLog_Dewford
NeoLog_RefugeProgress:
	goto_if_set FLAG_NEO_C4_CREW_CHECKED, NeoLog_CrewChecked
	goto_if_unset FLAG_NEO_C4_WORKER_SAFE, NeoLog_Worker
	goto_if_unset FLAG_NEO_C4_COURIER_SAFE, NeoLog_Courier
	goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, NeoLog_Assistant
	goto_if_set FLAG_NEO_C4_READING_CHECKED, NeoLog_Bunks
	msgbox NeoLog_RefugeText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Worker:
	msgbox NeoLog_WorkerText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Courier:
	msgbox NeoLog_CourierText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Assistant:
	msgbox NeoLog_AssistantText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_CrewChecked:
	goto_if_set FLAG_NEO_C4_READING_CHECKED, NeoLog_CaveReport
	msgbox NeoLog_GaugeText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Bunks:
	msgbox NeoLog_BunksText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_CaveReport:
	msgbox NeoLog_CaveReportText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Dewford:
	goto_if_eq VAR_BOARD_BRINEY_BOAT_STATE, 2, NeoLog_DewfordPassage
	goto_if_set FLAG_VISITED_DEWFORD_TOWN, NeoLog_DewfordBrief
NeoLog_DewfordPassage:
	msgbox NeoLog_DewfordText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_DewfordBrief:
	msgbox NeoLog_DewfordBriefText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_RelayReport:
	msgbox NeoLog_RelayReportText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Copy:
	msgbox NeoLog_CopyText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Guard:
	msgbox NeoLog_GuardText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Crew:
	msgbox NeoLog_CrewText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Cutter:
	msgbox NeoLog_CutterText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Badge:
	goto_if_set FLAG_BADGE01_GET, NeoLog_Certification
	msgbox NeoLog_BadgeText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Certification:
	goto_if_set FLAG_NEO_PLAYER_CUTTER, NeoLog_Promotion
	msgbox NeoLog_CertificationText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Promotion:
	msgbox NeoLog_PromotionText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Liaison:
	msgbox NeoLog_LiaisonText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Briney:
	msgbox NeoLog_BrineyText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Cargo:
	msgbox NeoLog_CargoText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Demo:
	msgbox NeoLog_DemoText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Woods:
	goto_if_set FLAG_DEFEATED_RIVAL_ROUTE_104, NeoLog_WoodsReady
	msgbox NeoLog_SparText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_WoodsReady:
	msgbox NeoLog_WoodsText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Rival:
	msgbox NeoLog_RivalText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Hale:
	msgbox NeoLog_HaleText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Dock:
	msgbox NeoLog_DockText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Rescue:
	msgbox NeoLog_RescueText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Sailor:
	msgbox NeoLog_SailorText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_Close:
	releaseall
	end
NeoLog_FiledText:
	.string "Dewford survey filed with HALE.\p"
	.string "Meet STERN at SLATEPORT's\n"
	.string "shipyard, second floor.$"
NeoLog_SailHomeText:
	.string "Ask BRINEY to sail to SLATEPORT.\p"
	.string "Meet STERN at his shipyard,\n"
	.string "second floor.$"
NeoLog_HaleReportText:
	.string "Ask BRINEY at ROUTE 104 to\n"
	.string "take you back to DEWFORD.\p"
	.string "Then sail to SLATEPORT. Find\n"
	.string "STERN at his shipyard, floor 2.$"
NeoLog_WorkerText:
	.string "DEWFORD: Search B3F for the\n"
	.string "missing repair worker.$"
NeoLog_CourierText:
	.string "Worker accounted for.\p"
	.string "Search B4F for the courier.$"
NeoLog_AssistantText:
	.string "Worker and courier are safe.\p"
	.string "Find the assistant on B5F.\n"
	.string "Resolve the NEO AQUA incident.$"
NeoLog_RefugeText:
	.string "Return to the refuge on 1F.\p"
	.string "Check the warden's roster.$"
NeoLog_BunksText:
	.string "Gauge readings copied.\p"
	.string "Return to the refuge on 1F.\n"
	.string "Report to the bunk warden.$"
NeoLog_GaugeText:
	.string "Refuge crew accounted for.\p"
	.string "Speak to the assistant on B5F\n"
	.string "for the pressure readings.$"
NeoLog_CaveReportText:
	.string "Both checks are complete.\p"
	.string "Return up the refuge ladder.\n"
	.string "Report to the Hiker near the\l"
	.string "cave entrance.$"
NeoLog_DewfordText:
	.string "Ask BRINEY at his ROUTE 104\n"
	.string "cottage for passage to DEWFORD.\p"
	.string "Find BRAWLY by the GYM on B2F.$"
NeoLog_DewfordBriefText:
	.string "Enter DEWFORD UNDERGROUND.\p"
	.string "Meet BRAWLY by the GYM on B2F.$"
NeoLog_RelayReportText:
	.string "Take the relay copy to Hale.\nHis office is in west Rustboro.$"
NeoLog_CopyText:
	.string "Rusturf Tunnel: copy the log\nfrom the relay near the guard.$"
NeoLog_GuardText:
	.string "The technicians are safe.\nConfront the Rusturf relay guard.$"
NeoLog_CrewText:
	.string "Enter Rusturf from Route 116.\nFind the stranded technicians.$"
NeoLog_CutterText:
	.string "Route 116, east of Rustboro.\nUse your Cutter near the berries.$"
NeoLog_BadgeText:
	.string "Earn Roxanne's Stone Badge.\n"
	.string "Revisit her at the UNIVERSITY.$"
NeoLog_CertificationText:
	.string "STONE BADGE earned!\p"
	.string "Visit ROXANNE on UNIVERSITY 4F\n"
	.string "to receive your CUTTER upgrade.$"

NeoLog_PromotionText:
	.string "CUTTER acquired!\p"
	.string "Report to HALE at the west\n"
	.string "field office for Rank 2.$"
NeoLog_LiaisonText:
	.string "Return to RUSTBORO UNIVERSITY.\p"
	.string "Find the field student outside\n"
	.string "the university entrance. Give\l"
	.string "BRINEY's manifest number.$"
NeoLog_BrineyText:
	.string "The cargo is safe. Find Briney\nin his cottage on Route 104.$"
NeoLog_CargoText:
	.string "Follow Route 104 south.\nCheck on the relief crew and\ltheir cargo near the cottage.$"
NeoLog_DemoText:
	.string "Find your partner by the fallen\ntrees in Petalburg Woods.$"
NeoLog_SparText:
	.string "Meet your partner on ROUTE 104\n"
	.string "outside the WOODS for a spar.$"
NeoLog_WoodsText:
	.string "Follow Route 104 into the Woods.\nFind the Devon researcher and\lspeak to the Neo Magma grunt.$"
NeoLog_RivalText:
	.string "Meet your Ranger contact by\nthe Rustboro University steps.$"
NeoLog_HaleText:
	.string "All passengers accounted for.\nReport to Hale at waterfront HQ.$"
NeoLog_DockText:
	.string "Take the child and Poochyena\nto the waterfront ferry crew.$"
NeoLog_RescueText:
	.string "A child is missing. Search near\nthe Mart and the lower stairs.$"
NeoLog_SailorText:
	.string "Check in with the ferry crew\nat the waterfront Ranger HQ.$"
NeoLog_OrientationText:
	.string "Meet the dispatch team and\nchoose your Ranger partner.$"

NeoLog_MeetSlateportHaleText:
	.string "STERN compared the readings.\p"
	.string "Speak to HALE on the second\n"
	.string "floor of STERN's shipyard.$"

NeoLog_Summit:
	buffernumberstring STR_VAR_1, VAR_NEO_RANGER_MISSIONS
	buffernumberstring STR_VAR_2, VAR_NEO_RANGER_RANK
	msgbox NeoLog_CallHaleText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, NeoLog_CallHale
	goto NeoLog_SummitStatus

NeoLog_CallHale:
	playse SE_PIN
	goto_if_set FLAG_NEO_ARCHIVE_REPORTED, NeoArchive_Log
	goto_if_set FLAG_NEO_KLEAVOR_RESOLVED, NeoArchive_Report
	goto_if_set FLAG_BADGE05_GET, NeoEast_Log
	goto_if_set FLAG_NEO_HALE_SUMMIT_REPORTED, NeoLog_SummitStatus
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, NeoLog_ReportSummit
	goto NeoLog_SummitStatus

NeoLog_ReportSummit:
	goto_if_set FLAG_NEO_HALE_SUMMIT_REPORTED, NeoLog_SummitStatus
	setflag FLAG_NEO_HALE_SUMMIT_REPORTED
	call NeoOffice_MissionCredit
	msgbox NeoLog_SummitReportText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_SummitStatus:
	goto_if_set FLAG_BADGE05_GET, NeoEast_Log
	goto_if_set FLAG_BADGE04_GET, NeoLog_TideBadge
	goto_if_set FLAG_BADGE03_GET, NeoLog_SummitBadge
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, NeoLog_SummitLavaridge
	goto_if_set FLAG_NEO_PYRAMID_REPORT, NeoLog_SummitCable
	msgbox NeoLog_SummitSurveyText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_SummitCable:
	msgbox NeoLog_SummitCableText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_SummitLavaridge:
	msgbox NeoLog_SummitLavaridgeText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_SummitBadge:
	goto_if_set FLAG_BADGE04_GET, NeoLog_TideBadge
	msgbox NeoLog_SummitBadgeText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_CallHaleText:
	.string "Ranger rank: {STR_VAR_2}\n"
	.string "Missions filed: {STR_VAR_1}\p"
	.string "Call Commander HALE?$"

NeoLog_SummitSurveyText:
	.string "Check in with the surveyor at\n"
	.string "the RELICREST excavation.$"

NeoLog_SummitCableText:
	.string "Emergency assignment: MT. CHIMNEY.\p"
	.string "Take the cable car on ROUTE 112.\n"
	.string "Promotion review is on hold.$"

NeoLog_SummitReportText:
	.string "HALE: Summit report received.\n"
	.string "I'll look into VOLCANION.\p"
	.string "Check in with FLANNERY while\n"
	.string "you're in LAVARIDGE.$"

NeoLog_SummitLavaridgeText:
	.string "The summit is secure.\n"
	.string "Check in with FLANNERY.$"

NeoLog_SummitBadgeText:
	.string "HEAT BADGE earned.\n"
	.string "Check in at the SLATEPORT shipyard.$"

NeoLog_TideBadge:
	goto_if_set FLAG_BADGE05_GET, NeoEast_Log
	goto_if_set FLAG_NEO_GRID_REPORTED, NeoLog_GridGym
	goto_if_set FLAG_NEO_GRID_ASSIGNED, NeoLog_GridAssigned
	msgbox NeoLog_TideBadgeText, MSGBOX_DEFAULT
	goto NeoLog_Close

NeoLog_TideBadgeText:
	.string "TIDE BADGE earned.\n"
	.string "Find the engineer near the\lGAME CORNER in MAUVILLE.$"

NeoLog_GridGym:
	msgbox NeoLog_GridGymText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_GridGymText:
	.string "The grid is safe. Challenge\nWATTSON at the MAUVILLE GYM.$"

NeoLog_GridAssigned:
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, NeoLog_GridReport
	msgbox NeoLog_GridAssignedText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_GridReport:
	msgbox NeoLog_GridReportText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoLog_GridAssignedText:
	.string "Take the engineer's shuttle.\n"
	.string "Shut down NEW MAUVILLE's generator.$"
NeoLog_GridReportText:
	.string "Generator isolated. Report to\n"
	.string "the engineer at the GAME CORNER.$"

NeoNav_StevenRelicrest::
	pokenavcall NeoNav_StevenRelicrestText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenRelicrestText:
	.string "STEVEN: You reached RELICREST?\n"
	.string "Wonderful! Explore the bazaar.\p"
	.string "It lives up to its name!\n"
	.string "Say hello to PROF. CAYTON for me!$"

NeoNav_StevenLavaridge::
	pokenavcall NeoNav_StevenLavaridgeText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenLavaridgeText:
	.string "STEVEN: In LAVARIDGE, are you?\n"
	.string "FLANNERY is no joke!\p"
	.string "The old man inside the MART\n"
	.string "sells armor for CHARCADET.$"

NeoNav_StevenDesert::
	pokenavcall NeoNav_StevenDesertText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenDesertText:
	.string "STEVEN: The desert? I can barely\n"
	.string "hear you over that wind!\p"
	.string "Try looking for GIBLE there.\n"
	.string "Watch out for the sandstorms!$"

NeoNav_StevenSlateport::
	pokenavcall NeoNav_StevenSlateportText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenSlateportText:
	.string "STEVEN: SLATEPORT! STERN really\n"
	.string "became our deep-sea expert.\p"
	.string "Electric moves help, but watch\n"
	.string "out for LANTURN's VOLT ABSORB.\p"
	.string "Enjoy the market. Good luck!$"

NeoNav_StevenFortree::
	pokenavcall NeoNav_StevenFortreeText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenFortreeText:
	.string "STEVEN: FORTREE is so quiet now.\n"
	.string "Check in with WINONA.\p"
	.string "The POKéMON CENTER is still open.\n"
	.string "Take care on the forest paths.$"

NeoNav_StevenRoute119::
	pokenavcall NeoNav_StevenRoute119Text
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenRoute119Text:
	.string "STEVEN: On ROUTE 119? Look near\n"
	.string "the house for a rare item dealer.\p"
	.string "SCYTHER live in the long grass.\p"
	.string "Look for levels 32 to 35.\n"
	.string "The dealer sells BLACK AUGURITE.$"

NeoNav_StevenDewford::
	pokenavcall NeoNav_StevenDewfordText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenDewfordText:
	.string "STEVEN: Exploring DEWFORD?\n"
	.string "Check each ladder carefully.\p"
	.string "Ask the locals for directions.\n"
	.string "HALE can explain your assignment.$"


@ Contact menu uses a transient region selector set by the Start menu. No persistent contact flags.
NeoNav_Contacts::
	lockall
NeoNav_Home:
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_HomeWithFly
	multichoice 0, 0, MULTI_NEO_NAV_HOME, FALSE
	switch VAR_RESULT
	case 0, NeoNav_MissionLog
	case 1, NeoNav_Comms
	case 2, NeoNav_Tips
	goto NeoLog_Close

NeoNav_HomeWithFly:
	multichoice 0, 0, MULTI_NEO_NAV_HOME_FLY, FALSE
	switch VAR_RESULT
	case 0, NeoNav_MissionLog
	case 1, NeoNav_Comms
	case 2, NeoNav_Tips
	case 3, NeoNav_Fly
	goto NeoLog_Close

NeoNav_Fly:
	callnative NeoRanger_CheckFly
	goto_if_eq VAR_RESULT, FALSE, NeoNav_FlyUnavailable
	fadescreen FADE_TO_BLACK
	releaseall
	callnative NeoRanger_OpenFlyMap
	end

NeoNav_FlyUnavailable:
	msgbox NeoNav_FlyUnavailableText, MSGBOX_DEFAULT
	goto NeoNav_Home
NeoNav_FlyUnavailableText:
	.string "FLY cannot be used here.$"

NeoNav_Comms:
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, NeoNav_CommsNessa
	multichoice 0, 0, MULTI_NEO_NAV_COMMS_VERN, FALSE
	goto NeoNav_CommsChoice
NeoNav_CommsNessa:
	multichoice 0, 0, MULTI_NEO_NAV_COMMS_NESSA, FALSE
NeoNav_CommsChoice:
	switch VAR_RESULT
	case 0, NeoNav_Hale
	case 1, NeoNav_Partner
	goto NeoNav_Home

NeoNav_Tips:
	multichoice 0, 0, MULTI_NEO_NAV_TIPS, FALSE
	switch VAR_RESULT
	case 0, NeoNav_Steven
	case 1, NeoNav_May
	case 2, NeoNav_Roxanne
	goto NeoNav_Home
NeoNav_MissionLog:
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoNav_NullStatus
	goto_if_set FLAG_NEO_MAUVILLE_BRIEFED, NeoLog_SummitStatus
	releaseall
	goto NeoRanger_FieldLog
NeoNav_Hale:
	goto_if_set FLAG_NEO_C1_FLIGHT_RUSTBORO, NeoNav_HaleRegistered
	goto_if_unset FLAG_NEO_MAUVILLE_BRIEFED, NeoNav_NoSignal
NeoNav_HaleRegistered:
	goto_if_set FLAG_NEO_LILYCOVE_REPORT, NeoNav_NullHale
	goto_if_set FLAG_NEO_MAUVILLE_BRIEFED, NeoLog_CallHale
	goto NeoNav_MissionLog
NeoNav_Steven:
	goto_if_set FLAG_REGISTERED_STEVEN_POKENAV, NeoNav_StevenRegistered
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_NoSignal
NeoNav_StevenRegistered:
	switch VAR_0x8004
	case 1, NeoNav_StevenRelicrest
	case 2, NeoNav_StevenLavaridge
	case 3, NeoNav_StevenDesert
	case 4, NeoNav_StevenSlateport
	case 5, NeoNav_StevenFortree
	case 6, NeoNav_StevenRoute119
	case 7, NeoNav_StevenDewford
	case 8, NeoNav_StevenMauville
	case 9, NeoNav_StevenPetalburg
	case 10, NeoNav_StevenLilycove
	case 11, NeoNav_StevenInstitute
	case 12, NeoNav_StevenRoute120
	pokenavcall NeoNav_StevenDefaultText
	goto NeoNav_EndCall
NeoNav_Partner:
	goto_if_unset FLAG_NEO_C2_RIVAL_MET, NeoNav_PartnerUnavailable
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, NeoNav_PartnerNessa
	pokenavcall NeoNav_VernText
	goto NeoNav_PartnerStatus
NeoNav_PartnerNessa:
	pokenavcall NeoNav_NessaText
NeoNav_PartnerStatus:
	waitmessage
	closemessage
	goto_if_set FLAG_NEO_NULL_BIRCH_RESCUED, NeoNav_PartnerHQCheck
	goto_if_unset FLAG_DEFEATED_RIVAL_ROUTE_104, NeoNav_PartnerEarlyCheck
	goto_if_unset FLAG_NEO_VS_SEEKER_RECEIVED, NeoNav_PartnerGiftCheck
	goto NeoNav_PartnerTraining
NeoNav_PartnerEarlyCheck:
	goto_if_set FLAG_NEO_C2_MAGMA_DONE, NeoNav_PartnerGiftCheck
	msgbox NeoNav_PartnerRoute104Text, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_PartnerGiftCheck:
	goto_if_unset FLAG_DEFEATED_LAVARIDGE_GYM, NeoNav_PartnerTraining
	msgbox NeoNav_PartnerLavaridgeText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_PartnerTraining:
	msgbox NeoNav_PartnerTrainingText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_PartnerUnavailable:
	msgbox NeoNav_PartnerUnavailableText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_Roxanne:
	goto_if_unset FLAG_BADGE01_GET, NeoNav_NoSignal
	goto_if_unset FLAG_NEO_PLAYER_CUTTER, NeoNav_NoSignal
	pokenavcall NeoNav_RoxanneIntroText
	waitmessage
	closemessage
NeoNav_RoxanneMethod:
	multichoice 0, 0, MULTI_NEO_SURVEY_METHOD, FALSE
	goto_if_ge VAR_RESULT, 5, NeoNav_Home
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_0x8006, 0
NeoNav_RoxanneNext:
	special NeoRangerBufferSurveyRow
	goto_if_eq VAR_RESULT, FALSE, NeoNav_RoxanneEnd
	msgbox NeoNav_RoxanneSurveyText, MSGBOX_DEFAULT
	msgbox NeoNav_RoxanneMoreText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_RoxanneMethod
	addvar VAR_0x8006, 1
	goto NeoNav_RoxanneNext
NeoNav_RoxanneEnd:
	goto_if_eq VAR_0x8006, 0, NeoNav_RoxanneNoData
	msgbox NeoNav_RoxanneFinishedText, MSGBOX_DEFAULT
	goto NeoNav_RoxanneMethod
NeoNav_RoxanneNoData:
	msgbox NeoNav_RoxanneNoDataText, MSGBOX_DEFAULT
	goto NeoNav_RoxanneMethod
NeoNav_RoxanneIntroText:
	.string "ROXANNE: Field survey service.\p"
	.string "Choose an encounter method.\n"
	.string "Rates are base slot weights.$"
NeoNav_RoxanneSurveyText:
	.string "{STR_VAR_1}\n"
	.string "Levels: {STR_VAR_3}\p"
	.string "Base weight: {STR_VAR_2}\p"
	.string "Lures and abilities can change\n"
	.string "actual encounters.$"
NeoNav_RoxanneMoreText:
	.string "Read the next species?$"
NeoNav_RoxanneFinishedText:
	.string "End of this method's survey.$"
NeoNav_RoxanneNoDataText:
	.string "No accessible public data here.\p"
	.string "Check your gear or try another\n"
	.string "route or encounter method.$"
NeoNav_May:
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_NoSignal
	goto_if_set FLAG_NEO_MAY_REVEALED, NeoNav_NoSignal
	goto_if_unset FLAG_NEO_ARCHIVE_MAY_MET, NeoNav_NoSignal
	pokenavcall NeoNav_MayText
	goto NeoNav_EndCall
NeoNav_NoSignal:
	msgbox NeoNav_NoSignalText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_EndCall:
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_VernText:
	.string "VERN: Hey, partner! How's the\n"
	.string "assignment going?$"
NeoNav_NessaText:
	.string "NESSA: Hey, partner! How's the\n"
	.string "assignment going?$"
NeoNav_PartnerRoute104Text:
	.string "I'm on ROUTE 104 by the woods.\n"
	.string "Come find me for a practice match.$"
NeoNav_PartnerLavaridgeText:
	.string "Meet me outside LAVARIDGE GYM.\n"
	.string "I've got something for you!$"
NeoNav_PartnerTrainingText:
	.string "I'm on a separate assignment.\p"
	.string "Train a balanced team.\n"
	.string "I'll catch up with you later!$"
NeoNav_PartnerUnavailableText:
	.string "Your partner isn't registered\n"
	.string "on this channel yet.$"
NeoNav_MayText:
	.string "MAY: Hello, RANGER!\p"
	.string "How is your investigation going?\n"
	.string "Where are you headed next?\p"
	.string "Take care out there. HOENN\n"
	.string "needs dedicated RANGERS.$"
NeoNav_NoSignalText:
	.string "No response on this channel.$"
NeoNav_StevenDefaultText:
	.string "STEVEN: Explore at your own pace.\p"
	.string "The locals often know more than\n"
	.string "any guidebook. Good luck!$"

NeoNav_StevenMauville:
	pokenavcall NeoNav_StevenMauvilleText
	goto NeoNav_EndCall
NeoNav_StevenMauvilleText:
	.string "STEVEN: MAUVILLE is a busy hub.\n"
	.string "The DAY CARE is west of town.\p"
	.string "Ground moves can help against\n"
	.string "Electric types. Train carefully!$"

NeoNav_StevenPetalburg:
	pokenavcall NeoNav_StevenPetalburgText
	goto NeoNav_EndCall
NeoNav_StevenPetalburgText:
	.string "STEVEN: PETALBURG? WALLY has\n"
	.string "come a long way.\p"
	.string "Bring two strong partners.\n"
	.string "His battles reward teamwork.$"

NeoNav_StevenLilycove:
	pokenavcall NeoNav_StevenLilycoveText
	goto NeoNav_EndCall
NeoNav_StevenLilycoveText:
	.string "STEVEN: Visit the DEPT. STORE.\p"
	.string "2F sells travel supplies.\n"
	.string "3F sells training items.\p"
	.string "4F is the TM counter.\n"
	.string "The lift serves floors 1 to 5.$"

NeoNav_StevenInstitute:
	pokenavcall NeoNav_StevenInstituteText
	goto NeoNav_EndCall
NeoNav_StevenInstituteText:
	.string "STEVEN: At the WEATHER INSTITUTE?\n"
	.string "They study changing climates.\p"
	.string "Speak to the scientist upstairs.\n"
	.string "You may find a new partner.$"

NeoNav_StevenRoute120:
	pokenavcall NeoNav_StevenRoute120Text
	goto NeoNav_EndCall
NeoNav_StevenRoute120Text:
	.string "STEVEN: On ROUTE 120 now?\p"
	.string "RALTS and ABSOL live here.\n"
	.string "Keep an eye on the weather.\p"
	.string "If you want SCYTHER, try ROUTE\n"
	.string "119, just west of FORTREE.$"

NeoNav_PartnerHQCheck:
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_PartnerTraining
	msgbox NeoNav_PartnerHQText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_PartnerHQText:
	.string "I'm heading to RANGER HQ.\n"
	.string "Meet us on the second floor.$"

NeoNav_NullHale:
	pokenavcall NeoNav_NullHaleText
	waitmessage
	closemessage
	goto NeoNav_NullStatus

NeoNav_NullHaleText:
	.string "HALE: I read you, RANGER.\n"
	.string "Here is your current objective.$"

@ Read-only objective selection. Never grant security flags from a call.
NeoNav_NullStatus:
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoArchive_Log
	goto_if_set FLAG_NEO_NULL_BIRCH_RESCUED, NeoArchive_Log
	goto_if_eq VAR_0x8004, 16, NeoNav_NullEntrance
	goto_if_eq VAR_0x8004, 15, NeoNav_NullB3
	goto_if_eq VAR_0x8004, 14, NeoNav_NullB2
	goto_if_eq VAR_0x8004, 13, NeoNav_NullB1
	goto NeoEast_LogAfterArchive
NeoNav_NullEntrance:
	goto_if_unset FLAG_NEO_NULL_ENTRY_GUARD1, NeoNav_NullEntryGuards
	goto_if_unset FLAG_NEO_NULL_ENTRY_GUARD2, NeoNav_NullEntryGuards
	msgbox NeoNav_NullEntrySealedText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullEntryGuards:
	msgbox NeoNav_NullEntryGuardsText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullEntryGuardsText:
	.string "Navigate the rotating gates.\n"
	.string "Defeat both guards at the hatch.$"
NeoNav_NullEntrySealedText:
	.string "Perimeter guards defeated.\n"
	.string "Inspect the security hatch.$"
NeoNav_NullB1:
	goto_if_unset FLAG_NEO_NULL_B1F_BLUE, NeoNav_NullCircuits
	goto_if_unset FLAG_NEO_NULL_B1F_GREEN, NeoNav_NullCircuits
	goto_if_unset FLAG_NEO_NULL_B1F_KEY, NeoNav_NullKey
	goto_if_unset FLAG_NEO_NULL_B1F_DOOR, NeoNav_NullKey
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE1, NeoNav_NullWaves
	goto_if_unset FLAG_NEO_NULL_B1F_WAVE2, NeoNav_NullWaves
	msgbox NeoNav_NullB1ExitText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullB2:
	goto_if_unset FLAG_NEO_NULL_B2F_KEY, NeoNav_NullKey
	goto_if_unset FLAG_NEO_NULL_B2F_DOOR, NeoNav_NullKey
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE1, NeoNav_NullWaves
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE2, NeoNav_NullWaves
	msgbox NeoNav_NullB2ExitText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullB3:
	goto_if_unset FLAG_NEO_NULL_B3F_GUARD, NeoNav_NullGuard
	msgbox NeoNav_NullBirchText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullCircuits:
	msgbox NeoNav_NullCircuitsText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullKey:
	msgbox NeoNav_NullKeyText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullWaves:
	msgbox NeoNav_NullWavesText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullGuard:
	msgbox NeoNav_NullGuardText, MSGBOX_DEFAULT
	goto NeoLog_Close
NeoNav_NullCircuitsText:
	.string "B1F: Activate both security\n"
	.string "circuits, blue and green.$"
NeoNav_NullKeyText:
	.string "Obtain this floor's keycard.\p"
	.string "Use it at the security door.$"
NeoNav_NullWavesText:
	.string "Clear both battle checkpoints.\p"
	.string "Keep two POKéMON fit to battle.$"
NeoNav_NullB1ExitText:
	.string "B1F clearance confirmed.\n"
	.string "Take the stairs down to B2F.$"
NeoNav_NullB2ExitText:
	.string "B2F clearance confirmed.\n"
	.string "Descend to the detention level.$"
NeoNav_NullGuardText:
	.string "B3F: Defeat the detention guard.\n"
	.string "Then search the cells.$"
NeoNav_NullBirchText:
	.string "Detention security is clear.\n"
	.string "Locate BIRCH in the west cell.$"
