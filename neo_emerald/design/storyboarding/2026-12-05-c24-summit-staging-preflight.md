# C24 — Summit staging preflight
Predecessor C23 6044fdce72fbb0d3230ca5cdadcaa44907cd2500, blob f7548be047d5bf0e007160419896c820b6a03c8d retrieved. Production ref neo-emerald/build-26-production-sprint; no atomic head established.
Verified data/maps/SkyPillar_Top/scripts.inc f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b; map.json c80a805dce4afe889df5335116fce223f49e96e3; include/constants/flags.h cad2ec9c02492ac2d1c28d3a4037f99556c66b6c.
Summit has only hidden sleeping Rayquaza at (14,7) and expert at (14,6), elevation 3. No trainer or coordinate events. Retreat warp (16,14), elevation 3, MAP_SKY_PILLAR_5F warp 1. Preserve these positions and exit. No approved faction local IDs exist in this map. Do not use VAR_LAST_TALKED from historical expert as faction object.
Relevant four November authoritative references reviewed: optional preliminary Pyre investigation, ritual after Coral, no early brothers reveal, no premature Arceus. C18 exact scene and consolidated continuity not retrieved. Asset library neo_emerald/ASSET_LIBRARY.md on production returned 404. Do not infer roster or allocate IDs.
## Native draft: read-only preflight helper
Call from a future qualified scene entry, never from history interaction. Returns TRUE only for verified prerequisite state; does not authorize spawning or combat. This is a proposed conservative gate, subject to C18 chronology. Caller must additionally check approved scene prerequisites and completion.
```asm
NeoC24_CheckPrerequisites:
    setvar VAR_RESULT, FALSE
    goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED, NeoC24_Return
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC24_Return
    setvar VAR_RESULT, TRUE
NeoC24_Return:
    return
NeoC24_FieldLogHint:
    msgbox NeoC24_FieldLogText, MSGBOX_DEFAULT
    return
NeoC24_FieldLogText:
    .string "Check the investigation site.\\n"
    .string "Keep the exit route clear.$"
```
Do not install hint ahead of later objectives. No reward or new flags. Existing FLAG_NEO_PYRE_INVESTIGATION_COMPLETE (0x288) is preliminary only, not automatically a Sky Pillar victory. FLAG_NEO_SKY_HISTORY_READ (0x40) is exploration only. C23 success predicates remain unbound. Battle parties/AI and sprites must reuse approved C18 bindings; no proposals until retrieved.
## Machine-readable preflight fixtures (not executed)
```json
[
 {"id":"no_rescue","rescued":false,"debrief":false,"result":false},
 {"id":"no_debrief","rescued":true,"debrief":false,"result":false},
 {"id":"eligible_preflight","rescued":true,"debrief":true,"result":true,"spawnAuthorized":false},
 {"id":"history_only","history":true,"successWrite":false},
 {"id":"pyre_only","pyre":true,"successWrite":false},
 {"id":"retreat","warp":[16,14],"destination":"MAP_SKY_PILLAR_5F","destinationWarp":1,"successWrite":false},
 {"id":"repeat_hint","flagDelta":0,"rewardDelta":0}
]
```
Loss/reentry: preserve existing earned trainer flags once bound; no success on loss or retreat; reconstruct only outstanding encounters. Keep warp unobstructed; verify reciprocal warp and collision before staging. No assets integrated, no runtime edits, compile or emulator tests. Next: locate C18 exact file on storyboarding, bind trainer/object references and verify reciprocal 5F warp; do not merge this helper before chronology review.
