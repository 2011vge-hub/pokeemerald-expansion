GraniteCave_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_1F_NeoEscapeAnchor
	.byte 0

GraniteCave_1F_NeoEscapeAnchor:
	@ This settlement has an internal Center; its sole outdoor entrance is Route 106.
	setescapewarp MAP_ROUTE106, 48, 17
	end

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_NEO_C4_SURVEY, GraniteCave_NeoSurveyReminder
	goto_if_set FLAG_NEO_C4_BRIEF, GraniteCave_NeoSurvey
	goto GraniteCave_NeoAwait

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Teach that hidden move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "But, to use it, you need the GYM BADGE\n"
	.string "from DEWFORD's POKéMON GYM.$"


@ Refuge survey: preserve the two existing persistent checks and guide incomplete visits.
GraniteCave_NeoSurvey:
	goto_if_set FLAG_NEO_C4_SURVEY, GraniteCave_NeoSurveyReminder
	goto_if_unset FLAG_NEO_C4_BRIEF, GraniteCave_NeoAwait
	goto_if_unset FLAG_NEO_C4_CREW_CHECKED, GraniteCave_NeoCrewMissing
	goto_if_unset FLAG_NEO_C4_READING_CHECKED, GraniteCave_NeoReadingMissing
	msgbox GraniteCave_NeoSurveyText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_SURVEY
GraniteCave_NeoSurveyReminder:
	msgbox GraniteCave_NeoSurveyReminderText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoAwait:
	msgbox GraniteCave_NeoAwaitText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoSurveyText:
	.string "HIKER: Thanks for checking both.\n"
	.string "The crew is safe for now.\p"
	.string "CAYTON wants to compare these\n"
	.string "tremors with his inland site.\p"
	.string "Take a copy of our report to HALE.$"
GraniteCave_NeoSurveyReminderText:
	.string "NEXT: BRINEY at the DEWFORD dock.\p"
	.string "Sail to SLATEPORT. Find STERN\n"
	.string "at his shipyard.$"
GraniteCave_NeoAwaitText:
	.string "HIKER: Speak to BRAWLY about\n"
	.string "the survey before you go deeper.$"

GraniteCave_NeoCrewMissing:
	goto_if_unset FLAG_NEO_C4_READING_CHECKED, GraniteCave_NeoRefugeDirections
	msgbox GraniteCave_NeoCrewMissingText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoReadingMissing:
	msgbox GraniteCave_NeoReadingMissingText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoRefugeDirections:
	msgbox GraniteCave_NeoRefugeDirectionsText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoRefugeCrew::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, GraniteCave_NeoAwait
	goto_if_set FLAG_NEO_C4_CREW_CHECKED, GraniteCave_NeoCrewConfirmed
	goto_if_unset FLAG_NEO_C4_WORKER_SAFE, GraniteCave_NeoWorkerMissing
	goto_if_unset FLAG_NEO_C4_COURIER_SAFE, GraniteCave_NeoCourierMissing
	goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, GraniteCave_NeoAssistantMissing
	setflag FLAG_NEO_C4_CREW_CHECKED
GraniteCave_NeoCrewConfirmed:
	msgbox GraniteCave_NeoCrewText, MSGBOX_DEFAULT
	release
	end
GraniteCave_NeoRefugeSurveyor::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, GraniteCave_NeoAwait
	goto_if_set FLAG_NEO_C4_ASSISTANT_SAFE, GraniteCave_NeoSurveyReadings
	msgbox GraniteCave_NeoAssistantCheckText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_ASSISTANT_SAFE
GraniteCave_NeoSurveyReadings:
	msgbox GraniteCave_NeoReadingText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_READING_CHECKED
	release
	end
GraniteCave_NeoSupplies::
	msgbox GraniteCave_NeoSuppliesText, MSGBOX_SIGN
	end
GraniteCave_NeoWarden::
	msgbox GraniteCave_NeoRefugeDirectionsText, MSGBOX_NPC
	end
GraniteCave_NeoRefugeChild::
	msgbox GraniteCave_NeoChildText, MSGBOX_NPC
	end
GraniteCave_NeoChildText:
	.string "Grandpa used to dive for stone.\p"
	.string "Now he knocks on every bunk at\n"
	.string "lights-out. Even the empty ones.$"
GraniteCave_NeoRefugeDirectionsText:
	.string "Take the northeast ladder to B1F.\n"
	.string "Head east to the next ladder.\p"
	.string "Find BRAWLY on B2F. Then take\n"
	.string "the ladder east of him to B3F.\p"
	.string "Search B3F through B5F.\p"
	.string "Return to the refuge roster.\p"
	.string "Bring both reports to the Hiker\n"
	.string "at the cave mouth.$"
GraniteCave_NeoCrewMissingText:
	.string "HIKER: I have the readings.\n"
	.string "We still need the crew report.\p"
	.string "Take the ladder by the crates.\n"
	.string "Check the warden's roster.$"
GraniteCave_NeoReadingMissingText:
	.string "HIKER: The crew is accounted for.\n"
	.string "We still need the gauge readings.\p"
	.string "Take the ladder, then go east\n"
	.string "from the bunks to the survey room.$"
