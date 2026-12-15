Relicrest_TownWorker::
	msgbox Relicrest_TownWorkerText, MSGBOX_NPC
	end
Relicrest_TownWorkerText:
	.string "CAYTON is in the fossil lab.\n"
	.string "Our excavation crew needs help.$"
Relicrest_TownResident::
	msgbox Relicrest_TownResidentText, MSGBOX_NPC
	end
Relicrest_TownResidentText:
	.string "We built RELICREST to study\n"
	.string "the desert's ancient history.$"
Relicrest_LabSign::
	msgbox Relicrest_LabSignText, MSGBOX_SIGN
	end
Relicrest_LabSignText:
	.string "RELICREST FOSSIL LAB$"
Relicrest_GymSign::
	msgbox Relicrest_GymSignText, MSGBOX_SIGN
	end
Relicrest_GymSignText:
	.string "RELICREST POKéMON GYM$"
Relicrest_ExcavationSign::
	msgbox Relicrest_ExcavationSignText, MSGBOX_SIGN
	end
Relicrest_ExcavationSignText:
	.string "EXCAVATION - AUTHORIZED CREW$"
Relicrest_GymGate::
	msgbox Relicrest_GymGateText, MSGBOX_NPC
	end
Relicrest_GymGateText:
	.string "The GYM is closed during the\n"
	.string "excavation emergency. See CAYTON.$"
Relicrest_CaytonLab::
	lock
	faceplayer
	goto_if_set FLAG_NEO_RELICREST_GYM_READY, Relicrest_LabComplete
	goto_if_unset FLAG_NEO_RELICREST_CREW_SAFE, Relicrest_LabBrief
	goto_if_unset FLAG_NEO_RELICREST_EVIDENCE, Relicrest_LabBrief
	setflag FLAG_NEO_RELICREST_GYM_READY
Relicrest_LabComplete:
	msgbox Relicrest_LabCompleteText, MSGBOX_DEFAULT
	release
	end
Relicrest_LabBrief:
	msgbox Relicrest_LabBriefText, MSGBOX_DEFAULT
	release
	end
Relicrest_LabBriefText:
	.string "CAYTON: The tremor trapped my\n"
	.string "crew inside the excavation.\p"
	.string "Find the repair worker and\n"
	.string "check the survey equipment.\p"
	.string "NEO MAGMA has been sighted there.$"
Relicrest_LabCompleteText:
	.string "CAYTON: The crew is safe.\p"
	.string "These readings match DEWFORD.\n"
	.string "Something is moving below us.\p"
	.string "You've earned my respect.\n"
	.string "Meet me at the GYM, RANGER.$"
Relicrest_RescueWorker::
	lock
	faceplayer
	goto_if_set FLAG_NEO_RELICREST_CREW_SAFE, Relicrest_RescueAlreadySafe
	msgbox Relicrest_RescueWorkerText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RescuePause
	msgbox Relicrest_RescueBraceText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RescuePause
	msgbox Relicrest_RescueSuccessText, MSGBOX_DEFAULT
	setflag FLAG_NEO_RELICREST_CREW_SAFE
	release
	end
Relicrest_RescueAlreadySafe:
	msgbox Relicrest_RescueAlreadySafeText, MSGBOX_DEFAULT
	release
	end
Relicrest_RescuePause:
	msgbox Relicrest_RescuePauseText, MSGBOX_DEFAULT
	release
	end
Relicrest_RescueWorkerText:
	.string "The roof support has slipped.\p"
	.string "Secure the brace before we\n"
	.string "move the fallen beam?$"
Relicrest_RescueBraceText:
	.string "The brace is holding.\p"
	.string "Shall we use the hand winch\n"
	.string "to lift the fallen beam?$"
Relicrest_RescueSuccessText:
	.string "The passage is clear!\p"
	.string "I'll lead the crew to safety.\n"
	.string "Stop MAGMA and check the data.$"
Relicrest_RescueAlreadySafeText:
	.string "The crew is safe, RANGER.\n"
	.string "Thank you for your help.$"
Relicrest_RescuePauseText:
	.string "We'll wait here for now.\n"
	.string "Come back when you're ready.$"
