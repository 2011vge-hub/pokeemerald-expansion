# E4 — Fortree communications and evacuation
Post-Wally only; not a Build26 release dependency. E3 immutable commit 8a41ec6ea02504ea8f2a04f3b50958e39e3b1404, blob 7f8875678a0730797ea41d86d34bf758a1b7cd94; encounter expansion blob 51250b9f; override 97c6b216; world rebuild e1f84182; asset library 179f6158 (no matching Fortree assets). Preview data/maps/FortreeCity/scripts.inc f1694aaa still has legacy Gym dialogue. B2/B3 runtime maps, consolidated continuity and branch head not verified; all new symbols below are placeholders requiring allocation. No numeric IDs assigned.
## Binding contract
E3 B1_CLEAR prerequisite. B2 two independent terminal interactions, each guarded by a separate trainer; after both, B3 door opens. B3 two civilian evacuation confirmations and one record interaction, then administrator battle, then B4 access. No identity assignment to administrator until approved hierarchy reconciled. No May identification, Norman fate or Hale/Vex reveal. All exits remain usable. Use existing trainer defeat flags to reconcile victory callbacks on reentry; never set mission flags on loss. No item reward or badge; no bag capacity dependency. No forced partner battle.
## Native-style include draft (uncompiled)
```asm
NeoE4_TerminalA::
    lockall
    goto_if_unset FLAG_NEO_E3_B1_CLEAR, NeoE4_Locked
    goto_if_unset FLAG_NEO_E4_GUARD_A_WIN, NeoE4_Locked
    setflag FLAG_NEO_E4_TERMINAL_A
    msgbox NeoE4_Text_A, MSGBOX_DEFAULT
    releaseall
    end
NeoE4_TerminalB::
    lockall
    goto_if_unset FLAG_NEO_E3_B1_CLEAR, NeoE4_Locked
    goto_if_unset FLAG_NEO_E4_GUARD_B_WIN, NeoE4_Locked
    setflag FLAG_NEO_E4_TERMINAL_B
    msgbox NeoE4_Text_B, MSGBOX_DEFAULT
    releaseall
    end
NeoE4_B3Door::
    lockall
    goto_if_unset FLAG_NEO_E4_TERMINAL_A, NeoE4_Locked
    goto_if_unset FLAG_NEO_E4_TERMINAL_B, NeoE4_Locked
    msgbox NeoE4_Text_Open, MSGBOX_DEFAULT
    releaseall
    end
NeoE4_WorkerA::
    lock
    faceplayer
    setflag FLAG_NEO_E4_WORKER_A
    msgbox NeoE4_Text_Worker, MSGBOX_DEFAULT
    release
    end
NeoE4_WorkerB::
    lock
    faceplayer
    setflag FLAG_NEO_E4_WORKER_B
    msgbox NeoE4_Text_Worker, MSGBOX_DEFAULT
    release
    end
NeoE4_Record::
    lockall
    setflag FLAG_NEO_E4_RECORD
    msgbox NeoE4_Text_Record, MSGBOX_DEFAULT
    releaseall
    end
NeoE4_Locked::
    msgbox NeoE4_Text_Locked, MSGBOX_DEFAULT
    releaseall
    end
NeoE4_Text_A:
    .string "External relay isolated.\\n"
    .string "Local systems remain active.$"
NeoE4_Text_B:
    .string "Internal relay isolated.\\n"
    .string "Maintenance access restored.$"
NeoE4_Text_Open:
    .string "Both relays are offline.\\n"
    .string "The lab access is clear.$"
NeoE4_Text_Worker:
    .string "The exit is safe now?\\n"
    .string "I'll follow the marked route.$"
NeoE4_Text_Record:
    .string "Transfer log: research records\\n"
    .string "moved to lower detention.$"
NeoE4_Text_Locked:
    .string "Access is not secure yet.$"
```
Door script is an interaction dispatcher, not a warp: bind audited reciprocal warp only after both flags; collision must enforce the same predicate on all approaches. Worker and record scripts require B3 access enforced by map entry; add defensive checks if alternate entrances exist. Worker flags mean safe route confirmed; don't hide objects until safe evacuation staging exists. Admin dispatcher checks both worker flags and record, calls audited trainerbattle_single, victory callback sets FLAG_NEO_E4_ADMIN_WIN; B4 gate checks all four flags. Proposed guards: Magneton62/Skarmory63 and Houndoom63/Drapion64; admin proposed Malamar64/Corviknight65/Absol66, subject to species availability and approved identity/roster audit. Use existing smart AI conventions, no forced Mega. Field Log priority: B1 clear > guard A/B > terminal A/B > B3 > workers A/B > record > admin > B4. Repeatable, no rewards.
## Machine-readable acceptance fixture
```json
[
  {
    "given": "B1 uncleared",
    "expect": "B2 inaccessible; retreat possible"
  },
  {
    "given": "guard A loss",
    "expect": "terminal A locked"
  },
  {
    "given": "guard B win first",
    "expect": "terminal B usable; B3 locked"
  },
  {
    "given": "both terminals set",
    "expect": "B3 accessible"
  },
  {
    "given": "reload after one terminal",
    "expect": "state retained"
  },
  {
    "given": "worker B first",
    "expect": "worker A remains available"
  },
  {
    "given": "record only",
    "expect": "admin gate locked"
  },
  {
    "given": "both workers and record",
    "expect": "admin challenge available"
  },
  {
    "given": "admin loss",
    "expect": "B4 locked; objectives retained"
  },
  {
    "given": "admin win",
    "expect": "B4 accessible; no badge or item"
  },
  {
    "given": "repeat all interactions",
    "expect": "no duplicate rewards"
  },
  {
    "given": "import Build25 post-Cayton save",
    "expect": "no E4 access or flag collision"
  },
  {
    "given": "exit each floor",
    "expect": "reciprocal safe return"
  },
  {
    "given": "read all public dialogue",
    "expect": "no May identity or brother reveal"
  }
]
```
Assets: two distinct terminals with readable active/off states, marked evacuation path, two civilian sprites, record console, Null guards and approved admin sprite, B2/B3 maps with safe exits. No existing asset availability asserted. Development: allocate symbols, verify trainer table and native macro syntax, integrate map bindings only after B1 and Wally-specific gate. Build26 urgent regression remains Winona legacy Badge6 award; do not clear existing save flags. Next B4 detention and Birch reveal, after approved Nox binding verification.
