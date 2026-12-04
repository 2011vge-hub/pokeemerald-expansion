FortreeCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FortreeCity_Gym_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, FortreeCity_Gym_NeoHatchRestore
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_Gym_NeoResume
	.byte 0

FortreeCity_Gym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

FortreeCity_Gym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, FortreeCity_Gym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
FortreeCity_Gym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

FortreeCity_Gym_EventScript_Winona::
	release
	end

@ Legacy battle kept for reference; no active NPC should call it.
FortreeCity_Gym_LegacyWinonaBattle::
	release
	end

FortreeCity_Gym_EventScript_WinonaDefeated::
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce2::
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce::
	return

FortreeCity_Gym_EventScript_WinonaRematch::
	release
	end

FortreeCity_Gym_EventScript_Jared::
	msgbox FortreeCity_Gym_NeoStaffJared, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_Edwardo::
	msgbox FortreeCity_Gym_NeoStaffEdwardo, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_Flint::
	msgbox FortreeCity_Gym_NeoStaffFlint, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_Ashley::
	msgbox FortreeCity_Gym_NeoStaffAshley, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_Humberto::
	msgbox FortreeCity_Gym_NeoStaffHumberto, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_Darius::
	msgbox FortreeCity_Gym_NeoStaffDarius, MSGBOX_NPC
	end

FortreeCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	msgbox FortreeCity_Gym_NeoGuideText, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_GymGuidePostVictory::
	msgbox FortreeCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_LeftGymStatue::
	msgbox FortreeCity_Gym_NeoMemorialPlaque, MSGBOX_SIGN
	end

FortreeCity_Gym_EventScript_RightGymStatue::
	msgbox FortreeCity_Gym_NeoMemorialPlaque, MSGBOX_SIGN
	end

FortreeCity_Gym_EventScript_GymStatueCertified::
	msgbox FortreeCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_EventScript_GymStatue::
	msgbox FortreeCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_Text_GymGuideAdvice:
	.string "Yo, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "FORTREE GYM LEADER WINONA is\n"
	.string "a master of FLYING-type POKéMON.\p"
	.string "She's waiting at the back of this GYM,\n"
	.string "behind the rotating doors.\p"
	.string "She's waiting for new challengers\n"
	.string "who are trying to take wing!\p"
	.string "Okay, go for it!$"

FortreeCity_Gym_Text_GymGuidePostVictory:
	.string "You did it!\n"
	.string "You've achieved liftoff!$"

FortreeCity_Gym_Text_JaredIntro:
	.string "Behold the elegant battle style of\n"
	.string "BIRD POKéMON!$"

FortreeCity_Gym_Text_JaredDefeat:
	.string "You…\n"
	.string "You're strong…$"

FortreeCity_Gym_Text_JaredPostBattle:
	.string "A TRAINER has to be smart to keep\n"
	.string "up with unexpected turns of events.\p"
	.string "Do you have the smarts to get to\n"
	.string "our LEADER?$"

FortreeCity_Gym_Text_EdwardoIntro:
	.string "The lovers of BIRD POKéMON aspire\n"
	.string "to join this GYM.\p"
	.string "As a member of the FORTREE GYM,\n"
	.string "I'm not allowed to lose!$"

FortreeCity_Gym_Text_EdwardoDefeat:
	.string "It was too much of a load for me\n"
	.string "to bear…$"

FortreeCity_Gym_Text_EdwardoPostBattle:
	.string "The world is huge, and there are\n"
	.string "countless tough TRAINERS.\p"
	.string "I'm going to keep training and make\n"
	.string "myself even stronger.$"

FortreeCity_Gym_Text_FlintIntro:
	.string "There's no need for WINONA, our GYM\n"
	.string "LEADER, to deal with you!\p"
	.string "I'm plenty good enough for you!$"

FortreeCity_Gym_Text_FlintDefeat:
	.string "WINONA, I…\n"
	.string "I lost!$"

FortreeCity_Gym_Text_FlintPostBattle:
	.string "WINONA is cute and she's strong.\n"
	.string "She's the ultimate LEADER!\p"
	.string "Blush…$"

FortreeCity_Gym_Text_AshleyIntro:
	.string "WINONA taught me personally!\n"
	.string "You can't beat me easily!$"

FortreeCity_Gym_Text_AshleyDefeat:
	.string "I was beaten…$"