Relicrest_Sable::
	lock
	faceplayer
	goto_if_defeated TRAINER_NEO_SABLE, Relicrest_SableAfter
	goto_if_unset FLAG_NEO_RELICREST_CREW_SAFE, Relicrest_SableWait
	msgbox Relicrest_SableText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NEO_SABLE, Relicrest_SableDefeatText
Relicrest_SableAfter:
	msgbox Relicrest_SableAfterText, MSGBOX_DEFAULT
	release
	end
Relicrest_SableWait:
	msgbox Relicrest_SableWaitText, MSGBOX_DEFAULT
	release
	end
Relicrest_SableWaitText:
	.string "SABLE: Your crew is still trapped.\p"
	.string "We can settle this after they're\n"
	.string "out of danger.$"
Relicrest_SableText:
	.string "SABLE: NEO MAGMA needs these\n"
	.string "seismic records.\p"
	.string "The heat beneath this desert\n"
	.string "could change everything.\p"
	.string "I won't let a RANGER stop us!$"
Relicrest_SableDefeatText:
	.string "The readings have already been\n"
	.string "transmitted.$"
Relicrest_SableAfterText:
	.string "SABLE: You've won this time.\p"
	.string "CAYTON's equipment is yours.\n"
	.string "But this is far from over.$"
Relicrest_Evidence::
	lock
	faceplayer
	goto_if_set FLAG_NEO_MAUVILLE_BRIEFED, Relicrest_NeoPyramidBrief
	goto_if_unset FLAG_NEO_RELICREST_CREW_SAFE, Relicrest_EvidenceWait
	goto_if_not_defeated TRAINER_NEO_SABLE, Relicrest_EvidenceGuarded
	msgbox Relicrest_EvidenceText, MSGBOX_DEFAULT
	setflag FLAG_NEO_RELICREST_EVIDENCE
	release
	end
Relicrest_EvidenceGuarded:
	msgbox Relicrest_EvidenceGuardedText, MSGBOX_DEFAULT
	release
	end
Relicrest_EvidenceGuardedText:
	.string "NEO MAGMA is guarding the data.\n"
	.string "Confront SABLE first, RANGER.$"
Relicrest_EvidenceWait:
	msgbox Relicrest_EvidenceWaitText, MSGBOX_DEFAULT
	release
	end
Relicrest_EvidenceWaitText:
	.string "Find the missing worker first.$"
Relicrest_EvidenceText:
	.string "The record shows a heat pulse\n"
	.string "before the cavern shifted.\p"
	.string "NEO MAGMA copied the readings.\n"
	.string "Bring this report to CAYTON.$"
Relicrest_LabScientist::
	lock
	faceplayer
	checkitem ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Relicrest_RestoreSkullOffer
	goto Relicrest_RestoreCheckArmor
Relicrest_RestoreCheckDone:
	msgbox Relicrest_LabScientistText, MSGBOX_DEFAULT
	release
	end
Relicrest_RestoreSkullOffer:
	msgbox Relicrest_RestoreSkullOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreDecline
	checkitem ITEM_SKULL_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreDecline
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CRANIDOS
	givemon SPECIES_CRANIDOS, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Relicrest_RestoreParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Relicrest_RestorePC
	goto Common_EventScript_NoMoreRoomForPokemon
Relicrest_RestoreParty:
	call Relicrest_RestoreSuccess
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreFinish
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Relicrest_RestoreFinish
Relicrest_RestorePC:
	call Relicrest_RestoreSuccess
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreTransfer
	call Common_EventScript_NameReceivedBoxMon
Relicrest_RestoreTransfer:
	call Common_EventScript_TransferredToPC
Relicrest_RestoreFinish:
	release
	end
Relicrest_RestoreSuccess:
	removeitem ITEM_SKULL_FOSSIL
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	playfanfare MUS_OBTAIN_ITEM
	message Relicrest_RestoreSuccessText
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CRANIDOS
	return
Relicrest_RestoreDecline:
	msgbox Relicrest_RestoreDeclineText, MSGBOX_DEFAULT
	release
	end
Relicrest_LabScientistText:
	.string "Ancient fossils preserve clues\n"
	.string "to the region's past.\p"
	.string "Bring me a SKULL, ARMOR, JAW\n"
	.string "or SAIL FOSSIL to restore.$"
Relicrest_RestoreSkullOfferText:
	.string "That's a SKULL FOSSIL!\p"
	.string "Shall I restore it to life?$"
