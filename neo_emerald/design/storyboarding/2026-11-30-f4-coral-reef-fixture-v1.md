# F4 — Coral and the Dying Reef
Design-only continuation of F3 (blob b4b600bd413805adf67cfa225d32d48affb05779). Encounter expansion 51250b9f044824cec06e9a0bb0aefb775d48aab2; override 97c6b21693244bb42db5a69bac4c3ac19b901af5; asset library 179f6158f63466cbf96cf2c450a54935c5e143be; continuity 6dd15d533aa6adf72aedd860c51a04375899565a. Not a Build26 release dependency.

## Verified source anchors
Candidate runtime branch neo-emerald/build-26-production-sprint, ancestry unverified. data/maps/PacifidlogTown/map.json blob 2e32158109791ffa869b042cedc7708c8d3cd663: six existing warps (Center and five houses), three NPCs, no coordinate events; connections Route132 west and Route131 east. Preserve warp indices, houses and Center. scripts.inc blob 384fa0753cddb6e3d3ca1cfebb47e919ae1a689f: PacifidlogTown_OnTransition sets FLAG_VISITED_PACIFIDLOG_TOWN; OnResume sets STEP_CB_PACIFIDLOG_BRIDGE; retain both. Candidate Gym path data/maps/PacifidlogTown_Gym/scripts.inc returned HTTP404; do not infer no Gym elsewhere. Search map registry before allocating new map. Route131 map blob c1e127092baf13647d12216b3381399868ee8457: eight swimmer objects and Sky Pillar entrance warp (36,6), preserve. Route131 scripts blob 17060c183b8fa48dcb315b0d273f78c5ff8cdfef: Route131_OnTransition calls legacy weather when VAR_SOOTOPOLIS_CITY_STATE >=4 and unconditionally calls Route131_EventScript_SetLayout (LAYOUT_ROUTE131_SKY_PILLAR). Audit weather caller and both layouts before adding objects; no new writes to legacy variables. Existing TRAINER_RELI_AND_IAN double battle shared by two objects; preserve. No dive connection declared in Route131 map; do not place underwater entrance there without audited new reciprocal connection. Use verified existing dive site or dedicated reef map after geometry audit. Exact gear, Gym, object, trainer and flag bindings UNKNOWN.

## Scene and integration contract
Coral receives F3 routing record at a dry monitoring station in Pacifidlog. Two independent sample interactions at reachable underwater stations (temperature and suspended sediment); no consumable item required. A stranded technician is blocked by a remaining Null guard seeking the routing record. Proposed guard party Drapion73, Toxicroak74, Skuntank74; verify available trainer slot and AI, do not overwrite approved teams. After victory, player activates marked safety beacon and escorts technician via verified safe exit; no timed escort. Restore station operation only after both samples and rescue. Coral explains evidence indicates local stress, not proof of universal cause. Visual recovery is operational equipment and safe crew, not instant reef restoration. Gym eligibility requires F4 report and seven prior badges; preserve approved Coral roster Glimmora, Toxapex, Overqwil, Dragalge, Sneasler, Mega Gengar; proposed levels 73/74/75/75/76/77. Venom Badge and Sludge Bomb; verify existing reward constants, battle handler and Mega AI. Badge and TM independent persistent claims; full bag retry without rebattle. No automatic League unlock. Postbadge report points to Sootopolis Ranger assessment with Juan; no public Null hub reveal.

Proposed event labels NeoF4_Briefing, NeoF4_SampleA, NeoF4_SampleB, NeoF4_Guard, NeoF4_Rescue, NeoF4_Restore, NeoF4_Report, NeoF4_GymGate, NeoF4_FieldLog. All new bindings unallocated. Use native trainerbattle handler; set victory only after successful return. Reconstruct NPC visibility on load; never consume samples or lock exits. Field Log selects first incomplete objective, then Gym, then Sootopolis. No new major canon.

