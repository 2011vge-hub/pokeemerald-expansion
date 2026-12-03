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
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
	pokenavcall NeoNav_StevenRelicrestText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenRelicrestText:
	.string "STEVEN: You reached RELICREST?\n"
	.string "Wonderful! Explore the bazaar.\n"
	.string "It certainly lives up to its name.\p"
	.string "Say hello to PROF. CAYTON for me!$"

NeoNav_StevenLavaridge::
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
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
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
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
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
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
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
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
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
	pokenavcall NeoNav_StevenRoute119Text
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenRoute119Text:
	.string "STEVEN: On ROUTE 119? Look near\n"
	.string "the house for a rare item dealer.\p"
	.string "SCYTHER live in the long grass.\n"
	.string "The Institute studies weather.$"

NeoNav_StevenDewford::
	lockall
	msgbox NeoNav_StevenOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoNav_BackToLog
	pokenavcall NeoNav_StevenDewfordText
	waitmessage
	closemessage
	goto NeoLog_Close
NeoNav_StevenDewfordText:
	.string "STEVEN: Exploring DEWFORD?\n"
	.string "Check each ladder carefully.\p"
	.string "Ask the locals for directions.\n"
	.string "HALE can explain your assignment.$"

NeoNav_BackToLog:
	releaseall
	goto NeoRanger_FieldLog
NeoNav_StevenOfferText:
	.string "Call STEVEN for local advice?\p"
	.string "Choose NO for your mission log.$"