FortreeCity_Gym_Text_AshleyPostBattle:
	.string "Thanks to WINONA, the people of\n"
	.string "FORTREE can live without fear.$"

FortreeCity_Gym_Text_HumbertoIntro:
	.string "When WINONA takes to battle, her face\n"
	.string "shines with beautiful determination…\p"
	.string "I'm not letting you witness that\n"
	.string "lovely sight!$"

FortreeCity_Gym_Text_HumbertoDefeat:
	.string "Urk!\n"
	.string "I couldn't stop you.$"

FortreeCity_Gym_Text_HumbertoPostBattle:
	.string "You'd better watch it!\n"
	.string "Don't get distracted staring at WINONA\l"
	.string "or you'll go crashing down in a heap!$"

FortreeCity_Gym_Text_DariusIntro:
	.string "You'd better know that there are all\n"
	.string "sorts of FLYING-type POKéMON.\p"
	.string "You do know that, right?$"

FortreeCity_Gym_Text_DariusDefeat:
	.string "You seem to know your stuff!$"

FortreeCity_Gym_Text_DariusPostBattle:
	.string "Sure, you beat me all right.\n"
	.string "But you'd better watch it! Our LEADER\l"
	.string "WINONA's POKéMON are all business.$"

FortreeCity_Gym_Text_WinonaIntro:
	.string "I am WINONA. I am the LEADER of\n"
	.string "the FORTREE POKéMON GYM.\p"
	.string "I have become one with BIRD POKéMON\n"
	.string "and have soared the skies…\p"
	.string "However grueling the battle, we have\n"
	.string "triumphed with grace…\p"
	.string "Witness the elegant choreography\n"
	.string "of BIRD POKéMON and I!$"

FortreeCity_Gym_Text_WinonaDefeat:
	.string "Never before have I seen a TRAINER\n"
	.string "command POKéMON with more grace\l"
	.string "than I…\p"
	.string "In recognition of your prowess,\n"
	.string "I present to you this GYM BADGE.$"

FortreeCity_Gym_Text_ReceivedFeatherBadge:
	.string "{PLAYER} received the FEATHER BADGE\n"
	.string "from WINONA.$"

FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis:
	.string "With the FEATHER BADGE, all POKéMON up\n"
	.string "to LV 70, even those received through\l"
	.string "trades, will obey your every command.\p"
	.string "You will also be able to use\n"
	.string "the HM move FLY outside of battle.\p"
	.string "And this…\n"
	.string "This is a gift from me.$"

FortreeCity_Gym_Text_ExplainAerialAce:
	.string "TM40 contains AERIAL ACE.\p"
	.string "Its speed…\n"
	.string "No POKéMON should be able to avoid it.\p"
	.string "… … … … … …$"

FortreeCity_Gym_Text_RegisteredWinona:
	.string "Registered GYM LEADER WINONA\n"
	.string "in the POKéNAV.$"

FortreeCity_Gym_Text_WinonaPostBattle:
	.string "Though I fell to you, I will remain\n"
	.string "devoted to BIRD POKéMON.$"

FortreeCity_Gym_Text_GymStatue:
	.string "FORTREE CITY POKéMON GYM$"

FortreeCity_Gym_Text_GymStatueCertified:
	.string "FORTREE CITY POKéMON GYM\p"
	.string "WINONA'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

FortreeCity_Gym_Text_WinonaPreRematch:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!$"

FortreeCity_Gym_Text_WinonaRematchDefeat:
	.string "I failed to reach your height again…$"

FortreeCity_Gym_Text_WinonaPostRematch:
	.string "WINONA: Even though I have lost,\n"
	.string "the wings of my heart remain unbroken.\p"
	.string "I can rise and soar again and\n"
	.string "yet again.\p"
	.string "I am convinced of it!$"

FortreeCity_Gym_Text_WinonaRematchNeedTwoMons:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!\p"
	.string "Oh, no… Do you have but one\n"
	.string "POKéMON with you?\p"
	.string "Please return with two POKéMON\n"
	.string "at the very least.$"

FortreeCity_Gym_NeoPatrolText:
	.string "WINONA: This is a RANGER post.\p"
	.string "The missing patrol takes priority.\n"
	.string "We are not awarding GYM BADGES.$"

