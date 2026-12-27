#include "global.h"
#include "battle_tent.h"
#include "overworld.h"
#include "event_data.h"
#include "field_specials.h"
#include "constants/neo_ranger.h"
#include "constants/vars.h"
#include "constants/flags.h"
#include "region_map.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_tower.h"
#include "random.h"
#include "item.h"
#include "battle_factory_screen.h"
#include "frontier_util.h"
#include "string_util.h"
#include "constants/battle_tent.h"
#include "constants/battle_tent_trainers.h"
#include "constants/battle_tent_mons.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/region_map_sections.h"
#include "constants/trainers.h"

// This file's functions.
static void InitVerdanturfTentChallenge(void);
static void GetVerdanturfTentPrize(void);
static void SetVerdanturfTentPrize(void);
static void SetVerdanturfTentTrainerGfx(void);
static void BufferVerdanturfTentTrainerIntro(void);
static void SaveVerdanturfTentChallenge(void);
static void SetRandomVerdanturfTentPrize(void);
static void GiveVerdanturfTentPrize(void);
static void InitFallarborTentChallenge(void);
static void GetFallarborTentPrize(void);
static void SetFallarborTentPrize(void);
static void SaveFallarborTentChallenge(void);
static void SetRandomFallarborTentPrize(void);
static void GiveFallarborTentPrize(void);
static void BufferFallarborTentTrainerName(void);
static void InitSlateportTentChallenge(void);
static void GetSlateportTentPrize(void);
static void SetSlateportTentPrize(void);
static void SaveSlateportTentChallenge(void);
static void SetRandomSlateportTentPrize(void);
static void GiveSlateportTentPrize(void);
static void SelectInitialRentalMons(void);
static void SwapRentalMons(void);
static void GenerateOpponentMons(void);
static void GenerateInitialRentalMons(void);

/*
 * Battle Tents are mini versions of particular Battle Frontier facilities
 * As such they each share some scripts and functions with their counterpart
 *
 * Verdanturf Battle Tent: Battle Palace
 * Fallarbor Battle Tent:  Battle Arena
 * Slateport Battle Tent:  Battle Factory
 *
 */

static u16 sRandMonId;
static bool8 ClaimNeoTrainingPrize(u16 *receipt, u8 facility);

void static (*const sVerdanturfTentFuncs[])(void) =
{
    [VERDANTURF_TENT_FUNC_INIT]               = InitVerdanturfTentChallenge,
    [VERDANTURF_TENT_FUNC_GET_PRIZE]          = GetVerdanturfTentPrize,
    [VERDANTURF_TENT_FUNC_SET_PRIZE]          = SetVerdanturfTentPrize,
    [VERDANTURF_TENT_FUNC_SET_OPPONENT_GFX]   = SetVerdanturfTentTrainerGfx,
    [VERDANTURF_TENT_FUNC_GET_OPPONENT_INTRO] = BufferVerdanturfTentTrainerIntro,
    [VERDANTURF_TENT_FUNC_SAVE]               = SaveVerdanturfTentChallenge,
    [VERDANTURF_TENT_FUNC_SET_RANDOM_PRIZE]   = SetRandomVerdanturfTentPrize,
    [VERDANTURF_TENT_FUNC_GIVE_PRIZE]         = GiveVerdanturfTentPrize
};

// Native prize receipts remain in the existing Frontier save fields. No new
// save bytes, IDs, or flags are allocated by this first training-network step.
struct NeoTentReward
{
    u16 item;
    u8 weight;
    u8 minBadges;
};

static const struct NeoTentReward sVerdanturfTentRewards[] =
{
    {ITEM_NEST_BALL, 40, 0},
    {ITEM_SUPER_POTION, 30, 0},
    {ITEM_PROTEIN, 25, 3},
    {ITEM_DUSK_STONE, 5, 6},
};

