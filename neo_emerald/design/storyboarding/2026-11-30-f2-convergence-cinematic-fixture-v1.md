# F2 — The Convergence: cinematic and evidence fixture
Design-only extension of F1, not a Build 26 release dependency. F1 verified blob 521c4f20597ad781b112283428fc617848cc7145; encounter expansion F2 blob 51250b9f044824cec06e9a0bb0aefb775d48aab2; cinematic handoff 07d6bb1d781c8580354aadc73fc20138f3ebbff0; asset library 179f6158f63466cbf96cf2c450a54935c5e143be; continuity 6dd15d533aa6adf72aedd860c51a04375899565a. Latest user directive governs. No existing storyboard superseded.

## Verified candidate source and legacy isolation
On neo-emerald/build-26-production-sprint (ancestry not independently verified), data/maps/SeafloorCavern_Room1/map.json blob 840d39814045ec45a3547febe0a56a3f6a3db03f: MAP_SEAFLOOR_CAVERN_ROOM1, warps to entrance, room5 and room2; two Aqua objects use SeafloorCavern_Room1_EventScript_Grunt1/2 and FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS. Existing scripts blob fefa4ca27a59d09105d209d4591f43e9cdefa260 binds TRAINER_GRUNT_SEAFLOOR_CAVERN_1/2. These are existing IDs, NOT allocated F2 trainers. Audit old flags, party and all references before reuse. Preserve warp indices and audit gear-dependent boulders/rocks. Exact geothermal chamber location remains undecided; these are candidate access anchors, not an approved map selection.
Room9/scripts.inc blob 48cc55b0e8beaf6074e851e2791034f4d06b43fd contains SeafloorCavern_Room9_EventScript_ArchieAwakenKyogre, TRAINER_ARCHIE, writes VAR_ROUTE128_STATE, VAR_SOOTOPOLIS_CITY_STATE, VAR_SEAFLOOR_CAVERN_STATE, FLAG_SYS_WEATHER_CTRL, FLAG_LEGENDARIES_IN_SOOTOPOLIS, FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN and numerous visibility flags; warps to MAP_ROUTE128. Isolate all callers and map triggers before opening candidate route. Never call this handler for F2, never clear old save flags wholesale, never repurpose these state variables. Audit Room9 map JSON and reciprocal geometry before integration. No runtime edits here.

## Scene implementation contract
Proposed labels NeoF2_Entry, NeoF2_Log, NeoF2_Transfer, NeoF2_GuardA, NeoF2_GuardB, NeoF2_Ceasefire, NeoF2_Reveal, NeoF2_Pump, NeoF2_Drill, NeoF2_Rescue, NeoF2_Report, NeoF2_FieldLog. Numeric flags, local objects, trainer IDs and map binding UNKNOWN. Entry requires F1 report and gear. Log records matching survey packet timestamps and inconsistent origin labels; witnessed transfer shows an unidentified courier passing matching data to both camps (no identity or Null insignia confirmation). Two independent clues plus two guard wins unlock confrontation. Proposed guards: Magma Armarouge71/Coalossal72; Aqua Kingdra71/Clawitzer72; competent existing AI, no new leader battle or forced Mega. Loss never sets win. Leaders independently compare evidence and order ceasefire. Both controls must be disabled after reveal; evacuate workers and wild Pokemon via marked safe path. No mandatory capture, ownership, legendary battle or final fate decision. Report only local emergency resolved; F3 lead, not automatic faction disbandment.

