#include "global.h"
#include "test/battle.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "constants/opponents.h"
#include "constants/vars.h"

#if !IS_FRLG

// The controller awards EXP through the ordinary native battle pipeline.
// These are engine fixtures, not a campaign playthrough or historical save.
WILD_BATTLE_TEST("Neo Contract 001 partner EXP is consumed only by the registered Pokemon", u32 exp)
{
    u16 pending = 0;
    bool32 matching = TRUE;
    PARAMETRIZE { pending = 0; matching = TRUE; }
    PARAMETRIZE { pending = 250; matching = TRUE; }
    PARAMETRIZE { pending = 250; matching = FALSE; }

    GIVEN {
        PLAYER(SPECIES_SPHEAL) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(5); HP(1); }
        u32 personality = GetMonData(&PLAYER_PARTY[0], MON_DATA_PERSONALITY);
        if (!matching)
            personality ^= 1;
        VarSet(VAR_NEO_STARTER_PERSONALITY_LO, personality & 0xFFFF);
        VarSet(VAR_NEO_STARTER_PERSONALITY_HI, personality >> 16);
        VAR_SET(VAR_NEO_PARTNER_EXP_PENDING, pending);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 0);
    } THEN {
        u16 remaining = VarGet(VAR_NEO_PARTNER_EXP_PENDING);
        VarSet(VAR_NEO_STARTER_PERSONALITY_LO, 0);
        VarSet(VAR_NEO_STARTER_PERSONALITY_HI, 0);
        VarSet(VAR_NEO_PARTNER_EXP_PENDING, 0);
        results[i].exp = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP)
            - gExperienceTables[gSpeciesInfo[SPECIES_SPHEAL].growthRate][10];
        EXPECT_EQ(remaining, matching ? 0 : pending);
    } FINALLY {
        EXPECT_GT(results[0].exp, 0);
        EXPECT_EQ(results[1].exp, results[0].exp + 250);
        EXPECT_EQ(results[2].exp, results[0].exp);
    }
}