void static (*const sFallarborTentFuncs[])(void) =
{
    [FALLARBOR_TENT_FUNC_INIT]              = InitFallarborTentChallenge,
    [FALLARBOR_TENT_FUNC_GET_PRIZE]         = GetFallarborTentPrize,
    [FALLARBOR_TENT_FUNC_SET_PRIZE]         = SetFallarborTentPrize,
    [FALLARBOR_TENT_FUNC_SAVE]              = SaveFallarborTentChallenge,
    [FALLARBOR_TENT_FUNC_SET_RANDOM_PRIZE]  = SetRandomFallarborTentPrize,
    [FALLARBOR_TENT_FUNC_GIVE_PRIZE]        = GiveFallarborTentPrize,
    [FALLARBOR_TENT_FUNC_GET_OPPONENT_NAME] = BufferFallarborTentTrainerName
};

static const struct NeoTentReward sFallarborTentRewards[] =
{
    {ITEM_SUPER_POTION, 35, 0},
    {ITEM_HYPER_POTION, 35, 0},
    {ITEM_FULL_HEAL, 25, 3},
    {ITEM_RARE_CANDY, 5, 7},
};

void static (*const sSlateportTentFuncs[])(void) =
{
    [SLATEPORT_TENT_FUNC_INIT]                   = InitSlateportTentChallenge,
    [SLATEPORT_TENT_FUNC_GET_PRIZE]              = GetSlateportTentPrize,
    [SLATEPORT_TENT_FUNC_SET_PRIZE]              = SetSlateportTentPrize,
    [SLATEPORT_TENT_FUNC_SAVE]                   = SaveSlateportTentChallenge,
    [SLATEPORT_TENT_FUNC_SET_RANDOM_PRIZE]       = SetRandomSlateportTentPrize,
    [SLATEPORT_TENT_FUNC_GIVE_PRIZE]             = GiveSlateportTentPrize,
    [SLATEPORT_TENT_FUNC_SELECT_RENT_MONS]       = SelectInitialRentalMons,
    [SLATEPORT_TENT_FUNC_SWAP_RENT_MONS]         = SwapRentalMons,
    [SLATEPORT_TENT_FUNC_GENERATE_OPPONENT_MONS] = GenerateOpponentMons,
    [SLATEPORT_TENT_FUNC_GENERATE_RENTAL_MONS]   = GenerateInitialRentalMons
};

static const struct NeoTentReward sSlateportTentRewards[] =
{
    {ITEM_FULL_HEAL, 40, 0},
    {ITEM_GREAT_BALL, 30, 0},
    {ITEM_ULTRA_BALL, 25, 3},
    {ITEM_RARE_CANDY, 5, 7},
};

// Isolated candidate: retired SaveBlock1 seen flags. The original field and
// save layout remain unchanged. Never write unknown historical contents.
#define NEO_TRAINING_RECORD_BYTES (4 + NEO_TRAINING_FACILITY_COUNT * 4)
STATIC_ASSERT(sizeof(((struct SaveBlock1 *)0)->filler1) >= NEO_TRAINING_RECORD_BYTES, NeoTrainingRecordFits);

static const u8 sNeoTrainingMagic[] = {'N', 'R', 'T', '1'};

static bool8 NeoTrainingRecordValid(void)
{
    const u8 *p = gSaveBlock1Ptr->filler1;
    for (u32 i = 0; i < sizeof(sNeoTrainingMagic); i++)
        if (p[i] != sNeoTrainingMagic[i])
            return FALSE;
    return TRUE;
}

static u16 ReadNeoTrainingRecord(u8 facility, u8 field)
{
    if (facility >= NEO_TRAINING_FACILITY_COUNT || !NeoTrainingRecordValid())
        return 0;
    const u8 *p = gSaveBlock1Ptr->filler1 + 4 + facility * 4 + field;
    return p[0] | (p[1] << 8);
}

