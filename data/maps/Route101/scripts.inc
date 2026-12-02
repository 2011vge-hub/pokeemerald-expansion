Route101_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route101_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route101_OnTransition
	.byte 0

Route101_OnTransition:
	setvar VAR_TEMP_4, 0
	clearflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	clearflag FLAG_TEMP_5
	call_if_set FLAG_BADGE06_GET, Route101_NeoHideCheckpointRocks
	setflag FLAG_TEMP_1
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	end

Route101_NeoHideCheckpointRocks:
	setflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	return

Route101_OnFrame:
	map_script_2 VAR_ROUTE101_STATE, 0, Route101_EventScript_HideMapNamePopup
	.2byte 0

Route101_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_ROUTE101_STATE, 1
	end

Route101_EventScript_StartBirchRescue::
	@ Retired vanilla intro; retained symbol for legacy references.
	end

Route101_EventScript_PreventExitSouth::
	@ Retired vanilla intro; retained symbol for legacy references.
	end

Route101_EventScript_PreventExitWest::
	@ Retired vanilla intro; retained symbol for legacy references.
	end

Route101_EventScript_PreventExitNorth::
	@ Retired vanilla intro; retained symbol for legacy references.
	end

Route101_Movement_PreventExitSouth:
	walk_up
	step_end

Route101_Movement_PreventExitWest:
	walk_right
	step_end

Route101_Movement_PreventExitNorth:
	walk_down
	step_end

Route101_Movement_ZigzagoonChaseInCircles:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	step_end

Route101_Movement_ZigzagoonChase1:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_ZigzagoonFaceBirch:
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	walk_in_place_fast_left
	step_end

Route101_Movement_EnterScene:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	step_end

Route101_Movement_BirchRunInCircles:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route101_Movement_BirchRunAway1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_BirchFaceZigzagoon:
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_in_place_fast_right
	step_end

Route101_Movement_Unused1:
	walk_up
	walk_up
	step_end

Route101_Movement_Unused2:
	walk_up
	walk_left
	walk_up
	step_end

Route101_EventScript_Youngster::
	msgbox Route101_Text_TakeTiredPokemonToPokeCenter, MSGBOX_NPC
	end

Route101_EventScript_Boy::
	msgbox Route101_Text_WildPokemonInTallGrass, MSGBOX_NPC
	end

Route101_EventScript_RouteSign::
	msgbox Route101_Text_RouteSign, MSGBOX_SIGN
	end

Route101_EventScript_BirchsBag::
	@ Retired vanilla intro; retained symbol for legacy references.
	end

Route101_EventScript_HideMayInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	return

Route101_EventScript_HideBrendanInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	return

Route101_Movement_BirchApproachPlayer:
	walk_right
	step_end

Route101_Text_HelpMe:
	.string "H-help me!$"

Route101_Text_PleaseHelp:
	.string "Hello! You over there!\n"
	.string "Please! Help!\p"
	.string "In my BAG!\n"
	.string "There's a POKé BALL!$"

Route101_Text_DontLeaveMe:
	.string "Wh-Where are you going?!\n"
	.string "Don't leave me like this!$"

Route101_Text_YouSavedMe:
	.string "PROF. BIRCH: Whew…\p"
	.string "I was in the tall grass studying wild\n"
	.string "POKéMON when I was jumped.\p"
	.string "You saved me.\n"
	.string "Thanks a lot!\p"
	.string "Oh?\p"
	.string "Hi, you're {PLAYER}{KUN}!\p"
	.string "This is not the place to chat, so come\n"
	.string "by my POKéMON LAB later, okay?$"

Route101_Text_TakeTiredPokemonToPokeCenter:
	.string "The old southern trail is quiet.\p"
	.string "Rest at the OLDALE CENTER before\n"
	.string "entering the LITTLEROOT ruins.$"

Route101_Text_WildPokemonInTallGrass:
	.string "The grass swallowed the old path.\p"
	.string "Watch for wild POKéMON and\n"
	.string "stay clear of unstable timber.$"

Route101_Text_RouteSign:
	.string "ROUTE 101\n"
	.string "{UP_ARROW} OLDALE TOWN$"


Route101_NeoPreston::
	trainerbattle_single TRAINER_PRESTON, Route101_NeoPrestonIntro, Route101_NeoPrestonDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route101_NeoPrestonRematch
	msgbox Route101_NeoPrestonAfter, MSGBOX_AUTOCLOSE
	end

Route101_NeoPrestonRematch:
	trainerbattle_rematch TRAINER_PRESTON, Route101_NeoPrestonIntro, Route101_NeoPrestonDefeat
	msgbox Route101_NeoPrestonAfter, MSGBOX_AUTOCLOSE
	end
Route101_NeoPrestonIntro:
	.string "I used to train at MOSSDEEP.\pNow I watch the southern trail.$"
Route101_NeoPrestonDefeat:
	.string "Your focus is stronger than mine.$"
Route101_NeoPrestonAfter:
	.string "Stay alert near the ruins.$"

Route101_NeoVirgil::
	trainerbattle_double TRAINER_VIRGIL, Route101_NeoVirgilIntro, Route101_NeoVirgilDefeat, Route101_NeoVirgilNeedTwo
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route101_NeoVirgilRematch
	msgbox Route101_NeoVirgilAfter, MSGBOX_AUTOCLOSE
	end

Route101_NeoVirgilRematch:
	trainerbattle_rematch_double TRAINER_VIRGIL, Route101_NeoVirgilIntro, Route101_NeoVirgilDefeat, Route101_NeoVirgilNeedTwo
	msgbox Route101_NeoVirgilAfter, MSGBOX_AUTOCLOSE
	end
Route101_NeoVirgilIntro:
	.string "A RANGER must protect both partners.\pLet me test your coordination.$"
Route101_NeoVirgilDefeat:
	.string "You read our movements perfectly.$"
Route101_NeoVirgilAfter:
	.string "Don't let your guard down in the woods.$"
Route101_NeoVirgilNeedTwo:
	.string "Bring two POKéMON that can battle.$"
