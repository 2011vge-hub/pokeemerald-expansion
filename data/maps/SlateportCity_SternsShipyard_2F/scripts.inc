SlateportCity_SternsShipyard_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NeoSlateport_ResearchVisibility
	.byte 0

NeoSlateport_ResearchVisibility:
	setflag FLAG_TEMP_1
	goto_if_unset FLAG_NEO_C4_SURVEY, NeoSlateport_ResearchVisibilityDone
	clearflag FLAG_TEMP_1
NeoSlateport_ResearchVisibilityDone:
	end

SlateportCity_SternsShipyard_2F_EventScript_Scientist1::
	msgbox SlateportCity_SternsShipyard_2F_Text_ShipDesignMoreLikeBuilding, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_2F_EventScript_Scientist2::
	msgbox SlateportCity_SternsShipyard_2F_Text_FloatsBecauseBuoyancy, MSGBOX_NPC
	end

SlateportCity_SternsShipyard_2F_Text_ShipDesignMoreLikeBuilding:
	.string "Designing a large ship is more like\n"
	.string "making a big building than putting\l"
	.string "together a transportation vehicle.$"

SlateportCity_SternsShipyard_2F_Text_FloatsBecauseBuoyancy:
	.string "Don't you think it's strange that\n"
	.string "a ship made of heavy iron floats?\p"
	.string "It floats because of a principle\n"
	.string "called buoyancy.$"


@ First visit is a research briefing, not the later Devon cargo event.
NeoSlateport_Stern::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, NeoSlateport_SternGymDirections
	goto_if_unset FLAG_NEO_C4_SURVEY, NeoSlateport_SternWait
	goto_if_set FLAG_NEO_C4_STERN_REVIEWED, NeoSlateport_SternRepeat
	msgbox NeoSlateport_SternEvidence, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_STERN_REVIEWED
NeoSlateport_SternRepeat:
	msgbox NeoSlateport_SternNext, MSGBOX_DEFAULT
	release
	end
NeoSlateport_SternGymDirections:
	msgbox TidalGym_SternDirectionsText, MSGBOX_DEFAULT
	release
	end
NeoSlateport_SternWait:
	msgbox NeoSlateport_SternWaitText, MSGBOX_DEFAULT
	release
	end
NeoSlateport_Hale::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_STERN_REVIEWED, NeoSlateport_HaleWait
	goto_if_set FLAG_NEO_C4_REPORTED, NeoSlateport_HaleOrders
	setflag FLAG_NEO_C4_REPORTED
	addvar VAR_NEO_RANGER_MISSIONS, 1
	addvar VAR_NEO_RANGER_XP, 100
	setvar VAR_0x8004, 0
	special NeoRangerCreditMissionTraining
	msgbox NeoSlateport_HaleFiled, MSGBOX_DEFAULT
NeoSlateport_HaleOrders:
	setflag FLAG_NEO_RELICREST_CLEARANCE
	msgbox NeoSlateport_HaleOrdersText, MSGBOX_DEFAULT
	release
	end
NeoSlateport_HaleWait:
	msgbox NeoSlateport_HaleWaitText, MSGBOX_DEFAULT
	release
	end
NeoSlateport_SternEvidence:
	.string "STERN: BRAWLY sent word. Let me\n"
	.string "see the DEWFORD readings.\p"
	.string "These pressure spikes match\n"
	.string "the tremors on ROUTE 111.\p"
	.string "They happened at the same time.\n"
	.string "That isn't proof of a cause.$"
NeoSlateport_SternNext:
	.string "STERN: Tell HALE what we found.\n"
	.string "He's here in the research room.$"
NeoSlateport_SternWaitText:
	.string "STERN: Bring the DEWFORD survey\n"
	.string "when your crew has finished.$"
NeoSlateport_HaleFiled:
	.string "HALE: Good work, RANGER.\p"
	.string "I'll file the DEWFORD report\n"
	.string "with STERN's findings.$"
NeoSlateport_HaleOrdersText:
	.string "HALE: Change of orders.\p"
	.string "CAYTON reports collapsed chambers\n"
	.string "at his desert excavation.\p"
	.string "These readings resemble those\n"
	.string "from GROUDON's awakening.\p"
	.string "That was 25 years ago. It does\n"
	.string "not mean GROUDON has returned.\p"
	.string "Protect CAYTON's crew. Find out\n"
	.string "what is happening underground.\p"
	.string "Our route leads through MAUVILLE.\n"
	.string "Relicrest access is cleared.$"
NeoSlateport_HaleWaitText:
	.string "HALE: Speak with CAPT. STERN.\n"
	.string "We need his comparison first.$"

SlateportCity_TidalGym_MapScripts::
	.byte 0

TidalGym_DeckWatch::
	msgbox TidalGym_DeckWatchText, MSGBOX_NPC
	end

TidalGym_DeckWatchText:
	.string "Feel the deck shift? Both tanks\n"
	.string "fill on the same tide as the beach.\p"
	.string "STERN stands on the center pier\n"
	.string "to judge WATER-type battles.$"

TidalGym_Stern::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, TidalGym_SternReward
	goto_if_unset FLAG_BADGE03_GET, TidalGym_SternWait
	msgbox TidalGym_SternChallengeText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NEO_STERN, TidalGym_SternDefeatText
	setflag FLAG_BADGE04_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	message TidalGym_SternBadgeText
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
TidalGym_SternReward:
	goto_if_set FLAG_NEO_RECEIVED_TM_SCALD, TidalGym_SternAfter
	giveitem ITEM_TM_SCALD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_NEO_RECEIVED_TM_SCALD
TidalGym_SternAfter:
	msgbox TidalGym_SternAfterText, MSGBOX_DEFAULT
	release
	end

TidalGym_SternWait:
	msgbox TidalGym_SternWaitText, MSGBOX_DEFAULT
	release
	end

TidalGym_SternDirectionsText:
	.string "STERN: Take the door onto the\n"
	.string "tidal deck. I'll meet you there.$"

TidalGym_SternWaitText:
	.string "STERN: The tide's rising, RANGER.\p"
	.string "Come back with the HEAT BADGE\n"
	.string "when LAVARIDGE has settled.$"

TidalGym_SternChallengeText:
	.string "STERN: We pulled the last crew\n"
	.string "off the breakwater at dawn.\p"
	.string "The water is still warm where\n"
	.string "NEO AQUA took their samples.\p"
	.string "I need to see how you handle\n"
	.string "a battle on a moving deck.$"

TidalGym_SternDefeatText:
	.string "Steady footing, even on the tide.$"

TidalGym_SternBadgeText:
	.string "Received the TIDE BADGE!$"

TidalGym_SternAfterText:
	.string "STERN: I sent the crew's readings\n"
	.string "to WATTSON. Head to MAUVILLE.$"