u16 NeoTrainingGetCompletions(u8 facility)
{
    return ReadNeoTrainingRecord(facility, 2);
}

u16 NeoTrainingGetPreviousPrize(u8 facility)
{
    return ReadNeoTrainingRecord(facility, 0);
}

static void RecordNeoTrainingClaim(u8 facility, u16 item)
{
    u8 *p = gSaveBlock1Ptr->filler1;
    if (facility >= NEO_TRAINING_FACILITY_COUNT)
        return;
    if (!NeoTrainingRecordValid())
    {
        // Only an entirely blank retired field is eligible for initialization.
        // Nonblank legacy saves retain their bytes and normal reward behavior.
        for (u32 i = 0; i < sizeof(gSaveBlock1Ptr->filler1); i++)
            if (p[i] != 0)
                return;
        for (u32 i = 0; i < sizeof(sNeoTrainingMagic); i++)
            p[i] = sNeoTrainingMagic[i];
    }
    u16 count = NeoTrainingGetCompletions(facility);
    if (count != 0xFFFF)
        count++;
    p += 4 + facility * 4;
    p[0] = item & 0xFF;
    p[1] = item >> 8;
    p[2] = count & 0xFF;
    p[3] = count >> 8;
}

// Milestone prizes replace (rather than stack on) the normal earned receipt.
// All are repeatable consumables, absent from the ordinary pools. Since the
// count advances only after delivery, full-bag retries cannot skip milestones.
static u16 NeoTrainingMilestonePrize(u16 completed)
{
    switch (completed)
    {
    case 4:  return ITEM_HP_UP;
    case 9:  return ITEM_ZINC;
    case 24: return ITEM_PP_UP;
    case 49: return ITEM_PP_MAX;
    default: return ITEM_NONE;
    }
}

static u16 SelectNeoTentPrize(const struct NeoTentReward *pool, u32 count, u8 facility)
{
    u16 previous = NeoTrainingGetPreviousPrize(facility);
    u32 i, badges = 0, totalWeight = 0, roll;
    if (NeoTrainingRecordValid())
    {
        u16 milestone = NeoTrainingMilestonePrize(NeoTrainingGetCompletions(facility));
        if (milestone != ITEM_NONE && milestone != previous)
            return milestone;
    }
    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        if (FlagGet(i))
            badges++;
    for (i = 0; i < count; i++)
        if (badges >= pool[i].minBadges && pool[i].item != previous)
            totalWeight += pool[i].weight;
    // Each pool has unconditional entries; fail closed if a future pool does not.
    if (totalWeight == 0)
        return ITEM_NONE;
    roll = Random() % totalWeight;
    for (i = 0; i < count; i++)
    {
        if (badges < pool[i].minBadges || pool[i].item == previous)
            continue;
        if (roll < pool[i].weight)
            return pool[i].item;
        roll -= pool[i].weight;
    }
    return ITEM_NONE;
}

// code
void CallVerdanturfTentFunction(void)
{
    sVerdanturfTentFuncs[gSpecialVar_0x8004]();
}

static void InitVerdanturfTentChallenge(void)
{
    gSaveBlock2Ptr->frontier.challengeStatus = 0;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
    gSaveBlock2Ptr->frontier.challengePaused = FALSE;
    SetDynamicWarp(0, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE);
}

static void GetVerdanturfTentPrize(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->frontier.verdanturfTentPrize;
}

static void SetVerdanturfTentPrize(void)
{
    gSaveBlock2Ptr->frontier.verdanturfTentPrize = gSpecialVar_0x8006;
}

static void SetVerdanturfTentTrainerGfx(void)
{
    TRAINER_BATTLE_PARAM.opponentA = (u32)((Random() % 255) * 5) / 64;
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
}

static void BufferVerdanturfTentTrainerIntro(void)
{
    if (TRAINER_BATTLE_PARAM.opponentA < FRONTIER_TRAINERS_COUNT)
        FrontierSpeechToString(gFacilityTrainers[TRAINER_BATTLE_PARAM.opponentA].speechBefore);
}

