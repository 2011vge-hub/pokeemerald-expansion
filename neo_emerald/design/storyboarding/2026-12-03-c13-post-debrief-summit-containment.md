# C13 — Post-debrief dispatch and legacy summit containment
Source-reconciled candidate, not compiled. Predecessor C12 commit 57ac44370f9a2a332d5fcb823db9edea97504fb8, blob bb928a90d7dfd9208597a58dd2a6b919df3afcb5. Runtime ref neo-emerald/build-26-production-sprint, head not pinned.
## Verified gap
MossdeepCity_RangerBase_2F/scripts.inc (820d885f1da519f162a58e57556ffb756589714e) sets FLAG_NEO_NULL_DEBRIEF_DONE before NeoOffice_MissionCredit but does not set FLAG_NEO_MAY_REVEALED in the debrief callback. neo_field_log.inc (dcc3e2baa9c8a3b0374958906172cdee0c90b768) NeoNav_May checks only MAY_REVEALED and ARCHIVE_MAY_MET, so a pending friendly call is possible after Birch identifies May, unless another path sets MAY_REVEALED. Prefer checking existing debrief flag directly rather than changing its semantics or migrating saves.
Insert as first instruction of existing NeoNav_May:
```asm
    goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoNav_NoSignal
```
No new flags, locks, rewards or assets. Existing NoSignal goes to NeoLog_Close (releaseall/end). Preserve pre-reveal call availability. Verify both old and new saves. This is a proposed technical correction, not a reproduced runtime defect.
## Repeatable Field Log
neo_littleroot.inc (59edf4b218166d32b3e10ba045b286f1d66db7e8) NeoArchive_LogFiled already prioritizes debrief done then rescued, and NeoArchive_NullDebriefLog displays Mt. Pyre assignment. NeoLog_CallHale routes archive reported to NeoArchive_Log. Do not replace these paths. NeoLog_SummitStatus routes badge five to NeoEast_Log; inspect that dispatch separately before claiming both menu paths equivalent.
## Summit containment
MtPyre_Summit/map.json 798a3eeb98e1500f4cdba6ccc5622c18b1a665c2 and scripts.inc 3366848341ab07ab0f6a90f8d768ebc6d1ffb31e still bind vanilla Archie/Maxie, four Aqua grunts, six coordinate triggers for VAR_MT_PYRE_STATE 0/2, and a Magma Emblem reward. SkyPillar_Top/map.json c80a805dce4afe889df5335116fce223f49e96e3 and scripts.inc f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b have a history NPC and hidden Rayquaza, no Bell or faction objects. Do not assume these scenes are reachable: audit upstream route gates. Do not activate legacy triggers or remove existing map IDs/warp indices. Before opening access, replace or disable legacy trigger bindings and verify object visibility on imported saves. Preserve summit exit (22–24,31) to exterior warp 1 and Sky Pillar top exit (16,14) to 5F warp 1; reciprocal destination and collision unverified.
## Scene staging contract
Authority: legendary cinematic handoff blob 07d6bb1d781c8580354aadc73fc20138f3ebbff0 and Hale/Vex override 97c6b21693244bb42db5a69bac4c3ac19b901af5. The post-Birch investigation is not the post-Coral completed ritual. Phoebe confrontation and incomplete Sky Pillar staging must not summon Arceus, disclose brotherhood or assign embedded admin identities. Actual Phoebe/admin/Bell object and trainer symbols unknown; no numeric IDs proposed. Preserve existing teams. A01 Bell and A02 aura assets not verified; use no cinematic effects until validated. Proposed repeatable Phoebe text for the investigation only (not bound):
```asm
NeoC13_PhoebeLeadText:
    .string "PHOEBE: The trail leads away\n"
    .string "from this mountain.\p"
    .string "Check SKY PILLAR. Be careful.$"
```
No new reward for repeat dialogue. Combat loss must retain unresolved state and allow retry; no teleport or completion until explicit victory callback. Do not open late ritual before Coral. Exact early scene authority and route gates require further reconciliation.
## Fixtures (unexecuted)
```json
[
  {
    "id": "C1301",
    "archiveMayMet": true,
    "debrief": false,
    "mayRevealed": false,
    "action": "call May",
    "expect": "existing friendly call"
  },
  {
    "id": "C1302",
    "archiveMayMet": true,
    "debrief": true,
    "mayRevealed": false,
    "action": "call May",
    "expect": "no signal; controls restored"
  },
  {
    "id": "C1303",
    "debrief": true,
    "action": "call Hale twice",
    "expect": "Mt Pyre assignment; no credit delta"
  },
  {
    "id": "C1304",
    "debrief": false,
    "action": "approach summit",
    "expect": "no legacy orb cutscene or reward"
  },
  {
    "id": "C1305",
    "debrief": true,
    "action": "approach summit with legacy state 0 or 2",
    "expect": "no legacy Archie/Maxie event"
  },
  {
    "id": "C1306",
    "action": "retreat from Sky Pillar top",
    "expect": "reciprocal stair and no freeze"
  },
  {
    "id": "C1307",
    "badge8": false,
    "action": "complete investigation",
    "expect": "no Arceus summon or brother reveal; gym progression retained"
  }
]
```
Asset library lookup at neo_emerald/design/storyboarding/ASSET_LIBRARY.md returned 404. Mission credit subroutine not inspected. Next: locate actual route gates and approved encounter expansion section, verify NeoEast_Log, then build guarded Phoebe staging using verified symbols. No runtime changes or emulator tests.