FortreeCity_Gym_NeoGuideText:
	.string "This facility supports WINONA\n"
	.string "and the forest patrols.\p"
	.string "Report any unusual activity\n"
	.string "to the RANGERS.$"

FortreeCity_Gym_NeoStaffJared:
	.string "I used to train here with WINONA.\p"
	.string "These days I help maintain the\n"
	.string "patrol equipment.$"

FortreeCity_Gym_NeoStaffEdwardo:
	.string "The GYM closed when WINONA left\n"
	.string "the LEAGUE to join the RANGERS.\p"
	.string "We still use the building.$"

FortreeCity_Gym_NeoStaffFlint:
	.string "The forest reclaimed our old\n"
	.string "training grounds.\p"
	.string "We keep the paths clear now.$"

FortreeCity_Gym_NeoStaffAshley:
	.string "Most of my friends moved away.\p"
	.string "I stayed to help the RANGERS.$"

FortreeCity_Gym_NeoStaffHumberto:
	.string "Those old gates are a reminder\n"
	.string "of the GYM's better days.$"

FortreeCity_Gym_NeoStaffDarius:
	.string "Our patrols have been disappearing.\p"
	.string "Watch your back out there.$"

FortreeCity_Gym_NeoMemorialPlaque:
	.string "FORMER FORTREE GYM\p"
	.string "In recognition of WINONA and all\n"
	.string "who trained here.$"

@ Retain the original eight rotating gates. Entrance encounters use no TEMP vars.
@ Public hatch stays sealed until the underground campaign is qualified.
FortreeCity_Gym_NeoHatchRestore:
	call FortreeCity_Gym_NeoRefreshHatch
	end

FortreeCity_Gym_NeoRefreshHatch:
	setmetatile 15, 2, 0x250, TRUE
	specialvar VAR_RESULT, NeoFortreeCanDescend
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_Gym_NeoOpenHatch
	return

FortreeCity_Gym_NeoOpenHatch:
	setmetatile 15, 2, 0x251, FALSE
	return

FortreeCity_Gym_NeoResume:
	@ Restore hatch from release and earned flags, not cached map tiles.
	call FortreeCity_Gym_NeoRefreshHatch
	call_if_set FLAG_NEO_NULL_ENTRY_GUARD1, FortreeCity_Gym_NeoRemoveGuard1
	call_if_set FLAG_NEO_NULL_ENTRY_GUARD2, FortreeCity_Gym_NeoRemoveGuard2
	end

FortreeCity_Gym_NeoRemoveGuard1:
	removeobject LOCALID_NEO_NULL_ENTRY_GUARD1
	return

FortreeCity_Gym_NeoRemoveGuard2:
	removeobject LOCALID_NEO_NULL_ENTRY_GUARD2
	return

FortreeCity_Gym_NeoNullGuard1::
	lockall
	faceplayer
	call FortreeCity_Gym_NeoNullPrerequisites
	goto_if_ne VAR_RESULT, TRUE, FortreeCity_Gym_NeoRelease
	goto_if_set FLAG_NEO_NULL_ENTRY_GUARD1, FortreeCity_Gym_NeoRelease
	@ Retired trainer slot: clear legacy defeat bit before a fresh encounter.
	cleartrainerflag TRAINER_NEO_NULL_ENTRY_GUARD1
	trainerbattle LOCALID_NEO_NULL_ENTRY_GUARD1, TRAINER_NEO_NULL_ENTRY_GUARD1, FortreeCity_Gym_NeoGuard1Intro, FortreeCity_Gym_NeoGuard1Loss, FortreeCity_Gym_NeoGuard1Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoGuard1Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_ENTRY_GUARD1, FortreeCity_Gym_NeoRelease
	setflag FLAG_NEO_NULL_ENTRY_GUARD1
	call FortreeCity_Gym_NeoRemoveGuard1
	call FortreeCity_Gym_NeoRefreshHatch
	special DrawWholeMapView
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoNullGuard2::
	lockall
	faceplayer
	call FortreeCity_Gym_NeoNullPrerequisites
	goto_if_ne VAR_RESULT, TRUE, FortreeCity_Gym_NeoRelease
	goto_if_set FLAG_NEO_NULL_ENTRY_GUARD2, FortreeCity_Gym_NeoRelease
	@ Retired trainer slot: clear legacy defeat bit before a fresh encounter.
	cleartrainerflag TRAINER_NEO_NULL_ENTRY_GUARD2
	trainerbattle LOCALID_NEO_NULL_ENTRY_GUARD2, TRAINER_NEO_NULL_ENTRY_GUARD2, FortreeCity_Gym_NeoGuard2Intro, FortreeCity_Gym_NeoGuard2Loss, FortreeCity_Gym_NeoGuard2Victory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoGuard2Victory:
	goto_if_not_defeated TRAINER_NEO_NULL_ENTRY_GUARD2, FortreeCity_Gym_NeoRelease
	setflag FLAG_NEO_NULL_ENTRY_GUARD2
	call FortreeCity_Gym_NeoRemoveGuard2
	call FortreeCity_Gym_NeoRefreshHatch
	special DrawWholeMapView
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoNullPrerequisites:
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_Gym_NeoNullNeedBadge
	goto_if_unset FLAG_NEO_FORTREE_REPORT, FortreeCity_Gym_NeoNullNeedReport
	goto_if_unset FLAG_NEO_ARCHIVE_REPORTED, FortreeCity_Gym_NeoNullNeedArchive
	goto_if_unset FLAG_NEO_LILYCOVE_REPORT, FortreeCity_Gym_NeoNullNeedRelay
	setvar VAR_RESULT, TRUE
	return

