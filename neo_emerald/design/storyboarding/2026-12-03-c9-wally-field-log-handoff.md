# C9 — Wally-first dispatch (bounded native patch)
Previous verified deliverable 88c30a1cb165d76e1acd9ef10882703834529faa. Runtime branch neo-emerald/build-26-production-sprint, mutable head not pinned. Field Log blob caaf6273f9b76973b6c63589dc9685cc5b7a94cf; Petalburg Gym blob 5262d816491bd1954581ab7fe09c91c9a93a1513. Authority world rebuild e1f841820194492ef5a4a8a545e2e83da7d22c02 and encounter expansion 51250b9f044824cec06e9a0bb0aefb775d48aab2, D2/E1. Latest user override: limited east exploration after Wattson, faction noncombat checkpoint until Wally, ruined Littleroot afterward.
## Native patch draft
In data/scripts/neo_field_log.inc, insert the following immediately after lockall in NeoRanger_FieldLog, so imported badge5 saves do not depend on earlier briefing flags. New label is proposed, no new persistent identifiers.
```asm
    goto_if_unset FLAG_BADGE05_GET, NeoC9_ResumeEarlyLog
    goto_if_unset FLAG_BADGE06_GET, NeoC9_WallyLog
NeoC9_ResumeEarlyLog:
```
Keep all original lines following lockall. In NeoLog_CallHale and NeoLog_TideBadge replace the existing badge5 branch target NeoEast_Log with NeoC9_BadgeDispatch. In CallHale place badge5 dispatch before archive checks ONLY for badge5/no badge6; preserve existing archive reporting precedence for badge6. Add these labels:
```asm
NeoC9_BadgeDispatch:
    goto_if_set FLAG_BADGE06_GET, NeoEast_Log
NeoC9_WallyLog:
    msgbox NeoC9_WallyText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC9_WallyText:
    .string "Head to PETALBURG CITY.\\p"
    .string "Challenge WALLY at the GYM.\\n"
    .string "Earn your sixth BADGE.$"
```
Important: early top-level bypass removes Call Hale prompt for badge5/no badge6; if communication UI is retained, instead route to existing NeoLog_Summit and add the same badge5/no badge6 guard to NeoLog_CallHale and NeoLog_SummitStatus before earlier checks. Prefer that variant to preserve menu behavior. Do not change badge6+ archive reporting, mission credit, rank, or existing NeoEast_Log implementation without locating its definition. Existing NeoLog_Close releases lockall. No new flags or object IDs. Preserve Wally trainer and team, mandatory double battle, Balance Badge, Calm Mind and existing recovery path; verify Strength gear separately. Approved roster Roserade48/Azumarill49/Magnezone50/Garchomp51/Gardevoir52/Mega Gallade53; existing runtime roster wins pending reconciliation. No extra mandatory fight.
## Acceptance fixtures (not executed)
```json
[
  {
    "id": "C901",
    "badge5": false,
    "action": "challenge Wally",
    "expect": "denied"
  },
  {
    "id": "C902",
    "badge5": true,
    "badge6": false,
    "healthy": 1,
    "action": "challenge Wally",
    "expect": "double battle denied"
  },
  {
    "id": "C903",
    "badge5": true,
    "badge6": false,
    "action": "lose Wally",
    "expect": "badge6 remains unset"
  },
  {
    "id": "C904",
    "badge5": true,
    "badge6": false,
    "action": "win Wally",
    "expect": "badge6 once"
  },
  {
    "id": "C905",
    "badge6": true,
    "action": "full bag then retry TM",
    "expect": "Calm Mind once"
  },
  {
    "id": "C906",
    "badge6": true,
    "action": "import save and challenge",
    "expect": "no initial battle replay"
  },
  {
    "id": "C907",
    "badge5": true,
    "badge6": false,
    "action": "cross east bridge",
    "expect": "limited exploration; faction checkpoint blocks without battle"
  },
  {
    "id": "C908",
    "badge6": true,
    "action": "enter and exit Littleroot",
    "expect": "safe reciprocal travel"
  },
  {
    "id": "C909",
    "badge5": true,
    "badge6": false,
    "briefed": false,
    "action": "Field Log and Call Hale",
    "expect": "Wally objective; no mission credit"
  },
  {
    "id": "C910",
    "badge6": false,
    "trainerDefeated": true,
    "action": "interact with Wally",
    "expect": "audit legitimate victory recovery versus stale trainer flag; no blind flag clearing"
  },
  {
    "id": "C911",
    "badge6": true,
    "archiveReported": false,
    "kleavorResolved": true,
    "action": "Call Hale",
    "expect": "existing archive report preserved"
  }
]
```
## Integration boundaries
Route101 rocks, Route119/121 checkpoint object bindings and collision must be verified in native map data; no numeric IDs assumed. Do not close the entire east bridge until badge6. No new art required for Field Log; faction checkpoint uses existing approved grunt art subject to binding audit. Asset library lookup at neo_emerald/design/storyboarding/ASSET_LIBRARY.md and neo_emerald/ASSET_LIBRARY.md returned 404; data/scripts/neo_east.inc also returned 404, so actual NeoEast_Log definition remains unknown. No source compatibility or compile claim. Next: locate east dispatch and checkpoint bindings, then reconcile ruined Littleroot archive and Kleavor. Storyboarding only.
