# C21 — Runtime reconciliation and save-safety handoff
Supersedes C20 candidate bindings and earlier C21 draft. C20 predecessor c2e71d29ce1111479eda8a7fb87933fcc6fa21d3 verified by immutable file retrieval. Runtime branch neo-emerald/build-26-production-sprint, file blobs below; branch head not pinned.
## Critical correction
include/constants/flags.h blob cad2ec9c02492ac2d1c28d3a4037f99556c66b6c:
- 0x284 Birch rescued; 0x285 debrief done.
- 0x286 FLAG_NEO_NULL_ENTRY_GUARD1; 0x287 FLAG_NEO_NULL_ENTRY_GUARD2. NEVER bind C16/C18 to these. Existing saves may already contain both bits.
- 0x288 FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, existing preliminary incident only, not ritual completion. Reuse this symbol for C16 semantics after checking actual success callback. Do not allocate another Pyre flag.
- 0x289–0x28D appear unused in current header but are NOT approved allocations. Historical and computed reference audit still required. No zero aliases.
## Existing dispatcher (do not duplicate)
data/scripts/neo_littleroot.inc blob f9430d36bd53e735a61b83c195218ab27b5952bb lines 267–280 already dispatches FLAG_NEO_PYRE_INVESTIGATION_COMPLETE to NeoArchive_SkyAssignment; otherwise existing Mt. Pyre text. Preserve.
data/scripts/neo_field_log.inc blob 774f7d35ed14a973203c27fafcd0ea26bac27f07: NeoNav_MissionLog and NeoNav_Hale select Null status after Lilycove report; NeoNav_NullStatus routes debrief/rescue to NeoArchive_Log. Keep entrance guard checks and floor guidance unchanged.
## Conditional script draft (NOT compiled; unresolved symbols deliberately not allocated)
Insert only after verifying later objective precedence and actual Sky Pillar success callback. At existing NeoArchive_NullDebriefLog entry, before Pyre check, add:
    goto_if_set FLAG_NEO_C18_PILLAR_COMPLETE, NeoC21_PillarFiled
The above flag is a placeholder, not a defined runtime symbol. Proposed fallback label, only if no later objective applies:
NeoC21_PillarFiled:
    msgbox NeoC21_PillarFiledText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC21_PillarFiledText:
    .string "SKY PILLAR investigation filed.\\p"
    .string "Await your next assignment.$"
No new battle, party, reward, object, asset, or mandatory mission. Existing text and cleanup retained. No writes in dispatcher. Later approved objective must take precedence over fallback. Do not include draft until binding and success callback verified.
## Acceptance fixtures (JSON; expected, not executed)
```json
[
 {"id":"guard_bits_not_pyre","guard1":true,"guard2":true,"debrief":true,"pyre":false,"pillar":false,"expected":"NeoArchive_NullDebriefText"},
 {"id":"pyre_success","debrief":true,"pyre":true,"pillar":false,"expected":"NeoArchive_SkyAssignmentText"},
 {"id":"pillar_success","debrief":true,"pyre":true,"pillar":true,"later":false,"expected":"NeoC21_PillarFiledText"},
 {"id":"later_precedence","debrief":true,"pyre":true,"pillar":true,"later":true,"expected":"existing approved later objective"},
 {"id":"loss_retreat","event":"loss_or_retreat","expected":"no completion bit change"},
 {"id":"repeat_read","event":"repeat Mission Log and Call Hale","expected":"no persistent state or inventory mutation"}
]
```
## Development handoff
Reject old C20 candidate slots immediately. Inspect actual Pyre and Sky Pillar callbacks and historical references before choosing a Pillar binding. Verify old battery saves with guard bits set, then loss/reentry and later-objective precedence. No runtime files modified. Asset library and consolidated continuity not retrieved this run; no asset change proposed. No compile or emulator validation. Next batch: bind existing Sky Pillar success if present, otherwise audit candidate slots and approved scene before drafting callback.