Relicrest_RestoreSuccessText:
	.string "{PLAYER} received CRANIDOS!$"
Relicrest_RestoreDeclineText:
	.string "Come back whenever you're ready.$"
Relicrest_Merchant::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Relicrest_Mart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
	.align 2
Relicrest_Mart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend
Relicrest_GymGuide::
	msgbox Relicrest_GymGuideText, MSGBOX_NPC
	end
Relicrest_GymGuideText:
	.string "CAYTON studies prehistoric life.\p"
	.string "Study the fossil exhibit, then\n"
	.string "pass the curator's three tests.$"
Relicrest_PuzzleSign::
	msgbox Relicrest_PuzzleSignText, MSGBOX_SIGN
	end
Relicrest_PuzzleSignText:
	.string "FOSSIL EXHIBIT: FIELD NOTES\p"
	.string "SHIELDON: ARMOR FOSSIL.\n"
	.string "CRANIDOS: SKULL FOSSIL.\p"
	.string "TYRUNT: JAW FOSSIL.\n"
	.string "AMAURA: SAIL FOSSIL.$"
Relicrest_GymPuzzle::
	lock
	faceplayer
	goto_if_set FLAG_NEO_RELICREST_PUZZLE, Relicrest_GymPuzzleDone
	msgbox Relicrest_GymPuzzleText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_GymPuzzleWrong
	msgbox Relicrest_GymPuzzleSecondText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, NO, Relicrest_GymPuzzleWrong
	msgbox Relicrest_GymPuzzleThirdText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_GymPuzzleWrong
	msgbox Relicrest_GymPuzzleCorrectText, MSGBOX_DEFAULT
	setflag FLAG_NEO_RELICREST_PUZZLE
	setflag FLAG_TEMP_1
	removeobject LOCALID_RELICREST_PUZZLE
	release
	end
Relicrest_GymPuzzleWrong:
	msgbox Relicrest_GymPuzzleWrongText, MSGBOX_DEFAULT
	release
	end
Relicrest_GymPuzzleDone:
	msgbox Relicrest_GymPuzzleCorrectText, MSGBOX_DEFAULT
	release
	end
Relicrest_GymPuzzleText:
	.string "TEST 1: Defensive adaptation.\p"
	.string "Does SHIELDON come from the\n"
	.string "ARMOR FOSSIL?$"
Relicrest_GymPuzzleSecondText:
	.string "TEST 2: Fossil identification.\p"
	.string "Does CRANIDOS come from the\n"
	.string "SAIL FOSSIL?$"
Relicrest_GymPuzzleThirdText:
	.string "TEST 3: Predator research.\p"
	.string "Does TYRUNT come from the\n"
	.string "JAW FOSSIL?$"
Relicrest_GymPuzzleWrongText:
	.string "Read the fossil marker again.$"
Relicrest_GymPuzzleCorrectText:
	.string "All three tests passed!\pYou may challenge CAYTON.$"
Relicrest_CaytonGym::
	lock
	faceplayer
	goto_if_set FLAG_NEO_RELIC_BADGE, Relicrest_CaytonReward
	goto_if_unset FLAG_NEO_RELICREST_GYM_READY, Relicrest_CaytonWait
	goto_if_unset FLAG_NEO_RELICREST_PUZZLE, Relicrest_CaytonPuzzleWait
	goto_if_defeated TRAINER_NEO_FLINT, Relicrest_CaytonAward
	msgbox Relicrest_CaytonIntroText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_NEO_FLINT, Relicrest_CaytonDefeatText
Relicrest_CaytonAward:
	setflag FLAG_NEO_RELIC_BADGE
	setflag FLAG_BADGE02_GET
	message Relicrest_BadgeText
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox Relicrest_BadgeInfoText, MSGBOX_DEFAULT
Relicrest_CaytonReward:
	goto_if_set FLAG_NEO_RELIC_TM, Relicrest_CaytonRepeat
	giveitem ITEM_TM_ANCIENT_POWER
	goto_if_eq VAR_RESULT, FALSE, Relicrest_CaytonBagFull
	setflag FLAG_NEO_RELIC_TM
	msgbox Relicrest_TmText, MSGBOX_DEFAULT
	release
	end
Relicrest_CaytonBagFull:
	msgbox Relicrest_CaytonBagFullText, MSGBOX_DEFAULT
	release
	end
