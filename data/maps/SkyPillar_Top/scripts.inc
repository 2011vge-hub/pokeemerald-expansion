SkyPillar_Top_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Top_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Top_OnTransition
	.byte 0

SkyPillar_Top_OnResume:
	call SkyPillar_NeoSelectCast
	goto_if_set FLAG_TEMP_1, SkyPillar_NeoResumeHidden
	addobject LOCALID_NEO_SKY_GUARD
	addobject LOCALID_NEO_SKY_MAY
	addobject LOCALID_NEO_SKY_SHADOW_W
	addobject LOCALID_NEO_SKY_SHADOW_C
	addobject LOCALID_NEO_SKY_SHADOW_E
	end

SkyPillar_NeoResumeHidden:
	call SkyPillar_NeoRemoveCast
	end

SkyPillar_Top_EventScript_TryRemoveRayquaza::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SkyPillar_Top_OnTransition:
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	call SkyPillar_NeoSelectCast
	end

SkyPillar_Top_EventScript_SetCleanLayout::
	setmaplayoutindex LAYOUT_SKY_PILLAR_TOP_CLEAN
	setobjectmovementtype LOCALID_RAYQUAZA_SLEEPING, MOVEMENT_TYPE_FACE_DOWN
	return

SkyPillar_Top_EventScript_TryShowRayquaza::
	call_if_unset FLAG_DEFEATED_RAYQUAZA, SkyPillar_Top_EventScript_ShowRayquaza
	return

SkyPillar_Top_EventScript_ShowRayquaza::
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	return

SkyPillar_Top_OnWarp:
	map_script_2 VAR_SKY_PILLAR_STATE, 0, SkyPillar_Top_EventScript_RayquazaFaceDown
	.2byte 0

SkyPillar_Top_EventScript_RayquazaFaceDown::
	turnobject LOCALID_RAYQUAZA_SLEEPING, DIR_SOUTH
	end

SkyPillar_Top_EventScript_Rayquaza::
	lock
	faceplayer
	msgbox SkyPillar_NeoHistoryText, MSGBOX_DEFAULT
	setflag FLAG_NEO_SKY_HISTORY_READ
	release
	end

SkyPillar_Top_EventScript_DefeatedRayquaza::
	setflag FLAG_DEFEATED_RAYQUAZA
	goto SkyPillar_Top_EventScript_DefeatedRayquaza2
	end

SkyPillar_Top_EventScript_RanFromRayquaza::
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	goto SkyPillar_Top_EventScript_RanFromRayquaza2
	end

SkyPillar_Top_EventScript_DefeatedRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

SkyPillar_Top_EventScript_RanFromRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox gText_LegendaryFlewAway, MSGBOX_DEFAULT
	releaseall
	end

SkyPillar_Top_EventScript_AwakenRayquaza::
	releaseall
	end

SkyPillar_Top_Movement_RayquazaStir:
	delay_16
	walk_in_place_fast_left  @ Coiled, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_left  @ Coiled, mouth open
	delay_16
	walk_in_place_right  @ Normal, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

SkyPillar_Top_Movement_RayquazaFlyOff:
	delay_16
	walk_in_place_down  @ Coiled, asleep
	delay_8
	walk_in_place_right  @ Normal, awake
	delay_8
	walk_faster_up  @ Fly up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

SkyPillar_Top_Movement_CameraPanUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

SkyPillar_Top_Movement_CameraPanDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

SkyPillar_Top_Text_RayquazaFlewOff:
	.string "The awakened RAYQUAZA flew off…$"


SkyPillar_NeoHistoryText:
	.string "The old stories tell of land,\n"
	.string "sea and the sky above them.\p"
	.string "RAYQUAZA once calmed their clash.\p"
	.string "These records are a reminder:\n"
	.string "HOENN must live in balance.$"

