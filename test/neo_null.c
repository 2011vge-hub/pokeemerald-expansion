#include "global.h"
#include "global.fieldmap.h"
#include "battle_setup.h"
#include "battle.h"
#include "match_call.h"
#include "vs_seeker.h"
#include "item.h"
#include "constants/items.h"
#include "constants/battle.h"
#include "constants/opponents.h"
#include "constants/trainers.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_control_avatar.h"
#include "field_move.h"
#include "constants/layouts.h"
#include "field_specials.h"
#include "constants/neo_ranger.h"
#include "map_name_popup.h"
#include "menu.h"
#include "string_util.h"
#include "text.h"
#include "overworld.h"
#include "script.h"
#include "trainer_see.h"
#include "constants/trainer_types.h"
#include "constants/script_commands.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/vars.h"
#include "decompress.h"
#include "malloc.h"
#include "pokemon_icon.h"
#include "constants/abilities.h"
#include "test/test.h"
#include "money.h"
#include "pokeblock.h"
#include "safari_zone.h"
#include "wild_encounter.h"
#include "battle_tent.h"
#include "constants/battle_tent.h"
#include "script_menu.h"

#if !IS_FRLG
TEST("Neo Grimyena uses distinct native battle graphics and palettes through species loaders")
{
    const struct SpeciesInfo *g = &gSpeciesInfo[SPECIES_GRIMYENA];
    const struct SpeciesInfo *m = &gSpeciesInfo[SPECIES_MIGHTYENA];
    enum { FRONT_BYTES = 4096, BACK_BYTES = 2048 };
    EXPECT_EQ(GetSpeciesBaseStatTotal(SPECIES_GRIMYENA), 530);
    EXPECT_EQ(GetSpeciesType(SPECIES_GRIMYENA, 0), TYPE_DARK);
    EXPECT_EQ(GetSpeciesType(SPECIES_GRIMYENA, 1), TYPE_FIRE);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_GRIMYENA, 0), ABILITY_DUAL_FANG);
    EXPECT(g->frontPic != m->frontPic);
    EXPECT(g->backPic != m->backPic);
    EXPECT(g->iconSprite != m->iconSprite);
    EXPECT_EQ(GetDecompressedDataSize(g->frontPic), FRONT_BYTES);
    EXPECT_EQ(GetDecompressedDataSize(g->backPic), BACK_BYTES);
    EXPECT_EQ(GetDecompressedDataSize(m->frontPic), FRONT_BYTES);
    u32 *front = AllocZeroed(FRONT_BYTES);
    u32 *back = AllocZeroed(BACK_BYTES);
    u32 *original = AllocZeroed(FRONT_BYTES);
    HandleLoadSpecialPokePic(TRUE, front, SPECIES_GRIMYENA, 0);
    HandleLoadSpecialPokePic(FALSE, back, SPECIES_GRIMYENA, 0);
    HandleLoadSpecialPokePic(TRUE, original, SPECIES_MIGHTYENA, 0);
    bool32 frontNonzero = FALSE, backNonzero = FALSE;
    for (u32 i = 0; i < BACK_BYTES / sizeof(u32); i++)
    {
        frontNonzero |= front[i] != 0;
        backNonzero |= back[i] != 0;
    }
    EXPECT(frontNonzero);
    EXPECT(backNonzero);
    EXPECT(memcmp(front, front + BACK_BYTES / sizeof(u32), BACK_BYTES) != 0);
    EXPECT(memcmp(front, original, FRONT_BYTES) != 0);
    EXPECT(GetMonSpritePalFromSpecies(SPECIES_GRIMYENA, FALSE, FALSE) == g->palette);
    EXPECT(GetMonSpritePalFromSpecies(SPECIES_GRIMYENA, TRUE, FALSE) == g->shinyPalette);
    EXPECT(memcmp(g->palette, g->shinyPalette, 32) != 0);
    EXPECT(GetMonIconPtr(SPECIES_GRIMYENA, 0) == g->iconSprite);
    EXPECT_EQ(GetMonIconPaletteIndexFromSpecies(SPECIES_GRIMYENA), 2);
    Free(original);
    Free(back);
    Free(front);
}

TEST("Neo reserve walking never consumes Safari Balls or ends the visit")
{
    SetSafariZoneFlag();
    gNumSafariBalls = 30;
    gSafariZoneStepCounter = 1; // Old limit would expire immediately.
    for (u32 i = 0; i < 2000; i++)
        EXPECT(!SafariZoneTakeStep());
    EXPECT(GetSafariZoneFlag());
    EXPECT_EQ(gNumSafariBalls, 30);
    EXPECT_EQ(gSafariZoneStepCounter, 1);
    ResetSafariZoneFlag();
    gNumSafariBalls = 0;
    gSafariZoneStepCounter = 0;
}

TEST("Neo reserve counter purchases native Pokeblocks without charging failed sales")
{
    SetBagItemsPointers();
    ClearBag();
    ClearPokeblocks();
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    EXPECT_EQ(NeoReservePurchasePokeblock(0), NEO_RESERVE_BUY_NO_CASE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000);
    EXPECT(AddBagItem(ITEM_POKEBLOCK_CASE, 1));
    EXPECT_EQ(NeoReservePurchasePokeblock(99), NEO_RESERVE_BUY_INVALID);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000);
    for (u32 i = 0; i < 5; i++)
    {
        EXPECT_EQ(NeoReservePurchasePokeblock(i), NEO_RESERVE_BUY_OK);
        EXPECT_EQ(gSaveBlock1Ptr->pokeblocks[i].color, PBLOCK_CLR_RED + i);
        EXPECT_EQ(GetPokeblockData(&gSaveBlock1Ptr->pokeblocks[i], PBLOCK_SPICY + i), 10);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000 - (i + 1) * NEO_RESERVE_POKEBLOCK_PRICE);
    }
    SetMoney(&gSaveBlock1Ptr->money, 99);
    EXPECT_EQ(NeoReservePurchasePokeblock(0), NEO_RESERVE_BUY_NO_MONEY);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 99);
    EXPECT_EQ(GetFirstFreePokeblockSlot(), 5);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    struct Pokeblock filler = {PBLOCK_CLR_RED, 10, 0, 0, 0, 0, 20};
    while (AddPokeblock(&filler)) {}
    EXPECT_EQ(NeoReservePurchasePokeblock(4), NEO_RESERVE_BUY_FULL);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000);
    EXPECT_EQ(GetFirstFreePokeblockSlot(), -1);
    ClearPokeblocks();
    ClearBag();
}

TEST("Neo Ranger Nav hides unearned and compromised contacts without shifting script choices")
{
    static const u16 flags[] = {FLAG_NEO_C1_FLIGHT_RUSTBORO, FLAG_NEO_MAUVILLE_BRIEFED,
        FLAG_NEO_C2_RIVAL_MET, FLAG_REGISTERED_STEVEN_POKENAV, FLAG_NEO_NULL_DEBRIEF_DONE,
        FLAG_NEO_ARCHIVE_MAY_MET, FLAG_NEO_MAY_REVEALED, FLAG_BADGE01_GET, FLAG_NEO_PLAYER_CUTTER};
    for (u32 mask = 0; mask < (1u << ARRAY_COUNT(flags)); mask++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
            if (mask & (1u << i)) FlagSet(flags[i]); else FlagClear(flags[i]);
        bool8 expected[] = {(mask & 24) != 0, (mask & 32) && !(mask & 80), (mask & 384) == 384, TRUE};
        u8 row = 0;
        for (u32 i = 0; i < ARRAY_COUNT(expected); i++)
        {
            EXPECT_EQ(NeoNavChoiceAvailable(MULTI_NEO_NAV_TIPS, i), expected[i]);
            if (expected[i]) EXPECT_EQ(NeoNavResolveChoice(MULTI_NEO_NAV_TIPS, row++), i);
        }
        EXPECT_EQ(NeoNavResolveChoice(MULTI_NEO_NAV_TIPS, row), MULTI_B_PRESSED);
        EXPECT_EQ(NeoNavChoiceAvailable(MULTI_NEO_NAV_COMMS_NESSA, 0), (mask & 3) != 0);
        EXPECT_EQ(NeoNavChoiceAvailable(MULTI_NEO_NAV_COMMS_VERN, 1), (mask & 4) != 0);
        EXPECT(NeoNavChoiceAvailable(MULTI_NEO_NAV_COMMS_NESSA, 2));
    }
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++) FlagClear(flags[i]);
}

extern const u8 MossdeepCity_Waterfront_EventScript_Boarding[];
TEST("Neo Contract 001 stale boarding entry cannot mutate saved rewards")
{
    static const u16 stale[] = {0, 1, 2, 3, 5, 6, 0xFFFF};
    VarSet(VAR_NEO_RANGER_MISSIONS, 7);
    VarSet(VAR_NEO_RANGER_XP, 900);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 321);
    for (u32 i = 0; i < ARRAY_COUNT(stale); i++)
    {
        VarSet(VAR_NEO_FERRY_DISPATCH, stale[i]);
        EXPECT(Script_HasNoEffect(MossdeepCity_Waterfront_EventScript_Boarding));
        EXPECT_EQ(VarGet(VAR_NEO_FERRY_DISPATCH), stale[i]);
        EXPECT_EQ(VarGet(VAR_NEO_RANGER_MISSIONS), 7);
        EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 900);
        EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 321);
    }
}

TEST("Neo Slateport training prize consumes receipt and credits bounded Merit and EXP once")
{
    SetBagItemsPointers();
    ClearBag();
    VarSet(VAR_NEO_FERRY_DISPATCH, 5);
    VarSet(VAR_NEO_RANGER_XP, 0xFFFF - 10);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 0xFFFF - 20);
    VarSet(VAR_NEO_RANGER_MISSIONS, 1);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_NONE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 0xFFFF);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 0xFFFF);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_MISSIONS), 1);
    VarSet(VAR_NEO_RANGER_XP, 0);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 0);
    EXPECT(!NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 0);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 0);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), NEO_RANGER_SLATEPORT_TRAINING_EXP);
}

TEST("Neo Slateport training full bag preserves receipt and non-Rangers receive no career credit")
{
    SetBagItemsPointers();
    ClearBag();
    VarSet(VAR_NEO_FERRY_DISPATCH, 5);
    VarSet(VAR_NEO_RANGER_XP, 20);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 30);
    VarSet(VAR_NEO_RANGER_MISSIONS, 2);
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(ITEM_FULL_HEAL)];
    for (u32 i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_POTION, 1);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(!CheckBagHasSpace(ITEM_FULL_HEAL, 1));
    EXPECT(!NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_FULL_HEAL);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 20);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 30);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_MISSIONS), 2);
    ClearBag();
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 20 + NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 30 + NEO_RANGER_SLATEPORT_TRAINING_EXP);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_NONE);
    VarSet(VAR_NEO_FERRY_DISPATCH, 3);
    VarSet(VAR_NEO_RANGER_XP, 0);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 0);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 0);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 0);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_MISSIONS), 2);
}

