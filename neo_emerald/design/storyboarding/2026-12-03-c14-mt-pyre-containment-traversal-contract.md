# C14 — Mt. Pyre containment and reciprocal traversal contract
Status: source-reconciled storyboard candidate; not compiled or integrated. Predecessor C13 commit 403d8368ed841c6dbbebd2c455a428852493e7c6, blob c94ff0cf3e06d01d073e4f536a9c0310ccb4ef64. Runtime branch neo-emerald/build-26-production-sprint, head not pinned.
## Verified bindings
data/maps/MtPyre_Summit/map.json blob 798a3eeb98e1500f4cdba6ccc5622c18b1a665c2; scripts.inc blob 3366848341ab07ab0f6a90f8d768ebc6d1ffb31e. Six coordinate events at x22–24,y7 (state 0) and x22–24,y9 (state 2) bind TeamAquaTrigger0–2 and ArchieMaxieTrigger0–2 respectively. Redirect all six script fields to the following candidate, preserving coordinates and indices:
```asm
NeoC14_SummitLegacyDisabled::
    end
```
Do not remove legacy labels or change VAR_MT_PYRE_STATE. Existing transition calls SetArchieMaxiePositions at state 2: suppress that call in the redesigned map callback before enabling access. Four GRUNT_1–4 objects have trainer type NORMAL, sight 3, and Grunt1–4 scripts bound to TRAINER_GRUNT_MT_PYRE_1–4. Set trainer type NONE, sight 0 and inert interaction for these obsolete objects before opening access; also suppress Archie/Maxie and all four grunts using map-local visibility strategy verified against save reload. Do not globally set legacy hide flags without auditing consumers. OldLady interaction can mutate FLAG_RETURNED_RED_OR_BLUE_ORB and should be replaced with nonmutating memorial dialogue. OldMan dialogue also needs continuity review. No existing trainer IDs or save flags are removed.
## Reciprocal traversal
data/maps/MtPyre_Exterior/map.json blob a9b52bdff187d96539002560f256a0831debbe41: exterior warp indices 1 and 2 at (19,10),(20,10), elevation 3, both target summit index 1. Summit indices 0–2 at (22–24,31), elevation 3, all target exterior index 1. Reciprocal map references verified, physical collision and landing behavior not verified. Exterior scripts blob 83bced7359a6a12d8ce623b05ca413bb5ea3c71b contains transition CheckEnterFromSummit; inspect movement before changing arrival anchors. Keep all indices. No public access activation in this package.
## Phoebe candidate
Authority: world rebuild e1f841820194492ef5a4a8a545e2e83da7d22c02, encounter expansion 51250b9f044824cec06e9a0bb0aefb775d48aab2, Hale/Vex override 97c6b21693244bb42db5a69bac4c3ac19b901af5, cinematic handoff 07d6bb1d781c8580354aadc73fc20138f3ebbff0. Earlier optional caretaker visit is distinct from post-Birch investigation and post-Coral ritual. Existing debrief flag from C13 can guard repeatable dialogue. Candidate only, not bound; Phoebe graphics/object ID and encounter completion symbols unknown. Do not substitute vanilla trainer IDs or invent admin identities. No new party or reward.
```asm
NeoC14_PhoebeTalk::
    lock
    faceplayer
    goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoC14_PhoebeLead
    msgbox NeoC14_PhoebeMemorialText, MSGBOX_DEFAULT
    release
    end
NeoC14_PhoebeLead:
    msgbox NeoC14_PhoebeLeadText, MSGBOX_DEFAULT
    release
    end
NeoC14_PhoebeMemorialText:
    .string "PHOEBE: This is a place of\n"
    .string "remembrance. Please be respectful.$"
NeoC14_PhoebeLeadText:
    .string "PHOEBE: We must protect the\n"
    .string "memorials here.$"
```
Do not issue Sky Pillar lead until approved confrontation completes; use existing Field Log assignment until then. Loss/reentry must retain unresolved state; only explicit victory callback can advance mandatory combat. No credit or items from repeatable talk. Actual Phoebe/admin choreography and completion flags unresolved. No Bell/aura effects in this batch; asset library root lookup returned 404. Preserve no premature brother reveal or Arceus summon.
## Machine-readable fixtures (not executed)
```json
[
  {
    "id": "C1401",
    "state": 0,
    "action": "cross all y7 triggers",
    "expect": "no vanilla scene or reward"
  },
  {
    "id": "C1402",
    "state": 2,
    "action": "reload and cross all y9 triggers",
    "expect": "no legacy reposition or cutscene"
  },
  {
    "id": "C1403",
    "debrief": false,
    "action": "talk to Phoebe",
    "expect": "memorial text only"
  },
  {
    "id": "C1404",
    "action": "walk both exterior entrances and all three summit exits",
    "expect": "safe reciprocal arrival"
  },
  {
    "id": "C1405",
    "action": "repeat Phoebe talk",
    "expect": "no credit or inventory delta"
  },
  {
    "id": "C1406",
    "action": "lose future mandatory battle",
    "expect": "retry available; no completion"
  },
  {
    "id": "C1407",
    "action": "approach all four legacy grunts on imported save",
    "expect": "no obsolete trainer battle"
  },
  {
    "id": "C1408",
    "action": "interact with legacy memorial NPCs",
    "expect": "no legacy orb flag mutation"
  }
]
```
Next: verify exterior transition and upstream gates, locate approved Phoebe asset and existing completion symbols, then bind actual confrontation. Consolidated continuity not retrieved. No runtime files modified.
