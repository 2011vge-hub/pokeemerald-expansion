@ Neo Emerald: Mossdeep Ranger Base command floor.
@ Ranger rank and promotion requirements: include/constants/neo_ranger.h

MossdeepCity_RangerBase_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_RangerBase_2F_NullTransition
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_RangerBase_2F_NullTransition
	map_script MAP_SCRIPT_ON_RESUME, MossdeepCity_RangerBase_2F_NullResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_RangerBase_2F_NullFrame
	.byte 0

MossdeepCity_RangerBase_2F_NullTransition:
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setvar VAR_TEMP_1, 0
	goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED, MossdeepCity_RangerBase_2F_NullTransitionEnd
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NullTransitionEnd
	clearflag FLAG_TEMP_1
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, MossdeepCity_RangerBase_2F_NullFemaleRival
	clearflag FLAG_TEMP_2
	goto MossdeepCity_RangerBase_2F_NullPending
MossdeepCity_RangerBase_2F_NullFemaleRival:
	clearflag FLAG_TEMP_3
MossdeepCity_RangerBase_2F_NullPending:
	setvar VAR_TEMP_1, 1
MossdeepCity_RangerBase_2F_NullTransitionEnd:
	end

MossdeepCity_RangerBase_2F_NullResume:
	@ Existing saves may load this map without a fresh transition.
	goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED, MossdeepCity_RangerBase_2F_NullHideGuests
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NullHideGuests
	end

MossdeepCity_RangerBase_2F_NullHideGuests:
	setvar VAR_TEMP_1, 0
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	removeobject LOCALID_NULL_DEBRIEF_BIRCH
	removeobject LOCALID_NULL_DEBRIEF_ROXANNE
	removeobject LOCALID_NULL_DEBRIEF_STEVEN
	removeobject LOCALID_NULL_DEBRIEF_WALLACE
	removeobject LOCALID_NULL_DEBRIEF_RIVAL_M
	removeobject LOCALID_NULL_DEBRIEF_RIVAL_F
	end

MossdeepCity_RangerBase_2F_NullFrame:
	map_script_2 VAR_TEMP_1, 1, MossdeepCity_RangerBase_2F_NullDebrief
	.2byte 0

MossdeepCity_RangerBase_2F_EventScript_Commander::
	lock
	faceplayer
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NormalCommander
	goto_if_set FLAG_NEO_NULL_BIRCH_RESCUED, MossdeepCity_RangerBase_2F_NullDebrief
MossdeepCity_RangerBase_2F_NormalCommander:
	@ Complete the rescue before receiving orders to leave Mossdeep.
	goto_if_ge VAR_NEO_FERRY_DISPATCH, 5, MossdeepCity_RangerBase_2F_EventScript_Chapter1Debrief
MossdeepCity_RangerBase_2F_EventScript_RankCheck:
	goto_if_unset FLAG_NEO_PYRAMID_REPORT, NeoRanger_RankAssessment
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, NeoRanger_DeferAssessment
NeoRanger_RankAssessment:
	goto_if_ge VAR_NEO_RANGER_RANK, RANGER_RANK_MAX, MossdeepCity_RangerBase_2F_EventScript_CommanderTopRank
	msgbox MossdeepCity_RangerBase_2F_Text_CommanderIntro, MSGBOX_DEFAULT
	call MossdeepCity_RangerBase_2F_EventScript_CountBadges
	switch VAR_NEO_RANGER_RANK
	case RANGER_RANK_ROOKIE, MossdeepCity_RangerBase_2F_EventScript_ReqRanger
	case RANGER_RANK_RANGER, MossdeepCity_RangerBase_2F_EventScript_ReqSenior
	case RANGER_RANK_SENIOR, MossdeepCity_RangerBase_2F_EventScript_ReqArea
	goto MossdeepCity_RangerBase_2F_EventScript_ReqTop

