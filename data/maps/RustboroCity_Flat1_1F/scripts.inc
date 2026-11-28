RustboroCity_Flat1_1F_MapScripts::
	.byte 0

RustboroCity_Flat1_1F_EventScript_Man::
	msgbox RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_EventScript_Woman::
	msgbox RustboroCity_Flat1_1F_Text_PokemonStrange, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility:
	.string "Every POKéMON has a special ability\n"
	.string "that it can use.$"

RustboroCity_Flat1_1F_Text_PokemonStrange:
	.string "POKéMON are such strange creatures.$"


NeoOffice_Hale::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C2_DEBRIEF_DONE, NeoOffice_Early
	goto_if_eq VAR_NEO_CH3_STEP, 9, NeoOffice_Complete
	goto_if_eq VAR_NEO_CH3_STEP, 8, NeoOffice_Report
	goto_if_ge VAR_NEO_CH3_STEP, 6, NeoOffice_Tunnel
	goto_if_unset FLAG_BADGE01_GET, NeoOffice_Badge
	goto_if_unset FLAG_NEO_PLAYER_CUTTER, NeoOffice_UniversityFirst
	goto_if_ge VAR_NEO_RANGER_RANK, RANGER_RANK_RANGER, NeoOffice_Install
	setvar VAR_NEO_RANGER_RANK, RANGER_RANK_RANGER
NeoOffice_Install:
	setvar VAR_NEO_CH3_STEP, 6
	msgbox NeoOffice_Certified, MSGBOX_DEFAULT
NeoOffice_Tunnel:
	goto_if_eq VAR_NEO_CH3_STEP, 11, NeoOffice_Secure
	goto_if_eq VAR_NEO_CH3_STEP, 12, NeoOffice_Copy
	msgbox NeoOffice_Inspect, MSGBOX_DEFAULT
	release
	end
NeoOffice_UniversityFirst:
	msgbox NeoOffice_UniversityFirstText, MSGBOX_DEFAULT
	release
	end
NeoOffice_UniversityFirstText:
	.string "HALE: Visit ROXANNE on the fourth\n"
	.string "floor of the UNIVERSITY.\p"
	.string "She has your CUTTER upgrade.$"
NeoOffice_Badge:
	msgbox NeoOffice_OneBadge, MSGBOX_DEFAULT
	release
	end
NeoOffice_Early:
	msgbox NeoOffice_Notice, MSGBOX_DEFAULT
	release
	end
NeoOffice_Report:
	setvar VAR_NEO_CH3_STEP, 9
	call NeoOffice_MissionCredit
	msgbox NeoOffice_Log, MSGBOX_DEFAULT
NeoOffice_Complete:
	goto_if_set FLAG_NEO_C4_REPORTED, NeoOffice_C4Closed
	goto_if_set FLAG_NEO_C4_SURVEY, NeoOffice_C4Report
	msgbox NeoOffice_Board, MSGBOX_DEFAULT
	release
	end
NeoOffice_C4Report:
	setflag FLAG_NEO_C4_REPORTED
	call NeoOffice_MissionCredit
	msgbox NeoOffice_C4ReportText, MSGBOX_DEFAULT
	release
	end
NeoOffice_C4Closed:
	msgbox NeoOffice_C4ClosedText, MSGBOX_DEFAULT
	release
	end
NeoOffice_MissionCredit:
	addvar VAR_NEO_RANGER_MISSIONS, 1
	addvar VAR_NEO_RANGER_XP, 100
	setvar VAR_0x8004, 0
	special NeoRangerCreditMissionTraining
	return

NeoOffice_Certified:
	.string "HALE: Briney's report just came in.\n"
	.string "Rusturf missed its check-in.\p"
	.string "Two techs went in before dawn.\n"
	.string "Their names are still on my board.\p"
	.string "You've earned Rank 2, Ranger.\n"
	.string "ROXANNE approved your CUTTER.\n"
	.string "Good work. You're cleared.$"

NeoOffice_Inspect:
	.string "NEXT: ROUTE 116, east of town.\p"
	.string "Cut the branch by the berries.\n"
	.string "Find both technicians.\p"
	.string "Follow their relay instructions.\n"
	.string "Return here with the report.$"

NeoOffice_OneBadge:
	.string "HALE: Two tunnel technicians\n"
	.string "missed their check-in.\p"
	.string "Earn ROXANNE's STONE BADGE\n"
	.string "then visit her at the UNIVERSITY.\p"
	.string "Return here for your promotion.$"

NeoOffice_Notice:
	.string "HALE: Follow the supply run from\n"
	.string "the woods to the Route 104 cottage.$"

NeoOffice_Log:
	.string "HALE: Both technicians are safe.\p"
	.string "Let's hear that relay recording.\p"
	.string "Our crew... DEVON... and a third\n"
	.string "signal before the line went dead.\p"
	.string "Three clues, not three answers.\p"
	.string "DEWFORD has asked for help.\n"
	.string "Start with the people who need us.$"

NeoOffice_Board:
	.string "NEXT: DEWFORD ISLAND.\p"
	.string "BRINEY's cottage is on ROUTE 104.\n"
	.string "Ask him for passage.\p"
	.string "Meet BRAWLY outside the GYM.\n"
	.string "Check his cave crew and readings.\p"
	.string "Then sail to SLATEPORT and meet\n"
	.string "STERN at his shipyard.$"

NeoOffice_C4ReportText:
	.string "HALE: Good work. The cave crew\n"
	.string "is accounted for.\p"
	.string "CAYTON needs these records.\p"
	.string "Meet STERN at his SLATEPORT\n"
	.string "shipyard to compare them.$"
NeoOffice_C4ClosedText:
	.string "DEWFORD survey complete.\p"
	.string "Meet STERN at his SLATEPORT\n"
	.string "shipyard for the next briefing.$"


NeoOffice_Secure:
	msgbox NeoOffice_SecureText, MSGBOX_DEFAULT
	release
	end
NeoOffice_Copy:
	msgbox NeoOffice_CopyText, MSGBOX_DEFAULT
	release
	end
NeoOffice_SecureText:
	.string "HALE: Good work freeing the crew.\p"
	.string "Secure the relay before returning.$"
NeoOffice_CopyText:
	.string "HALE: Copy the relay recording.\n"
	.string "We need to hear that third signal.$"
