GraniteCave_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_B2F_NeoTransition
	.byte 0


GraniteCave_B2F_NeoTransition:
	call DewfordTown_NeoGateVisibility
	goto_if_set FLAG_TEMP_1, GraniteCave_B2F_NeoTransitionDone
	setmetatile 20, 14, 0x3B0, FALSE
GraniteCave_B2F_NeoTransitionDone:
	end
