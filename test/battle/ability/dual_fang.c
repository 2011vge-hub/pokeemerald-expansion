#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Dual Fang repeats eligible biting moves half the time")
{
    PASSES_RANDOMLY(1, 2, RNG_HITS);
    GIVEN {
        ASSUME(IsBitingMove(MOVE_BITE));
        ASSUME(GetMoveStrikeCount(MOVE_BITE) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_BITE); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat non-biting moves")
{
    GIVEN {
        ASSUME(!IsBitingMove(MOVE_SCRATCH));
        ASSUME(GetMoveStrikeCount(MOVE_SCRATCH) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent);
        NOT MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang repeats Fire Fang half the time")
{
    PASSES_RANDOMLY(1, 2, RNG_HITS);
    GIVEN {
        ASSUME(IsBitingMove(MOVE_FIRE_FANG));
        ASSUME(GetMoveStrikeCount(MOVE_FIRE_FANG) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_FANG); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat non-biting Fire moves")
{
    GIVEN {
        ASSUME(!IsBitingMove(MOVE_FLAME_WHEEL));
        ASSUME(GetMoveStrikeCount(MOVE_FLAME_WHEEL) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLAME_WHEEL); }
    } SCENE {
        HP_BAR(opponent);
        NOT MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang repeats Thunder Fang half the time")
{
    PASSES_RANDOMLY(1, 2, RNG_HITS);
    GIVEN {
        ASSUME(IsBitingMove(MOVE_THUNDER_FANG));
        ASSUME(GetMoveStrikeCount(MOVE_THUNDER_FANG) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_FANG); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang repeats Ice Fang half the time")
{
    PASSES_RANDOMLY(1, 2, RNG_HITS);
    GIVEN {
        ASSUME(IsBitingMove(MOVE_ICE_FANG));
        ASSUME(GetMoveStrikeCount(MOVE_ICE_FANG) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_FANG); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat an inherently multi-strike move")
{
    GIVEN {
        ASSUME(GetMoveStrikeCount(MOVE_DOUBLE_KICK) == 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); }
    } SCENE {
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat a biting move against an immune target")
{
    GIVEN {
        ASSUME(IsBitingMove(MOVE_THUNDER_FANG));
        ASSUME(GetMoveStrikeCount(MOVE_THUNDER_FANG) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_DIGLETT) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_THUNDER_FANG); }
    } SCENE {
        NONE_OF {
            HP_BAR(opponent);
            MESSAGE("The Pokémon was hit 2 times!");
        }
    }
}

SINGLE_BATTLE_TEST("Dual Fang cannot bypass Protect")
{
    GIVEN {
        ASSUME(IsBitingMove(MOVE_BITE));
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_BITE); MOVE(opponent, MOVE_PROTECT); }
    } SCENE {
        NONE_OF {
            HP_BAR(opponent);
            MESSAGE("The Pokémon was hit 2 times!");
        }
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat non-biting Dark moves")
{
    GIVEN {
        ASSUME(!IsBitingMove(MOVE_KNOCK_OFF));
        ASSUME(GetMoveStrikeCount(MOVE_KNOCK_OFF) < 2);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_KNOCK_OFF); }
    } SCENE {
        HP_BAR(opponent);
        NOT MESSAGE("The Pokémon was hit 2 times!");
    }
}

SINGLE_BATTLE_TEST("Dual Fang does not repeat status moves")
{
    GIVEN {
        ASSUME(!IsBitingMove(MOVE_GROWL));
        ASSUME_STAT_CHANGE(MOVE_GROWL, attack: -1);
        PLAYER(SPECIES_GRIMYENA) { Level(20); Ability(ABILITY_DUAL_FANG); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_GROWL); }
    } SCENE {
        NONE_OF {
            HP_BAR(opponent);
            MESSAGE("The Pokémon was hit 2 times!");
        }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
    }
}
