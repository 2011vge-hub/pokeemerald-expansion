Relicrest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Relicrest_OnTransition
	.byte 0
Relicrest_OnTransition:
	clearflag FLAG_TEMP_1
	goto_if_unset FLAG_NEO_RELICREST_GYM_READY, Relicrest_TransitionEnd
	setflag FLAG_TEMP_1
Relicrest_TransitionEnd:
	end
