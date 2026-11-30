# F3 — Vex tactical interception
Design-only continuation; not Build 26 release dependency. F2 verified blob 74838e8f010b6e56ea5f96b330b5eb0939eadadf; encounter expansion 51250b9f044824cec06e9a0bb0aefb775d48aab2; override 97c6b21693244bb42db5a69bac4c3ac19b901af5; asset library 179f6158f63466cbf96cf2c450a54935c5e143be; continuity 6dd15d533aa6adf72aedd860c51a04375899565a. No previous storyboard superseded.

## Candidate source
On neo-emerald/build-26-production-sprint (ancestry unverified), data/maps/Route129/map.json c87f21f99f2e01ff814fae9397795ec24a354bec connects Route128 north, Route130 west, UnderwaterRoute129 via dive. Five existing swimmer objects, no warps/coord/bg events. scripts.inc 7055675a0e4103d336be067560aa6edd37a2976d binds TRAINER_CHASE, TRAINER_ALLISON, TRAINER_REED, TRAINER_TISHA, TRAINER_CLARENCE; preserve these IDs and objects. Route129_OnTransition and Route129_OnLoad invoke legacy abnormal weather based on VAR_SOOTOPOLIS_CITY_STATE, FLAG_SYS_WEATHER_CTRL and VAR_ABNORMAL_WEATHER_LOCATION; Route129_OnFrame invokes cleanup. Audit all callers before opening route; never reuse these variables for F3 or clear imported flags. Route129 is a transit candidate, not a verified dry staging map. Place interception on validated dry platform/interior accessible from maritime route, not on unsupported ocean tiles. Exact map, collision, warp, gear, trainer and object bindings UNKNOWN. Preserve reciprocal access.

## Scene contract
F2 report directs Ranger to inspect a cargo routing record at a maritime relay. Null guards intercept the player; two coordinated encounters, sequential singles fallback if double support unavailable. Proposed guard A Corviknight72/Rotom-Wash73; guard B Absol72/Kingambit73. Vex orders withdrawal of equipment but stops when a civilian crew is endangered. Player clears marked evacuation route, then challenges Vex after crew safe. Proposed expedition party only: Bisharp72, Mienshao73, Houndoom74, Aegislash75; reconcile established Vex roster before allocation; no replacement of approved party, no forced Mega. Use existing competent AI and verified moves. Vex withdraws after battle, leaving routing record with repeated cargo codes and reef monitoring destination; no named headquarters, embedded identities or ritual details. Record supports logistics link, not proof of responsibility for every disaster. No Hale appearance or radio exchange during scene; no rival family recognition. No decision on Volcanion ownership.

Proposed event labels NeoF3_Entry, NeoF3_CargoLog, NeoF3_GuardA, NeoF3_GuardB, NeoF3_Evacuation, NeoF3_Rescue, NeoF3_VexBattle, NeoF3_Record, NeoF3_Report, NeoF3_FieldLog. Bind existing flags only after audit; independent persistent states below. Set battle win only after victory; no reward on loss. Report idempotent; no new item required, evidence stored as mission state. Restore object visibility from state on map load. Never lock exit; release movement after each short scene.

## Native text draft
```asm
NeoF3_Text_Cargo:
    .string "The cargo codes match the\n"
    .string "records from the cavern.$"
NeoF3_Text_Guard:
    .string "Hold your position!\n"
    .string "Secure the relay!$"
NeoF3_Text_VexOrder:
    .string "VEX: Leave the equipment.\p"
    .string "Get those people to safety!$"
NeoF3_Text_Vex:
    .string "The most drastic era requires\n"
    .string "the most drastic resolutions.$"
NeoF3_Text_VexAfter:
    .string "You saved them. Good.\p"
    .string "But this changes nothing.$"
NeoF3_Text_Record:
    .string "The routing record points to\n"
    .string "a reef monitoring station.$"
NeoF3_Text_Report:
    .string "Take these findings to CORAL.\n"
    .string "She knows the reef.$"
NeoF3_Text_LogCargo:
    .string "Inspect the maritime relay.$"
NeoF3_Text_LogGuards:
    .string "Secure the relay approach.$"
NeoF3_Text_LogRescue:
    .string "Guide the crew to safety.$"
NeoF3_Text_LogBattle:
    .string "Confront the NULL officer.$"
NeoF3_Text_LogRecord:
    .string "Recover the routing record.$"
NeoF3_Text_LogReturn:
    .string "Report the maritime findings.$"
```
Field Log selects first incomplete objective; repeatable, no state consumption. Asset dependencies: approved Vex masked overworld/battle art (verify runtime references), Null guards, Ranger rescue crew, relay terminal and cargo cases, safe dry platform, evacuation markers. No new portrait or unmasking. Validate indexed palettes, collision and object slots; no claim assets installed.

## Acceptance fixture
```json
{
  "scene": "F3",
  "status": "draft; all new bindings unallocated",
  "entry": [
    "F2_reported",
    "badge7",
    "underwater_permission"
  ],
  "states": [
    "accepted",
    "cargo_log",
    "guard_a_win",
    "guard_b_win",
    "evacuation_order",
    "crew_safe",
    "vex_win",
    "routing_record",
    "reported"
  ],
  "requires": {
    "evacuation_order": [
      "cargo_log",
      "guard_a_win",
      "guard_b_win"
    ],
    "vex_win": [
      "crew_safe"
    ],
    "routing_record": [
      "vex_win"
    ],
    "reported": [
      "routing_record"
    ]
  },
  "tests": [
    {
      "id": "F3-01",
      "given": "F2 incomplete",
      "expect": "entry unavailable; exit safe"
    },
    {
      "id": "F3-02",
      "given": "loss to either guard",
      "expect": "no win flag; retry"
    },
    {
      "id": "F3-03",
      "given": "one guard won then reload",
      "expect": "first win persists"
    },
    {
      "id": "F3-04",
      "given": "evacuation incomplete",
      "expect": "Vex challenge unavailable"
    },
    {
      "id": "F3-05",
      "given": "crew safe then blackout",
      "expect": "crew stays safe"
    },
    {
      "id": "F3-06",
      "given": "Vex loss",
      "expect": "retry without replaying evacuation"
    },
    {
      "id": "F3-07",
      "given": "Vex win then reload",
      "expect": "record remains obtainable"
    },
    {
      "id": "F3-08",
      "given": "report twice",
      "expect": "no duplicate reward"
    },
    {
      "id": "F3-09",
      "given": "legacy weather flags set",
      "expect": "no new awakening or weather writes"
    },
    {
      "id": "F3-10",
      "given": "Hale or rival nearby",
      "expect": "no simultaneous Hale appearance or family disclosure"
    },
    {
      "id": "F3-11",
      "given": "copied Build25 save",
      "expect": "no inferred F3 completion"
    },
    {
      "id": "F3-12",
      "given": "leave at each stage",
      "expect": "safe reciprocal exit"
    },
    {
      "id": "F3-13",
      "given": "completion",
      "expect": "Coral reef lead only; no Sootopolis reveal"
    }
  ]
}
```
Next F4 Coral reef sampling/rescue and Gym eligibility; verify Pacifidlog map and legacy scripts. No compile or emulator test.
