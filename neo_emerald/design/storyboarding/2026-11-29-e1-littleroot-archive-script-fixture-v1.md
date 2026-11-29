# E1 — The Silent Archive (post-Wally; not a Build 26 blocker)
Draft, not compiled. Source refs: neo-emerald/build-25-preview, LittlerootTown/map.json 1e91f8cf, scripts.inc 6a2c6af4; Route101/map.json 4fcd98d9; LittlerootTown_ProfessorBirchsLab/map.json 19c38cdf. Canon: encounter expansion 51250b9f, Hale/Vex override 97c6b216, cinematic handoff 07d6bb1d, continuity 01357f60, asset library ee0391a1. Previous deliverable Dewford fdf21a09 at 73139eef. Branch heads not independently resolved.
## Binding and migration
Route101 connects north to Oldale and south to Littleroot; town reciprocates north. Preserve town warp index 2 at (7,16) to lab index 0; lab exits (6,12),(7,12) both return to town index 2. Keep house indices 0/1. Gate southern approach on six actual badge flags and working Strength gear (symbols unresolved); allow retreat regardless of state. Do not gate Build26 completion on E1.
Existing town transition/frame/warp handlers still invoke vanilla Mom, Birch rescue, truck and Dex upgrade. Route101 has rescue triggers at (10,19),(11,19), and state-2 exit prevention. Suppress legacy handlers and objects in Neo campaign without changing numeric map IDs or global rescue flags. Lab aide at (9,8), Birch at (6,4), rival at (7,4), starter balls at (6,8) are legacy; suppress their visibility and old scripts. Do not use FLAG_RESCUED_BIRCH as E1 completion. Inspect lab scripts before integration. Existing map sign anchors: machine (10,7)/(11,7), book (7,1)/(8,1), shelf (1,1), PC (4,1)/(3,1). Proposed bindings: recorder at machine pair, journal at book pair, cabinet at shelf; verify collision and rebuilt layout before binding. Both tiles of each paired prop use same label. No numeric IDs allocated.
## Native-style draft
All FLAG_NEO_E1_* symbols are proposed placeholders requiring audited allocation. Existing badge and gear symbols unresolved. Text uses native line/paragraph escapes. Bind only after access gate and layout verification.
```asm
NeoE1_Cabinet::
 lock
 goto_if_set FLAG_NEO_E1_CABINET, NeoE1_CabinetRead
 setflag FLAG_NEO_E1_CABINET
NeoE1_CabinetRead::
 msgbox NeoE1_TextCabinet, MSGBOX_DEFAULT
 release
 end
NeoE1_Recorder::
 lock
 goto_if_set FLAG_NEO_E1_RECORDER, NeoE1_RecorderRead
 setflag FLAG_NEO_E1_RECORDER
NeoE1_RecorderRead::
 msgbox NeoE1_TextRecorder, MSGBOX_DEFAULT
 release
 end
NeoE1_Journal::
 lock
 goto_if_set FLAG_NEO_E1_JOURNAL, NeoE1_JournalRead
 setflag FLAG_NEO_E1_JOURNAL
NeoE1_JournalRead::
 msgbox NeoE1_TextJournal, MSGBOX_DEFAULT
 release
 end
NeoE1_TextCabinet:
 .string "The cabinet holds old RANGER\n"
 .string "recruitment records.\p"
 .string "Several pages are missing.$"
NeoE1_TextRecorder:
 .string "A damaged recording plays.\p"
 .string "The first shape... the origin...\n"
 .string "We need more evidence.$"
NeoE1_TextJournal:
 .string "A field journal lies open.\p"
 .string "Research equipment was sent\n"
 .string "through LILYCOVE's harbor.$"
```
## Encounter and report
Proposed Null retrieval scout: Mightyena 54, Drapion 55; retrieval officer: Corviknight 56, Absol 57. Grimyena substitution only if existing approved species and balance verified. Use legal moves and existing smart trainer AI, no mandatory Mega. Trainer IDs and battle macros unresolved; use audited native trainerbattle patterns, never set victory on loss. Separate trainer flags from evidence. Place scout and officer away from both exits; allow evidence in any order and retreat. Officer challenges after scout victory and all three evidence flags. After officer victory, rival report interaction sets proposed FLAG_NEO_E1_REPORTED once; no bag item required. Repeated report displays next objective. No automatic warp. Proposed dialogue: "They came for the same records.\pLet's trace the shipment before\nwe draw any conclusions.$" Public log: investigate archive → recover missing records → stop retrieval team → report findings → trace shipment in Lilycove. No May, Norman fate, Arceus ritual, Hale/Vex or embedded admin disclosure. Birch remains missing; no living Birch sprite or rescue here.
## Machine-readable acceptance fixtures
```json
[
  {
    "id": "E1-01",
    "given": "five badges",
    "expect": "southern archive inaccessible; retreat available"
  },
  {
    "id": "E1-02",
    "given": "six badges and missing Strength reward",
    "expect": "recover reward through Wally; no forced archive entry"
  },
  {
    "id": "E1-03",
    "given": "six badges and Strength",
    "expect": "walk Route101 to town and back"
  },
  {
    "id": "E1-04",
    "given": "imported save with legacy intro vars",
    "expect": "no truck, starter, Mom or Birch rescue scenes"
  },
  {
    "id": "E1-05",
    "given": "lab entry",
    "expect": "both exit tiles return to town warp 2"
  },
  {
    "id": "E1-06",
    "given": "all six evidence permutations",
    "expect": "same three flags; no duplicate rewards"
  },
  {
    "id": "E1-07",
    "given": "lose scout battle",
    "expect": "no victory; evidence persists"
  },
  {
    "id": "E1-08",
    "given": "lose officer battle",
    "expect": "scout victory and evidence persist; retry officer"
  },
  {
    "id": "E1-09",
    "given": "save and reload before report",
    "expect": "report available; no repeated battle"
  },
  {
    "id": "E1-10",
    "given": "report twice",
    "expect": "one completion; same Lilycove objective"
  },
  {
    "id": "E1-11",
    "given": "full bag",
    "expect": "evidence and report unaffected"
  },
  {
    "id": "E1-12",
    "given": "Build26 ends at Wally",
    "expect": "no E1 requirement or forced travel"
  }
]
```
Assets: native overgrown streets, damaged lab exterior, archive cabinet, recorder, journal, optional old photo without invented identities, existing approved Null and rival sprites. No cinematic required. Next: audit lab and Route101 scripts, then Lilycove evidence handoff; development prioritizes A–D and Dewford/Relicrest regressions.