## Native text draft
```asm
NeoF2_Text_Log:
    .string "Both records carry the same\n"
    .string "survey time, but different\l"
    .string "source labels.$"
NeoF2_Text_Transfer:
    .string "The courier hands matching\n"
    .string "records to both expeditions.$"
NeoF2_Text_Caspian:
    .string "You sent us chasing the same\n"
    .string "signal. Why?$"
NeoF2_Text_Vesta:
    .string "Someone wanted us both here.\p"
    .string "Look at these records.$"
NeoF2_Text_Ceasefire:
    .string "CASPIAN: Get the crews out!\p"
    .string "VESTA: Shut down the drills!$"
NeoF2_Text_Reveal:
    .string "VOLCANION released a violent\n"
    .string "burst of steam!$"
NeoF2_Text_Pump:
    .string "The pressure pump stops.$"
NeoF2_Text_Drill:
    .string "The drill falls silent.$"
NeoF2_Text_Report:
    .string "The crews are safe.\p"
    .string "We still need to find out who\n"
    .string "sent those records.$"
NeoF2_Text_LogEvidence:
    .string "Compare the expedition records\n"
    .string "and observe the courier.$"
NeoF2_Text_LogGuards:
    .string "Secure the expedition paths.$"
NeoF2_Text_LogControls:
    .string "Stop the pump and drill.\n"
    .string "Guide the crews to safety.$"
NeoF2_Text_LogReturn:
    .string "Report to the Ranger contact.$"
```
Field Log priority: missing evidence, missing guard wins, confrontation/reveal, missing controls, rescue, report, F3 lead. Repeatable, no state consumption. Cinematic: lock only during short scene; use validated V01 steam and V03 existing sprite, restrained optional effects; restore camera, music, movement and control on all exits. Mark reveal only after visible presentation and cleanup. V02 cavern and V05 safe states required for final art; V04 only if battle later approved. Static fallback must still show validated Volcanion art; no unsupported scaling. No physical appearance before F2. No new legendary outcome.

## Machine-readable acceptance fixture
```json
{
  "scene": "F2",
  "status": "draft; all new symbols unallocated",
  "entry": [
    "F1_reported",
    "badge7",
    "underwater_permission"
  ],
  "states": [
    "accepted",
    "log_read",
    "transfer_witnessed",
    "guard_a_win",
    "guard_b_win",
    "ceasefire",
    "reveal_seen",
    "pump_safe",
    "drill_safe",
    "crew_safe",
    "reported"
  ],
  "ceasefireRequires": [
    "log_read",
    "transfer_witnessed",
    "guard_a_win",
    "guard_b_win"
  ],
  "reportRequires": [
    "ceasefire",
    "reveal_seen",
    "pump_safe",
    "drill_safe",
    "crew_safe"
  ],
  "tests": [
    {
      "id": "F2-01",
      "given": "F1 incomplete",
      "expect": "entry blocked; return available"
    },
    {
      "id": "F2-02",
      "given": "legacy cavern state 0 or 1",
      "expect": "no Archie/Kyogre event"
    },
    {
      "id": "F2-03",
      "given": "one evidence source",
      "expect": "no confirmed manipulation"
    },
    {
      "id": "F2-04",
      "given": "loss to either guard",
      "expect": "no win state; retry"
    },
    {
      "id": "F2-05",
      "given": "both evidence and wins",
      "expect": "ceasefire eligible"
    },
    {
      "id": "F2-06",
      "given": "reload before reveal",
      "expect": "reveal available"
    },
    {
      "id": "F2-07",
      "given": "reload after reveal",
      "expect": "no duplicate cinematic"
    },
    {
      "id": "F2-08",
      "given": "missing art",
      "expect": "static reveal only if validated sprite available; otherwise defer release"
    },
    {
      "id": "F2-09",
      "given": "one control disabled",
      "expect": "remaining hazard indicated"
    },
    {
      "id": "F2-10",
      "given": "blackout after rescue",
      "expect": "rescue persists"
    },
    {
      "id": "F2-11",
      "given": "report twice",
      "expect": "no duplicate reward"
    },
    {
      "id": "F2-12",
      "given": "leave at every state",
      "expect": "reciprocal exit safe"
    },
    {
      "id": "F2-13",
      "given": "completion",
      "expect": "no capture or ownership assignment"
    },
    {
      "id": "F2-14",
      "given": "copied Build25 save",
      "expect": "no inferred F2 flags; existing progression unchanged"
    },
    {
      "id": "F2-15",
      "given": "completion",
      "expect": "F3 lead only; no Sootopolis or brother reveal"
    }
  ]
}
```
Next F3: Vex tactical interception and maritime logistics evidence; no Hale simultaneous appearance or brother reveal. No compilation or emulator validation.