Relicrest_CaytonRepeat:
	msgbox Relicrest_CaytonRepeatText, MSGBOX_DEFAULT
	release
	end
Relicrest_CaytonWait:
	msgbox Relicrest_GymGateText, MSGBOX_DEFAULT
	release
	end
Relicrest_CaytonPuzzleWait:
	msgbox Relicrest_CaytonPuzzleWaitText, MSGBOX_DEFAULT
	release
	end
Relicrest_CaytonPuzzleWaitText:
	.string "CAYTON: Study the fossil exhibit.\p"
	.string "Pass the curator's three tests,\n"
	.string "then return to challenge me.$"
Relicrest_CaytonBagFullText:
	.string "CAYTON: Your BAG is full.\p"
	.string "Make room and return for your\n"
	.string "ANCIENT POWER TM. It's yours.$"
Relicrest_CaytonIntroText:
	.string "CAYTON: Fossils tell stories\n"
	.string "of survival and adaptation.\p"
	.string "Show me how your team adapts!$"
Relicrest_CaytonDefeatText:
	.string "Excellent. You've earned it!$"
Relicrest_BadgeText:
	.string "{PLAYER} received the RELIC BADGE!$"
Relicrest_BadgeInfoText:
	.string "CAYTON: That's your second badge.\n"
	.string "You've earned this TM, too.$"
Relicrest_TmText:
	.string "ANCIENT POWER carries the might\n"
	.string "of the prehistoric world.$"
Relicrest_CaytonRepeatText:
	.string "Our research will continue.\n"
	.string "Thank you, RANGER.$"
Relicrest_LogBadge:
	goto_if_unset FLAG_NEO_RELIC_TM, Relicrest_LogRewardPending
	msgbox Relicrest_LogBadgeText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogRewardPending:
	msgbox Relicrest_LogRewardPendingText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogRewardPendingText:
	.string "RELIC BADGE earned!\p"
	.string "Make room in your BAG and\n"
	.string "collect CAYTON's ANCIENT POWER TM.$"
Relicrest_LogBadgeText:
	.string "RELIC BADGE earned!\p"
	.string "Return to MAUVILLE for your\n"
	.string "next briefing from HALE.$"
Relicrest_LogProgress:
	goto_if_set FLAG_NEO_RELICREST_GYM_READY, Relicrest_LogGym
	goto_if_set FLAG_NEO_RELICREST_EVIDENCE, Relicrest_LogLab
	goto_if_set FLAG_NEO_RELICREST_CREW_SAFE, Relicrest_LogSable
	msgbox Relicrest_LogExcavateText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogSable:
	goto_if_defeated TRAINER_NEO_SABLE, Relicrest_LogReadings
	msgbox Relicrest_LogSableText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogReadings:
	msgbox Relicrest_LogReadingsText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogSableText:
	.string "The worker is safe.\p"
	.string "Defeat SABLE in the excavation.$"
Relicrest_LogReadingsText:
	.string "Collect the seismic data from\n"
	.string "the excavation scientist.$"
Relicrest_LogGym:
	goto_if_set FLAG_NEO_RELICREST_PUZZLE, Relicrest_LogGymReady
	msgbox Relicrest_LogPuzzleText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogGymReady:
	msgbox Relicrest_LogGymText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogLab:
	msgbox Relicrest_LogLabText, MSGBOX_DEFAULT
	goto NeoLog_Close
Relicrest_LogExcavateText:
	.string "From SLATEPORT, take ROUTE 110\n"
	.string "north to MAUVILLE.\p"
	.string "Continue north onto ROUTE 111.\n"
	.string "Follow the RELICREST sign.\p"
	.string "Find CAYTON at the fossil lab.$"
Relicrest_LogLabText:
	.string "Return the report to CAYTON\n"
	.string "at the RELICREST fossil lab.$"
Relicrest_LogGymText:
	.string "Challenge CAYTON at the\n"
	.string "RELICREST GYM.$"

Relicrest_LogPuzzleText:
	.string "Study the fossil exhibit inside\n"
	.string "RELICREST GYM.\p"
	.string "Pass the curator's three tests.$"

Relicrest_BazaarRareBerries::
	lock
	faceplayer
	message Relicrest_BazaarRareBerriesText
	waitmessage
	pokemart Relicrest_BazaarRareBerriesStock
	goto Relicrest_BazaarRareBerriesExit
