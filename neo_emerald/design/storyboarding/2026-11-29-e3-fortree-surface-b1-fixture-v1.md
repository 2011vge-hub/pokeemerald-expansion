# E3 — Fortree: Beneath the Canopy
Future post-Wally content; independent of Build 26 acceptance. Draft, not compiled.
Sources retrieved this run: E2 at immutable 4868dd12 (blob 7f34691d); encounter expansion 51250b9f; override 97c6b216; world rebuild e1f84182; asset library 179f6158 (no Fortree-specific matching entry found). Preview sources: data/maps/FortreeCity/map.json a78d4067, scripts.inc f1694aaa; data/maps/FortreeCity_Gym/map.json ede0e539, scripts.inc 1c9a2756; include/constants/event_objects.h 070d23d4. Branch head not independently established.

## Critical pre-Wally regression
City warp index 2 at (22,11) enters MAP_FORTREE_CITY_GYM warp 0; both interior exits (15,24)/(16,24) return to city index 2. Existing FortreeCity_Gym_EventScript_Winona calls TRAINER_WINONA_1 and its victory handler sets FLAG_BADGE06_GET and awards legacy Aerial Ace. This conflicts with Wally's sixth badge. Development must disable this legacy award path before Build26 release, even if E3 is deferred. Do not clear existing badge flags or reuse legacy victory as proof of Wally victory. Preserve map IDs, exit indices and trainer IDs; replace the reachable Winona interaction with a non-battle Ranger contact, suppress legacy sight battles and rotating gate initialization only after replacing collision/layout. Preserve city STEP_CB_FORTREE_BRIDGE callback until bridge layout audited. Existing invisible Kecleon at (25,8) requires ITEM_DEVON_SCOPE; ensure mission access has an independent walkable route, not a global item bypass. City connects Route119 west and Route120 east. Winona graphics OBJ_EVENT_GFX_WINONA verified, native object currently (15,2), elevation 3 inside former Gym. City woman at (32,10) and Gym sign at (26,10) still advertise Gym; replace text. Do not move objects without collision inspection.

## Surface scene
Before E2 report: Winona coordinates ordinary relief, no facility disclosure. After E2 report and verified Wally-specific completion: Winona compares manifest with abandoned equipment, asks Ranger and rival to rescue two stranded workers. Rival stays at a safe staging point; player interacts independently with each worker, no fragile scripted bridge walking. After both rescued, inspect marked crate, then report to Winona. She identifies concealed maintenance access from matching shipment mark. B1 guard blocks onward passage, not retreat. B1–B4 remain distinct floors; Birch and May reveal reserved for B4. No Hale/Vex joint appearance or embedded identity reveal.