// This verifies identity and outcome across actual engine combat before
// exercising the same persistence function used by the overworld callback.
AI_SINGLE_BATTLE_TEST("Neo Fortree trainer identity survives native battle victory and defeat")
{
    bool32 win = FALSE;
    PARAMETRIZE { win = TRUE; }
    PARAMETRIZE { win = FALSE; }

    GIVEN {
        gBattleTestRunnerState->data.recordedBattle.opponentA = TRAINER_NEO_NULL_ENTRY_GUARD1;
        gBattleTestRunnerState->data.recordedBattle.opponentB = TRAINER_NONE;
        PLAYER(SPECIES_WOBBUFFET) { Level(20); HP(win ? 20 : 1); Speed(win ? 100 : 1); }
        OPPONENT(SPECIES_DRAGONITE) { Level(20); HP(win ? 1 : 100); Speed(win ? 1 : 100); Moves(win ? MOVE_CELEBRATE : MOVE_DRAGON_RAGE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u16 id = TRAINER_NEO_NULL_ENTRY_GUARD1;
        bool8 old = HasTrainerBeenFought(id);
        ClearTrainerFlag(id);
        bool32 recorded = TryRecordTrainerBattleVictory(gBattleOutcome);
        bool8 defeated = HasTrainerBeenFought(id);
        ClearTrainerFlag(id);
        if (old)
            SetTrainerFlag(id);
        EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, id);
        EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentB, TRAINER_NONE);
        EXPECT_EQ(gBattleOutcome, win ? B_OUTCOME_WON : B_OUTCOME_LOST);
        EXPECT_EQ(recorded, win);
        EXPECT_EQ(defeated, win);

        // A subsequent loss must not erase an already-earned victory.
        SetTrainerFlag(id);
        bool32 lossRecorded = TryRecordTrainerBattleVictory(B_OUTCOME_LOST);
        bool8 retained = HasTrainerBeenFought(id);
        ClearTrainerFlag(id);
        if (old)
            SetTrainerFlag(id);
        EXPECT(!lossRecorded);
        EXPECT(retained);

        // Replaying the victory callback must retain the same trainer identity.
        SetTrainerFlag(id);
        TryRecordTrainerBattleVictory(B_OUTCOME_WON);
        bool8 replayRetained = HasTrainerBeenFought(id);
        ClearTrainerFlag(id);
        if (old)
            SetTrainerFlag(id);
        EXPECT(replayRetained);

        // A stale secondary identity must neither gain nor lose credit in
        // this single-opponent battle, even when the victory callback repeats.
        u16 secondary = TRAINER_NEO_NULL_ENTRY_GUARD2;
        bool8 oldSecondary = HasTrainerBeenFought(secondary);
        TRAINER_BATTLE_PARAM.opponentB = secondary;
        ClearTrainerFlag(secondary);
        TryRecordTrainerBattleVictory(B_OUTCOME_WON);
        bool8 falseCredit = HasTrainerBeenFought(secondary);
        SetTrainerFlag(secondary);
        TryRecordTrainerBattleVictory(B_OUTCOME_WON);
        bool8 secondaryRetained = HasTrainerBeenFought(secondary);
        ClearTrainerFlag(secondary);
        if (oldSecondary)
            SetTrainerFlag(secondary);
        TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
        ClearTrainerFlag(id);
        if (old)
            SetTrainerFlag(id);
        EXPECT(!falseCredit);
        EXPECT(secondaryRetained);

        // A non-winning retry must not credit either cleared trainer, even
        // when a stale secondary identity survives the previous battle.
        TRAINER_BATTLE_PARAM.opponentB = secondary;
        ClearTrainerFlag(id);
        ClearTrainerFlag(secondary);
        bool32 retryRecorded = TryRecordTrainerBattleVictory(B_OUTCOME_LOST);
        bool8 retryPrimary = HasTrainerBeenFought(id);
        bool8 retrySecondary = HasTrainerBeenFought(secondary);
        if (old)
            SetTrainerFlag(id);
        if (oldSecondary)
            SetTrainerFlag(secondary);
        TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
        EXPECT(!retryRecorded);
        EXPECT(!retryPrimary);
        EXPECT(!retrySecondary);

        // A missing primary identity must not award the secondary trainer.
        TRAINER_BATTLE_PARAM.opponentA = TRAINER_NONE;
        TRAINER_BATTLE_PARAM.opponentB = secondary;
        ClearTrainerFlag(secondary);
        bool32 missingPrimaryRecorded = TryRecordTrainerBattleVictory(B_OUTCOME_WON);
        bool8 missingPrimaryCredit = HasTrainerBeenFought(secondary);
        ClearTrainerFlag(secondary);
        if (oldSecondary)
            SetTrainerFlag(secondary);
        TRAINER_BATTLE_PARAM.opponentA = id;
        TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
        EXPECT(!missingPrimaryRecorded);
        EXPECT(!missingPrimaryCredit);

        // A missing primary identity must also preserve an earned secondary
        // victory; rejecting the callback must not clear existing credit.
        TRAINER_BATTLE_PARAM.opponentA = TRAINER_NONE;
        TRAINER_BATTLE_PARAM.opponentB = secondary;
        SetTrainerFlag(secondary);
        bool32 missingPrimaryReplay = TryRecordTrainerBattleVictory(B_OUTCOME_WON);
        bool8 earnedSecondaryRetained = HasTrainerBeenFought(secondary);
        ClearTrainerFlag(secondary);
        if (oldSecondary)
            SetTrainerFlag(secondary);
        TRAINER_BATTLE_PARAM.opponentA = id;
        TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
        EXPECT(!missingPrimaryReplay);
        EXPECT(earnedSecondaryRetained);
    }
}

#endif