Relicrest_BazaarRareBerriesExit:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Relicrest_BazaarRareBerriesText:
	.string "I'm NAHLA, a desert botanist.\n"
	.string "Rare berries thrive in the shade.$"
	.align 2
Relicrest_BazaarRareBerriesStock::
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_LEPPA_BERRY
	.2byte ITEM_SHUCA_BERRY
	.2byte ITEM_YACHE_BERRY
	.2byte ITEM_RINDO_BERRY
	.2byte ITEM_CHOPLE_BERRY
	.2byte ITEM_CHARTI_BERRY
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_TAMATO_BERRY
	pokemartlistend

Relicrest_BazaarBattleGear::
	lock
	faceplayer
	message Relicrest_BazaarBattleGearText
	waitmessage
	pokemart Relicrest_BazaarBattleGearStock
	goto Relicrest_BazaarBattleGearExit
Relicrest_BazaarBattleGearExit:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Relicrest_BazaarBattleGearText:
	.string "BRAM: Gear for tough battles!\p"
	.string "Only one of each. Once it sells,\n"
	.string "it is gone for good!$"
	.align 2
Relicrest_BazaarBattleGearStock::
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_FOCUS_BAND
	.2byte ITEM_QUICK_CLAW
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_EXPERT_BELT
	pokemartlistend

Relicrest_BazaarGroundTms::
	lock
	faceplayer
	message Relicrest_BazaarGroundTmsText
	waitmessage
	goto_if_set FLAG_NEO_RELIC_BADGE, Relicrest_BazaarGroundTmsLate
	pokemart Relicrest_BazaarGroundTmsStock
	goto Relicrest_BazaarGroundTmsExit
Relicrest_BazaarGroundTmsLate:
	pokemart Relicrest_BazaarGroundTmsLateStock
Relicrest_BazaarGroundTmsExit:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Relicrest_BazaarGroundTmsText:
	.string "SAHIR: TMs from the desert.\n"
	.string "Master the ground beneath you.$"
	.align 2
Relicrest_BazaarGroundTmsStock:
	.2byte ITEM_TM_DIG
	pokemartlistend
	.align 2
Relicrest_BazaarGroundTmsLateStock:
	.2byte ITEM_TM_DIG
	.2byte ITEM_TM_EARTHQUAKE
	pokemartlistend

Relicrest_BazaarTypeGear::
	lock
	faceplayer
	message Relicrest_BazaarTypeGearText
	waitmessage
	pokemart Relicrest_BazaarTypeGearStock
	goto Relicrest_BazaarTypeGearExit
Relicrest_BazaarTypeGearExit:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Relicrest_BazaarTypeGearText:
	.string "MIRA: Match a held item to\n"
	.string "your partner's move type.$"
	.align 2
Relicrest_BazaarTypeGearStock:
	.2byte ITEM_SOFT_SAND
	.2byte ITEM_HARD_STONE
	.2byte ITEM_CHARCOAL
	.2byte ITEM_MYSTIC_WATER
	.2byte ITEM_MIRACLE_SEED
	.2byte ITEM_MAGNET
	.2byte ITEM_NEVER_MELT_ICE
	.2byte ITEM_BLACK_BELT
	.2byte ITEM_POISON_BARB
	.2byte ITEM_SHARP_BEAK
	.2byte ITEM_TWISTED_SPOON
	.2byte ITEM_SILVER_POWDER
	.2byte ITEM_SPELL_TAG
	.2byte ITEM_DRAGON_FANG
	.2byte ITEM_BLACK_GLASSES
	.2byte ITEM_METAL_COAT
	.2byte ITEM_SILK_SCARF
	.2byte ITEM_FAIRY_FEATHER
	pokemartlistend

Relicrest_NeoPyramidBrief:
	goto_if_set FLAG_NEO_PYRAMID_REPORT, Relicrest_NeoPyramidRepeat
	msgbox Relicrest_NeoPyramidBriefText, MSGBOX_DEFAULT
	setflag FLAG_NEO_PYRAMID_REPORT
	setflag FLAG_HIDE_ROUTE_112_TEAM_MAGMA
	release
	end

Relicrest_NeoPyramidRepeat:
	msgbox Relicrest_NeoPyramidBriefText, MSGBOX_DEFAULT
	release
	end

