Relicrest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Relicrest_OnTransition
	.byte 0
Relicrest_OnTransition:
	clearflag FLAG_TEMP_1
	goto_if_unset FLAG_NEO_RELICREST_GYM_READY, Relicrest_TransitionEnd
	setflag FLAG_TEMP_1
Relicrest_TransitionEnd:
	end

Relicrest_TrenchResearcher::
	msgbox Relicrest_TrenchResearcher_Text, MSGBOX_NPC
	end

Relicrest_TrenchSurveyor::
	msgbox Relicrest_TrenchSurveyor_Text, MSGBOX_NPC
	end

Relicrest_OasisKeeper::
	msgbox Relicrest_OasisKeeper_Text, MSGBOX_NPC
	end

Relicrest_Stoneworker::
	lock
	faceplayer
	message Relicrest_Stoneworker_Text
	waitmessage
	pokemart NeoRelicrest_StoneStock
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

Relicrest_Stoneworker_Text:
	.string "The desert hides rare stones.\n"
	.string "I sell stones for evolution.$"

Relicrest_BazaarVisitor::
	lock
	faceplayer
	message Relicrest_BazaarVisitor_Text
	waitmessage
	pokemart NeoRelicrest_FossilStock
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

Relicrest_BazaarVisitor_Text:
	.string "Fossils! Genuine ancient relics!\n"
	.string "History does not come cheap.$"

Relicrest_TrenchResearcher_Text:
	.string "That rib cage runs under the ledge.\n"
	.string "We're tracing it before we dig.$"

Relicrest_TrenchSurveyor_Text:
	.string "Take the steps on the east side\n"
	.string "if you're headed down to the dig.$"

Relicrest_OasisKeeper_Text:
	.string "These reeds keep sand out of the\n"
	.string "spring that feeds the berry beds.$"

Relicrest_Stoneworker_Text:
	.string "I cut the sandstone blocks for\n"
	.string "the lab across the bazaar.$"

Relicrest_BazaarVisitor_Text:
	.string "SAHIR sells ground TMs under\n"
	.string "the blue awning to the east.$"

	.align 2
NeoRelicrest_StoneStock::
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_ICE_STONE
	.2byte ITEM_SUN_STONE
	.2byte ITEM_MOON_STONE
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_DAWN_STONE
	pokemartlistend

	.align 2
NeoRelicrest_FossilStock::
	.2byte ITEM_SKULL_FOSSIL
	.2byte ITEM_ARMOR_FOSSIL
	.2byte ITEM_JAW_FOSSIL
	.2byte ITEM_SAIL_FOSSIL
	pokemartlistend