## Native text draft (not assembled)
```asm
NeoF4_Text_Briefing:
    .string "CORAL: The reef is struggling.\p"
    .string "Two stations stopped reporting.\n"
    .string "One technician is missing.$"
NeoF4_Text_SampleA:
    .string "Heat readings recorded.$"
NeoF4_Text_SampleB:
    .string "Sediment readings recorded.$"
NeoF4_Text_Guard:
    .string "Hand over that routing record!$"
NeoF4_Text_Rescue:
    .string "The safety beacon is active.\n"
    .string "The technician can return.$"
NeoF4_Text_Report:
    .string "CORAL: We can monitor it again.\p"
    .string "Healing the reef takes time.\p"
    .string "You have earned a challenge.$"
NeoF4_Text_Gate:
    .string "Finish the reef survey first.$"
NeoF4_Text_After:
    .string "Take your findings to SOOTOPOLIS.\n"
    .string "JUAN is expecting a RANGER.$"
NeoF4_Text_LogSamples:
    .string "Inspect both reef stations.$"
NeoF4_Text_LogRescue:
    .string "Rescue the missing technician.$"
NeoF4_Text_LogReport:
    .string "Report your findings to CORAL.$"
NeoF4_Text_LogGym:
    .string "Challenge the PACIFIDLOG GYM.$"
NeoF4_Text_LogNext:
    .string "Report to JUAN in SOOTOPOLIS.$"
```
Asset dependencies: approved Coral art (runtime binding unverified), technician, Null guard, reef monitoring terminal, beacon off/on, damaged/operational station, native underwater reef tiles and safe surfacing marker. Preserve bridge callback and indexed palette budgets. No asset integration claimed.

## Machine-readable acceptance fixture
```json
{
  "scene": "F4",
  "bindings": "unallocated",
  "entry": [
    "F3_reported",
    "badge7",
    "underwater_permission"
  ],
  "states": [
    "accepted",
    "sample_a",
    "sample_b",
    "guard_win",
    "crew_safe",
    "station_restored",
    "reported",
    "coral_win",
    "tm_claimed"
  ],
  "requires": {
    "crew_safe": [
      "guard_win"
    ],
    "station_restored": [
      "sample_a",
      "sample_b",
      "crew_safe"
    ],
    "reported": [
      "station_restored"
    ],
    "coral_win": [
      "reported",
      "badge7"
    ],
    "tm_claimed": [
      "coral_win"
    ]
  },
  "tests": [
    {
      "id": "F4-01",
      "given": "F3 incomplete",
      "expect": "briefing gives safe return hint; Gym locked"
    },
    {
      "id": "F4-02",
      "given": "seven badges absent",
      "expect": "Gym locked even if samples present"
    },
    {
      "id": "F4-03",
      "given": "no underwater permission",
      "expect": "no forced dive; certification hint"
    },
    {
      "id": "F4-04",
      "given": "sample A twice",
      "expect": "one state transition"
    },
    {
      "id": "F4-05",
      "given": "sample B before A",
      "expect": "both independently obtainable"
    },
    {
      "id": "F4-06",
      "given": "loss to guard",
      "expect": "no victory state; retry"
    },
    {
      "id": "F4-07",
      "given": "rescue then blackout",
      "expect": "crew remains safe"
    },
    {
      "id": "F4-08",
      "given": "leave underwater",
      "expect": "reciprocal surfacing remains usable"
    },
    {
      "id": "F4-09",
      "given": "both samples but crew unsafe",
      "expect": "report incomplete"
    },
    {
      "id": "F4-10",
      "given": "report twice",
      "expect": "no duplicate reward"
    },
    {
      "id": "F4-11",
      "given": "Coral loss",
      "expect": "Gym remains eligible; no badge"
    },
    {
      "id": "F4-12",
      "given": "Coral win and full bag",
      "expect": "badge persists; TM retry only"
    },
    {
      "id": "F4-13",
      "given": "reload after win",
      "expect": "no duplicate badge or TM"
    },
    {
      "id": "F4-14",
      "given": "legacy weather state set",
      "expect": "no new weather or awakening writes"
    },
    {
      "id": "F4-15",
      "given": "copied Build25 save",
      "expect": "no inferred reef completion"
    },
    {
      "id": "F4-16",
      "given": "badge8 earned",
      "expect": "Sootopolis crisis lead; League not automatically open"
    }
  ]
}
```
Next G1 Sootopolis assessment and earned hidden-hub reveal. No compile or emulator test.
