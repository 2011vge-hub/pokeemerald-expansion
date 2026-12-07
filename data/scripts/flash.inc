EventScript_UseFlash::
	animateflash 1
	setflashlevel 1
	releaseall
	end

#if !IS_FRLG
NeoRanger_UseFloodlight::
	lockall
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoRanger_FloodlightEnd
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, NeoRanger_FloodlightEnd
	goto_if_unset FLAG_BADGE07_GET, NeoRanger_FloodlightEnd
	goto_if_unset FLAG_BADGE08_GET, NeoRanger_FloodlightEnd
	goto_if_unset FLAG_NEO_BRINEY_FINAL_GEAR, NeoRanger_FloodlightEnd
	goto_if_set FLAG_SYS_USE_FLASH, NeoRanger_FloodlightEnd
	msgbox NeoRanger_FloodlightPrompt, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NeoRanger_FloodlightEnd
	setflag FLAG_SYS_USE_FLASH
	playse SE_M_REFLECT
	goto EventScript_UseFlash
NeoRanger_FloodlightEnd:
	releaseall
	end
NeoRanger_FloodlightPrompt:
	.string "Switch on your RANGER FLOODLIGHT?$"
#endif
