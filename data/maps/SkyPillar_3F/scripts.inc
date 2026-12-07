SkyPillar_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_3F_OnTransition
	.byte 0

SkyPillar_3F_OnTransition:
	call SkyPillar_3F_EventScript_CleanFloor
	end

SkyPillar_3F_EventScript_CleanFloor::
	setmaplayoutindex LAYOUT_SKY_PILLAR_3F_CLEAN
	return


@ An optional survey transcription, not a main-story flag or reward.
SkyPillar_3F_NeoSurveyPlaque::
	msgbox SkyPillar_3F_NeoSurveyPlaqueText, MSGBOX_SIGN
	end

SkyPillar_3F_NeoSurveyPlaqueText:
	.string "SURVEY NOTES: THE HIGH-WATER MARK\p"
	.string "The old cut in the stone is not\n"
	.string "a boundary. It marks a dry landing.\p"
	.string "Copied from a shelter ledger:\p"
	.string "FORTREE sent boards. SLATEPORT\n"
	.string "sent boats. We counted everyone.\p"
	.string "The upper landings are still open.$"