GraniteCave_NeoCrewText:
	.string "WARDEN: All three are safe.\p"
	.string "The worker, courier and survey\n"
	.string "assistant are accounted for.\p"
	.string "I'll keep the lower passage shut\n"
	.string "until the supports are checked.$"
GraniteCave_NeoReadingText:
	.string "ASSISTANT: Look at this graph.\p"
	.string "The pressure rose before the\n"
	.string "rock began to shift.\p"
	.string "CAYTON needs these readings.\n"
	.string "Take a copy for your report.$"
GraniteCave_NeoSuppliesText:
	.string "Emergency shelter supplies.\n"
	.string "Water, blankets and ropes.$"

GraniteCave_NeoWorkerMissing:
		msgbox GraniteCave_NeoWorkerMissingText, MSGBOX_DEFAULT
		release
		end
GraniteCave_NeoCourierMissing:
		msgbox GraniteCave_NeoCourierMissingText, MSGBOX_DEFAULT
		release
		end
GraniteCave_NeoAssistantMissing:
		msgbox GraniteCave_NeoAssistantMissingText, MSGBOX_DEFAULT
		release
		end
GraniteCave_NeoWorkerMissingText:
	.string "WARDEN: Find the repair worker\n"
	.string "on B3F.\p"
	.string "Use the lower stairs.$"
GraniteCave_NeoCourierMissingText:
	.string "WARDEN: We still need to check\n"
	.string "the courier on B4F.$"
GraniteCave_NeoAssistantMissingText:
	.string "WARDEN: Check the survey assistant.\n"
	.string "Search B5F.$"
GraniteCave_NeoAssistantCheckText:
	.string "ASSISTANT: I'm safe, RANGER.\p"
	.string "I left the unstable passage\n"
	.string "when the gauge started shaking.\p"
	.string "Tell the warden I'm accounted for.$"

DewfordUnderground_Merchant::
	lock
	faceplayer
	message DewfordUnderground_MerchantGreeting
	waitmessage
	pokemart DewfordUnderground_Mart
	msgbox DewfordUnderground_MerchantFarewell, MSGBOX_DEFAULT
	release
	end
	.align 2
DewfordUnderground_Mart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend
DewfordUnderground_MerchantGreeting:
	.string "Need supplies for the lower levels?$"
DewfordUnderground_MerchantFarewell:
	.string "Watch your step down there.$"
DewfordUnderground_Resident::
	msgbox DewfordUnderground_ResidentText, MSGBOX_NPC
	end
DewfordUnderground_ResidentText:
	.string "Our homes may be carved from\nstone, but they're still home.$"
DewfordUnderground_Workshop::
	msgbox DewfordUnderground_WorkshopText, MSGBOX_NPC
	end
DewfordUnderground_WorkshopText:
	.string "We repair the harbor supports\nright here in the workshops.$"
DewfordUnderground_CenterSign::
	msgbox DewfordUnderground_CenterText, MSGBOX_SIGN
	end
DewfordUnderground_CenterText:
	.string "POKéMON CENTER - DEWFORD 1F$"
DewfordUnderground_CivicSign::
	msgbox DewfordUnderground_CivicText, MSGBOX_SIGN
	end
DewfordUnderground_CivicText:
	.string "UPPER DEWFORD\pRefuge and public services.$"
DewfordUnderground_ResidentialSign::
	msgbox DewfordUnderground_ResidentialText, MSGBOX_SIGN
	end
DewfordUnderground_ResidentialText:
	.string "B1F - RESIDENTIAL DISTRICT\p"
	.string "Main descent: east ladder.\n"
	.string "Return to 1F: west ladder.$"
DewfordUnderground_GymSign::
	msgbox DewfordUnderground_GymText, MSGBOX_SIGN
	end
DewfordUnderground_GymText:
	.string "B2F - DEWFORD POKéMON GYM$"
DewfordUnderground_ExpeditionSign::
	msgbox DewfordUnderground_ExpeditionText, MSGBOX_SIGN
	end
DewfordUnderground_ExpeditionText:
	.string "B3F-B5F - LOWER PASSAGES\p"
	.string "Search the lower chambers.\n"
	.string "Return by the northwest ladder.$"

DewfordUnderground_CivicResident::
	msgbox DewfordUnderground_CivicResidentText, MSGBOX_NPC
	end
DewfordUnderground_CivicResidentText:
	.string "The old town sank, but we stayed.\p"
	.string "Every family helped build these\n"
	.string "streets beneath the island.$"
DewfordUnderground_Lampkeeper::
	msgbox DewfordUnderground_LampkeeperText, MSGBOX_NPC
	end
DewfordUnderground_LampkeeperText:
	.string "We keep the main streets lit.\p"
	.string "The deeper rescue tunnels are\n"
	.string "still dangerous after the tremors.$"
DewfordUnderground_MarketGuide::
	msgbox DewfordUnderground_MarketGuideText, MSGBOX_NPC
	end
DewfordUnderground_MarketGuideText:
	.string "Supplies are in this market.\p"
	.string "The CENTER is north. The refuge\n"
	.string "is southeast by the workers.$"