// Call the native dispatchers rather than testing a duplicate reward model.
extern void CallSlateportTentFunction(void);
extern void CallVerdanturfTentFunction(void);
extern void CallFallarborTentFunction(void);

TEST("Neo Ranger training prizes respect badge gates and preserve pending receipts")
{
    for (u32 badge = FLAG_BADGE01_GET; badge <= FLAG_BADGE08_GET; badge++)
        FlagClear(badge);

    for (u32 i = 0; i < 32; i++)
    {
        gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_NONE;
        gSpecialVar_0x8004 = SLATEPORT_TENT_FUNC_SET_RANDOM_PRIZE;
        CallSlateportTentFunction();
        u16 slateport = gSaveBlock2Ptr->frontier.slateportTentPrize;
        EXPECT(slateport == ITEM_FULL_HEAL || slateport == ITEM_GREAT_BALL);
        CallSlateportTentFunction();
        EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, slateport);

        gSaveBlock2Ptr->frontier.verdanturfTentPrize = ITEM_NONE;
        gSpecialVar_0x8004 = VERDANTURF_TENT_FUNC_SET_RANDOM_PRIZE;
        CallVerdanturfTentFunction();
        u16 verdanturf = gSaveBlock2Ptr->frontier.verdanturfTentPrize;
        EXPECT(verdanturf == ITEM_NEST_BALL || verdanturf == ITEM_SUPER_POTION);
        CallVerdanturfTentFunction();
        EXPECT_EQ(gSaveBlock2Ptr->frontier.verdanturfTentPrize, verdanturf);

        gSaveBlock2Ptr->frontier.fallarborTentPrize = ITEM_NONE;
        gSpecialVar_0x8004 = FALLARBOR_TENT_FUNC_SET_RANDOM_PRIZE;
        CallFallarborTentFunction();
        u16 fallarbor = gSaveBlock2Ptr->frontier.fallarborTentPrize;
        EXPECT(fallarbor == ITEM_SUPER_POTION || fallarbor == ITEM_HYPER_POTION);
        CallFallarborTentFunction();
        EXPECT_EQ(gSaveBlock2Ptr->frontier.fallarborTentPrize, fallarbor);
    }

    // A previously earned native prize must survive even if its item is no
    // longer eligible under the player's present badge state.
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_RARE_CANDY;
    gSpecialVar_0x8004 = SLATEPORT_TENT_FUNC_SET_RANDOM_PRIZE;
    CallSlateportTentFunction();
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_RARE_CANDY);
}

TEST("Neo Verdanturf and Fallarbor training receipts grant bounded career rewards once")
{
    SetBagItemsPointers();
    ClearBag();
    VarSet(VAR_NEO_FERRY_DISPATCH, 5);
    VarSet(VAR_NEO_RANGER_XP, 0);
    VarSet(VAR_NEO_PARTNER_EXP_PENDING, 0);
    VarSet(VAR_NEO_RANGER_MISSIONS, 2);
    gSaveBlock2Ptr->frontier.verdanturfTentPrize = ITEM_NEST_BALL;
    gSpecialVar_0x8004 = VERDANTURF_TENT_FUNC_GIVE_PRIZE;
    CallVerdanturfTentFunction();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.verdanturfTentPrize, ITEM_NONE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), NEO_RANGER_SLATEPORT_TRAINING_EXP);
    CallVerdanturfTentFunction();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), NEO_RANGER_SLATEPORT_TRAINING_MERIT);

    gSaveBlock2Ptr->frontier.fallarborTentPrize = ITEM_HYPER_POTION;
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(ITEM_HYPER_POTION)];
    for (u32 i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_POTION, 1);
    gSpecialVar_0x8004 = FALLARBOR_TENT_FUNC_GIVE_PRIZE;
    CallFallarborTentFunction();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.fallarborTentPrize, ITEM_HYPER_POTION);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    ClearBag();
    CallFallarborTentFunction();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.fallarborTentPrize, ITEM_NONE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 2 * NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 2 * NEO_RANGER_SLATEPORT_TRAINING_EXP);
    CallFallarborTentFunction();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 2 * NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_MISSIONS), 2);

    VarSet(VAR_NEO_FERRY_DISPATCH, 3);
    gSaveBlock2Ptr->frontier.verdanturfTentPrize = ITEM_NEST_BALL;
    gSpecialVar_0x8004 = VERDANTURF_TENT_FUNC_GIVE_PRIZE;
    CallVerdanturfTentFunction();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), 2 * NEO_RANGER_SLATEPORT_TRAINING_MERIT);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), 2 * NEO_RANGER_SLATEPORT_TRAINING_EXP);
}

TEST("Neo ecological survey lists unique species level ranges and rod-specific slots")
{
    static const struct WildPokemon mons[NUM_LAND_MONS_ENCOUNTER_SLOTS] =
    {
        {2, 5, SPECIES_POOCHYENA}, {7, 4, SPECIES_POOCHYENA},
        {10, 12, SPECIES_ZIGZAGOON}, {11, 14, SPECIES_ZIGZAGOON},
        {15, 18, SPECIES_MAGIKARP}, {20, 22, SPECIES_GOLDEEN},
        {20, 22, SPECIES_GOLDEEN}, {20, 22, SPECIES_GOLDEEN},
        {20, 22, SPECIES_GOLDEEN}, {20, 22, SPECIES_GOLDEEN}
    };
    const struct WildPokemonInfo info = {20, mons};
    struct NeoSurveyRow row;
    EXPECT(NeoGetSurveyTableRow(&info, NEO_SURVEY_LAND, 0, &row));
    EXPECT_EQ(row.species, SPECIES_POOCHYENA);
    EXPECT_EQ(row.minLevel, 2);
    EXPECT_EQ(row.maxLevel, 7);
    EXPECT(NeoGetSurveyTableRow(&info, NEO_SURVEY_LAND, 1, &row));
    EXPECT_EQ(row.species, SPECIES_ZIGZAGOON);
    EXPECT_EQ(row.maxLevel, 14);
    EXPECT(NeoGetSurveyTableRow(&info, NEO_SURVEY_OLD_ROD, 0, &row));
    EXPECT_EQ(row.species, SPECIES_POOCHYENA);
    EXPECT_EQ(row.weight, row.total);
    EXPECT(!NeoGetSurveyTableRow(&info, NEO_SURVEY_OLD_ROD, 1, &row));
    EXPECT(!NeoGetSurveyTableRow(&info, 255, 0, &row));
}

TEST("Neo ecological survey aggregates native land slots and rejects missing tables")
{
    static const struct WildPokemon mons[NUM_LAND_MONS_ENCOUNTER_SLOTS] =
    {
        {2, 3, SPECIES_POOCHYENA},
        {2, 3, SPECIES_POOCHYENA},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
        {2, 3, SPECIES_ZIGZAGOON},
    };
    const struct WildPokemonInfo info = {20, mons};
    const struct WildPokemonInfo empty = {0, mons};
    struct NeoLandSurvey survey;
    EXPECT(!NeoSummarizeLandTable(NULL, &survey));
    EXPECT(!NeoSummarizeLandTable(&empty, &survey));
    EXPECT(NeoSummarizeLandTable(&info, &survey));
    // The thresholds are private to the generated encounter implementation.
    // Isolate each species in the same slot positions; the two weights must
    // partition the actual denominator and the combined result must be the larger.
    struct WildPokemon isolated[NUM_LAND_MONS_ENCOUNTER_SLOTS];
    struct WildPokemonInfo isolatedInfo = {20, isolated};
    struct NeoLandSurvey first, other;
    for (u32 i = 0; i < ARRAY_COUNT(isolated); i++)
    {
        isolated[i] = mons[i];
        if (isolated[i].species != SPECIES_POOCHYENA)
            isolated[i].species = SPECIES_NONE;
    }
    EXPECT(NeoSummarizeLandTable(&isolatedInfo, &first));
    for (u32 i = 0; i < ARRAY_COUNT(isolated); i++)
    {
        isolated[i] = mons[i];
        if (isolated[i].species != SPECIES_ZIGZAGOON)
            isolated[i].species = SPECIES_NONE;
    }
    EXPECT(NeoSummarizeLandTable(&isolatedInfo, &other));
    EXPECT(survey.total > 0);
    EXPECT_EQ(first.total, survey.total);
    EXPECT_EQ(other.total, survey.total);
    EXPECT_EQ(first.weight + other.weight, survey.total);
    EXPECT_EQ(survey.weight, max(first.weight, other.weight));
    EXPECT_EQ(survey.species, first.weight >= other.weight ? SPECIES_POOCHYENA : SPECIES_ZIGZAGOON);
}

TEST("Neo Ranger traversal authorization cannot be earned by vanilla badges alone")
{
    static const u16 flags[] = {FLAG_NEO_PLAYER_CUTTER, FLAG_NEO_MAUVILLE_BRIEFED,
        FLAG_NEO_NULL_DEBRIEF_DONE, FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED,
        FLAG_NEO_DEEPWATER_CERTIFIED, FLAG_NEO_BRINEY_FINAL_GEAR,
        FLAG_BADGE07_GET, FLAG_BADGE08_GET};
    FlagSet(FLAG_BADGE01_GET);
    for (u32 mask = 0; mask < (1u << ARRAY_COUNT(flags)); mask++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
            if (mask & (1u << i)) FlagSet(flags[i]); else FlagClear(flags[i]);
        bool32 dive = (mask & 92) == 92;
        bool32 finalGear = (mask & 236) == 236;
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_CUT), !!(mask & 1));
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_ROCK_SMASH), !!(mask & 2));
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_STRENGTH), !!(mask & 4));
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_SURF), !!(mask & 4));
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_FLY), !!(mask & 4));
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_DIVE), dive);
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_FLASH), finalGear);
        EXPECT_EQ(IsFieldMoveUnlocked(FIELD_MOVE_WATERFALL), finalGear);
        if (!(mask & 4))
        {
            EXPECT(!SetUpFieldMove(FIELD_MOVE_SURF));
            EXPECT(!SetUpFieldMove(FIELD_MOVE_FLY));
            EXPECT(!SetUpFieldMove(FIELD_MOVE_STRENGTH));
        }
        if (!dive) EXPECT(!SetUpFieldMove(FIELD_MOVE_DIVE));
        if (!finalGear)
        {
            EXPECT(!SetUpFieldMove(FIELD_MOVE_FLASH));
            EXPECT(!SetUpFieldMove(FIELD_MOVE_WATERFALL));
        }
    }
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++) FlagClear(flags[i]);
    FlagClear(FLAG_BADGE01_GET);
}

