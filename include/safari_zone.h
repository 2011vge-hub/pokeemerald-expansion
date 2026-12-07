#ifndef GUARD_SAFARI_ZONE_H
#define GUARD_SAFARI_ZONE_H

extern u8 gNumSafariBalls;
extern u16 gSafariZoneStepCounter;

bool32 GetSafariZoneFlag(void);
void SetSafariZoneFlag(void);
void ResetSafariZoneFlag(void);

void EnterSafariMode(void);
void ExitSafariMode(void);

bool8 SafariZoneTakeStep(void);
void SafariZoneRetirePrompt(void);

void CB2_EndSafariBattle(void);

struct Pokeblock *SafariZoneGetActivePokeblock(void);
void SafariZoneActivatePokeblockFeeder(u8 pkblId);

#define NEO_RESERVE_POKEBLOCK_PRICE 100
enum
{
    NEO_RESERVE_BUY_INVALID,
    NEO_RESERVE_BUY_OK,
    NEO_RESERVE_BUY_NO_CASE,
    NEO_RESERVE_BUY_NO_MONEY,
    NEO_RESERVE_BUY_FULL
};
u8 NeoReservePurchasePokeblock(u16 selection);
void NeoReserveBuyPokeblock(void);
#endif // GUARD_SAFARI_ZONE_H