## Native-style draft (all NEO_E3_* flags and NEO_E2_REPORT_DONE/NEO_WALLY_VICTORY placeholders; allocate only after audit; no numeric IDs)
```asm
NeoE3_Winona::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_WALLY_VICTORY, NeoE3_Early
    goto_if_unset FLAG_NEO_E2_REPORT_DONE, NeoE3_Early
    goto_if_set FLAG_NEO_E3_ACCESS, NeoE3_Access
    goto_if_unset FLAG_NEO_E3_ACCEPTED, NeoE3_Accept
    goto_if_unset FLAG_NEO_E3_WORKER_A, NeoE3_Pending
    goto_if_unset FLAG_NEO_E3_WORKER_B, NeoE3_Pending
    goto_if_unset FLAG_NEO_E3_CRATE, NeoE3_Pending
    setflag FLAG_NEO_E3_ACCESS
    goto NeoE3_Access
NeoE3_Early:
    msgbox NeoE3_TextEarly, MSGBOX_DEFAULT
    release
    end
NeoE3_Accept:
    msgbox NeoE3_TextAccept, MSGBOX_DEFAULT
    setflag FLAG_NEO_E3_ACCEPTED
    release
    end
NeoE3_Pending:
    msgbox NeoE3_TextPending, MSGBOX_DEFAULT
    release
    end
NeoE3_Access:
    msgbox NeoE3_TextAccess, MSGBOX_DEFAULT
    release
    end
NeoE3_WorkerA::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_E3_ACCEPTED, NeoE3_Early
    goto_if_set FLAG_NEO_E3_WORKER_A, NeoE3_WorkerSafe
    setflag FLAG_NEO_E3_WORKER_A
    goto NeoE3_WorkerSafe
NeoE3_WorkerB::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_E3_ACCEPTED, NeoE3_Early
    goto_if_set FLAG_NEO_E3_WORKER_B, NeoE3_WorkerSafe
    setflag FLAG_NEO_E3_WORKER_B
NeoE3_WorkerSafe:
    msgbox NeoE3_TextSafe, MSGBOX_DEFAULT
    release
    end
NeoE3_Crate::
    lock
    goto_if_unset FLAG_NEO_E3_WORKER_A, NeoE3_Pending
    goto_if_unset FLAG_NEO_E3_WORKER_B, NeoE3_Pending
    setflag FLAG_NEO_E3_CRATE
    msgbox NeoE3_TextCrate, MSGBOX_DEFAULT
    release
    end
NeoE3_TextEarly:
    .string "WINONA: Mind the old bridges.\n"
    .string "We're keeping the routes safe.$"
NeoE3_TextAccept:
    .string "WINONA: Two workers are stranded.\n"
    .string "Your partner can guide them back.\p"
    .string "We'll check the shipment afterward.$"
NeoE3_TextPending:
    .string "Check both workers first.\n"
    .string "Then inspect the marked crate.$"
NeoE3_TextSafe:
    .string "The path is clear now.\n"
    .string "I'll meet your partner below.$"
NeoE3_TextCrate:
    .string "The mark matches the manifest.\n"
    .string "Report this to WINONA.$"
NeoE3_TextAccess:
    .string "WINONA: That mark is familiar.\n"
    .string "There's a service door below us.\p"
    .string "Find out where it leads.$"
```
Worker flags represent confirmed safe route, not teleport; keep objects interactable until art supports evacuation. Gate entrance with interaction dispatcher checking ACCESS; use audited warp command and destination, no guessed map constants. B1 guard proposed Null trainer Corviknight 61, Drapion 62, Absol 62; AI smart switching/viability subject to existing engine flags. Use audited unique trainer ID; trainerbattle_single victory callback sets proposed FLAG_NEO_E3_B1_CLEAR, never on loss. Reconcile already-defeated trainer flag on reentry; no duplicate battle reward. Guard interaction must permit exit to surface on all states. No item reward or badge here. Field Log repeatable priority: E2 report > meet Winona > missing workers > crate > report > enter B1 > defeat guard > B2 communications. Asset dependencies: approved Winona and rival sprites, overgrown elevated paths with collision/elevation, two workers, marked crate, service door, Null guard, four-floor facility map allocation. No native asset availability claimed beyond Winona identifier.

## Acceptance fixtures
```json
[
  {
    "id": "E3-01",
    "given": "pre-Wally city visit",
    "expect": "no Winona badge or legacy TM; exits safe"
  },
  {
    "id": "E3-02",
    "given": "badge06 set but Wally-specific victory absent",
    "expect": "E3 remains gated; no flag cleared"
  },
  {
    "id": "E3-03",
    "given": "Wally won but E2 incomplete",
    "expect": "ordinary relief dialogue"
  },
  {
    "id": "E3-04",
    "given": "E2 complete",
    "expect": "Winona accepts mission once"
  },
  {
    "id": "E3-05",
    "given": "worker B then A",
    "expect": "both flags persist"
  },
  {
    "id": "E3-06",
    "given": "save/reload after worker A",
    "expect": "A remains safe; B available"
  },
  {
    "id": "E3-07",
    "given": "crate before both workers",
    "expect": "no evidence flag"
  },
  {
    "id": "E3-08",
    "given": "both workers and crate",
    "expect": "Winona grants access once"
  },
  {
    "id": "E3-09",
    "given": "B1 guard loss",
    "expect": "no B1 clear; surface exit usable"
  },
  {
    "id": "E3-10",
    "given": "B1 guard win and reentry",
    "expect": "B2 available; no duplicate reward"
  },
  {
    "id": "E3-11",
    "given": "no Devon Scope",
    "expect": "legitimate mission path remains accessible"
  },
  {
    "id": "E3-12",
    "given": "imported post-Cayton save",
    "expect": "no progression reset or premature reveal"
  },
  {
    "id": "E3-13",
    "given": "both old Gym exits",
    "expect": "return to city warp index 2"
  },
  {
    "id": "E3-14",
    "given": "all public dialogue",
    "expect": "no May identity, Norman fate or brothers reveal"
  }
]
```
Next: B2 communications terminals and B3 research evacuation, then B4 detention with Nox and Birch reveal; verify approved admin assignments before binding. No runtime edit or compilation in this batch.