@ Chapter 1 bridge: players return to Hale after the once-only evacuation
@ credit. A save-persistent flag prevents replaying the debrief/flight.
@ The full upstairs evacuation staging and air-transport visuals are still TODO.
MossdeepCity_RangerBase_2F_EventScript_Chapter1Debrief:
	goto_if_set FLAG_NEO_C1_FLIGHT_RUSTBORO, MossdeepCity_RangerBase_2F_EventScript_RankCheck
	msgbox MossdeepCity_RangerBase_2F_Text_Chapter1RescueDebrief, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_Text_Chapter1LateSiren, MSGBOX_DEFAULT
	playse SE_PIN
	msgbox MossdeepCity_RangerBase_2F_Text_Chapter1EmergencyCall, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_Text_Chapter1FlightOrders, MSGBOX_DEFAULT
	closemessage
	@ Rustboro becomes the respawn destination before risking a Gym whiteout.
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	@ Simple fade and travel audio are provisional until Hale's flight animation exists.
	playse SE_WARP_OUT
	fadescreen FADE_TO_BLACK
	@ Commit the transfer before warping so revisiting Hale never repeats it.
	setflag FLAG_NEO_C1_FLIGHT_RUSTBORO
	warp MAP_RUSTBORO_CITY, 27, 35
	waitstate
	end

MossdeepCity_RangerBase_2F_Text_Chapter1RescueDebrief:
	.string "HALE: You found the missing child\n"
	.string "and brought his POOCHYENA back.\p"
	.string "Against that flood, you kept\n"
	.string "your head. Well done, Ranger.\p"
	.string "Our duty isn't winning battles.\n"
	.string "It's bringing everyone home.$"

MossdeepCity_RangerBase_2F_Text_Chapter1LateSiren:
	.string "One thing bothers me. The public\n"
	.string "siren sounded far too late.\p"
	.string "Keep that in your report.\n"
	.string "We will investigate.$"

MossdeepCity_RangerBase_2F_Text_Chapter1EmergencyCall:
	.string "BEEP! INCOMING EMERGENCY CALL!\p"
	.string "HALE: The evacuation vessel made\n"
	.string "an emergency landing? Route 104?\p"
	.string "Near MR. BRINEY's old cottage...\n"
	.string "Understood.$"

MossdeepCity_RangerBase_2F_Text_Chapter1FlightOrders:
	.string "HALE: I'll fly you to RUSTBORO.\n"
	.string "My field contact will meet you.\p"
	.string "Your first rescue is over, Ranger.\n"
	.string "The next assignment starts now.\p"
	.string "Hale's aircraft lifts into\n"
	.string "the clouds above MOSSDEEP...$"

MossdeepCity_RangerBase_2F_EventScript_ReqRanger:
	setvar VAR_0x8005, RANGER_REQ_RANGER_MISSIONS
	setvar VAR_0x8006, RANGER_REQ_RANGER_XP
	setvar VAR_0x8007, RANGER_REQ_RANGER_BADGES
	goto MossdeepCity_RangerBase_2F_EventScript_EvaluatePromotion

MossdeepCity_RangerBase_2F_EventScript_ReqSenior:
	setvar VAR_0x8005, RANGER_REQ_SENIOR_MISSIONS
	setvar VAR_0x8006, RANGER_REQ_SENIOR_XP
	setvar VAR_0x8007, RANGER_REQ_SENIOR_BADGES
	goto MossdeepCity_RangerBase_2F_EventScript_EvaluatePromotion

MossdeepCity_RangerBase_2F_EventScript_ReqArea:
	setvar VAR_0x8005, RANGER_REQ_AREA_MISSIONS
	setvar VAR_0x8006, RANGER_REQ_AREA_XP
	setvar VAR_0x8007, RANGER_REQ_AREA_BADGES
	goto MossdeepCity_RangerBase_2F_EventScript_EvaluatePromotion

MossdeepCity_RangerBase_2F_EventScript_ReqTop:
	setvar VAR_0x8005, RANGER_REQ_TOP_MISSIONS
	setvar VAR_0x8006, RANGER_REQ_TOP_XP
	setvar VAR_0x8007, RANGER_REQ_TOP_BADGES
	goto MossdeepCity_RangerBase_2F_EventScript_EvaluatePromotion

