# F1 — Two Tides, One Fire: missing survey crew
Design handoff only; post-Brawly, not a Build 26 release dependency. Supersedes no existing storyboard. E6 blob 426c20711f5cac69f1633321a444201b49f0c412; encounter expansion F1–F4 blob 51250b9f044824cec06e9a0bb0aefb775d48aab2; asset library 179f6158f63466cbf96cf2c450a54935c5e143be; continuity 6dd15d533aa6adf72aedd860c51a04375899565a. Latest user directive governs conflicts.

## Verified candidate runtime anchors
On neo-emerald/build-26-production-sprint, data/maps/Underwater_Route128/map.json blob 6ea1c442c03e63ae9d1232801874d4ef69bcf330 has MAP_UNDERWATER_ROUTE128, north connection to MAP_UNDERWATER_ROUTE127, emerge to MAP_ROUTE128, no objects or coord events. Existing warp (38,26,elevation 3) leads to MAP_UNDERWATER_SEAFLOOR_CAVERN warp 0. Preserve indices and hidden items at (38,19) and (69,18). scripts.inc blob 215268cf585cace0091d9402eac0e9667e849fc1 has Underwater_Route128_MapScripts:: and .byte 0. Geometry and lineage not independently verified; do not place objects until collision audit. Surface Route128/scripts.inc blob 06a75d87c4803419719bfa3dc6c5d71083c6c27a dispatches VAR_ROUTE128_STATE=1 to Route128_EventScript_KyogreAwakenedScene and calls abnormal weather on FLAG_SYS_WEATHER_CTRL. Audit all writers and direct callers, cavern entry and reciprocal exit before opening survey; isolate legacy awakening in Neo campaign without clearing existing save flags or removing unrelated trainers. Do not reuse VAR_ROUTE128_STATE for F1.

## Scene contract
Proposed labels (not existing bindings): NeoF1_Brief, NeoF1_HeatStation, NeoF1_PressureStation, NeoF1_MagmaGuard, NeoF1_AquaGuard, NeoF1_FieldSpecialist, NeoF1_Crew, NeoF1_Report, NeoF1_FieldLog. All mission flags below symbolic, allocation UNKNOWN. Briefing at accessible surface Ranger contact after badge7 and verified underwater gear permission; no new HM dependency. Do not require Rank5 if gear grant depends on this mission. Crew rescue and station readings independent; battle guards protect actual access lanes, never the only exit. Crew moved to safe staging after both guard victories and explicit rescue interaction; specialist guards final survey record. Return to surface contact to compare readings. Report sets completion once; no item reward required, no duplicate EXP grant. F2 unlocked by report, not by visiting cavern. No Volcanion sprite, cry, battle or confirmed cause here; no double-agent identity reveal.

## Native text draft (labels proposed; no compiled claim)
```asm
NeoF1_Text_Brief:
    .string "A survey crew is missing.\p"
    .string "Check the heat and pressure\n"
    .string "stations below ROUTE 128.\p"
    .string "Bring the crew home safely.$"
NeoF1_Text_Heat:
    .string "The heat readings are rising.\n"
    .string "You record the measurements.$"
NeoF1_Text_Pressure:
    .string "The pressure readings fluctuate.\n"
    .string "You record the measurements.$"
NeoF1_Text_Crew:
    .string "Our equipment failed.\p"
    .string "Thank you, RANGER! We'll follow\n"
    .string "the marked evacuation route.$"
NeoF1_Text_Report:
    .string "Both teams are following the\n"
    .string "same geothermal signal.\p"
    .string "We still don't know its source.\n"
    .string "Let's keep the crews safe.$"
NeoF1_Text_Log:
    .string "Check both survey stations.\n"
    .string "Find the missing crew.$"
NeoF1_Text_LogReturn:
    .string "Return to the surface contact\n"
    .string "with the survey readings.$"
NeoF1_Text_LogDone:
    .string "Survey complete. Follow the\n"
    .string "geothermal expedition lead.$"
```

## Encounter proposals
Magma guard Coalossal68/Magmortar69/Armarouge70; Aqua guard Clawitzer69/Golisopod70/Kingdra71; specialist Excadrill70/Ceruledge71/Camerupt72. Use existing faction trainer class and competent AI after source audit; trainer IDs UNKNOWN, no mandatory Mega. Loss never marks victory; reentry restores each objective independently. Existing trainer flags may be used only after collision audit. Optional exploration does not gate report.

## State/test fixture
```json
{"scene":"F1","symbols":"proposed; allocation unknown","entry":["badge7","underwater_permission"],"states":["accepted","heat","pressure","magma_win","aqua_win","specialist_win","crew_safe","reported"],"crew_requires":["magma_win","aqua_win"],"report_requires":["accepted","heat","pressure","magma_win","aqua_win","specialist_win","crew_safe"],"tests":[{"id":"F1-01","given":"badge6","expect":"no survey access"},{"id":"F1-02","given":"badge7 without gear","expect":"reachable gear handoff"},{"id":"F1-03","given":"loss at any guard","expect":"no victory state; safe retry"},{"id":"F1-04","given":"one station inspected then reload","expect":"reading persists"},{"id":"F1-05","given":"crew before guards defeated","expect":"no rescue completion"},{"id":"F1-06","given":"crew rescued then blackout","expect":"crew remains safe"},{"id":"F1-07","given":"any report requirement missing","expect":"repeatable log identifies remaining objective"},{"id":"F1-08","given":"all requirements","expect":"report once; F2 eligible"},{"id":"F1-09","given":"repeat report","expect":"no duplicate reward"},{"id":"F1-10","given":"legacy route state 1","expect":"no original awakening in Neo campaign"},{"id":"F1-11","given":"underwater warp and emerge","expect":"safe reciprocal travel"},{"id":"F1-12","given":"copied Build25 save","expect":"no F1 state inferred; prior progression intact"},{"id":"F1-13","given":"F1 completed","expect":"Volcanion remains unseen; no premature reveal"}]}
```
Field Log dispatcher checks missing objectives individually, then return/report, then F2 lead; never consumes state. Asset dependencies: native pressure gauge, heat monitor, Aqua pump and Magma drill, researcher and faction objects, safe staging tiles; reuse approved art after verification, no new legendary assets needed. Next F2: independent communications log and witnessed transfer, temporary evacuation ceasefire, first physical Volcanion reveal only in approved cavern staging; outcome unresolved. No runtime edit, compile or emulator test.
