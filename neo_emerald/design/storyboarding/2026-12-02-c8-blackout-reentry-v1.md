# C8 Blackout Protocol — bounded integration handoff
Previous deliverable 499bea39b4b965fc284a5f56b5d476ddbf3ea223; cargo package retrieved (blob 15aa63bc56e7f5dd72ce9de5c77dfd7bd46af297). Runtime inspected on neo-emerald/build-26-production-sprint; not a verified immutable head. Authority encounter expansion C1–C3 blob 51250b9f044824cec06e9a0bb0aefb775d48aab2 and asset library 179f6158f63466cbf96cf2c450a54935c5e143be.
## Existing working spine
MauvilleCity/scripts.inc blob 4d1ca23e1aa8e05b5a535a22611209f73964f4e7 lines 33–41, 679–714: badge4 -> engineer -> Basement Key -> FLAG_NEO_GRID_ASSIGNED -> shuttle records escape warp -> MAP_NEW_MAUVILLE_ENTRANCE (4,5). Red switch in NewMauville_Inside/scripts.inc (f7b911d508a2c50460b522f5ef1ea507338f3cab) sets VAR_NEW_MAUVILLE_STATE=2 and generator off metatiles. Engineer reports once, removes LOCALID_MAUVILLE_GYM_SAFETY, credits mission. Existing Field Log (5e1aec2eef26c3fe34a2e862725b65526c7a6e05) tracks assignment, generator and report. Preserve these; no new mandatory gate until all tasks accessible.
## Immediate native patch draft
MauvilleCity_Gym/scripts.inc: badge5 currently jumps to initial trainerbattle_single TRAINER_WATTSON_1. Imported badge5 without trainer flag risks repeat victory and duplicate VAR_PETALBURG_GYM_STATE increment. Insert badge5 dispatch immediately after faceplayer, before badge1–4 checks, remove old badge5 jump. Add:
```asm
MauvilleCity_Gym_NeoBadgeRecovery:
    goto_if_unset FLAG_NEO_RECEIVED_TM_THUNDERBOLT, MauvilleCity_Gym_EventScript_GiveShockWave2
    goto_if_not_defeated TRAINER_WATTSON_1, MauvilleCity_Gym_NeoBadgeDirections
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, MauvilleCity_Gym_EventScript_WattsonRematch
MauvilleCity_Gym_NeoBadgeDirections:
    msgbox NeoEast_DispatchText, MSGBOX_DEFAULT
    release
    end
```
Do not set trainer flag blindly; existing legitimate rematches preserved. Audit puzzle state separately: badge5 should deactivate puzzle on load even if FLAG_DEFEATED_MAUVILLE_GYM absent. Existing deactivate label ends script; add badge5 branch before current defeated check. Existing victory callback and Thunderbolt flag untouched.
Replace Wattson intro text only after locating exact definition; proposed native text:
```asm
MauvilleCity_Gym_Text_WattsonIntro:
    .string "WATTSON: Now, where did I put\p"
    .string "my notes? Ah! Never mind.\p"
    .string "You isolated the old generator.\n"
    .string "Let's see how you handle a surge!$"
```
Preserve TRAINER_WATTSON_1 and current party/AI; approved ace48, actual party not retrieved. No new Mega or roster replacement.
## Expanded scene draft (conditional, not mandatory yet)
Two substations and technician evacuation before central relay. Reuse native utility tiles, worker art, existing generator; actual station coordinates and object IDs unknown. Proposed persistent symbolic flags FLAG_NEO_GRID_STATION_A/B, FLAG_NEO_GRID_CREW_SAFE, FLAG_NEO_GRID_RELAY_WON; allocate only after audit. Each station interaction checks badge4 and GRID_ASSIGNED, sets its own flag once; technician interaction confirms both stations isolated and safe exit, sets CREW_SAFE; relay officer battle requires crew safe, sets RELAY_WON only in verified victory callback. Proposed Null scout Rotom42/Klang43/Houndoom43 and officer Corviknight44/Magneton44/Absol45 (existing roster wins; trainer IDs unknown). No forced partner battle. Vex brief retreat only if approved asset and existing event binding available; Hale absent, no identity reveal. Evidence text: "These access codes use a RANGER\nformat. Who entered them is unclear.$" No attribution of all outages to Null.
Existing VAR_NEW_MAUVILLE_STATE=2 or GRID_REPORTED or badge5 on imported saves bypass new tasks. Do not reset generator or replay mission credit. New gate at red switch only after all station/crew/relay bindings tested. Field Log after assignment: first missing station, second station, crew, relay, red switch, engineer report, Gym. Read-only; existing later badge dispatch wins. Existing shuttle and reciprocal exit remain available at every state. Diagnostic module and Rank4 eligibility must use existing audited reward path, no invented item or rank ID.
## Machine-readable acceptance fixtures (not executed)
```json
[
  {
    "id": "C801",
    "pre": "badge3",
    "action": "engineer",
    "expect": "no assignment"
  },
  {
    "id": "C802",
    "pre": "badge4, full bag",
    "action": "accept",
    "expect": "retry without assignment"
  },
  {
    "id": "C803",
    "pre": "badge4",
    "action": "decline shuttle",
    "expect": "retain key and assignment"
  },
  {
    "id": "C804",
    "pre": "assigned",
    "action": "shuttle, escape rope",
    "expect": "return to recorded outdoor tile"
  },
  {
    "id": "C805",
    "pre": "assigned",
    "action": "lose relay battle",
    "expect": "no relay victory flag"
  },
  {
    "id": "C806",
    "pre": "tasks complete",
    "action": "red switch, reload",
    "expect": "generator remains off"
  },
  {
    "id": "C807",
    "pre": "state2 imported",
    "action": "engineer twice",
    "expect": "one mission credit"
  },
  {
    "id": "C808",
    "pre": "grid reported",
    "action": "lose Wattson",
    "expect": "no badge5"
  },
  {
    "id": "C809",
    "pre": "badge5, trainer flag absent",
    "action": "talk Wattson",
    "expect": "no initial battle or duplicate badge"
  },
  {
    "id": "C810",
    "pre": "badge5, reward absent",
    "action": "full bag then retry",
    "expect": "Thunderbolt once"
  },
  {
    "id": "C811",
    "pre": "badge5",
    "action": "reload gym",
    "expect": "puzzle inactive"
  },
  {
    "id": "C812",
    "pre": "badge5",
    "action": "Field Log",
    "expect": "existing eastern/Petalburg dispatch"
  }
]
```
Next: verify actual Wally Gym and eastern dispatch, preserve double battle and post-Wally Littleroot gate. No compile, emulator, or runtime integration performed.