// These tests exercise compiled map data, actual event bytecode and engine
// collision/warp APIs in the mGBA ROM test runner. They do not simulate player
// inputs, battle victories, a battery save/load, or the full overworld UI.
static void LoadNullMap(u16 map)
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
    LoadObjEventTemplatesFromHeader();
    ClearTempFieldEventData();
    RunOnTransitionMapScript();
    InitMap();
}

// The native staging entry must not bypass the party/menu/interaction gates.
TEST("Neo native Dive staging requires all certifications and preserves legacy resurfacing")
{
    static const u16 flags[] = {FLAG_NEO_NULL_DEBRIEF_DONE,
        FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED, FLAG_BADGE07_GET,
        FLAG_NEO_DEEPWATER_CERTIFIED};
    struct MapPosition position = {.x = 30 + MAP_OFFSET, .y = 32 + MAP_OFFSET};

    // This Route124 tile has a reciprocal native Dive/Emerge connection.
    LoadNullMap(MAP_ROUTE124);
    gPlayerAvatar.objectEventId = 0;
    gObjectEvents[0].currentCoords.x = position.x;
    gObjectEvents[0].currentCoords.y = position.y;
    EXPECT_EQ(MapGridGetMetatileBehaviorAt(position.x, position.y), MB_DEEP_WATER);
    for (u32 mask = 0; mask < (1u << ARRAY_COUNT(flags)); mask++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
            if (mask & (1u << i)) FlagSet(flags[i]); else FlagClear(flags[i]);
        bool32 qualified = mask == (1u << ARRAY_COUNT(flags)) - 1;
        EXPECT_EQ(TrySetDiveWarp(), qualified ? 2 : 0);
        if (!qualified)
            EXPECT(!TryDoDiveWarp(&position, MB_DEEP_WATER));
    }

    // A legacy battery save underwater must still be able to stage an escape.
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        FlagClear(flags[i]);
    LoadNullMap(MAP_UNDERWATER_ROUTE124);
    gPlayerAvatar.objectEventId = 0;
    gObjectEvents[0].currentCoords.x = position.x;
    gObjectEvents[0].currentCoords.y = position.y;
    EXPECT_EQ(TrySetDiveWarp(), 1);
}

static bool32 Blocked(s32 x, s32 y)
{
    return MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET) != 0;
}

static u32 Behavior(s32 x, s32 y)
{
    return MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET);
}

static void ClearNullFlags(void)
{
    for (u16 flag = FLAG_NEO_NULL_B1F_SCOUT_CLEAR; flag <= FLAG_NEO_NULL_DEBRIEF_DONE; flag++)
        FlagClear(flag);
}

TEST("Neo Null B1F native map load and persistent circuits")
{
    ClearNullFlags();
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    EXPECT(Blocked(23, 36));
    EXPECT(Blocked(28, 24));
    EXPECT(Blocked(30, 5));
    EXPECT(Blocked(38, 4));
    EXPECT_EQ(Behavior(38, 4), MB_LADDER);

    FlagSet(FLAG_NEO_NULL_B1F_BLUE);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    EXPECT(!Blocked(23, 36));
    EXPECT(Blocked(28, 24));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 1);

    FlagSet(FLAG_NEO_NULL_B1F_GREEN);
    FlagSet(FLAG_NEO_NULL_B1F_KEY);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    EXPECT(!Blocked(23, 36));
    EXPECT(!Blocked(28, 24));
    EXPECT(Blocked(30, 5)); // key alone does not open the door
    EXPECT(Blocked(38, 4));

    FlagSet(FLAG_NEO_NULL_B1F_DOOR);
    FlagSet(FLAG_NEO_NULL_B1F_WAVE1);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    EXPECT(!Blocked(30, 5));
    EXPECT(Blocked(38, 4)); // both waves are mandatory

    FlagSet(FLAG_NEO_NULL_B1F_WAVE2);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    EXPECT(!Blocked(38, 4));
    EXPECT_EQ(Behavior(38, 4), MB_LADDER);
    EXPECT_EQ(VarGet(VAR_TEMP_4), 1);
    EXPECT_EQ(VarGet(VAR_TEMP_5), 1);
    RunOnResumeMapScript();
    EXPECT(!Blocked(38, 4));
    ClearNullFlags();
}

TEST("Neo Null B2F gate and staircase restore from saved flags")
{
    ClearNullFlags();
    LoadNullMap(MAP_FORTREE_NULL_BASE_B2F);
    EXPECT(!Blocked(8, 1));
    EXPECT_EQ(Behavior(8, 1), MB_LADDER);
    EXPECT(Blocked(8, 5));
    EXPECT(Blocked(8, 10));

    FlagSet(FLAG_NEO_NULL_B2F_KEY);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B2F);
    EXPECT(Blocked(8, 5));
    FlagSet(FLAG_NEO_NULL_B2F_DOOR);
    FlagSet(FLAG_NEO_NULL_B2F_WAVE1);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B2F);
    EXPECT(!Blocked(8, 5));
    EXPECT(Blocked(8, 10));
    FlagSet(FLAG_NEO_NULL_B2F_WAVE2);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B2F);
    EXPECT(!Blocked(8, 10));
    EXPECT_EQ(Behavior(8, 10), MB_LADDER);
    RunOnResumeMapScript();
    EXPECT(!Blocked(8, 1));
    EXPECT(!Blocked(8, 10));
    ClearNullFlags();
}

TEST("Neo Null downward warp clearance cannot bypass missing door or wave flags")
{
    static const u16 layouts[] = {LAYOUT_FORTREE_NULL_BASE_B1F, LAYOUT_FORTREE_NULL_BASE_B2F};
    static const u16 flags[][3] = {
        {FLAG_NEO_NULL_B1F_DOOR, FLAG_NEO_NULL_B1F_WAVE1, FLAG_NEO_NULL_B1F_WAVE2},
        {FLAG_NEO_NULL_B2F_DOOR, FLAG_NEO_NULL_B2F_WAVE1, FLAG_NEO_NULL_B2F_WAVE2},
    };
    ClearNullFlags();
    for (u32 floor = 0; floor < ARRAY_COUNT(layouts); floor++)
    {
        // All eight possible combinations, including inconsistent older saves.
        for (u32 mask = 0; mask < 8; mask++)
        {
            for (u32 bit = 0; bit < 3; bit++)
            {
                if (mask & (1 << bit))
                    FlagSet(flags[floor][bit]);
                else
                    FlagClear(flags[floor][bit]);
            }
            EXPECT_EQ(NeoNullCanUseFloorWarp(layouts[floor], 1), mask == 7);
            EXPECT(NeoNullCanUseFloorWarp(layouts[floor], 0));
        }
        ClearNullFlags();
    }
    EXPECT(NeoNullCanUseFloorWarp(LAYOUT_FORTREE_NULL_BASE_B3F, 0));
    EXPECT(NeoNullCanUseFloorWarp(LAYOUT_FORTREE_CITY_GYM, 0));
    EXPECT(NeoNullCanUseFloorWarp(LAYOUT_FORTREE_CITY_GYM, 2));
    ClearNullFlags();
}

TEST("Neo Null B3F cell restoration and Stan cleared position")
{
    ClearNullFlags();
    LoadNullMap(MAP_FORTREE_NULL_BASE_B3F);
    EXPECT(Blocked(4, 7));
    EXPECT(Blocked(12, 7));
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[2].x, 12);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[2].y, 9);

    FlagSet(FLAG_NEO_NULL_B3F_GUARD);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B3F);
    EXPECT(!Blocked(4, 7));
    EXPECT(!Blocked(12, 7));
    EXPECT(!Blocked(8, 1));
    EXPECT_EQ(Behavior(8, 1), MB_LADDER);
    FlagSet(FLAG_NEO_NULL_STAN_CLEAR);
    LoadNullMap(MAP_FORTREE_NULL_BASE_B3F);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[2].x, 12);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[2].y, 10);
    EXPECT(!Blocked(12, 10));
    // Southern interaction must have a clear step-aside tile before Stan moves.
    EXPECT(!Blocked(11, 10));
    ClearNullFlags();
}

static void CheckWarp(u16 fromMap, u8 index, u16 expectedMap, u8 expectedIndex, s16 x, s16 y)
{
    const struct MapHeader *from = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(fromMap), MAP_NUM(fromMap));
    EXPECT(index < from->events->warpCount);
    const struct WarpEvent *warp = &from->events->warps[index];
    EXPECT_EQ(warp->mapGroup, MAP_GROUP(expectedMap));
    EXPECT_EQ(warp->mapNum, MAP_NUM(expectedMap));
    EXPECT_EQ(warp->warpId, expectedIndex);
    SetWarpDestinationToMapWarp(warp->mapGroup, warp->mapNum, warp->warpId);
    WarpIntoMap();
    EXPECT_EQ(gSaveBlock1Ptr->location.mapGroup, MAP_GROUP(expectedMap));
    EXPECT_EQ(gSaveBlock1Ptr->location.mapNum, MAP_NUM(expectedMap));
    EXPECT_EQ(gSaveBlock1Ptr->pos.x, x);
    EXPECT_EQ(gSaveBlock1Ptr->pos.y, y);
}

TEST("Neo trainer victory flags preserve all legacy IDs and reject invalid aliases")
{
    // Restore each original saved bit after testing its mapping.
    for (u16 id = 0; id < MAX_TRAINERS_COUNT_EMERALD; id++)
    {
        u16 flag = TRAINER_FLAGS_START + id;
        bool8 previous = FlagGet(flag);
        ClearTrainerFlag(id);
        EXPECT(!FlagGet(flag));
        EXPECT(!HasTrainerBeenFought(id));
        SetTrainerFlag(id);
        EXPECT(FlagGet(flag));
        EXPECT(HasTrainerBeenFought(id));
        if (!previous)
            ClearTrainerFlag(id);
    }

    // The first out-of-range ID formerly aliased FLAG_SYS_POKEMON_GET.
    bool8 old = FlagGet(FLAG_SYS_POKEMON_GET);
    FlagClear(FLAG_SYS_POKEMON_GET);
    SetTrainerFlag(MAX_TRAINERS_COUNT_EMERALD);
    EXPECT(!FlagGet(FLAG_SYS_POKEMON_GET));
    FlagSet(FLAG_SYS_POKEMON_GET);
    EXPECT(!HasTrainerBeenFought(MAX_TRAINERS_COUNT_EMERALD));
    ClearTrainerFlag(MAX_TRAINERS_COUNT_EMERALD);
    EXPECT(FlagGet(FLAG_SYS_POKEMON_GET));
    SetTrainerFlag(TRAINER_SECRET_BASE);
    ClearTrainerFlag(TRAINER_LINK_OPPONENT);
    EXPECT(!HasTrainerBeenFought(TRAINER_UNION_ROOM));
    if (!old)
        FlagClear(FLAG_SYS_POKEMON_GET);
}

