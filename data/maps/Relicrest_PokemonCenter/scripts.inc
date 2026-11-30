Relicrest_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Relicrest_PokemonCenter_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Relicrest_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_RELICREST
	end

Relicrest_PokemonCenter_Nurse::
	setvar VAR_0x800B, LOCALID_RELICREST_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
