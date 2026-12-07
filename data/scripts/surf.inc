EventScript_UseSurf::
#if !IS_FRLG
	goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoRanger_UseSurfGear
#endif
	checkfieldmove FIELD_MOVE_SURF, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_EndUseSurf
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	lockall
	msgbox gText_WantToUseSurf, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_ReleaseUseSurf
	msgbox gText_PlayerUsedSurf, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_SURF
EventScript_ReleaseUseSurf::
	releaseall
EventScript_EndUseSurf::
	end

EventScript_CurrentTooFast::
	lockall
	checkfieldmove FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, FALSE, EventScript_CurrentTooFastEndMsg
	playse SE_SELECT
	msgbox Text_CurrentTooFast
EventScript_CurrentTooFastEndMsg::
	releaseall
	end

@ Ranger equipment: reuse native surf effect, omitting the party-mon presentation.
NeoRanger_UseSurfGear:
	lockall
	msgbox NeoRanger_SurfGearPrompt, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, EventScript_ReleaseUseSurf
	msgbox NeoRanger_SurfGearUsed, MSGBOX_DEFAULT
	closemessage
	setfieldeffectargument 0, PARTY_SIZE
	dofieldeffect FLDEFF_USE_SURF
	goto EventScript_ReleaseUseSurf

NeoRanger_SurfGearPrompt:
	.string "Use your RANGER SURF gear?$"
NeoRanger_SurfGearUsed:
	.string "{PLAYER} activated the SURF gear!$"