MossdeepCity_RangerBase_2F_EventScript_EvaluatePromotion:
	goto_if_lt VAR_NEO_RANGER_MISSIONS, VAR_0x8005, MossdeepCity_RangerBase_2F_EventScript_NotYet
	goto_if_lt VAR_NEO_RANGER_XP, VAR_0x8006, MossdeepCity_RangerBase_2F_EventScript_NotYet
	goto_if_lt VAR_0x8004, VAR_0x8007, MossdeepCity_RangerBase_2F_EventScript_NotYet
	addvar VAR_NEO_RANGER_RANK, 1
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	switch VAR_NEO_RANGER_RANK
	case RANGER_RANK_RANGER, MossdeepCity_RangerBase_2F_EventScript_PromotedRanger
	case RANGER_RANK_SENIOR, MossdeepCity_RangerBase_2F_EventScript_PromotedSenior
	case RANGER_RANK_AREA, MossdeepCity_RangerBase_2F_EventScript_PromotedArea
	msgbox MossdeepCity_RangerBase_2F_Text_PromotedTop, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_PromotedRanger:
	msgbox MossdeepCity_RangerBase_2F_Text_PromotedRanger, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_PromotedSenior:
	msgbox MossdeepCity_RangerBase_2F_Text_PromotedSenior, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_PromotedArea:
	msgbox MossdeepCity_RangerBase_2F_Text_PromotedArea, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_NotYet:
	buffernumberstring STR_VAR_1, VAR_0x8005
	buffernumberstring STR_VAR_2, VAR_0x8006
	buffernumberstring STR_VAR_3, VAR_0x8007
	msgbox MossdeepCity_RangerBase_2F_Text_NextRankNeeds, MSGBOX_DEFAULT
	buffernumberstring STR_VAR_1, VAR_NEO_RANGER_MISSIONS
	buffernumberstring STR_VAR_2, VAR_NEO_RANGER_XP
	buffernumberstring STR_VAR_3, VAR_0x8004
	msgbox MossdeepCity_RangerBase_2F_Text_YouHave, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_CommanderTopRank:
	msgbox MossdeepCity_RangerBase_2F_Text_CommanderTopRank, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_CountBadges:
	setvar VAR_0x8004, 0
	call_if_set FLAG_BADGE01_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE02_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE03_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE04_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE05_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE06_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE07_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	call_if_set FLAG_BADGE08_GET, MossdeepCity_RangerBase_2F_EventScript_AddBadge
	return

MossdeepCity_RangerBase_2F_EventScript_AddBadge:
	addvar VAR_0x8004, 1
	return

MossdeepCity_RangerBase_2F_Text_CommanderIntro:
	.string "CMDR. HALE: Rank in this service is\n"
	.string "earned three ways.\p"
	.string "Missions completed. Experience in\n"
	.string "the field. And GYM BADGES, because\l"
	.string "a Ranger must handle strong POKéMON.$"

MossdeepCity_RangerBase_2F_Text_NextRankNeeds:
	.string "Next rank needs {STR_VAR_1} missions,\n"
	.string "{STR_VAR_2} XP and {STR_VAR_3} BADGES.$"

MossdeepCity_RangerBase_2F_Text_YouHave:
	.string "Your record: {STR_VAR_1} missions,\n"
	.string "{STR_VAR_2} XP, {STR_VAR_3} BADGES.\p"
	.string "Now get back out there. Mossdeep\n"
	.string "needs every Ranger tonight.$"

MossdeepCity_RangerBase_2F_Text_PromotedRanger:
	.string "CMDR. HALE: Rookie no longer.\n"
	.string "You're a full RANGER now.$"

MossdeepCity_RangerBase_2F_Text_PromotedSenior:
	.string "CMDR. HALE: Promoted to SENIOR\n"
	.string "RANGER. Equipment upgrades are\l"
	.string "open to you. See TECH REMY.$"

MossdeepCity_RangerBase_2F_Text_PromotedArea:
	.string "CMDR. HALE: AREA RANGER. Hoenn's\n"
	.string "coast is yours to protect now.$"

MossdeepCity_RangerBase_2F_Text_PromotedTop:
	.string "CMDR. HALE: TOP RANGER.\n"
	.string "The highest rank I can give.$"

MossdeepCity_RangerBase_2F_Text_CommanderTopRank:
	.string "CMDR. HALE: TOP RANGER. There's\n"
	.string "nothing left for me to teach you.$"

MossdeepCity_RangerBase_2F_EventScript_Technician::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NeoTechRank
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, MossdeepCity_RangerBase_2F_NeoTechRank
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_RangerBase_2F_NeoTechRank
	goto_if_unset FLAG_NEO_DEEPWATER_CERTIFIED, MossdeepCity_RangerBase_2F_NeoIssueDive