TEST("Neo Fortree trainer victory persistence requires an explicit win")
{
    static const u16 ids[] = {
        TRAINER_NEO_NULL_ENTRY_GUARD1, TRAINER_NEO_NULL_ENTRY_GUARD2,
        TRAINER_NEO_NULL_B1F_KEY, TRAINER_NEO_NULL_B1F_WAVE1,
        TRAINER_NEO_NULL_B1F_WAVE2, TRAINER_NEO_NULL_B2F_KEY,
        TRAINER_NEO_NULL_B2F_WAVE1, TRAINER_NEO_NULL_B2F_WAVE2,
        TRAINER_NEO_NULL_B3F_GUARD, TRAINER_NEO_MENACE_STAN,
    };
    static const u32 nonWins[] = {
        0, B_OUTCOME_LOST, B_OUTCOME_DREW, B_OUTCOME_RAN,
        B_OUTCOME_PLAYER_TELEPORTED, B_OUTCOME_MON_FLED, B_OUTCOME_CAUGHT,
        B_OUTCOME_NO_SAFARI_BALLS, B_OUTCOME_FORFEITED,
        B_OUTCOME_MON_TELEPORTED, B_OUTCOME_LINK_BATTLE_RAN,
    };
    TrainerBattleParameter saved = gTrainerBattleParameter;
    u32 oldBattleType = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    bool8 previous[ARRAY_COUNT(ids)];
    bool8 nonePrevious = HasTrainerBeenFought(TRAINER_NONE);

    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
    {
        previous[i] = HasTrainerBeenFought(ids[i]);
        ClearTrainerFlag(ids[i]);
        for (u32 j = 0; j < i; j++)
            EXPECT(ids[i] != ids[j]);
    }
    ClearTrainerFlag(TRAINER_NONE);
    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
    {
        TRAINER_BATTLE_PARAM.opponentA = ids[i];
        TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
        for (u32 j = 0; j < ARRAY_COUNT(nonWins); j++)
        {
            EXPECT(!TryRecordTrainerBattleVictory(nonWins[j]));
            EXPECT(!HasTrainerBeenFought(ids[i]));
        }
        EXPECT(TryRecordTrainerBattleVictory(B_OUTCOME_WON));
        for (u32 j = 0; j < ARRAY_COUNT(ids); j++)
            EXPECT_EQ(HasTrainerBeenFought(ids[j]), i == j);
        ClearTrainerFlag(ids[i]);
    }
    // A double battle against one trainer must not mark a stale second ID.
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE;
    TRAINER_BATTLE_PARAM.opponentA = ids[0];
    TRAINER_BATTLE_PARAM.opponentB = ids[1];
    EXPECT(TryRecordTrainerBattleVictory(B_OUTCOME_WON));
    EXPECT(HasTrainerBeenFought(ids[0]));
    EXPECT(!HasTrainerBeenFought(ids[1]));
    ClearTrainerFlag(ids[0]);

    // A two-trainer win must mark exactly both identities, not a third.
    gBattleTypeFlags |= BATTLE_TYPE_TWO_OPPONENTS;
    EXPECT(!TryRecordTrainerBattleVictory(B_OUTCOME_LOST));
    EXPECT(!HasTrainerBeenFought(ids[0]));
    EXPECT(!HasTrainerBeenFought(ids[1]));
    EXPECT(TryRecordTrainerBattleVictory(B_OUTCOME_WON));
    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
        EXPECT_EQ(HasTrainerBeenFought(ids[i]), i < 2);

    TRAINER_BATTLE_PARAM.opponentA = TRAINER_NONE;
    TRAINER_BATTLE_PARAM.opponentB = ids[2];
    EXPECT(!TryRecordTrainerBattleVictory(B_OUTCOME_WON));
    EXPECT(!HasTrainerBeenFought(TRAINER_NONE));
    EXPECT(!HasTrainerBeenFought(ids[2]));

    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
    {
        ClearTrainerFlag(ids[i]);
        if (previous[i])
            SetTrainerFlag(ids[i]);
    }
    if (nonePrevious)
        SetTrainerFlag(TRAINER_NONE);
    gTrainerBattleParameter = saved;
    gBattleTypeFlags = oldBattleType;
}

TEST("Neo Brawly entry requires earned authorization and preserves seventh badge saves")
{
    static const u16 flags[] = {
        FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET,
        FLAG_BADGE04_GET, FLAG_BADGE05_GET, FLAG_BADGE06_GET,
        FLAG_BADGE07_GET, FLAG_NEO_NULL_DEBRIEF_DONE,
        FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED,
    };
    for (u32 mask = 0; mask < (1u << ARRAY_COUNT(flags)); mask++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        {
            if (mask & (1u << i))
                FlagSet(flags[i]);
            else
                FlagClear(flags[i]);
        }
        EXPECT_EQ(NeoCanEnterBrawlyGym(),
            (mask & 63) == 63 && ((mask & 64) || (mask & 384) == 384));
    }
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        FlagClear(flags[i]);
    // Verify destination indices without interpreting diagnostic warps as gameplay.
    CheckWarp(MAP_GRANITE_CAVE_B2F, 6, MAP_DEWFORD_TOWN_GYM, 0, 5, 27);
    CheckWarp(MAP_DEWFORD_TOWN_GYM, 0, MAP_GRANITE_CAVE_B2F, 6, 20, 14);
    CheckWarp(MAP_DEWFORD_TOWN_GYM, 1, MAP_GRANITE_CAVE_B2F, 6, 20, 14);
}

TEST("Neo legacy Dewford Gym trainees honor campaign authorization")
{
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_DEWFORD_TOWN_GYM), MAP_NUM(MAP_DEWFORD_TOWN_GYM));
    u8 oldGroup = gSaveBlock1Ptr->location.mapGroup;
    u8 oldNum = gSaveBlock1Ptr->location.mapNum;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_DEWFORD_TOWN_GYM);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_DEWFORD_TOWN_GYM);
    for (u16 badge = FLAG_BADGE01_GET; badge <= FLAG_BADGE07_GET; badge++)
        FlagClear(badge);
    FlagClear(FLAG_NEO_NULL_DEBRIEF_DONE);
    FlagClear(FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED);
    EXPECT(!CheckForTrainersWantingBattle());
    for (u16 badge = FLAG_BADGE01_GET; badge <= FLAG_BADGE06_GET; badge++)
        FlagSet(badge);
    u32 count = 0;
    for (u32 i = 0; i < header->events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *obj = &header->events->objectEvents[i];
        if (obj->trainerType != TRAINER_TYPE_NORMAL)
            continue;
        count++;
        for (u32 mask = 0; mask < 8; mask++)
        {
            static const u16 flags[] = {FLAG_BADGE07_GET, FLAG_NEO_NULL_DEBRIEF_DONE,
                FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED};
            for (u32 j = 0; j < ARRAY_COUNT(flags); j++)
            {
                if (mask & (1u << j))
                    FlagSet(flags[j]);
                else
                    FlagClear(flags[j]);
            }
            struct ScriptContext ctx;
            bool32 effect = RunScriptImmediatelyUntilEffect(
                SCREFF_V1 | SCREFF_SAVE | SCREFF_HARDWARE | SCREFF_TRAINERBATTLE,
                obj->script, &ctx);
            bool32 battle = effect && *ctx.scriptPtr == SCR_OP_TRAINERBATTLE;
            EXPECT_EQ(battle, (mask & 1) != 0 || (mask & 6) == 6);
        }
    }
    EXPECT_EQ(count, 6);
    for (u16 badge = FLAG_BADGE01_GET; badge <= FLAG_BADGE07_GET; badge++)
        FlagClear(badge);
    FlagClear(FLAG_NEO_NULL_DEBRIEF_DONE);
    FlagClear(FLAG_NEO_BRAWLY_CAMPAIGN_AUTHORIZED);
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    gSaveBlock1Ptr->location.mapNum = oldNum;
}

TEST("Neo Sky Pillar preliminary access ignores history and preserves postgame")
{
    static const u16 flags[] = {
        FLAG_NEO_NULL_DEBRIEF_DONE, FLAG_NEO_PYRE_INVESTIGATION_COMPLETE,
        FLAG_SYS_GAME_CLEAR, FLAG_NEO_SKY_HISTORY_READ,
    };
    for (u32 mask = 0; mask < (1u << ARRAY_COUNT(flags)); mask++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        {
            if (mask & (1u << i))
                FlagSet(flags[i]);
            else
                FlagClear(flags[i]);
        }
        EXPECT_EQ(NeoCanEnterSkyPillar(), (mask & 4) != 0 || (mask & 3) == 3);
    }
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        FlagClear(flags[i]);
    CheckWarp(MAP_SKY_PILLAR_5F, 1, MAP_SKY_PILLAR_TOP, 0, 16, 14);
    CheckWarp(MAP_SKY_PILLAR_TOP, 0, MAP_SKY_PILLAR_5F, 1, 10, 1);
}

TEST("Neo Null floor arrival names distinguish all three floors")
{
    static const u16 maps[] = {MAP_FORTREE_NULL_BASE_B1F, MAP_FORTREE_NULL_BASE_B2F, MAP_FORTREE_NULL_BASE_B3F};
    static const u8 names[][16] = {_("NULL BASE B1F"), _("NULL BASE B2F"), _("NULL BASE B3F")};
    u8 name[MAP_POPUP_STRING_BUFFER_LENGTH - MAP_POPUP_PREFIX_BUFFER_LENGTH];
    for (u32 i = 0; i < ARRAY_COUNT(maps); i++)
    {
        const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(maps[i]), MAP_NUM(maps[i]));
        EXPECT(NeoHasFloorPopup(header));
        GetPopUpMapName(name, header);
        EXPECT_EQ(StringCompare(name, names[i]), 0);
        EXPECT_LE(GetStringWidth(FONT_NARROWER, name, 0), 80);
    }
}

