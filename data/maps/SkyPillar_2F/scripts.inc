SkyPillar_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_2F_OnTransition
	.byte 0

SkyPillar_2F_OnTransition:
	call SkyPillar_2F_EventScript_CleanFloor
	end

SkyPillar_2F_EventScript_CleanFloor::
	setmaplayoutindex LAYOUT_SKY_PILLAR_2F_CLEAN
	return

@ Retained label for compatibility; Neo Emerald no longer uses hole warps here.
SkyPillar_2F_SetHoleWarp:
	end