FortreeCity_Gym_NeoNullNeedBadge:
	msgbox FortreeCity_Gym_NeoNullNeedBadgeText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoDeny
FortreeCity_Gym_NeoNullNeedReport:
	msgbox FortreeCity_Gym_NeoNullNeedReportText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoDeny
FortreeCity_Gym_NeoNullNeedArchive:
	msgbox FortreeCity_Gym_NeoNullNeedArchiveText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoDeny
FortreeCity_Gym_NeoNullNeedRelay:
	msgbox FortreeCity_Gym_NeoNullNeedRelayText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoDeny

FortreeCity_Gym_NeoDeny:
	setvar VAR_RESULT, FALSE
	return

FortreeCity_Gym_NeoHatch::
	lockall
	call FortreeCity_Gym_NeoNullPrerequisites
	goto_if_ne VAR_RESULT, TRUE, FortreeCity_Gym_NeoRelease
	goto_if_unset FLAG_NEO_NULL_ENTRY_GUARD1, FortreeCity_Gym_NeoHatchGuarded
	goto_if_unset FLAG_NEO_NULL_ENTRY_GUARD2, FortreeCity_Gym_NeoHatchGuarded
	call FortreeCity_Gym_NeoRefreshHatch
	special DrawWholeMapView
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_Gym_NeoHatchReady
	msgbox FortreeCity_Gym_NeoHatchSealedText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoHatchReady:
	msgbox FortreeCity_Gym_NeoHatchReadyText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoHatchGuarded:
	msgbox FortreeCity_Gym_NeoHatchGuardedText, MSGBOX_DEFAULT
	goto FortreeCity_Gym_NeoRelease

FortreeCity_Gym_NeoRelease:
	releaseall
	end

FortreeCity_Gym_NeoNullNeedBadgeText:
	.string "Turn back, RANGER.$"
FortreeCity_Gym_NeoNullNeedReportText:
	.string "Still looking for the patrol?$"
FortreeCity_Gym_NeoNullNeedArchiveText:
	.string "You won't find answers here.$"
FortreeCity_Gym_NeoNullNeedRelayText:
	.string "You have no business here.$"

FortreeCity_Gym_NeoGuard1Intro:
	.string "You traced the relay here?\p"
	.string "Then you know too much.$"
FortreeCity_Gym_NeoGuard1Loss:
	.string "The perimeter is breached...$"
FortreeCity_Gym_NeoGuard2Intro:
	.string "The old gates were only a delay.\p"
	.string "You won't get below this floor.$"
FortreeCity_Gym_NeoGuard2Loss:
	.string "I couldn't stop the RANGER...$"
FortreeCity_Gym_NeoHatchGuardedText:
	.string "A security hatch lies ahead.\n"
	.string "Both guards must be defeated.$"
FortreeCity_Gym_NeoHatchSealedText:
	.string "The hatch is still sealed.\n"
	.string "The security lock is engaged.$"

FortreeCity_Gym_NeoHatchReadyText:
	.string "The security hatch is unlocked.\n"
	.string "Step onto the stairs to descend.$"