@ Reuse the same B2F squad leader, now withdrawn to the Bell. New location,
@ same trainer identity and party. Do not erase their earned Fortree defeat.
SkyPillar_NeoSelectCast:
	setflag FLAG_TEMP_1
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, SkyPillar_NeoSelectCastEnd
	goto_if_unset FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, SkyPillar_NeoSelectCastEnd
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE2, SkyPillar_NeoSelectCastEnd
	goto_if_set FLAG_NEO_SKY_BELL_TAKEN, SkyPillar_NeoSelectCastEnd
	clearflag FLAG_TEMP_1
SkyPillar_NeoSelectCastEnd:
	return

SkyPillar_NeoRemoveCast:
	removeobject LOCALID_NEO_SKY_GUARD
	removeobject LOCALID_NEO_SKY_MAY
	removeobject LOCALID_NEO_SKY_SHADOW_W
	removeobject LOCALID_NEO_SKY_SHADOW_C
	removeobject LOCALID_NEO_SKY_SHADOW_E
	return

SkyPillar_NeoGuard::
	lockall
	faceplayer
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, SkyPillar_NeoGuardEnd
	goto_if_unset FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, SkyPillar_NeoGuardEnd
	goto_if_unset FLAG_NEO_NULL_B2F_WAVE2, SkyPillar_NeoGuardEnd
	goto_if_set FLAG_NEO_SKY_BELL_TAKEN, SkyPillar_NeoGuardEnd
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SkyPillar_NeoGuardTooFew
	@ skipFlagCheck permits this story rematch even when their old defeat bit is set.
	trainerbattle LOCALID_NEO_SKY_GUARD, TRAINER_NEO_NULL_B2F_WAVE2, SkyPillar_NeoGuardIntro, SkyPillar_NeoGuardDefeat, SkyPillar_NeoSummitVictory, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, SkyPillar_NeoGuardNeedTwo, TRUE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, TRUE
	goto SkyPillar_NeoGuardEnd

SkyPillar_NeoGuardTooFew:
	msgbox SkyPillar_NeoGuardNeedTwo, MSGBOX_DEFAULT
	goto SkyPillar_NeoGuardEnd

SkyPillar_NeoSummitVictory:
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SkyPillar_NeoGuardEnd
	goto_if_set FLAG_NEO_SKY_BELL_TAKEN, SkyPillar_NeoGuardEnd
	lockall
	removeobject LOCALID_NEO_SKY_GUARD
	msgbox SkyPillar_NeoMaySurvey, MSGBOX_DEFAULT
	msgbox SkyPillar_NeoMayDeparture, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_WARP_OUT
	setflag FLAG_TEMP_1
	call SkyPillar_NeoRemoveCast
	fadescreen FADE_FROM_BLACK
	msgbox SkyPillar_NeoNavReturn, MSGBOX_DEFAULT
	setflag FLAG_NEO_SKY_BELL_TAKEN
SkyPillar_NeoGuardEnd:
	releaseall
	end

SkyPillar_NeoStandOff::
	msgbox SkyPillar_NeoStandOffText, MSGBOX_SIGN
	end

SkyPillar_NeoGuardIntro:
	.string "NULL: FORTREE bought you one rescue.\n"
	.string "It didn't buy you this summit.$"
SkyPillar_NeoGuardDefeat:
	.string "You got through us again…$"
SkyPillar_NeoGuardNeedTwo:
	.string "Bring two POKéMON ready to battle.\n"
	.string "The stairs are still open.$"
SkyPillar_NeoStandOffText:
	.string "The RANGERS' former leader waits.\n"
	.string "The guard is watching you.$"
SkyPillar_NeoMaySurvey:
	.string "MAY: Did you see the marks below?\n"
	.string "Someone had to carve every line.\p"
	.string "How many times will you ask them\n"
	.string "to rebuild the same home?$"
SkyPillar_NeoMayDeparture:
	.string "MAY: You get them out alive.\n"
	.string "I want them never to have to run.\p"
	.string "The WATER BELL is coming with me.\n"
	.string "We're leaving. MT. PYRE awaits.$"
SkyPillar_NeoNavReturn:
	.string "RANGER NAV: WATER BELL moved.\n"
	.string "Return to PHOEBE at MT. PYRE.$"