MossdeepCity_RangerBase_2F_NeoTechRank:
	goto_if_ge VAR_NEO_RANGER_RANK, RANGER_RANK_SENIOR, MossdeepCity_RangerBase_2F_EventScript_TechnicianCleared
	msgbox MossdeepCity_RangerBase_2F_Text_Technician, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_EventScript_TechnicianCleared:
	msgbox MossdeepCity_RangerBase_2F_Text_TechnicianCleared, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_Text_Technician:
	.string "TECH REMY: Saltwater eats our gear\n"
	.string "alive. Bring me anything that\l"
	.string "sparks and I'll patch it.\p"
	.string "Reel, tether, transmitter upgrades?\n"
	.string "COMMAND clears those at SENIOR rank.$"

MossdeepCity_RangerBase_2F_Text_TechnicianCleared:
	.string "TECH REMY: SENIOR clearance, nice.\p"
	.string "The upgrade parts are still on the\n"
	.string "mainland. Once the ferries run,\l"
	.string "I'll fit them myself.$"

MossdeepCity_RangerBase_2F_EventScript_StormMonitor::
	msgbox MossdeepCity_RangerBase_2F_Text_StormMonitor, MSGBOX_SIGN
	end

MossdeepCity_RangerBase_2F_EventScript_Comms::
	msgbox MossdeepCity_RangerBase_2F_Text_Comms, MSGBOX_SIGN
	end

MossdeepCity_RangerBase_2F_Text_StormMonitor:
	.string "REGIONAL STORM MONITOR\p"
	.string "Pressure falling. Surge at MOSSDEEP\n"
	.string "is climbing past the seawall.\p"
	.string "ALERT LOG: surge detected 03:12.\n"
	.string "Public siren: PENDING.$"

MossdeepCity_RangerBase_2F_Text_Comms:
	.string "COMMS DESK\p"
	.string "Relay open: SOOTOPOLIS, LILYCOVE,\n"
	.string "EVER GRANDE.\p"
	.string "SLATEPORT band: static only.$"

NeoRanger_DeferAssessment:
	msgbox NeoRanger_DeferAssessmentText, MSGBOX_DEFAULT
	release
	end

NeoRanger_DeferAssessmentText:
	.string "HALE: The summit emergency comes\n"
	.string "first. We can assess you later.$"

MossdeepCity_RangerBase_2F_NullGuest::
	msgbox MossdeepCity_RangerBase_2F_NullGuestText, MSGBOX_NPC
	end
MossdeepCity_RangerBase_2F_NullGuestText:
	.string "HALE will start the briefing shortly.$"

MossdeepCity_RangerBase_2F_NullDebrief:
	lockall
	goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED, MossdeepCity_RangerBase_2F_NullDebriefEnd
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NullDebriefEnd
	setvar VAR_TEMP_1, 0
	msgbox MossdeepCity_RangerBase_2F_NullOpening, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullBirch, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullNorman, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullRoxanne, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullSteven, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullRival, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullRitual, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullMay, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullWallace, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueSafe, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueSteven, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	delay 20
	turnobject LOCALID_NULL_DEBRIEF_WALLACE, DIR_EAST
	turnobject LOCALID_NULL_DEBRIEF_STEVEN, DIR_EAST
	msgbox MossdeepCity_RangerBase_2F_NullLeagueRing, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueAnswer, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueAttack, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueKyogre, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueInjuries, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueThree, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueRetreat, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeaguePower, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueWallace, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueMeet, MSGBOX_DEFAULT
	closemessage
	delay 30
	turnobject LOCALID_NULL_DEBRIEF_WALLACE, DIR_WEST
	turnobject LOCALID_NULL_DEBRIEF_STEVEN, DIR_WEST
	turnobject LOCALID_NULL_DEBRIEF_BIRCH, DIR_EAST
	msgbox MossdeepCity_RangerBase_2F_NullLeagueSilence, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueBirch, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueStevenQuestion, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueBell, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullLeagueUrgency, MSGBOX_DEFAULT
	msgbox MossdeepCity_RangerBase_2F_NullOrders, MSGBOX_DEFAULT
	setflag FLAG_NEO_NULL_DEBRIEF_DONE
	call NeoOffice_MissionCredit
	closemessage
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	removeobject LOCALID_NULL_DEBRIEF_BIRCH
	removeobject LOCALID_NULL_DEBRIEF_ROXANNE
	removeobject LOCALID_NULL_DEBRIEF_STEVEN
	removeobject LOCALID_NULL_DEBRIEF_WALLACE
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, MossdeepCity_RangerBase_2F_NullRemoveFemale
	removeobject LOCALID_NULL_DEBRIEF_RIVAL_M
	goto MossdeepCity_RangerBase_2F_NullDebriefEnd
