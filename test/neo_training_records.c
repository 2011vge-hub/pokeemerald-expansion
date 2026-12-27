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
#include "test/test.h"
#include "money.h"
#include "pokeblock.h"
#include "safari_zone.h"
#include "wild_encounter.h"
#include "battle_tent.h"
#include "constants/battle_tent.h"
#include "script_menu.h"

#if !IS_FRLG
extern void CallSlateportTentFunction(void);
extern void CallVerdanturfTentFunction(void);
extern void CallFallarborTentFunction(void);

TEST("Neo persistent training prototype excludes the previous prize and counts only successful delivery")
{
    SetBagItemsPointers();
    ClearBag();
    memset(gSaveBlock1Ptr->filler1, 0, sizeof(gSaveBlock1Ptr->filler1));
    for (u32 badge = FLAG_BADGE01_GET; badge <= FLAG_BADGE08_GET; badge++)
        FlagClear(badge);
    VarSet(VAR_NEO_FERRY_DISPATCH, 3);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_NONE;
    for (u16 n = 0; n < 51; n++)
    {
        u16 last = NeoTrainingGetPreviousPrize(NEO_TRAINING_SLATEPORT);
        gSpecialVar_0x8004 = SLATEPORT_TENT_FUNC_SET_RANDOM_PRIZE;
        CallSlateportTentFunction();
        u16 prize = gSaveBlock2Ptr->frontier.slateportTentPrize;
        if (n == 4)
            EXPECT_EQ(prize, ITEM_HP_UP);
        else if (n == 9)
            EXPECT_EQ(prize, ITEM_ZINC);
        else if (n == 24)
            EXPECT_EQ(prize, ITEM_PP_UP);
        else if (n == 49)
            EXPECT_EQ(prize, ITEM_PP_MAX);
        else
            EXPECT(prize == ITEM_FULL_HEAL || prize == ITEM_GREAT_BALL);
        EXPECT(prize != last);
        CallSlateportTentFunction();
        EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, prize);
        EXPECT(NeoClaimSlateportTrainingPrize());
        EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_SLATEPORT), prize);
        EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), n + 1);
        EXPECT(!NeoClaimSlateportTrainingPrize());
        EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), n + 1);
        EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_VERDANTURF), 0);
    }
    // Unknown historical bytes must not be rewritten.
    memset(gSaveBlock1Ptr->filler1, 0xA5, sizeof(gSaveBlock1Ptr->filler1));
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    for (u32 i = 0; i < sizeof(gSaveBlock1Ptr->filler1); i++)
        EXPECT_EQ(gSaveBlock1Ptr->filler1[i], 0xA5);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 0);
    memset(gSaveBlock1Ptr->filler1, 0, sizeof(gSaveBlock1Ptr->filler1));
}

TEST("Neo training milestone survives a full bag and isolates facility records")
{
    SetBagItemsPointers();
    ClearBag();
    memset(gSaveBlock1Ptr->filler1, 0, sizeof(gSaveBlock1Ptr->filler1));
    VarSet(VAR_NEO_FERRY_DISPATCH, 5);
    for (u16 i = 0; i < 4; i++)
    {
        gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
        EXPECT(NeoClaimSlateportTrainingPrize());
    }
    gSpecialVar_0x8004 = SLATEPORT_TENT_FUNC_SET_RANDOM_PRIZE;
    CallSlateportTentFunction();
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_HP_UP);
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(ITEM_HP_UP)];
    for (u32 i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_POTION, 1);
    u16 merit = VarGet(VAR_NEO_RANGER_XP);
    u16 exp = VarGet(VAR_NEO_PARTNER_EXP_PENDING);
    EXPECT(!NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 4);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_SLATEPORT), ITEM_FULL_HEAL);
    EXPECT_EQ(VarGet(VAR_NEO_RANGER_XP), merit);
    EXPECT_EQ(VarGet(VAR_NEO_PARTNER_EXP_PENDING), exp);
    CallSlateportTentFunction();
    EXPECT_EQ(gSaveBlock2Ptr->frontier.slateportTentPrize, ITEM_HP_UP);
    ClearBag();
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 5);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_SLATEPORT), ITEM_HP_UP);
    EXPECT(!NeoClaimSlateportTrainingPrize());

    gSaveBlock2Ptr->frontier.verdanturfTentPrize = ITEM_NEST_BALL;
    gSpecialVar_0x8004 = VERDANTURF_TENT_FUNC_GIVE_PRIZE;
    CallVerdanturfTentFunction();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSaveBlock2Ptr->frontier.fallarborTentPrize = ITEM_HYPER_POTION;
    gSpecialVar_0x8004 = FALLARBOR_TENT_FUNC_GIVE_PRIZE;
    CallFallarborTentFunction();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 5);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_VERDANTURF), 1);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_FALLARBOR), 1);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_LILYCOVE), 0);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_VERDANTURF), ITEM_NEST_BALL);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_FALLARBOR), ITEM_HYPER_POTION);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_LILYCOVE), ITEM_NONE);
}

TEST("Neo training record count saturates and never writes unused storage")
{
    SetBagItemsPointers();
    ClearBag();
    memset(gSaveBlock1Ptr->filler1, 0, sizeof(gSaveBlock1Ptr->filler1));
    VarSet(VAR_NEO_FERRY_DISPATCH, 3);
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_GREAT_BALL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 1);
    // Write a synthetic already-saturated record. The unused tail remains
    // unchanged even when the leading training signature is valid.
    u8 *data = gSaveBlock1Ptr->filler1;
    data[6] = 0xFF;
    data[7] = 0xFF;
    for (u32 i = 20; i < sizeof(gSaveBlock1Ptr->filler1); i++)
        data[i] = 0xA5;
    gSaveBlock2Ptr->frontier.slateportTentPrize = ITEM_FULL_HEAL;
    EXPECT(NeoClaimSlateportTrainingPrize());
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_SLATEPORT), 0xFFFF);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_SLATEPORT), ITEM_FULL_HEAL);
    EXPECT_EQ(NeoTrainingGetCompletions(NEO_TRAINING_FACILITY_COUNT), 0);
    EXPECT_EQ(NeoTrainingGetPreviousPrize(NEO_TRAINING_FACILITY_COUNT), ITEM_NONE);
    for (u32 i = 20; i < sizeof(gSaveBlock1Ptr->filler1); i++)
        EXPECT_EQ(data[i], 0xA5);
    memset(gSaveBlock1Ptr->filler1, 0, sizeof(gSaveBlock1Ptr->filler1));
}

#endif