static void SaveVerdanturfTentChallenge(void)
{
    ClearEnemyPartyAfterChallenge();
    gSaveBlock2Ptr->frontier.challengeStatus = gSpecialVar_0x8005;
    VarSet(VAR_TEMP_CHALLENGE_STATUS, 0);
    gSaveBlock2Ptr->frontier.challengePaused = TRUE;
    SaveGameFrontier();
}

static void SetRandomVerdanturfTentPrize(void)
{
    // Never reroll or overwrite an earned but unclaimed prize (including old saves).
    if (gSaveBlock2Ptr->frontier.verdanturfTentPrize == ITEM_NONE)
        gSaveBlock2Ptr->frontier.verdanturfTentPrize = SelectNeoTentPrize(sVerdanturfTentRewards, ARRAY_COUNT(sVerdanturfTentRewards), NEO_TRAINING_VERDANTURF);
}

static void GiveVerdanturfTentPrize(void)
{
    gSpecialVar_Result = ClaimNeoTrainingPrize(&gSaveBlock2Ptr->frontier.verdanturfTentPrize, NEO_TRAINING_VERDANTURF);
}

void CallFallarborTentFunction(void)
{
    sFallarborTentFuncs[gSpecialVar_0x8004]();
}

static void InitFallarborTentChallenge(void)
{
    gSaveBlock2Ptr->frontier.challengeStatus = 0;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
    gSaveBlock2Ptr->frontier.challengePaused = FALSE;
    SetDynamicWarp(0, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE);
}

static void GetFallarborTentPrize(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->frontier.fallarborTentPrize;
}

static void SetFallarborTentPrize(void)
{
    gSaveBlock2Ptr->frontier.fallarborTentPrize = gSpecialVar_0x8006;
}

static void SaveFallarborTentChallenge(void)
{
    ClearEnemyPartyAfterChallenge();
    gSaveBlock2Ptr->frontier.challengeStatus = gSpecialVar_0x8005;
    VarSet(VAR_TEMP_CHALLENGE_STATUS, 0);
    gSaveBlock2Ptr->frontier.challengePaused = TRUE;
    SaveGameFrontier();
}

static void SetRandomFallarborTentPrize(void)
{
    // Never reroll or overwrite an earned but unclaimed prize (including old saves).
    if (gSaveBlock2Ptr->frontier.fallarborTentPrize == ITEM_NONE)
        gSaveBlock2Ptr->frontier.fallarborTentPrize = SelectNeoTentPrize(sFallarborTentRewards, ARRAY_COUNT(sFallarborTentRewards), NEO_TRAINING_FALLARBOR);
}

static void GiveFallarborTentPrize(void)
{
    gSpecialVar_Result = ClaimNeoTrainingPrize(&gSaveBlock2Ptr->frontier.fallarborTentPrize, NEO_TRAINING_FALLARBOR);
}

static void BufferFallarborTentTrainerName(void)
{
    GetFrontierTrainerName(gStringVar1, TRAINER_BATTLE_PARAM.opponentA);
}

void CallSlateportTentFunction(void)
{
    sSlateportTentFuncs[gSpecialVar_0x8004]();
}

static void InitSlateportTentChallenge(void)
{
    gSaveBlock2Ptr->frontier.challengeStatus = 0;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
    gSaveBlock2Ptr->frontier.challengePaused = FALSE;
    SetDynamicWarp(0, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE);
}

static void GetSlateportTentPrize(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->frontier.slateportTentPrize;
}

static void SetSlateportTentPrize(void)
{
    gSaveBlock2Ptr->frontier.slateportTentPrize = gSpecialVar_0x8006;
}

