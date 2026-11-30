Relicrest_PokemonCenter_MapScripts::
	.byte 0

Relicrest_PokemonCenter_Nurse::
	setvar VAR_0x800B, LOCALID_RELICREST_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
