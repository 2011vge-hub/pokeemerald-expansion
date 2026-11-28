Relicrest_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Relicrest_GymTransition
	.byte 0
Relicrest_GymTransition:
	clearflag FLAG_TEMP_1
	goto_if_unset FLAG_NEO_RELICREST_PUZZLE, Relicrest_GymTransitionEnd
	setflag FLAG_TEMP_1
Relicrest_GymTransitionEnd:
	end
