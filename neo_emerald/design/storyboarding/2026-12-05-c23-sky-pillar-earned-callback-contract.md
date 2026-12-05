# C23 — Sky Pillar earned callback contract
Verified predecessor da94dfd6ee4f667587dd4f32981792d7c281413c, C22 file blob d92df3a9869e121e3d68665914d385da59ad83e6. Runtime branch neo-emerald/build-26-production-sprint, data/maps/SkyPillar_Top/scripts.inc blob f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b reverified unchanged. No single runtime head established.

## Source binding
SkyPillar_Top_EventScript_Rayquaza is expert history interaction, not combat. Preserve lock, faceplayer, history message, FLAG_NEO_SKY_HISTORY_READ, release, end. SkyPillar_Top_OnTransition hides both vanilla Rayquaza objects. Do not repurpose legacy DefeatedRayquaza or TryRemoveRayquaza callbacks: they are not faction victory evidence. C22 history hint remains independent.

Relevant Nov 28 world rebuild, encounter expansion, late override and Nov 29 cinematic handoff reviewed. They place ritual after Coral and distinguish preliminary investigation. Exact C18 faction scene not retrieved; do not infer mandatory roster, staging or identity. Latest approved overrides must be reconciled before binding. Asset library at design/storyboarding/ASSET_LIBRARY.md returned 404; consolidated continuity unresolved.

## Proposed integration adapter (native script fragment, NOT compiled)
Insert only at verified earned success continuation, after all required battles and cleanup. UNBOUND_C23_ALL_REQUIRED_VICTORIES and UNBOUND_C23_SUCCESS are placeholders, not allocated flags. Do not install until mapped to audited existing state or approved save-safe allocation. No new reward or battle.
```asm
NeoC23_CommitInvestigation:
    goto_if_unset UNBOUND_C23_ALL_REQUIRED_VICTORIES, NeoC23_Incomplete
    goto_if_set UNBOUND_C23_SUCCESS, NeoC23_Done
    setflag UNBOUND_C23_SUCCESS
    msgbox NeoC23_ReportText, MSGBOX_DEFAULT
NeoC23_Done:
    return
NeoC23_Incomplete:
    return
NeoC23_ReportText:
    .string "Investigation complete.\\n"
    .string "Report to COMMANDER HALE.$"
```
Caller owns lock/release and movement cleanup. Do not use adapter as map-entry or history callback. Proposed report text only; later approved objective takes precedence. If scene has multiple earned battles, use existing trainer defeat flags individually; aggregate predicate above must be replaced by explicit checks if no aggregate exists. Loss/retreat leaves completion unset; reentry reconstructs outstanding encounters without resetting earned victories. No new party/AI proposal until actual approved trainer bindings retrieved. No new asset required for adapter; faction staging requires verified existing sprites and map object IDs. Never reveal Hale/Vex relationship here or restore vanilla Rayquaza.

## Acceptance fixtures (specifications)
```json
[
 {"id":"history_only","history":true,"allVictories":false,"success":false},
 {"id":"partial_victory","allVictories":false,"success":false,"reentry":"outstanding encounters"},
 {"id":"loss","allVictories":false,"success":false},
 {"id":"retreat","allVictories":false,"success":false},
 {"id":"earned_cleanup","allVictories":true,"cleanup":true,"success":true},
 {"id":"repeat_success","successBefore":true,"rewardDelta":0},
 {"id":"later_objective","success":true,"later":true,"log":"later objective"},
 {"id":"old_save_history","history":true,"success":false,"rewardDelta":0}
]
```
No runtime edit, flag allocation, asset integration, compile or emulator test. Next batch: retrieve C18 exact package and trainer scripts, audit historical flag references and map staging, then replace placeholders. This adapter is a bounded draft, not a source-qualified battle implementation.