TEST("Neo Null save location labels distinguish all three floors")
{
    static const u16 maps[] = {MAP_FORTREE_NULL_BASE_B1F, MAP_FORTREE_NULL_BASE_B2F, MAP_FORTREE_NULL_BASE_B3F};
    static const u8 names[][16] = {_("NULL BASE B1F"), _("NULL BASE B2F"), _("NULL BASE B3F")};
    struct MapHeader previousHeader = gMapHeader;
    u8 name[MAP_POPUP_STRING_BUFFER_LENGTH + 6];
    for (u32 i = 0; i < ARRAY_COUNT(maps); i++)
    {
        gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(maps[i]), MAP_NUM(maps[i]));
        BufferSaveMenuText(SAVE_MENU_LOCATION, name, TEXT_COLOR_GREEN);
        EXPECT_EQ(StringCompare(name + 6, names[i]), 0);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, name + 6, 0), 112);
    }
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_FORTREE_CITY), MAP_NUM(MAP_FORTREE_CITY));
    BufferSaveMenuText(SAVE_MENU_LOCATION, name, TEXT_COLOR_GREEN);
    EXPECT_EQ(StringCompare(name + 6, COMPOUND_STRING("FORTREE CITY")), 0);
    gMapHeader = previousHeader;
}

TEST("Neo Null lower floors reclose stale unlocked tiles without earned flags")
{
    ClearNullFlags();
    LoadNullMap(MAP_FORTREE_NULL_BASE_B2F);
    MapGridSetMetatileEntryAt(8 + MAP_OFFSET, 5 + MAP_OFFSET, 0x3210);
    MapGridSetMetatileEntryAt(8 + MAP_OFFSET, 10 + MAP_OFFSET, 0x32F8);
    VarSet(VAR_TEMP_1, 1);
    RunOnResumeMapScript();
    EXPECT(Blocked(8, 5));
    EXPECT(Blocked(8, 10));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 0);
    EXPECT(!Blocked(8, 1));
    LoadNullMap(MAP_FORTREE_NULL_BASE_B3F);
    MapGridSetMetatileEntryAt(4 + MAP_OFFSET, 7 + MAP_OFFSET, 0x3210);
    MapGridSetMetatileEntryAt(12 + MAP_OFFSET, 7 + MAP_OFFSET, 0x3210);
    VarSet(VAR_TEMP_1, 1);
    RunOnResumeMapScript();
    EXPECT(Blocked(4, 7));
    EXPECT(Blocked(12, 7));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 0);
    EXPECT(!Blocked(8, 1));
    ClearNullFlags();
}

TEST("Neo Fortree entrance native warp pair and clearance conditions")
{
    static const u16 flags[] = {FLAG_BADGE06_GET, FLAG_NEO_ARCHIVE_REPORTED,
        FLAG_NEO_FORTREE_REPORT, FLAG_NEO_LILYCOVE_REPORT,
        FLAG_NEO_NULL_ENTRY_GUARD1, FLAG_NEO_NULL_ENTRY_GUARD2};
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        FlagSet(flags[i]);
    EXPECT(NeoFortreeHasClearance());
    EXPECT_EQ(NeoFortreeCanDescend(), NEO_FORTREE_DESCENT_RELEASED);
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
    {
        FlagClear(flags[i]);
        EXPECT(!NeoFortreeHasClearance());
        EXPECT(!NeoFortreeCanDescend());
        FlagSet(flags[i]);
    }
    LoadNullMap(MAP_FORTREE_CITY_GYM);
    MapGridSetMetatileIdAt(15 + MAP_OFFSET, 2 + MAP_OFFSET, 0x251);
    EXPECT_EQ(Behavior(15, 2), MB_LADDER);
    CheckWarp(MAP_FORTREE_CITY_GYM, 2, MAP_FORTREE_NULL_BASE_B1F, 0, 32, 33);
    CheckWarp(MAP_FORTREE_NULL_BASE_B1F, 0, MAP_FORTREE_CITY_GYM, 2, 15, 2);
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
        FlagClear(flags[i]);
}

TEST("Neo Null compiled internal warp destinations resolve reciprocally")
{
    CheckWarp(MAP_FORTREE_NULL_BASE_B1F, 1, MAP_FORTREE_NULL_BASE_B2F, 0, 8, 1);
    CheckWarp(MAP_FORTREE_NULL_BASE_B2F, 1, MAP_FORTREE_NULL_BASE_B3F, 0, 8, 1);
    CheckWarp(MAP_FORTREE_NULL_BASE_B3F, 0, MAP_FORTREE_NULL_BASE_B2F, 1, 8, 10);
    CheckWarp(MAP_FORTREE_NULL_BASE_B2F, 0, MAP_FORTREE_NULL_BASE_B1F, 1, 38, 4);
}

TEST("Neo Null HQ transition selects only the opposite gender rival")
{
    u8 originalGender = gSaveBlock2Ptr->playerGender;
    ClearNullFlags();
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_MOSSDEEP_CITY_RANGER_BASE_2F), MAP_NUM(MAP_MOSSDEEP_CITY_RANGER_BASE_2F));
    RunOnTransitionMapScript();
    EXPECT(FlagGet(FLAG_TEMP_1));
    EXPECT(FlagGet(FLAG_TEMP_2));
    EXPECT(FlagGet(FLAG_TEMP_3));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 0);

    FlagSet(FLAG_NEO_NULL_BIRCH_RESCUED);
    gSaveBlock2Ptr->playerGender = MALE;
    RunOnTransitionMapScript();
    EXPECT(!FlagGet(FLAG_TEMP_1));
    EXPECT(FlagGet(FLAG_TEMP_2));
    EXPECT(!FlagGet(FLAG_TEMP_3));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 1);
    gSaveBlock2Ptr->playerGender = FEMALE;
    RunOnTransitionMapScript();
    EXPECT(!FlagGet(FLAG_TEMP_1));
    EXPECT(!FlagGet(FLAG_TEMP_2));
    EXPECT(FlagGet(FLAG_TEMP_3));

    FlagSet(FLAG_NEO_NULL_DEBRIEF_DONE);
    RunOnTransitionMapScript();
    EXPECT(FlagGet(FLAG_TEMP_1));
    EXPECT(FlagGet(FLAG_TEMP_2));
    EXPECT(FlagGet(FLAG_TEMP_3));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 0);
    gSaveBlock2Ptr->playerGender = originalGender;
    ClearNullFlags();
}
#endif


#if !IS_FRLG
TEST("Neo Null B1F discards stale saved viewport and restores persistent gates")
{
    ClearNullFlags();
    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_FORTREE_NULL_BASE_B1F), MAP_NUM(MAP_FORTREE_NULL_BASE_B1F), 0);
    WarpIntoMap();
    LoadNullMap(MAP_FORTREE_NULL_BASE_B1F);
    FlagSet(FLAG_NEO_NULL_B1F_BLUE);
    FlagSet(FLAG_NEO_NULL_B1F_GREEN);
    FlagSet(FLAG_NEO_NULL_B1F_KEY);
    FlagSet(FLAG_NEO_NULL_B1F_DOOR);
    FlagSet(FLAG_NEO_NULL_B1F_WAVE1);
    FlagSet(FLAG_NEO_NULL_B1F_WAVE2);
    for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->mapView); i++)
        gSaveBlock1Ptr->mapView[i] = 0x3C00;
    InitMapFromSavedGame();
    EXPECT(!Blocked(23, 36));
    EXPECT(!Blocked(28, 24));
    EXPECT(!Blocked(30, 5));
    EXPECT(!Blocked(38, 4));
    EXPECT_EQ(Behavior(38, 4), MB_LADDER);
    EXPECT_EQ(gSaveBlock1Ptr->mapView[0], 0);
    ClearNullFlags();
}

TEST("Neo retired Route103 cast stays hidden on map reload")
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_ROUTE103), MAP_NUM(MAP_ROUTE103));
    FlagClear(FLAG_HIDE_ROUTE_103_RIVAL);
    FlagClear(FLAG_HIDE_ROUTE_103_BIRCH);
    InitMap();
    EXPECT(FlagGet(FLAG_HIDE_ROUTE_103_RIVAL));
    EXPECT(FlagGet(FLAG_HIDE_ROUTE_103_BIRCH));
}
#endif

#if !IS_FRLG
TEST("Neo Dewford escape destination ignores stale saved warp on every floor")
{
    static const u16 maps[] = {
        MAP_GRANITE_CAVE_1F, MAP_GRANITE_CAVE_B1F, MAP_GRANITE_CAVE_B2F,
        MAP_GRANITE_CAVE_B3F, MAP_GRANITE_CAVE_B4F, MAP_GRANITE_CAVE_B5F,
        MAP_GRANITE_CAVE_STEVENS_ROOM, MAP_GRANITE_CAVE_REFUGE_HALL,
        MAP_GRANITE_CAVE_SURVEY_STATION, MAP_GRANITE_CAVE_RESIDENTIAL_ANNEX,
    };
    for (u32 i = 0; i < ARRAY_COUNT(maps); i++)
    {
        SetWarpDestinationToMapWarp(MAP_GROUP(maps[i]), MAP_NUM(maps[i]), 0);
        WarpIntoMap();
        EXPECT(gMapHeader.allowEscaping);
        SetEscapeWarp(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), WARP_ID_NONE, 5, 5);
        SetWarpDestinationToEscapeWarp();
        WarpIntoMap();
        EXPECT_EQ(gSaveBlock1Ptr->location.mapGroup, MAP_GROUP(MAP_ROUTE106));
        EXPECT_EQ(gSaveBlock1Ptr->location.mapNum, MAP_NUM(MAP_ROUTE106));
        EXPECT_EQ(gSaveBlock1Ptr->pos.x, 48);
        EXPECT_EQ(gSaveBlock1Ptr->pos.y, 17);
        const struct MapLayout *layout = gMapHeader.mapLayout;
        EXPECT(layout->width > 48 && layout->height > 17);
        EXPECT_EQ(layout->map[17 * layout->width + 48] & 0xC00, 0);
    }
}

TEST("Neo escape destination retains ordinary cave behavior")
{
    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS), 0);
    WarpIntoMap();
    SetEscapeWarp(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), WARP_ID_NONE, 5, 5);
    SetWarpDestinationToEscapeWarp();
    WarpIntoMap();
    EXPECT_EQ(gSaveBlock1Ptr->location.mapGroup, MAP_GROUP(MAP_ROUTE104));
    EXPECT_EQ(gSaveBlock1Ptr->location.mapNum, MAP_NUM(MAP_ROUTE104));
    EXPECT_EQ(gSaveBlock1Ptr->pos.x, 5);
    EXPECT_EQ(gSaveBlock1Ptr->pos.y, 5);
}
#endif

