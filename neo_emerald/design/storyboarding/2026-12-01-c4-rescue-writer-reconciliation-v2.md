# C4 rescue writer reconciliation — integration handoff
Predecessor ff0ed89dd716221dd5148897e7aa167bcdf7ada9 (ferry package retrieved, blob 8df3ddb6a4f02f8daa809805ea824f7534e02d0f). Runtime inspected on neo-emerald/build-26-production-sprint; ancestry/head not independently established. Recheck blobs before applying. Authority: world rebuild blob e1f841820194492ef5a4a8a545e2e83da7d22c02; asset library at neo_emerald/design/ASSET_LIBRARY.md blob ee0391a1c5b56aca7cef7bc19ebb1667fe0350a7. No new canon.
## Findings
- data/event_scripts.s (250c231249235419d4a45a7abdd38ecc4ef476dc) includes data/scripts/neo_dewford_rescue.inc (2cd60dd10bbbff5b2706ebad6496446294ce27e0).
- data/maps/GraniteCave_1F/scripts.inc (16baf5780eda5bcf37d729f16bc15c1b97297dbe): GraniteCave_NeoRefugeSurveyor contains a premature ASSISTANT_SAFE writer, but current SurveyStation object uses DewfordUnderground_SurveyIdle which guards it. Thus reachable bypass not demonstrated. Remove latent writer defensively.
- GraniteCave_SurveyStation/map.json (077484cc39fab8ccbffdbb6da18d2bff478c7e86): scientist (7,4), elevation 3, SurveyIdle. GraniteCave_RefugeHall/map.json (598ab2d131101dd76e58c7fc9033c692c83b74f9): roster (6,6), GraniteCave_NeoRefugeCrew. 1F map (afd107b576b16031af32e822a5fc8af018fefa05) uses Warden directions for both former refuge objects; hall entrance (31,10).
- B5F/map.json (e60f391d5ecf79436b8020ba6a1f48c32962b1e5): assistant (11,7), Rill (19,13), both elevation 3, existing scripts DewfordUnderground_Assistant and DewfordUnderground_Aqua. Return sign (4,1); B4F warp (3,2).
- Shared script already requires worker and courier before Rill battle, but checks TRAINER_GRUNT_UNUSED defeat before those guards. Assistant likewise checks defeat without checking other rescues or existing assistant flag. Verify trainer ID uniqueness globally before integration; no roster changes proposed. Only two assistant writers observed in inspected files, not a global search.
## Exact replacement draft (native script, not compiled)
Replace only GraniteCave_NeoRefugeSurveyor block up to GraniteCave_NeoSurveyReadings (retain latter label/body):
```asm
GraniteCave_NeoRefugeSurveyor::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_C4_BRIEF, GraniteCave_NeoAwait
    goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, GraniteCave_NeoAssistantMissing
GraniteCave_NeoSurveyReadings:
```
Last label is boundary, not duplicate. Existing readings text and flag writer remain; no new flags.
In shared rescue file replace Assistant entry through AssistantSafe label (retain existing success body):
```asm
DewfordUnderground_Assistant::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
    goto_if_set FLAG_NEO_C4_ASSISTANT_SAFE, DewfordUnderground_AssistantSafe
    goto_if_unset FLAG_NEO_C4_WORKER_SAFE, DewfordUnderground_AquaCheckCourier
    goto_if_unset FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_AquaWaitCourier
    goto_if_defeated TRAINER_GRUNT_UNUSED, DewfordUnderground_AssistantSafe
    goto DewfordUnderground_AssistantWait
DewfordUnderground_AssistantSafe:
```
Existing success sets assistant and reading flags idempotently. Existing worker/courier guards and messages release controls. Preserve legacy completed flags, including imported saves; do not clear or retroactively force battle. For fresh incomplete missions move Rill defeat check after worker/courier checks in Aqua entry, unless global trainer audit finds collision (then stop and reconcile ID without renumbering). Existing battle loss/blackout behavior unchanged; no item rewards. Existing hiker completion trusts CREW_CHECKED and READING_CHECKED; add worker/courier/assistant guards before setting SURVEY on incomplete saves only, using existing missing labels; preserve already completed SURVEY. Existing roster, signs and hiker reminders serve repeatable local log; actual PokéNav Field Log binding remains unverified, do not invent symbol.
## Test fixture (JSON)
```json
[
  {
    "id": "C4-01",
    "initial": "brief unset",
    "action": "talk assistant and surveyor",
    "expect": "no rescue or readings flags change"
  },
  {
    "id": "C4-02",
    "initial": "brief set; all rescues unset",
    "action": "talk survey station scientist",
    "expect": "no rescue flag change"
  },
  {
    "id": "C4-03",
    "initial": "worker and courier unset; Rill defeat set",
    "action": "talk B5F assistant",
    "expect": "missing rescue guidance; assistant stays unset"
  },
  {
    "id": "C4-04",
    "initial": "worker and courier safe; Rill undefeated",
    "action": "talk assistant then lose Rill battle",
    "expect": "assistant unset; reentry permits battle"
  },
  {
    "id": "C4-05",
    "initial": "worker and courier safe; Rill defeated",
    "action": "talk assistant twice",
    "expect": "assistant and readings set; no duplicate reward"
  },
  {
    "id": "C4-06",
    "initial": "all rescues safe",
    "action": "return lift then roster then hiker",
    "expect": "crew and survey set; controls restored"
  },
  {
    "id": "C4-07",
    "initial": "imported save with survey completed",
    "action": "reload and speak to hiker",
    "expect": "no flags cleared; Slateport reminder"
  },
  {
    "id": "C4-08",
    "initial": "imported assistant safe; readings unset",
    "action": "talk survey station scientist",
    "expect": "readings set; assistant retained"
  },
  {
    "id": "C4-09",
    "initial": "crew and readings set; assistant unset; survey unset",
    "action": "talk hiker",
    "expect": "survey remains unset until missing rescue completed"
  }
]
```
Assets: retain existing scientist, Aqua member, refuge roster sprites; verify collision/elevation and return lift destination (36,10) in emulator. No art dependency beyond current map accessibility. Next: global trainer/flag reference audit, then handoff to development for guarded source edits and compile. No runtime edits or emulator tests in this storyboard batch.
