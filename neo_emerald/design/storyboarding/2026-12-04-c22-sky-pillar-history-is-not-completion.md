# C22 — Sky Pillar callback qualification
Predecessor: 4503ce7b2a46cb4df7aecabba9c07247cbd75bd1 (immutable C21 retrieved). Runtime reads from neo-emerald/build-26-production-sprint, not pinned to a single head.
## Actual callback and binding
data/maps/SkyPillar_Top/scripts.inc blob f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b: SkyPillar_Top_EventScript_Rayquaza is a history conversation, sets FLAG_NEO_SKY_HISTORY_READ, releases and ends. No faction battle or investigation victory in this callback. OnTransition hides both Rayquaza objects. Do not restore vanilla encounter.
data/maps/SkyPillar_Top/map.json blob c80a805dce4afe889df5335116fce223f49e96e3: expert male at (14,6), elevation 3, script above, flag 0; no explicit local ID. Preserve object order and existing warp to 5F. Do not use LOCALID_RAYQUAZA_SLEEPING for expert.
include/constants/flags.h blob cad2ec9c02492ac2d1c28d3a4037f99556c66b6c: FLAG_NEO_SKY_HISTORY_READ 0x40 is regional field record, NOT C18 victory. 0x286/287 guards, 0x288 preliminary Pyre. No new allocation.
data/scripts/neo_littleroot.inc blob f9430d36bd53e735a61b83c195218ab27b5952bb: NeoArchive_NullDebriefLog -> NeoArchive_SkyAssignment after Pyre. data/scripts/neo_field_log.inc blob 08a7d393bd8a6e49488ef543fc7a942824d3863e: Mission Log and Hale route through Null status/archive. Partner training exists but is not evidence of campaign completion.
## Bounded native script draft: optional history-aware guidance only
Replace body of NeoArchive_SkyAssignment with following, retaining existing text label. Proposed text, no new mission or completion credit. This is independently useful even before C18 battle exists; later objective dispatcher must precede it when implemented.
```asm
NeoArchive_SkyAssignment:
    goto_if_set FLAG_NEO_SKY_HISTORY_READ, NeoC22_SkyHistoryHint
    msgbox NeoArchive_SkyAssignmentText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC22_SkyHistoryHint:
    msgbox NeoC22_SkyHistoryHintText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC22_SkyHistoryHintText:
    .string "SKY PILLAR records noted.\n"
    .string "Continue the investigation.$"
```
No persistent writes, reward, trainer or asset dependency for hint. Existing history dialogue remains repeatable. Do not mark C18 complete on entry, conversation, retreat, or vanilla Rayquaza defeat. Actual faction scene must have its own earned success callback after required battles and scene cleanup; symbol UNBOUND_C18_SUCCESS is a specification placeholder, not assembly. Preserve loss/reentry and no duplicate rewards. No invented object/trainer IDs or parties.
## Machine-readable fixtures (specifications, not emulator results)
```json
[
  {
    "id": "early_history",
    "history": true,
    "pyre": false,
    "debrief": true,
    "expected": "NeoArchive_NullDebriefText"
  },
  {
    "id": "pyre_only",
    "history": false,
    "pyre": true,
    "debrief": true,
    "expected": "NeoArchive_SkyAssignmentText"
  },
  {
    "id": "history_after_pyre",
    "history": true,
    "pyre": true,
    "debrief": true,
    "expected": "NeoC22_SkyHistoryHintText",
    "completion": false
  },
  {
    "id": "old_save_history",
    "history": true,
    "pyre": true,
    "debrief": true,
    "expected": "NeoC22_SkyHistoryHintText",
    "completion": false
  },
  {
    "id": "loss_or_retreat",
    "event": "loss_or_retreat",
    "completion": false
  },
  {
    "id": "repeat",
    "event": "Mission Log / Call Hale repeated",
    "persistent_delta": 0
  },
  {
    "id": "later_objective",
    "later": true,
    "expected": "approved later objective before hint"
  }
]
```
## Continuity and limits
Relevant sections read from all four Nov 28/29 authoritative documents. Late override and cinematic handoff preserve actual ritual after Coral; preliminary Pyre investigation is not ritual. No May/Hale/Vex reveal or new lore in this draft. Asset library fetch at neo_emerald/ASSET_LIBRARY.md on production and ASSET_LIBRARY.md on storyboarding returned 404; consolidated continuity not located. No asset edits. No compile or emulator execution. Next: locate actual C18 approved faction scene and historical flag references; bind earned callback only after verification. Do not integrate C21 provisional completion branch yet.
