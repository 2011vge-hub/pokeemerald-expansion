#ifndef GUARD_BATTLE_TENT_H
#define GUARD_BATTLE_TENT_H

bool8 InSlateportBattleTent(void);
bool8 NeoClaimSlateportTrainingPrize(void);

enum NeoTrainingFacility
{
    NEO_TRAINING_SLATEPORT,
    NEO_TRAINING_VERDANTURF,
    NEO_TRAINING_FALLARBOR,
    NEO_TRAINING_LILYCOVE,
    NEO_TRAINING_FACILITY_COUNT
};
u16 NeoTrainingGetCompletions(u8 facility);
u16 NeoTrainingGetPreviousPrize(u8 facility);

#endif //GUARD_BATTLE_TENT_H
