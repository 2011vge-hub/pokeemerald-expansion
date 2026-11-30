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
	msgbox Relicrest_Stoneworker_Text, MSGBOX_NPC
	end

Relicrest_BazaarVisitor::
	msgbox Relicrest_BazaarVisitor_Text, MSGBOX_NPC
	end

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