#if !IS_FRLG
TEST("Neo Littleroot connection requires badge six and preserves retreat")
{
    FlagClear(FLAG_BADGE06_GET);
    LoadNullMap(MAP_ROUTE101);
    EXPECT(!FlagGet(FLAG_TEMP_2)); // both checkpoint rocks visible
    EXPECT(GetMapConnectionAtPos(10 + MAP_OFFSET, gMapHeader.mapLayout->height + MAP_OFFSET) == NULL);
    EXPECT(GetMapConnectionAtPos(11 + MAP_OFFSET, gMapHeader.mapLayout->height + MAP_OFFSET) == NULL);

    FlagSet(FLAG_BADGE06_GET);
    LoadNullMap(MAP_ROUTE101);
    EXPECT(FlagGet(FLAG_TEMP_2));
    const struct MapConnection *south = GetMapConnectionAtPos(10 + MAP_OFFSET, gMapHeader.mapLayout->height + MAP_OFFSET);
    EXPECT(south != NULL);
    EXPECT_EQ(south->mapGroup, MAP_GROUP(MAP_LITTLEROOT_TOWN));
    EXPECT_EQ(south->mapNum, MAP_NUM(MAP_LITTLEROOT_TOWN));

    FlagClear(FLAG_BADGE06_GET);
    LoadNullMap(MAP_LITTLEROOT_TOWN);
    const struct MapConnection *north = GetMapConnectionAtPos(10 + MAP_OFFSET, MAP_OFFSET - 1);
    EXPECT(north != NULL);
    EXPECT_EQ(north->mapGroup, MAP_GROUP(MAP_ROUTE101));
    EXPECT_EQ(north->mapNum, MAP_NUM(MAP_ROUTE101));
}

TEST("Neo Littleroot saved map clears stale viewport and hides legacy cast")
{
    SetWarpDestination(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN), WARP_ID_NONE, 10, 1);
    WarpIntoMap();
    LoadNullMap(MAP_LITTLEROOT_TOWN);
    FlagClear(FLAG_TEMP_1);
    for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->mapView); i++)
        gSaveBlock1Ptr->mapView[i] = 0x3C00;
    InitMapFromSavedGame();
    EXPECT(FlagGet(FLAG_TEMP_1));
    EXPECT_EQ(gSaveBlock1Ptr->mapView[0], 0);
    EXPECT_EQ(gSaveBlock1Ptr->location.mapGroup, MAP_GROUP(MAP_LITTLEROOT_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->location.mapNum, MAP_NUM(MAP_LITTLEROOT_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->pos.x, 10);
    EXPECT_EQ(gSaveBlock1Ptr->pos.y, 1);
}
#endif

#if !IS_FRLG
TEST("Neo saved object script repair respects native object count")
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_RELICREST_POKEMON_CENTER), MAP_NUM(MAP_RELICREST_POKEMON_CENTER));
    EXPECT_EQ(gMapHeader.events->objectEventCount, 1);
    const u8 *script = gMapHeader.events->objectEvents[0].script;
    EXPECT(script != NULL);
    LoadObjEventTemplatesFromHeader();
    gSaveBlock1Ptr->objectEventTemplates[0].x = 4;
    gSaveBlock1Ptr->objectEventTemplates[0].script = NULL;
    for (u32 i = 1; i < ARRAY_COUNT(gSaveBlock1Ptr->objectEventTemplates); i++)
        gSaveBlock1Ptr->objectEventTemplates[i].script = script;
    LoadSaveblockObjEventScripts();
    EXPECT(gSaveBlock1Ptr->objectEventTemplates[0].script == script);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].x, 4);
    for (u32 i = 1; i < ARRAY_COUNT(gSaveBlock1Ptr->objectEventTemplates); i++)
        EXPECT(gSaveBlock1Ptr->objectEventTemplates[i].script == NULL);
}

TEST("Neo Null saved patrol metadata updates without moving saved actors")
{
    static const u16 maps[] = {MAP_FORTREE_NULL_BASE_B1F, MAP_FORTREE_NULL_BASE_B2F};
    for (u32 floor = 0; floor < ARRAY_COUNT(maps); floor++)
    {
        SetWarpDestinationToMapWarp(MAP_GROUP(maps[floor]), MAP_NUM(maps[floor]), 0);
        WarpIntoMap();
        LoadNullMap(maps[floor]);
        u32 count = floor == 0 ? 3 : 2;
        for (u32 i = 0; i < count; i++)
        {
            struct ObjectEventTemplate *obj = &gSaveBlock1Ptr->objectEventTemplates[i];
            obj->movementType = 0;
            obj->movementRangeY = 0;
            obj->trainerType = 0;
            obj->trainerRange_berryTreeId = 0;
        }
        s16 savedX = gSaveBlock1Ptr->objectEventTemplates[0].x;
        s16 savedY = gSaveBlock1Ptr->objectEventTemplates[0].y;
        u8 otherMovement = gSaveBlock1Ptr->objectEventTemplates[count].movementType;
        LoadSaveblockObjEventScripts();
        for (u32 i = 0; i < count; i++)
        {
            const struct ObjectEventTemplate *src = &gMapHeader.events->objectEvents[i];
            const struct ObjectEventTemplate *dst = &gSaveBlock1Ptr->objectEventTemplates[i];
            EXPECT_EQ(dst->movementType, src->movementType);
            EXPECT_EQ((u32)dst->movementRangeY, (u32)src->movementRangeY);
            EXPECT_EQ(dst->trainerType, src->trainerType);
            EXPECT_EQ(dst->trainerRange_berryTreeId, 3);
        }
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].x, savedX);
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].y, savedY);
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[count].movementType, otherMovement);
    }
}

TEST("Neo saved object script repair handles maps without objects")
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_RELICREST_POKEMON_CENTER), MAP_NUM(MAP_RELICREST_POKEMON_CENTER));
    const u8 *script = gMapHeader.events->objectEvents[0].script;
    EXPECT(script != NULL);
    for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->objectEventTemplates); i++)
        gSaveBlock1Ptr->objectEventTemplates[i].script = script;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_UNDERWATER_ROUTE126), MAP_NUM(MAP_UNDERWATER_ROUTE126));
    EXPECT_EQ(gMapHeader.events->objectEventCount, 0);
    EXPECT(gMapHeader.events->objectEvents == NULL);
    LoadSaveblockObjEventScripts();
    for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->objectEventTemplates); i++)
        EXPECT(gSaveBlock1Ptr->objectEventTemplates[i].script == NULL);
}
#endif

#if !IS_FRLG
// Inspect actual compiled map connections at their border, not just script text.
static bool32 NeoHasBorderConnection(u16 fromMap, u16 toMap, enum Connection direction)
{
    LoadNullMap(fromMap);
    s32 width = gMapHeader.mapLayout->width;
    s32 height = gMapHeader.mapLayout->height;
    s32 length = (direction == CONNECTION_NORTH || direction == CONNECTION_SOUTH) ? width : height;
    for (s32 i = 0; i < length; i++)
    {
        s32 x = direction == CONNECTION_WEST ? MAP_OFFSET - 1 :
                direction == CONNECTION_EAST ? width + MAP_OFFSET : i + MAP_OFFSET;
        s32 y = direction == CONNECTION_NORTH ? MAP_OFFSET - 1 :
                direction == CONNECTION_SOUTH ? height + MAP_OFFSET : i + MAP_OFFSET;
        const struct MapConnection *c = GetMapConnectionAtPos(x, y);
        if (c && c->mapGroup == MAP_GROUP(toMap) && c->mapNum == MAP_NUM(toMap))
            return TRUE;
    }
    return FALSE;
}

TEST("Neo eastern map boundaries require badge six and retain inland retreat")
{
    FlagClear(FLAG_BADGE05_GET);
    FlagClear(FLAG_BADGE06_GET);
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE119, MAP_FORTREE_CITY, CONNECTION_EAST));
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE123, MAP_ROUTE122, CONNECTION_NORTH));
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE124, MAP_LILYCOVE_CITY, CONNECTION_WEST));
    FlagSet(FLAG_BADGE05_GET);
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE119, MAP_FORTREE_CITY, CONNECTION_EAST));
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE123, MAP_ROUTE122, CONNECTION_NORTH));
    EXPECT(!NeoHasBorderConnection(MAP_ROUTE121, MAP_LILYCOVE_CITY, CONNECTION_EAST));
    EXPECT(NeoHasBorderConnection(MAP_FORTREE_CITY, MAP_ROUTE119, CONNECTION_WEST));
    EXPECT(NeoHasBorderConnection(MAP_ROUTE122, MAP_ROUTE123, CONNECTION_SOUTH));
    EXPECT(NeoHasBorderConnection(MAP_LILYCOVE_CITY, MAP_ROUTE121, CONNECTION_WEST));
    FlagSet(FLAG_BADGE06_GET);
    EXPECT(NeoHasBorderConnection(MAP_ROUTE119, MAP_FORTREE_CITY, CONNECTION_EAST));
    EXPECT(NeoHasBorderConnection(MAP_ROUTE123, MAP_ROUTE122, CONNECTION_NORTH));
    EXPECT(NeoHasBorderConnection(MAP_ROUTE124, MAP_LILYCOVE_CITY, CONNECTION_WEST));
    EXPECT(NeoHasBorderConnection(MAP_ROUTE121, MAP_LILYCOVE_CITY, CONNECTION_EAST));
    FlagClear(FLAG_BADGE06_GET);
    FlagClear(FLAG_BADGE05_GET);
}

TEST("Neo Weather Institute remains a quiet research stop without awarding victories")
{
    FlagClear(FLAG_HIDE_ROUTE_119_TEAM_AQUA);
    FlagClear(FLAG_RECEIVED_CASTFORM);
    VarSet(VAR_WEATHER_INSTITUTE_STATE, 0);
    LoadNullMap(MAP_ROUTE119_WEATHER_INSTITUTE_1F);
    EXPECT(FlagGet(FLAG_HIDE_ROUTE_119_TEAM_AQUA));
    EXPECT(!FlagGet(FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS));
    EXPECT(!FlagGet(FLAG_RECEIVED_CASTFORM));
    EXPECT_EQ(VarGet(VAR_WEATHER_INSTITUTE_STATE), 0);
    LoadNullMap(MAP_ROUTE119_WEATHER_INSTITUTE_2F);
    EXPECT(FlagGet(FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M));
    EXPECT(!FlagGet(FLAG_RECEIVED_CASTFORM));
    EXPECT_EQ(VarGet(VAR_WEATHER_INSTITUTE_STATE), 0);
}
#endif

