AbandonedShip_Underwater1_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AbandonedShip_Underwater1_OnResume
	.byte 0

AbandonedShip_Underwater1_OnResume:
	setdivewarp MAP_ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS, 0, 10
	end

@ Preserve the original ship exits; gate the new regional shortcut in both directions.
AbandonedShip_Underwater1_NeoReefPassage::
	lockall
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, AbandonedShip_Underwater1_NeoReefLocked
	goto_if_unset FLAG_BADGE07_GET, AbandonedShip_Underwater1_NeoReefLocked
	goto_if_unset FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, AbandonedShip_Underwater1_NeoReefLocked
	goto_if_unset FLAG_NEO_DEEPWATER_CERTIFIED, AbandonedShip_Underwater1_NeoReefLocked
	msgbox AbandonedShip_Underwater1_Text_NeoReefPassage, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, AbandonedShip_Underwater1_NeoReefCancel
	closemessage
	warp MAP_UNDERWATER_ROUTE124, 30, 32
	waitstate
AbandonedShip_Underwater1_NeoReefCancel:
	releaseall
	end

AbandonedShip_Underwater1_NeoReefLocked:
	msgbox Underwater_Route124_Text_NeoWreckLocked, MSGBOX_DEFAULT
	releaseall
	end

AbandonedShip_Underwater1_Text_NeoReefPassage:
	.string "The submerged passage leads back\n"
	.string "to the reef. Return?$"
