FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_HIDE_FORTREE_CITY_KECLEON
	setflag FLAG_KECLEON_FLED_FORTREE
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, FortreeCity_EventScript_WomanOnDuty
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanOnDuty:
	msgbox FortreeCity_Text_RangerWitness, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	goto_if_set FLAG_BADGE05_GET, NeoEast_FortreeWitness
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "The canopy hides more than it used\n"
	.string "to. I saw strangers moving below\l"
	.string "the bridges last night.\p"
	.string "They weren't wearing RANGER gear.$"

FortreeCity_Text_SomethingBlockingGym:
	.string "That old GYM has been abandoned\n"
	.string "for years.\p"
	.string "WINONA left to join the RANGERS.$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "The path to the old GYM is clear.\p"
	.string "I wouldn't go in there alone.$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "The trees grew so fast after the\n"
	.string "weather changed.\p"
	.string "We keep moving our bridges higher\n"
	.string "to stay above the new growth.$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "I've lived in these trees for\n"
	.string "most of my life.\p"
	.string "If you need a patrol report, come\n"
	.string "back once you're on duty here.$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "A BUG POKéMON came through my\n"
	.string "window this morning!\p"
	.string "I moved it outside instead of\n"
	.string "waking up the whole house.$"

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "I'm studying POKéMON evolution.\p"
	.string "Some evolve when traded. Others\n"
	.string "need a special item or a move.$"

FortreeCity_Text_SomethingUnseeable:
	.string "Something unseeable is in the way.$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "Something unseeable is in the way.\p"
	.string "Want to use the DEVON SCOPE?$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER} used the DEVON SCOPE.\p"
	.string "An invisible POKéMON became completely\n"
	.string "visible!\p"
	.string "The startled POKéMON fled!$"

FortreeCity_Text_RangerWitness:
	.string "RANGER! Speak to the old man\n"
	.string "about the recent patrol report.\p"
	.string "He may know what is happening\n"
	.string "around the abandoned GYM.$"

FortreeCity_Text_CitySign:
	.string "FORTREE CITY\n"
	.string "EVACUATED - RANGER ACCESS ONLY\p"
	.string "POKéMON CENTER remains open.$"

FortreeCity_Text_GymSign:
	.string "FORMER FORTREE POKéMON GYM\p"
	.string "Closed to challengers.\p"
	.string "RANGER patrol area.\n"
	.string "Entry at your own risk.$"


FortreeCity_NeoWinona::
	goto_if_set FLAG_BADGE05_GET, NeoEast_FortreeWitness
	lock
	faceplayer
	msgbox FortreeCity_NeoWinonaBeforeBadge, MSGBOX_DEFAULT
	release
	end

FortreeCity_NeoClosedShop::
	msgbox FortreeCity_NeoClosedShopText, MSGBOX_SIGN
	end

FortreeCity_NeoWinonaBeforeBadge:
	.string "WINONA: We evacuated the town.\p"
	.string "The forest has claimed most of\n"
	.string "the old paths. The CENTER is safe.\p"
	.string "Return when HALE clears you\n"
	.string "for the missing patrol.$"

FortreeCity_NeoClosedShopText:
	.string "CLOSED UNTIL FURTHER NOTICE\p"
	.string "Supplies and staff evacuated.$"