MossdeepCity_RangerBase_2F_NullRemoveFemale:
	removeobject LOCALID_NULL_DEBRIEF_RIVAL_F
MossdeepCity_RangerBase_2F_NullDebriefEnd:
	setvar VAR_TEMP_1, 0
	releaseall
	end

MossdeepCity_RangerBase_2F_NullOpening:
	.string "HALE: You're safe now, Professor.\n"
	.string "Take a moment. We're listening.$"

MossdeepCity_RangerBase_2F_NullBirch:
	.string "BIRCH: Years ago I recruited RANGERS\n"
	.string "to investigate HOENN's ancient power.\p"
	.string "A group of them broke away.\n"
	.string "They became TEAM NULL.\p"
	.string "When I would not cooperate, they\n"
	.string "locked me away beneath FORTREE.$"

MossdeepCity_RangerBase_2F_NullNorman:
	.string "BIRCH: MAY was among them.\n"
	.string "NORMAN went after her years ago.\p"
	.string "He never returned.$"

MossdeepCity_RangerBase_2F_NullRoxanne:
	.string "ROXANNE: The relic records refer\n"
	.string "to a WATER BELL. Is it connected?$"

MossdeepCity_RangerBase_2F_NullSteven:
	.string "STEVEN: DEVON's research records\n"
	.string "describe an ancient resonance.\p"
	.string "BIRCH, what did you discover?$"

MossdeepCity_RangerBase_2F_NullRival:
	.string "RIVAL: We got you out of there.\p"
	.string "But if NULL kept your research,\n"
	.string "what are they going to do with it?$"

MossdeepCity_RangerBase_2F_NullRitual:
	.string "BIRCH: The blood of KYOGRE, GROUDON\n"
	.string "and RAYQUAZA must enter the BELL.\p"
	.string "Then its ring at MT. PYRE can grant\n"
	.string "temporary control of ARCEUS.\p"
	.string "I never intended anyone to use it.$"

MossdeepCity_RangerBase_2F_NullMay:
	.string "BIRCH: MAY leads NULL. She believes\n"
	.string "she can restore HOENN's balance.\p"
	.string "She wants to undo the calamities\n"
	.string "even if others must pay the price.$"

MossdeepCity_RangerBase_2F_NullWallace:
	.string "WALLACE: Rewriting nature by force\n"
	.string "could tear HOENN apart again.\p"
	.string "We cannot let that happen.$"

MossdeepCity_RangerBase_2F_NullOrders:
	.string "HALE: WALLACE, coordinate here.\n"
	.string "RANGER, find PHOEBE at MT. PYRE.\p"
	.string "I'm clearing you to use STRENGTH,\n"
	.string "SURF and FLY. Check your RANGER NAV.\p"
	.string "Your POKéMON don't need to know\n"
	.string "those moves. Your gear can do it.\p"
	.string "Keep a way back open, RANGER.\n"
	.string "A rescue isn't over at the door.$"


@ User-approved League attack during the one-time Null debrief.
MossdeepCity_RangerBase_2F_NullLeagueSafe:
	.string "WALLACE: KYOGRE is safe at\n"
	.string "EVER GRANDE. With the LEAGUE's\p"
	.string "security, I cannot imagine anyone\n"
	.string "getting anywhere near it.$"

MossdeepCity_RangerBase_2F_NullLeagueSteven:
	.string "STEVEN: Let's hope you're right,\n"
	.string "WALLACE.$"

MossdeepCity_RangerBase_2F_NullLeagueRing:
	.string "WALLACE: BRENDAN? That's odd...\n"
	.string "Excuse me.$"

