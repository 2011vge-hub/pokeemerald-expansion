# E6 — Return to Dewford / seventh badge
Post-Wally design only. Sources: E5 at aa64956cbad3c5798921562d4663ebc6b1769312 (blob 5b66c6b3723fe8ac79fcbe739209c06caa1f841f); encounter expansion E4/F1 on storyboarding (blob 51250b9f044824cec06e9a0bb0aefb775d48aab2); data/maps/DewfordTown_Gym/scripts.inc on neo-emerald/build-26-production-sprint (blob c217e170916f2c90ad7814af5d15ce9e9553ee2c). Branch ancestry, asset library and consolidated continuity not reverified in this run.
## Guarded runtime handoff
Only apply after fetching current blob and reconciling newer edits. Existing Brawly dispatcher checks VAR_NEO_CH3_STEP=9 and FLAG_NEO_C4_BRIEF before six badge checks. Preserve that early survey interaction. Do not add Birch rescue as a gym prerequisite. Preserve TRAINER_BRAWLY_1 and existing party, six badge checks, badge 7, gym defeated and Bulk Up flags. Approved roster includes Kommo-o, Lucario, Hariyama, Urshifu; level range 65–70. Do not replace party or AI without verifying existing data. Retain gym lighting puzzle and all reciprocal exits.
In DewfordTown_Gym_EventScript_BrawlyDefeated remove only the obsolete addvar VAR_PETALBURG_GYM_STATE, 1 and call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle. Audit Common_EventScript_SetGymTrainers with VAR_0x8008=2 and Roxanne call scheduling before deciding whether to retire; do not change globally. Keep reward callback on win only. GiveBulkUp and GiveBulkUp2 already check bag result; ensure pending TM recovery precedes optional rematch dispatch after victory, with no duplicate grant. Do not clear existing flags or trainer defeat state on import.
## Native text replacement draft (replace existing labels, not append)
```asm
DewfordTown_Gym_NeoNotReadyText:
    .string "BRAWLY: You are not ready yet.\p"
    .string "Earn six BADGES and grow\n"
    .string "stronger. Then come back!$"
DewfordTown_Gym_Text_BrawlyIntro:
    .string "BRAWLY: So you've returned.\p"
    .string "The sea taught me patience.\n"
    .string "These caves taught me endurance.\p"
    .string "Show me what you've learned!$"
DewfordTown_Gym_Text_BrawlyDefeat:
    .string "You've earned this, RANGER.\n"
    .string "Take the KNUCKLE BADGE!$"
DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis:
    .string "Seven BADGES. You've come far.\p"
    .string "Take this TECHNICAL MACHINE,\n"
    .string "and keep training.$"
DewfordTown_Gym_Text_BrawlyPostBattle:
    .string "Speak with the RANGERS before\n"
    .string "heading into deeper waters.$"
```
## Return and equipment state contract
Repeatable Field Log: fewer than six badges -> continue badge journey; six and no seventh -> challenge Brawly; seventh and no underwater gear -> consult Rangers; gear ready -> underwater survey briefing. Birch testimony remains a separate story state; no public spoilers. Existing equipment/rank symbols UNKNOWN, resolve from runtime before implementation. Rank 5 eligibility and underwater gear must not require each other circularly; use existing grant mechanism, check ownership and allow retries if delivery fails. No HM dependency. B6 remains sealed. Community NPCs acknowledge prior rescue only if existing rescue completion state is set. Do not invent new rescue counts or overwrite old flags.
Assets: approved adult Brawly overworld/battle art, underground gym, Ranger equipment icon and accessible Ranger interaction anchor; verify library and map bindings before use. No new numeric IDs.
## Machine-readable acceptance fixture
```json
{
  "tests": [
    {
      "id": "E6-01",
      "given": "0–5 badges",
      "expect": "no Brawly battle; safe exit"
    },
    {
      "id": "E6-02",
      "given": "each of badges 1–6 individually absent",
      "expect": "gate refuses"
    },
    {
      "id": "E6-03",
      "given": "six badges, Birch not rescued",
      "expect": "existing gym eligibility unchanged"
    },
    {
      "id": "E6-04",
      "given": "early survey step 9",
      "expect": "brief once; no early badge"
    },
    {
      "id": "E6-05",
      "given": "Brawly loss",
      "expect": "no badge or TM; retry"
    },
    {
      "id": "E6-06",
      "given": "win with bag space",
      "expect": "badge7 and Bulk Up once"
    },
    {
      "id": "E6-07",
      "given": "win with full bag",
      "expect": "badge7 persists; TM pending"
    },
    {
      "id": "E6-08",
      "given": "pending TM and rematch eligible",
      "expect": "TM recovery reachable first"
    },
    {
      "id": "E6-09",
      "given": "repeat interaction after reward",
      "expect": "no duplicate TM or badge fanfare"
    },
    {
      "id": "E6-10",
      "given": "Wally already defeated",
      "expect": "Petalburg state unchanged by Brawly"
    },
    {
      "id": "E6-11",
      "given": "copied Build25 save",
      "expect": "no new flags inferred or cleared; early route unchanged"
    },
    {
      "id": "E6-12",
      "given": "badge7 without gear",
      "expect": "reachable Ranger handoff; retry safe"
    },
    {
      "id": "E6-13",
      "given": "gear already owned",
      "expect": "no duplicate grant"
    },
    {
      "id": "E6-14",
      "given": "all E6 objectives complete",
      "expect": "B6 remains sealed; legal survey route only"
    }
  ]
}
```
No compile or emulator test performed. Next: F1 underwater survey with actual map and equipment bindings. Immediate Build26 dependency remains Winona legacy badge6 regression, not E6.
