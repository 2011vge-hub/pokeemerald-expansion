# G1 — Sootopolis: Hidden in Plain Sight (assessment and evidence)
Design-only continuation of F4 blob 053440899bfc9f308f7e2e552715a8e02ad6b22e. Latest approved late-campaign override 97c6b21693244bb42db5a69bac4c3ac19b901af5; asset library 179f6158f63466cbf96cf2c450a54935c5e143be. No Build26 release dependency.

## Source anchors and regression
Candidate runtime branch neo-emerald/build-26-production-sprint, ancestry not verified. data/maps/SootopolisCity/map.json blob bd85b43b4f6de8bb62326002ed0146bde42feffe: Center (43,31), Mart (17,29), former Gym (31,32), Cave of Origin (31,16), 13 warps, no coordinate events. Preserve existing warp indices and reciprocal exits. Former Gym entrance is a candidate public HQ only, pending map registry and interior audit; do not assume Juan object exists. scripts.inc blob 3a13433a453c616866af91c9eca78f026f4a26b1: OnLoad locks Gym door unless FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE and locks nine houses based on FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN. OnTransition sets visited flag, calls SetWeather, SetLayout and legacy spectator/object repositioning. SetLayout selects LAYOUT_SOOTOPOLIS_CITY_LEGENDS_BATTLE; SetWeather may invoke Common_EventScript_SetAbnormalWeather. OnFrame/OnWarp/OnResume require further inspection. Isolate legacy dispatch in Neo campaign without resetting imported flags; preserve visited flag, safe doors and normal layout. Existing LOCALID_SOOTOPOLIS_STEVEN, MAXIE, ARCHIE, WALLACE and three legendary objects must not become visible through old progression. Do not reuse them as Juan or Null without allocation audit. No ninth Gym or HM Waterfall reward.

## Scene contract (proposed staging)
After F4 report and badge8, Juan receives reef findings at public HQ. He requests a practical assessment: help a stranded maintenance worker on a safe dry access route, then compare the public dispatch ledger and returned equipment receipt. The two records share F3 routing code but disagree on destination. Player investigates a restricted service corridor with Juan's authorization. A guard blocks access; only identify as Null if player has earned faction identification in earlier chapters. Proposed expedition party Drapion 76, Corviknight 77, Rotom-Wash 77; use native trainerbattle with audited free trainer slot, no approved roster replacement. Guard victory and rescue independent; report requires both records, rescue and victory. Juan certifies assessment once through existing rank handler (binding unknown); no new rank constant. Evidence leads to concealed annex in G2, not a public May accusation. No Hale/Vex joint scene, no ritual or blood acquisition explanation. Public HQ remains genuinely useful to civilians.

## Native text draft (not assembled)
```asm
NeoG1_Text_Brief:
    .string "JUAN: Welcome, RANGER.\p"
    .string "First, help our maintenance crew.\p"
    .string "Then check the dispatch records.$"
NeoG1_Text_Rescue:
    .string "The worker is safely ashore.$"
NeoG1_Text_Ledger:
    .string "The routing code matches.\n"
    .string "The destination does not.$"
NeoG1_Text_Receipt:
    .string "A second record bears that code.$"
NeoG1_Text_Guard:
    .string "You have no business down here!$"
NeoG1_Text_Report:
    .string "JUAN: These records disagree.\p"
    .string "Someone used our dispatch system.\p"
    .string "We must inspect the annex.$"
NeoG1_Text_LogRescue:
    .string "Help the maintenance worker.$"
NeoG1_Text_LogRecords:
    .string "Compare both dispatch records.$"
NeoG1_Text_LogGuard:
    .string "Secure the service corridor.$"
NeoG1_Text_LogReport:
    .string "Report your findings to JUAN.$"
NeoG1_Text_LogNext:
    .string "Investigate the restricted annex.$"
```
Proposed labels NeoG1_Brief, Rescue, Ledger, Receipt, Guard, Report, FieldLog (all prefixed NeoG1_). Bind flags only after source audit; use successful battle return, reconstruct object visibility on load, never lock exits. Field Log first missing objective, then report, then annex. Asset dependencies: approved Juan if available (binding unknown), Ranger desk/terminal, maintenance worker, service corridor and guard, public signage; native indexed tiles and verified collision. No assets produced.

## Acceptance fixture
```json
{
  "scene": "G1",
  "bindings": "unallocated",
  "entry": [
    "F4_reported",
    "badge8"
  ],
  "states": [
    "accepted",
    "crew_safe",
    "ledger_read",
    "receipt_read",
    "guard_win",
    "reported"
  ],
  "requires": {
    "reported": [
      "crew_safe",
      "ledger_read",
      "receipt_read",
      "guard_win"
    ]
  },
  "tests": [
    {
      "id": "G1-01",
      "given": "early arrival",
      "expect": "public services accessible; no secret clues"
    },
    {
      "id": "G1-02",
      "given": "badge8 without F4 report",
      "expect": "briefing blocked"
    },
    {
      "id": "G1-03",
      "given": "inspect archive before briefing",
      "expect": "ordinary public text"
    },
    {
      "id": "G1-04",
      "given": "inspect both records in either order",
      "expect": "independent flags"
    },
    {
      "id": "G1-05",
      "given": "evacuation before records",
      "expect": "crew safe persists"
    },
    {
      "id": "G1-06",
      "given": "loss to guard",
      "expect": "no victory; retry"
    },
    {
      "id": "G1-07",
      "given": "leave and return",
      "expect": "completed objectives persist"
    },
    {
      "id": "G1-08",
      "given": "report without all objectives",
      "expect": "first missing objective hint"
    },
    {
      "id": "G1-09",
      "given": "report twice",
      "expect": "no duplicate assessment"
    },
    {
      "id": "G1-10",
      "given": "legacy city state 1–5",
      "expect": "no legendary layout or forced scene"
    },
    {
      "id": "G1-11",
      "given": "old save at former Gym entrance",
      "expect": "safe reciprocal exit"
    },
    {
      "id": "G1-12",
      "given": "public visit",
      "expect": "no Null labels or May reveal"
    },
    {
      "id": "G1-13",
      "given": "all objectives complete",
      "expect": "restricted annex lead only"
    },
    {
      "id": "G1-14",
      "given": "blackout",
      "expect": "Center usable; no reset"
    }
  ]
}
```
Next G2 restricted annex and earned hub discovery; preserve approved May reveal timing. No compile or emulator test.