MossdeepCity_RangerBase_2F_NullLeagueAnswer:
	.string "WALLACE: BRENDAN! What's the\n"
	.string "matter?$"

MossdeepCity_RangerBase_2F_NullLeagueAttack:
	.string "BRENDAN: WALLACE, the POKéMON\n"
	.string "LEAGUE has come under attack.$"

MossdeepCity_RangerBase_2F_NullLeagueKyogre:
	.string "WALLACE: What?! KYOGRE?!$"

MossdeepCity_RangerBase_2F_NullLeagueInjuries:
	.string "BRENDAN: KYOGRE is safe, but it's\n"
	.string "sustained a serious wound.\p"
	.string "GIOVANNI's GROUDON and my\n"
	.string "RAYQUAZA have been injured as well.$"

MossdeepCity_RangerBase_2F_NullLeagueThree:
	.string "BRENDAN: They identified themselves\n"
	.string "as TEAM NULL.\p"
	.string "There were dozens of them, but\n"
	.string "three in particular were\p"
	.string "extraordinarily powerful.$"

MossdeepCity_RangerBase_2F_NullLeagueRetreat:
	.string "BRENDAN: They seemed almost\n"
	.string "single-mindedly fixated on GROUDON\p"
	.string "and RAYQUAZA.\p"
	.string "Once they'd injured them, they\n"
	.string "simply withdrew.$"

MossdeepCity_RangerBase_2F_NullLeaguePower:
	.string "BRENDAN: WALLACE... I believe they\n"
	.string "could have wiped us all out had\p"
	.string "they chosen to.$"

MossdeepCity_RangerBase_2F_NullLeagueWallace:
	.string "WALLACE: Yes... Unfortunately,\n"
	.string "that fits exactly with what's\p"
	.string "going on here.$"

MossdeepCity_RangerBase_2F_NullLeagueMeet:
	.string "WALLACE: I'll catch you up to speed.\n"
	.string "Meet me in MOSSDEEP as soon as\p"
	.string "you can.$"

MossdeepCity_RangerBase_2F_NullLeagueSilence:
	.string "… … …$"

MossdeepCity_RangerBase_2F_NullLeagueBirch:
	.string "BIRCH: They weren't trying to\n"
	.string "defeat the LEAGUE...\p"
	.string "They were collecting the blood.$"

MossdeepCity_RangerBase_2F_NullLeagueStevenQuestion:
	.string "STEVEN: Then they already have\n"
	.string "everything they need?$"

MossdeepCity_RangerBase_2F_NullLeagueBell:
	.string "BIRCH: Everything except the\n"
	.string "WATER BELL.$"

MossdeepCity_RangerBase_2F_NullLeagueUrgency:
	.string "BIRCH: MT. PYRE! We must contact\n"
	.string "PHOEBE immediately!$"

@ Certification is a persistent equipment capability; no item pocket or party move needed.
MossdeepCity_RangerBase_2F_NeoIssueDive:
	msgbox MossdeepCity_RangerBase_2F_Text_DeepwaterBrief, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox MossdeepCity_RangerBase_2F_Text_DeepwaterIssued, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_NEO_DEEPWATER_CERTIFIED
	msgbox MossdeepCity_RangerBase_2F_Text_DeepwaterUse, MSGBOX_DEFAULT
	release
	end

MossdeepCity_RangerBase_2F_Text_DeepwaterBrief:
	.string "TECH REMY: Seven BADGES, and you've\n"
	.string "completed HALE's field clearance.\p"
	.string "We can trust you below the surface.\p"
	.string "The currents have exposed wrecks\n"
	.string "and passages we haven't charted.\p"
	.string "Survey them. Bring everyone home.$"

MossdeepCity_RangerBase_2F_Text_DeepwaterIssued:
	.string "{PLAYER} received the RANGER\n"
	.string "DEEPWATER SUIT!$"

MossdeepCity_RangerBase_2F_Text_DeepwaterUse:
	.string "Press A over deep, diveable water.\n"
	.string "Press B where you can resurface.\p"
	.string "No POKéMON needs to know DIVE.\p"
	.string "Do not enter an uncharted passage\n"
	.string "without a safe way back.$"
