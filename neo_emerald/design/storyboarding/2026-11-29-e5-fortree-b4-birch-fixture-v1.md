# E5 — Fortree detention: the witness
Post-Wally only. Draft, not compiled. Predecessor E4 blob 89171797a09542445d21c0ac6e8edddbaa72d924; encounter expansion 51250b9f, override 97c6b216, world rebuild e1f84182, asset library 179f6158. Preview data/maps/FortreeCity/scripts.inc blob f1694aaa confirms legacy surface Gym dialogue, not B4 implementation. Consolidated continuity path neo_emerald/design/continuity_2026_11_26.md retrieved (6dd15d53), no matching detention lines. B4 map/object/trainer IDs and Nox roster not verified; all new symbols are placeholders. No numeric allocations.

Approved: Birch personally identifies May as Null leader after rescue. No Norman fate, brotherhood, embedded identities or ritual mechanics here. Nox detention role is established project canon; preserve existing roster if found. Proposed staging: guard at cell corridor, Nox at release console, Birch behind cell door. Winona coordinates safe exit, rival assists offscreen; no forced partner battle. Proposed guard Krookodile66/Scrafty66; Nox fallback proposal only if no approved party exists: Drapion66/Malamar67/Weavile68, smart AI per existing trainer conventions. Do not overwrite existing roster or force Mega.

## Native-style script draft (not source-compatible until bindings audited)
```asm
NeoE5_EventScript_Cell::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_E4_ADMIN_WIN, NeoE5_Locked
    goto_if_unset FLAG_NEO_E5_NOX_WIN, NeoE5_Locked
    goto_if_set FLAG_NEO_E5_BIRCH_REVEAL, NeoE5_Repeat
    msgbox NeoE5_Text_Birch, MSGBOX_DEFAULT
    setflag FLAG_NEO_E5_BIRCH_REVEAL
    release
    end
NeoE5_Locked:
    msgbox NeoE5_Text_Locked, MSGBOX_DEFAULT
    release
    end
NeoE5_Repeat:
    msgbox NeoE5_Text_Repeat, MSGBOX_DEFAULT
    release
    end
NeoE5_Text_Locked:
    .string "The detention door is locked.$"
NeoE5_Text_Birch:
    .string "BIRCH: You came for me.\n"
    .string "Thank goodness.\p"
    .string "There is something you must\n"
    .string "know about TEAM NULL.\p"
    .string "Their leader is MAY.\n"
    .string "I know her. I am certain.\p"
    .string "We must get out of here.\n"
    .string "I'll explain what I can later.$"
NeoE5_Text_Repeat:
    .string "BIRCH: Let's get to safety.$"
```
Bind only to Birch interaction after audited B4 access and guard/Nox victory. Nox dispatcher requires E4 completion and guard defeat; native trainerbattle victory callback sets NOX_WIN only on win. Reconcile persistent trainer defeat flags on entry, never infer victory from badge. Cell access predicate identical on every approach. Reveal flag is not evacuation completion. Separate surface report with Winona checks reveal and sets FLAG_NEO_E5_EVAC_COMPLETE once; repeat report has no reward. Birch object visibility follows evacuation completion, not reveal alone; safe exits always usable. No item, badge or bag dependency. Never reuse FLAG_RESCUED_BIRCH. Field Log (repeatable): reach detention / defeat guard / confront Nox / speak to Birch / return to Winona / return to Dewford for seventh badge. Before reveal log never names May. After reveal public log can say report Birch's testimony, not ritual. Brawly gate remains six badges; do not silently add E5 as a new Gym prerequisite without continuity review.

## Acceptance fixtures
```json
[
  {
    "case_id": "pre_wally",
    "expect": "B4 entry denied; no new flags"
  },
  {
    "case_id": "e4_incomplete",
    "expect": "B4 entry denied"
  },
  {
    "case_id": "guard_loss",
    "expect": "no guard win; retry possible"
  },
  {
    "case_id": "guard_win_reload",
    "expect": "guard stays defeated"
  },
  {
    "case_id": "nox_loss",
    "expect": "cell locked; guard progress retained"
  },
  {
    "case_id": "nox_win_reload",
    "expect": "cell accessible; no reveal yet"
  },
  {
    "case_id": "cell_before_win",
    "expect": "no reveal"
  },
  {
    "case_id": "birch_interact",
    "expect": "May identified once; reveal flag set"
  },
  {
    "case_id": "repeat_birch",
    "expect": "no duplicate reveal or reward"
  },
  {
    "case_id": "retreat_after_reveal",
    "expect": "safe exit; testimony retained"
  },
  {
    "case_id": "surface_report",
    "expect": "evac complete only after reveal"
  },
  {
    "case_id": "repeat_report",
    "expect": "no duplicate reward"
  },
  {
    "case_id": "import_build25",
    "expect": "no detention activation or flag collision"
  },
  {
    "case_id": "spoiler_audit",
    "expect": "no Norman fate, Hale/Vex relation or ritual"
  },
  {
    "case_id": "badge_audit",
    "expect": "no badge award or existing flag clearing"
  }
]
```
Assets: approved Nox/Birch/Winona sprites, detention doors with collision states, guard, console, cell interior, reciprocal stairs. Availability not verified. Validate native text widths in engine, map geometry, flags and trainer capacity, loss callbacks and battery save import. Immediate Build26 regression remains legacy Winona badge path; E5 is not a release dependency. Next: post-rescue Dewford return and Brawly gate regression, then faction convergence.
