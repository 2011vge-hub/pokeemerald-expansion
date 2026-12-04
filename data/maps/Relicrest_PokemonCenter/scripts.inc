Relicrest_PokemonCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Relicrest_PokemonCenter_OnTransition
	.byte 0

Relicrest_PokemonCenter_OnTransition:
	setrespawn HEAL_LOCATION_RELICREST
	end

@ Local stabilization fallback: avoid the ball/monitor effect and Union Room
@ callback on this single-floor field clinic. Keep healing, fanfare and Pokerus.
Relicrest_PokemonCenter_Nurse::
	lock
	faceplayer
	msgbox gText_WouldYouLikeToRestYourPkmn, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Relicrest_PokemonCenter_Goodbye
	incrementgamestat GAME_STAT_USED_POKECENTER
	msgbox gText_IllTakeYourPkmn, MSGBOX_DEFAULT
	hidefollower 0
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	callnative UpdateFollowingPokemon
	goto_if_set FLAG_POKERUS_EXPLAINED, Relicrest_PokemonCenter_Restored
	specialvar VAR_RESULT, IsPokerusInParty
	goto_if_ne VAR_RESULT, TRUE, Relicrest_PokemonCenter_Restored
	call EventScript_PkmnCenterNurse_ExplainPokerus
	waitmessage
	waitbuttonpress
Relicrest_PokemonCenter_Restored:
	msgbox gText_RestoredPkmnToFullHealth, MSGBOX_DEFAULT
Relicrest_PokemonCenter_Goodbye:
	msgbox gText_WeHopeToSeeYouAgain, MSGBOX_DEFAULT
	waitmessage
	waitbuttonpress
	release
	end