#if !IS_FRLG
TEST("Neo Route118 both bridge lanes retain elevation three and clear landings")
{
    LoadNullMap(MAP_ROUTE118);
    bool32 foundDalton = FALSE;
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *obj = &gMapHeader.events->objectEvents[i];
        EXPECT(!((obj->y == 7 || obj->y == 8) && obj->x >= 13 && obj->x <= 35));
        if (obj->x == 17 && obj->y == 11)
        {
            foundDalton = TRUE;
            EXPECT_EQ(obj->trainerRange_berryTreeId, 2);
        }
    }
    EXPECT(foundDalton);
    EXPECT(!MapGridIsNeoRoute118DeckAt(12 + MAP_OFFSET, 8 + MAP_OFFSET));
    for (s32 x = 19; x <= 27; x++)
    {
        EXPECT_EQ(MapGridGetMetatileIdAt(x + MAP_OFFSET, 6 + MAP_OFFSET), 0x2F2);
        EXPECT_EQ(MapGridGetMetatileLayerTypeAt(x + MAP_OFFSET, 6 + MAP_OFFSET), METATILE_LAYER_TYPE_COVERED);
    }
    for (s32 y = 7; y <= 8; y++)
    {
        for (s32 x = 12; x <= 38; x++)
        {
            EXPECT(!Blocked(x, y));
            EXPECT_EQ(MapGridGetElevationAt(x + MAP_OFFSET, y + MAP_OFFSET), 3);
        }
        for (s32 x = 13; x <= 35; x++)
        {
            EXPECT_EQ(Behavior(x, y), MB_BRIDGE_OVER_OCEAN);
            EXPECT(MapGridIsNeoRoute118DeckAt(x + MAP_OFFSET, y + MAP_OFFSET));
            EXPECT_EQ(MapGridGetMetatileLayerTypeAt(x + MAP_OFFSET, y + MAP_OFFSET), METATILE_LAYER_TYPE_COVERED);
            u32 id = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);
            const u16 *tiles = gMapHeader.mapLayout->secondaryTileset->metatiles
                + (id - GetNumMetatilesInPrimary(gMapHeader.mapLayout)) * 8;
            for (u32 i = 0; i < 4; i++)
                EXPECT_EQ(tiles[i], tiles[i + 4]);
        }
    }
}
#endif

#if !IS_FRLG
TEST("Neo Dewford residential partitions preserve clear ladders and passages")
{
    LoadNullMap(MAP_GRANITE_CAVE_RESIDENTIAL_ANNEX);
    EXPECT(Blocked(3, 6));
    EXPECT(Blocked(17, 7));
    EXPECT(!Blocked(5, 6));
    EXPECT(!Blocked(14, 7));
    EXPECT(!Blocked(10, 12));
    EXPECT_EQ(Behavior(10, 12), MB_LADDER);
    LoadNullMap(MAP_GRANITE_CAVE_REFUGE_HALL);
    EXPECT(Blocked(3, 8));
    EXPECT(!Blocked(9, 8));
    EXPECT(!Blocked(9, 10));
    EXPECT(!Blocked(16, 6));
    EXPECT(!Blocked(9, 7));
}
TEST("Neo Route109 Briney dry causeway preserves boat water")
{
    LoadNullMap(MAP_ROUTE109);
    for (s32 y = 0; y <= 25; y++)
        for (s32 x = 20; x <= 22; x++)
        {
            EXPECT(!Blocked(x, y));
            EXPECT_EQ(MapGridGetElevationAt(x + MAP_OFFSET, y + MAP_OFFSET), 3);
        }
    EXPECT_EQ(MapGridGetElevationAt(21 + MAP_OFFSET, 26 + MAP_OFFSET), 1);
    // Former beach is real ocean, not an elevation-three shallow-water floor.
    EXPECT_EQ(Behavior(15, 20), MB_OCEAN_WATER);
    EXPECT_EQ(MapGridGetElevationAt(15 + MAP_OFFSET, 20 + MAP_OFFSET), 1);
    EXPECT_EQ(Behavior(28, 20), MB_OCEAN_WATER);
    EXPECT(!Blocked(12, 9));
    EXPECT(!Blocked(26, 9));
    EXPECT(!Blocked(17, 9));
}
#endif

#if !IS_FRLG
TEST("Neo Vs Seeker appended slots preserve legacy Match Call indices")
{
    EXPECT_EQ(REMATCH_TABLE_ENTRIES, 78);
    EXPECT_EQ(REMATCH_VS_DAISY, 79);
    EXPECT_EQ(REMATCH_VS_ANDREW, 80);
    EXPECT_EQ(FirstBattleTrainerIdToRematchTableId(gRematchTable, TRAINER_DAISY), REMATCH_VS_DAISY);
    EXPECT_EQ(TrainerIdToRematchTableId(gRematchTable, TRAINER_ANDREW), REMATCH_VS_ANDREW);
    EXPECT_EQ(GetRematchIdxByTrainerIdx(TRAINER_DAISY), -1);
    EXPECT_EQ(GetRematchIdxByTrainerIdx(TRAINER_ANDREW), -1);
    EXPECT(!IS_VS_SEEKER_REMATCH(REMATCH_WALLY_VR));
    EXPECT(!IS_VS_SEEKER_REMATCH(REMATCH_SIDNEY));
    EXPECT(!IS_VS_SEEKER_REMATCH(REMATCH_TABLE_ENTRIES));
    EXPECT_EQ(FirstBattleTrainerIdToRematchTableId(gRematchTable, TRAINER_NONE), -1);
    FlagClear(FLAG_BADGE03_GET);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_DAISY), TRAINER_NONE);
    EXPECT(!ShouldTryRematchBattleForTrainerId(TRAINER_DAISY));
}
#endif

#if !IS_FRLG
TEST("Neo Route117 all advanced trainers have distinct rematch slots")
{
    static const u16 trainers[] = {TRAINER_DYLAN_2, TRAINER_LYDIA_2, TRAINER_ISAAC_2, TRAINER_MARIA_2, TRAINER_ANNA_AND_MEG_2, TRAINER_DYLAN_3, TRAINER_MARIA_3, TRAINER_LYDIA_3, TRAINER_ISAAC_3, TRAINER_ANNA_AND_MEG_3, TRAINER_DYLAN_4, TRAINER_MARIA_4};
    for (u32 i = 0; i < ARRAY_COUNT(trainers); i++)
    {
        s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, trainers[i]);
        EXPECT(IS_VS_SEEKER_REMATCH(slot));
        EXPECT_EQ(gRematchTable[slot].mapGroup, MAP_GROUP(MAP_ROUTE117));
        EXPECT_EQ(gRematchTable[slot].mapNum, MAP_NUM(MAP_ROUTE117));
        for (u32 j = 0; j < i; j++)
            EXPECT(slot != FirstBattleTrainerIdToRematchTableId(gRematchTable, trainers[j]));
        if (i >= 5)
            EXPECT_EQ(GetRematchIdxByTrainerIdx(trainers[i]), -1);
    }
    EXPECT_EQ(REMATCH_VS_ROUTE117_DEREK, 81);
    EXPECT_EQ(REMATCH_VS_ROUTE117_TESS, 87);
    FlagSet(FLAG_BADGE03_GET);
    FlagClear(FLAG_BADGE05_GET);
    SetTrainerFlag(TRAINER_DYLAN_2);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_DYLAN_2), TRAINER_DYLAN_2);
    FlagSet(FLAG_BADGE05_GET);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_DYLAN_2), TRAINER_DYLAN_5);
    ClearTrainerFlag(TRAINER_DYLAN_2);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_DYLAN_2), TRAINER_NONE);
}
#endif

#if !IS_FRLG && FREE_MATCH_CALL == FALSE
TEST("Neo Vs Seeker charge and expiry clear ordinary rematch readiness")
{
    LoadNullMap(MAP_ROUTE117);
    SetBagItemsPointers();
    ClearBag();
    FlagSet(FLAG_BADGE03_GET);
    FlagClear(FLAG_BADGE05_GET);
    FlagClear(FLAG_NEO_VS_SEEKER_CHARGING);
    SetTrainerFlag(TRAINER_MARIA_4);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_MARIA_4), TRAINER_NONE);
    EXPECT(AddBagItem(ITEM_VS_SEEKER, 1));
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_MARIA_4), TRAINER_MARIA_4);
    gSaveBlock1Ptr->trainerRematches[REMATCH_VS_ROUTE117_TESS] = 1;
    EXPECT(!ShouldTryRematchBattleForTrainerId(TRAINER_MARIA_4));
    FlagSet(FLAG_NEO_VS_SEEKER_CHARGING);
    EXPECT(ShouldTryRematchBattleForTrainerId(TRAINER_MARIA_4));
    gSaveBlock1Ptr->trainerRematchStepCounter = 0;
    for (u32 i = 1; i < VSSEEKER_RECHARGE_STEPS; i++)
        EXPECT(!UpdateVsSeekerStepCounter());
    EXPECT(UpdateVsSeekerStepCounter());
    EXPECT(!FlagGet(FLAG_NEO_VS_SEEKER_CHARGING));
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematches[REMATCH_VS_ROUTE117_TESS], 0);
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, VSSEEKER_RECHARGE_STEPS);
    EXPECT(!ShouldTryRematchBattleForTrainerId(TRAINER_MARIA_4));
    FlagSet(FLAG_NEO_VS_SEEKER_CHARGING);
    gSaveBlock1Ptr->trainerRematches[REMATCH_VS_ROUTE117_TESS] = 1;
    MapResetTrainerRematches(MAP_GROUP(MAP_ROUTE103), MAP_NUM(MAP_ROUTE103));
    EXPECT(!FlagGet(FLAG_NEO_VS_SEEKER_CHARGING));
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematches[REMATCH_VS_ROUTE117_TESS], 0);
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, VSSEEKER_RECHARGE_STEPS);
    ClearTrainerFlag(TRAINER_MARIA_4);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_MARIA_4), TRAINER_NONE);
}
TEST("Neo Route103 and Route110 ordinary rematch indices remain save bounded")
{
    static const u16 trainers[] = {TRAINER_RHETT, TRAINER_MARCOS, TRAINER_ISABELLE, TRAINER_PETE, TRAINER_EDWARD, TRAINER_JACLYN, TRAINER_DALE, TRAINER_TIMMY, TRAINER_KALEB, TRAINER_JOSEPH};
    EXPECT_EQ(REMATCH_VS_ROUTE103_RHETT, 88);
    EXPECT_EQ(REMATCH_VS_ROUTE110_JOSEPH, 97);
    EXPECT_EQ(REMATCH_TRANSIENT_START, 98);
    EXPECT_EQ(REMATCH_TOTAL_ENTRIES, 219);
    EXPECT_EQ(ARRAY_COUNT(gSaveBlock1Ptr->trainerRematches), 100);
    for (u32 i = 0; i < ARRAY_COUNT(trainers); i++)
    {
        s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, trainers[i]);
        EXPECT_EQ(slot, 88 + i);
        EXPECT_EQ(TrainerIdToRematchTableId(gRematchTable, trainers[i]), slot);
        EXPECT_EQ(GetRematchIdxByTrainerIdx(trainers[i]), -1);
        EXPECT_EQ(gRematchTable[slot].trainerIds[1], trainers[i]);
        EXPECT_EQ(gRematchTable[slot].mapNum, i < 4 ? MAP_NUM(MAP_ROUTE103) : MAP_NUM(MAP_ROUTE110));
    }
}
#endif