static void SaveSlateportTentChallenge(void)
{
    ClearEnemyPartyAfterChallenge();
    gSaveBlock2Ptr->frontier.challengeStatus = gSpecialVar_0x8005;
    VarSet(VAR_TEMP_CHALLENGE_STATUS, 0);
    gSaveBlock2Ptr->frontier.challengePaused = TRUE;
    SaveGameFrontier();
}

static void SetRandomSlateportTentPrize(void)
{
    // Never reroll or overwrite an earned but unclaimed prize (including old saves).
    if (gSaveBlock2Ptr->frontier.slateportTentPrize == ITEM_NONE)
        gSaveBlock2Ptr->frontier.slateportTentPrize = SelectNeoTentPrize(sSlateportTentRewards, ARRAY_COUNT(sSlateportTentRewards), NEO_TRAINING_SLATEPORT);
}

// A pending native prize is the existing earned completion receipt. Consume
// it only after successful item delivery; a full bag or repeated call pays nothing.
static bool8 ClaimNeoTrainingPrize(u16 *receipt, u8 facility)
{
    u16 prize = *receipt;
    u16 merit = 0, exp = 0;
    if (prize == ITEM_NONE || !AddBagItem(prize, 1))
        return FALSE;
    CopyItemName(prize, gStringVar1);
    *receipt = ITEM_NONE;
    RecordNeoTrainingClaim(facility, prize);
    if (VarGet(VAR_NEO_FERRY_DISPATCH) >= 5)
    {
        merit = NeoRangerCreditMerit(NEO_RANGER_SLATEPORT_TRAINING_MERIT);
        exp = NeoRangerCreditPartnerTraining(NEO_RANGER_SLATEPORT_TRAINING_EXP);
    }
    ConvertIntToDecimalStringN(gStringVar2, merit, STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar3, exp, STR_CONV_MODE_LEFT_ALIGN, 5);
    return TRUE;
}
bool8 NeoClaimSlateportTrainingPrize(void)
{
    return ClaimNeoTrainingPrize(&gSaveBlock2Ptr->frontier.slateportTentPrize, NEO_TRAINING_SLATEPORT);
}

static void GiveSlateportTentPrize(void)
{
    gSpecialVar_Result = NeoClaimSlateportTrainingPrize();
}

static void SelectInitialRentalMons(void)
{
    ZeroPlayerPartyMons();
    DoBattleFactorySelectScreen();
}

static void SwapRentalMons(void)
{
    DoBattleFactorySwapScreen();
}

bool8 InSlateportBattleTent(void)
{
    return gMapHeader.regionMapSectionId == MAPSEC_SLATEPORT_CITY
           && (gMapHeader.mapLayoutId == LAYOUT_BATTLE_TENT_CORRIDOR || gMapHeader.mapLayoutId == LAYOUT_BATTLE_TENT_BATTLE_ROOM);
}

static void GenerateInitialRentalMons(void)
{
    s32 i, j;
    u8 firstMonId;
    u16 monSetId;
    enum Species currSpecies;
    enum Species species[PARTY_SIZE];
    u16 monIds[PARTY_SIZE];
    enum Item heldItems[PARTY_SIZE];

    firstMonId = 0;
    gFacilityTrainers = gSlateportBattleTentTrainers;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        species[i] = 0;
        monIds[i] = 0;
        heldItems[i] = 0;
    }
    gFacilityTrainerMons = gSlateportBattleTentMons;
    currSpecies = SPECIES_NONE;
    i = 0;
    while (i != PARTY_SIZE)
    {
        // Cannot have two Pokémon of the same species.
        monSetId = Random() % NUM_SLATEPORT_TENT_MONS;
        for (j = firstMonId; j < firstMonId + i; j++)
        {
            if (monIds[j] == monSetId)
                break;
            if (species[j] == gFacilityTrainerMons[monSetId].species)
            {
                if (currSpecies == SPECIES_NONE)
                    currSpecies = gFacilityTrainerMons[monSetId].species;
                else
                    break;
            }
        }
        if (j != i + firstMonId)
            continue;

        // Cannot have two same held items.
        for (j = firstMonId; j < i + firstMonId; j++)
        {
            if (heldItems[j] != 0 && heldItems[j] == gFacilityTrainerMons[monSetId].heldItem)
            {
                if (gFacilityTrainerMons[monSetId].species == currSpecies)
                    currSpecies = SPECIES_NONE;
                break;
            }
        }
        if (j != i + firstMonId)
            continue;

        gSaveBlock2Ptr->frontier.rentalMons[i].monId = monSetId;
        species[i] = gFacilityTrainerMons[monSetId].species;
        heldItems[i] = gFacilityTrainerMons[monSetId].heldItem;
        monIds[i] = monSetId;
        i++;
    }
}

