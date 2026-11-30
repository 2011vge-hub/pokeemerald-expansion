Relicrest_PokemonCenter_MapScripts::
	.byte 0

@ Diagnostic only: first interaction tests plain dialogue; second uses stock nurse.
Relicrest_PokemonCenter_Nurse::
	goto_if_set FLAG_TEMP_5, Relicrest_PokemonCenter_Nurse_Normal
	setflag FLAG_TEMP_5
	msgbox Relicrest_DiagnosticNurseText, MSGBOX_NPC
	end

Relicrest_PokemonCenter_Nurse_Normal:
	setvar VAR_0x800B, LOCALID_RELICREST_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Relicrest_DiagnosticNurseText:
	.string "TEST N1: Dialogue only.\n"
	.string "Close this and check START.\p"
	.string "Talk again for the normal nurse.$"
