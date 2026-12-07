Underwater_Route124_MapScripts::
	.byte 0

@ Isolated prototype. Native Dive is still required to reach this reef.
Underwater_Route124_NeoWreckPassage::
	lockall
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, Underwater_Route124_NeoWreckLocked
	goto_if_unset FLAG_BADGE07_GET, Underwater_Route124_NeoWreckLocked
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, Underwater_Route124_NeoWreckLocked
	goto_if_unset FLAG_NEO_DEEPWATER_CERTIFIED, Underwater_Route124_NeoWreckLocked
	msgbox Underwater_Route124_Text_NeoWreckPassage, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Underwater_Route124_NeoWreckCancel
	closemessage
	warp MAP_ABANDONED_SHIP_UNDERWATER1, 3, 4
	waitstate
	releaseall
	end

Underwater_Route124_NeoWreckLocked:
	msgbox Underwater_Route124_Text_NeoWreckLocked, MSGBOX_DEFAULT
Underwater_Route124_NeoWreckCancel:
	releaseall
	end

Underwater_Route124_Text_NeoWreckPassage:
	.string "A submerged passage leads toward\n"
	.string "a wreck. Explore it?$"

Underwater_Route124_Text_NeoWreckLocked:
	.string "RANGER clearance for this passage\n"
	.string "is still pending.$"