static void GenerateOpponentMons(void)
{
    u16 trainerId;
    s32 i, j, k;
    const u16 *monSet;
    enum Species species[FRONTIER_PARTY_SIZE];
    enum Item heldItems[FRONTIER_PARTY_SIZE];
    s32 numMons = 0;

    gFacilityTrainers = gSlateportBattleTentTrainers;
    gFacilityTrainerMons = gSlateportBattleTentMons;

    while (1)
    {
        do
        {
            // Choose a random trainer, ensuring no repeats in this challenge
            trainerId = Random() % NUM_BATTLE_TENT_TRAINERS;
            for (i = 0; i < gSaveBlock2Ptr->frontier.curChallengeBattleNum; i++)
            {
                if (gSaveBlock2Ptr->frontier.trainerIds[i] == trainerId)
                    break;
            }
        } while (i != gSaveBlock2Ptr->frontier.curChallengeBattleNum);

        TRAINER_BATTLE_PARAM.opponentA = trainerId;
        monSet = gFacilityTrainers[TRAINER_BATTLE_PARAM.opponentA].monSet;
        while (monSet[numMons] != 0xFFFF)
            numMons++;
        if (numMons > 8)
            break;
        numMons = 0;
    }

    if (gSaveBlock2Ptr->frontier.curChallengeBattleNum < TENT_STAGES_PER_CHALLENGE - 1)
        gSaveBlock2Ptr->frontier.trainerIds[gSaveBlock2Ptr->frontier.curChallengeBattleNum] = TRAINER_BATTLE_PARAM.opponentA;

    monSet = gFacilityTrainers[TRAINER_BATTLE_PARAM.opponentA].monSet;
    i = 0;
    while (i != FRONTIER_PARTY_SIZE)
    {
        sRandMonId = monSet[Random() % numMons];

        // Ensure none of the opponent's Pokémon are the same as the potential rental Pokémon for the player
        for (j = 0; j < (int)ARRAY_COUNT(gSaveBlock2Ptr->frontier.rentalMons); j++)
        {
            if (gFacilityTrainerMons[sRandMonId].species == gFacilityTrainerMons[gSaveBlock2Ptr->frontier.rentalMons[j].monId].species)
                break;
        }
        if (j != (int)ARRAY_COUNT(gSaveBlock2Ptr->frontier.rentalMons))
            continue;

        // Ensure this species hasn't already been chosen for the opponent
        for (k = 0; k < i; k++)
        {
            if (species[k] == gFacilityTrainerMons[sRandMonId].species)
                break;
        }
        if (k != i)
            continue;

        // Ensure held items don't repeat on the opponent's team
        for (k = 0; k < i; k++)
        {
            if (heldItems[k] != ITEM_NONE && heldItems[k] == gFacilityTrainerMons[sRandMonId].heldItem)
                break;
        }
        if (k != i)
            continue;

        // Successful selection
        species[i] = gFacilityTrainerMons[sRandMonId].species;
        heldItems[i] = gFacilityTrainerMons[sRandMonId].heldItem;
        gFrontierTempParty[i] = sRandMonId;
        i++;
    }
}