#if !IS_FRLG && FREE_MATCH_CALL == FALSE
TEST("Neo overflow Vs Seeker readiness preserves all legacy SRAM indices")
{
    LoadNullMap(MAP_ROUTE116);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE116);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE116);
    SetBagItemsPointers();
    ClearBag();
    EXPECT(AddBagItem(ITEM_VS_SEEKER, 1));
    FlagSet(FLAG_BADGE03_GET);
    FlagSet(FLAG_NEO_VS_SEEKER_CHARGING);
    SetTrainerFlag(TRAINER_JOEY);
    SetTrainerFlag(TRAINER_JOSE);
    u8 saved[100];
    for (u32 i = 0; i < ARRAY_COUNT(saved); i++)
        saved[i] = gSaveBlock1Ptr->trainerRematches[i];
    gSaveBlock1Ptr->trainerRematches[98] = 0xA5;
    gSaveBlock1Ptr->trainerRematches[99] = 0x5A;
    saved[98] = 0xA5;
    saved[99] = 0x5A;
    VsSeekerResetTransientOnContinue();
    EXPECT_EQ(REMATCH_VS_ROUTE102_RICK, 98);
    EXPECT_EQ(REMATCH_VS_ROUTE118_DEANDRE, 115);
    EXPECT_EQ(GetRematchIdxByTrainerIdx(TRAINER_JOEY), -1);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_JOEY), TRAINER_JOEY);
    EXPECT(!ShouldTryRematchBattleForTrainerId(TRAINER_JOEY));
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE116_JOEY, TRUE);
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE116_JOSE, TRUE);
    EXPECT(ShouldTryRematchBattleForTrainerId(TRAINER_JOEY));
    EXPECT(ShouldTryRematchBattleForTrainerId(TRAINER_JOSE));
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE116_JOEY, FALSE);
    EXPECT(!ShouldTryRematchBattleForTrainerId(TRAINER_JOEY));
    EXPECT(ShouldTryRematchBattleForTrainerId(TRAINER_JOSE));
    VsSeekerSetRematchReady(-1, TRUE);
    VsSeekerSetRematchReady(REMATCH_TOTAL_ENTRIES, TRUE);
    VsSeekerSetRematchReady(REMATCH_WALLY_VR, TRUE);
    VsSeekerSetRematchReady(REMATCH_TABLE_ENTRIES, TRUE);
    EXPECT(!VsSeekerGetRematchReady(REMATCH_WALLY_VR));
    EXPECT(!VsSeekerGetRematchReady(REMATCH_TABLE_ENTRIES));
    EXPECT(!VsSeekerGetRematchReady(REMATCH_TOTAL_ENTRIES));
    for (u32 i = 0; i < ARRAY_COUNT(saved); i++)
        EXPECT_EQ(gSaveBlock1Ptr->trainerRematches[i], saved[i]);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE118);
    EXPECT(!VsSeekerGetRematchReady(REMATCH_VS_ROUTE116_JOSE));
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE116);
    VsSeekerResetTransientOnContinue();
    EXPECT(!VsSeekerGetRematchReady(REMATCH_VS_ROUTE116_JOSE));
    EXPECT(HasTrainerBeenFought(TRAINER_JOSE));
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE116_JOEY, TRUE);
    gSaveBlock1Ptr->trainerRematchStepCounter = (VSSEEKER_RECHARGE_STEPS - 1) << 8;
    EXPECT(UpdateVsSeekerStepCounter());
    EXPECT(!VsSeekerGetRematchReady(REMATCH_VS_ROUTE116_JOEY));
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematches[98], 0xA5);
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematches[99], 0x5A);
    FlagSet(FLAG_NEO_VS_SEEKER_CHARGING);
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE116_JOSE, TRUE);
    MapResetTrainerRematches(MAP_GROUP(MAP_ROUTE118), MAP_NUM(MAP_ROUTE118));
    EXPECT(!VsSeekerGetRematchReady(REMATCH_VS_ROUTE116_JOSE));
    EXPECT(HasTrainerBeenFought(TRAINER_JOSE));
}
#endif

#if !IS_FRLG && FREE_MATCH_CALL == FALSE
TEST("Neo southwestern ordinary route rematches share identities only within intended pairs")
{
    static const u16 trainers[] = {TRAINER_VIRGIL, TRAINER_PRESTON, TRAINER_IVAN, TRAINER_GINA_AND_MIA_1, TRAINER_BILLY, TRAINER_DARIAN, TRAINER_LUIS, TRAINER_DOMINIK, TRAINER_BEVERLY, TRAINER_IMANI, TRAINER_FOSTER, TRAINER_JOSUE, TRAINER_DOUGLAS, TRAINER_KYLA, TRAINER_DARRIN, TRAINER_DENISE, TRAINER_BETH, TRAINER_LISA_AND_RAY, TRAINER_CAMRON, TRAINER_JEROME, TRAINER_TARA, TRAINER_MATTHEW, TRAINER_MISSY, TRAINER_CAROLINA, TRAINER_DAVID, TRAINER_ALICE, TRAINER_HUEY, TRAINER_EDMOND, TRAINER_GWEN, TRAINER_AUSTINA, TRAINER_CARTER, TRAINER_MEL_AND_PAUL, TRAINER_HAILEY, TRAINER_CHANDLER, TRAINER_ELIJAH};
    static const u16 maps[] = {MAP_ROUTE101, MAP_ROUTE101, MAP_ROUTE104, MAP_ROUTE104, MAP_ROUTE104, MAP_ROUTE104, MAP_ROUTE105, MAP_ROUTE105, MAP_ROUTE105, MAP_ROUTE105, MAP_ROUTE105, MAP_ROUTE105, MAP_ROUTE106, MAP_ROUTE106, MAP_ROUTE107, MAP_ROUTE107, MAP_ROUTE107, MAP_ROUTE107, MAP_ROUTE107, MAP_ROUTE108, MAP_ROUTE108, MAP_ROUTE108, MAP_ROUTE108, MAP_ROUTE108, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109, MAP_ROUTE109};
    for (u32 i = 0; i < ARRAY_COUNT(trainers); i++)
    {
        s32 slot = FirstBattleTrainerIdToRematchTableId(gRematchTable, trainers[i]);
        EXPECT_EQ(slot, 116 + i);
        EXPECT_EQ(TrainerIdToRematchTableId(gRematchTable, trainers[i]), slot);
        EXPECT_EQ(gRematchTable[slot].mapGroup, MAP_GROUP(maps[i]));
        EXPECT_EQ(gRematchTable[slot].mapNum, MAP_NUM(maps[i]));
        EXPECT_EQ(GetRematchIdxByTrainerIdx(trainers[i]), -1);
        EXPECT_EQ(gRematchTable[slot].trainerIds[1], trainers[i]);
    }
}
#endif

#if !IS_FRLG && FREE_MATCH_CALL == FALSE
TEST("Neo all transient ordinary route rematches retain unique trainer identities")
{
    EXPECT_EQ(REMATCH_TRANSIENT_START, 98);
    EXPECT_EQ(REMATCH_VS_ROUTE111_HEIDI, 151);
    EXPECT_EQ(REMATCH_VS_ROUTE120_CALLIE, 218);
    EXPECT_EQ(REMATCH_TOTAL_ENTRIES, 219);
    EXPECT_EQ(ARRAY_COUNT(gSaveBlock1Ptr->trainerRematches), 100);
    for (u32 i = REMATCH_TRANSIENT_START; i < REMATCH_TOTAL_ENTRIES; i++)
    {
        u16 trainer = gRematchTable[i].trainerIds[0];
        EXPECT(trainer != TRAINER_NONE);
        EXPECT_EQ(FirstBattleTrainerIdToRematchTableId(gRematchTable, trainer), i);
        EXPECT_EQ(TrainerIdToRematchTableId(gRematchTable, trainer), i);
        EXPECT_EQ(gRematchTable[i].trainerIds[1], trainer);
        EXPECT_EQ(GetRematchIdxByTrainerIdx(trainer), -1);
    }
    EXPECT_EQ(FirstBattleTrainerIdToRematchTableId(gRematchTable, TRAINER_FABIAN), -1);
    EXPECT_EQ(FirstBattleTrainerIdToRematchTableId(gRematchTable, TRAINER_LEONEL), -1);
    LoadNullMap(MAP_ROUTE120);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE120);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE120);
    FlagSet(FLAG_NEO_VS_SEEKER_CHARGING);
    VsSeekerSetRematchReady(REMATCH_VS_ROUTE120_CALLIE, TRUE);
    EXPECT(VsSeekerGetRematchReady(REMATCH_VS_ROUTE120_CALLIE));
    EXPECT(!VsSeekerGetRematchReady(REMATCH_TOTAL_ENTRIES));
    VsSeekerResetTransientOnContinue();
    EXPECT(!VsSeekerGetRematchReady(REMATCH_VS_ROUTE120_CALLIE));
}
#endif

#if !IS_FRLG
TEST("Neo custom Mega stone IDs append without changing existing held item ABI")
{
    EXPECT_EQ(ITEM_LUCARIONITE, 334);
    EXPECT_EQ(ITEM_GLIMMORANITE, 873);
    EXPECT_EQ(ITEM_GRIMYENITE, 874);
    EXPECT_EQ(ITEM_BRELOOMITE, 875);
    EXPECT_EQ(ITEM_WALREINITE, 876);
    EXPECT(ITEM_WALREINITE < 1024); // saved Pokemon held-item bitfield
    const enum Item stones[] = {ITEM_GRIMYENITE, ITEM_BRELOOMITE, ITEM_WALREINITE};
    for (u32 i = 0; i < ARRAY_COUNT(stones); i++)
    {
        EXPECT_EQ(GetItemHoldEffect(stones[i]), HOLD_EFFECT_MEGA_STONE);
        EXPECT_EQ(GetItemPocket(stones[i]), POCKET_ITEMS);
        EXPECT_EQ(GetItemPrice(stones[i]), 0);
        EXPECT_EQ(GetItemFlingPower(stones[i]), 80);
    }
}
#endif