Relicrest_NeoPyramidBriefText:
	.string "The pyramid's ash layer matches\n"
	.string "fresh samples from MT. CHIMNEY.\p"
	.string "Someone copied the old vents onto\n"
	.string "a chart and marked the summit.\p"
	.string "I've sent HALE the coordinates.\n"
	.string "Take the cable car on ROUTE 112.$"

Relicrest_RestoreCheckArmor:
	checkitem ITEM_ARMOR_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreCheckSail
	bufferitemname STR_VAR_1, ITEM_ARMOR_FOSSIL
	msgbox Relicrest_RestoreOtherOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreCheckSail
	checkitem ITEM_ARMOR_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreDecline
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SHIELDON
	givemon SPECIES_SHIELDON, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Relicrest_RestoreArmorParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Relicrest_RestoreArmorPC
	goto Common_EventScript_NoMoreRoomForPokemon
Relicrest_RestoreArmorParty:
	call Relicrest_RestoreArmorConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreFinish
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Relicrest_RestoreFinish
Relicrest_RestoreArmorPC:
	call Relicrest_RestoreArmorConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreTransfer
	call Common_EventScript_NameReceivedBoxMon
	goto Relicrest_RestoreTransfer
Relicrest_RestoreArmorConsume:
	removeitem ITEM_ARMOR_FOSSIL
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	playfanfare MUS_OBTAIN_ITEM
	bufferspeciesname STR_VAR_1, SPECIES_SHIELDON
	message Relicrest_RestoreOtherSuccessText
	waitmessage
	waitfanfare
	return

Relicrest_RestoreCheckSail:
	checkitem ITEM_SAIL_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreCheckJaw
	bufferitemname STR_VAR_1, ITEM_SAIL_FOSSIL
	msgbox Relicrest_RestoreOtherOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreCheckJaw
	checkitem ITEM_SAIL_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreDecline
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_AMAURA
	givemon SPECIES_AMAURA, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Relicrest_RestoreSailParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Relicrest_RestoreSailPC
	goto Common_EventScript_NoMoreRoomForPokemon
Relicrest_RestoreSailParty:
	call Relicrest_RestoreSailConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreFinish
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Relicrest_RestoreFinish
Relicrest_RestoreSailPC:
	call Relicrest_RestoreSailConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreTransfer
	call Common_EventScript_NameReceivedBoxMon
	goto Relicrest_RestoreTransfer
Relicrest_RestoreSailConsume:
	removeitem ITEM_SAIL_FOSSIL
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	playfanfare MUS_OBTAIN_ITEM
	bufferspeciesname STR_VAR_1, SPECIES_AMAURA
	message Relicrest_RestoreOtherSuccessText
	waitmessage
	waitfanfare
	return

Relicrest_RestoreCheckJaw:
	checkitem ITEM_JAW_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreCheckDone
	bufferitemname STR_VAR_1, ITEM_JAW_FOSSIL
	msgbox Relicrest_RestoreOtherOfferText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreCheckDone
	checkitem ITEM_JAW_FOSSIL
	goto_if_ne VAR_RESULT, TRUE, Relicrest_RestoreDecline
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TYRUNT
	givemon SPECIES_TYRUNT, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Relicrest_RestoreJawParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Relicrest_RestoreJawPC
	goto Common_EventScript_NoMoreRoomForPokemon
Relicrest_RestoreJawParty:
	call Relicrest_RestoreJawConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreFinish
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Relicrest_RestoreFinish
Relicrest_RestoreJawPC:
	call Relicrest_RestoreJawConsume
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_RestoreTransfer
	call Common_EventScript_NameReceivedBoxMon
	goto Relicrest_RestoreTransfer
Relicrest_RestoreJawConsume:
	removeitem ITEM_JAW_FOSSIL
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	playfanfare MUS_OBTAIN_ITEM
	bufferspeciesname STR_VAR_1, SPECIES_TYRUNT
	message Relicrest_RestoreOtherSuccessText
	waitmessage
	waitfanfare
	return

Relicrest_RestoreOtherOfferText:
	.string "You have a {STR_VAR_1}!\p"
	.string "Shall I restore it to life?$"
Relicrest_RestoreOtherSuccessText:
	.string "{PLAYER} received {STR_VAR_1}!$"
