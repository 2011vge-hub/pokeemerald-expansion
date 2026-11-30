SkyPillar_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_4F_OnTransition
	.byte 0

SkyPillar_4F_OnTransition:
	call SkyPillar_4F_EventScript_CleanFloor
	end

SkyPillar_4F_EventScript_CleanFloor::
	setmaplayoutindex LAYOUT_SKY_PILLAR_4F_CLEAN
	return

@ Retained label for compatibility; Neo Emerald no longer uses hole warps here.
SkyPillar_4F_SetHoleWarp:
	end
