# H1 — Victory Road final rival
Status: unbound production handoff, not runtime code. G6 verified at e63d81af708bc3fcabbee86d9122da64ebb81e93 (blob 149a2fbb59575540c27116fad482cddd1e24c633). Authority: late-campaign override blob 97c6b21693244bb42db5a69bac4c3ac19b901af5; asset library 179f6158f63466cbf96cf2c450a54935c5e143be. Build26 remains through Wally.
## Exact baseline bindings
On neo-emerald/build-25-preview, data/maps/VictoryRoad_1F/map.json blob 60091daa471f21aca29e960db4c28bed826c56a8 and scripts.inc blob 3b16f26d909433dd0039d8b4fb4d4800ffffed47:
- Two legacy triggers at (2,23),(3,23), elevation 4, VAR_VICTORY_ROAD_1F_STATE=0, WallyBattleTrigger1/2. Isolate both and transition callbacks SetEntranceWallyPos1/2 in Neo mode; do not reset imported state.
- Entrance Wally object at (12,25), LOCALID_VICTORY_ROAD_ENTRANCE_WALLY; exit Wally at (31,9). Preserve allocations, TRAINER_WALLY_VR_1/2, FLAG_DEFEATED_WALLY_VICTORY_ROAD and both hide flags. Do not substitute rival into those IDs. Suppress obsolete appearances in Neo mode without deleting/reordering object slots. Adult Wally rematch remains separate.
- Preserve all five warps in order, especially Ever Grande exits (15,40) and (39,5); preserve Edgar, Hope, Albert, Katelynn, Quincy, Max Elixir, PP Up and hidden Ultra Ball.
- Proposed rival staging near north exit, not on warp; actual collision/elevation and bypass routes must be checked. Add independent object slots only after capacity audit. Use approved Nessa/Vern art, opposite player selection. Hale is rival's parent; no new family revelation.
## Script draft
Symbols FLAG_NEO_H1_RIVAL_WIN and NeoH1_BattleDispatch are unallocated. Dispatch must return TRUE only on actual victory, FALSE otherwise; on blackout engine may terminate script. Do not register until bound. Reuse verified starter-selection mechanism, not Wally trainer flags.
```asm
NeoH1_Encounter::
    lockall
    call NeoG6_CheckAdmission
    goto_if_ne VAR_RESULT, TRUE, NeoH1_Blocked
    goto_if_set FLAG_NEO_H1_RIVAL_WIN, NeoH1_Complete
    msgbox NeoH1_Text_Challenge, MSGBOX_DEFAULT
    call NeoH1_BattleDispatch
    goto_if_ne VAR_RESULT, TRUE, NeoH1_Release
    setflag FLAG_NEO_H1_RIVAL_WIN
NeoH1_Complete:
    msgbox NeoH1_Text_Complete, MSGBOX_DEFAULT
NeoH1_Release:
    releaseall
    end
NeoH1_Blocked:
    msgbox NeoH1_Text_Blocked, MSGBOX_DEFAULT
    releaseall
    end
NeoH1_Text_Challenge:
    .string "We've come a long way since\n"
    .string "our first assignment.\p"
    .string "One last battle before the\n"
    .string "POKéMON LEAGUE!$"
NeoH1_Text_Complete:
    .string "Show them what a RANGER\n"
    .string "can do!$"
NeoH1_Text_Blocked:
    .string "Our assignment isn't finished\n"
    .string "yet.$"
```
League forward guard must require G6 admission and H1 victory, never block retreat or healing. On reload reconstruct rival from independent victory flag; no item reward or rank change. Field Log read-only: before G6 show current mission; after G6 before H1 show "Meet your rival in VICTORY ROAD."; after H1 show "Challenge the POKéMON LEAGUE." Proposed levels 80–83, preserve existing starter-dependent species and Mega eligibility; AI proposal smart move choice and switching where supported. Exact IDs, parties and graphics constants unresolved; no numeric allocations.
## Acceptance fixture (not executed)
```json
{
  "scene": "H1",
  "status": "unbound",
  "tests": [
    [
      "g6_incomplete",
      "no_battle"
    ],
    [
      "male_player",
      "opposite_rival"
    ],
    [
      "female_player",
      "opposite_rival"
    ],
    [
      "each_starter",
      "correct_party"
    ],
    [
      "loss",
      "retry"
    ],
    [
      "win",
      "persist"
    ],
    [
      "reload_after_win",
      "no_repeat"
    ],
    [
      "legacy_wally_defeated",
      "no_h1_credit"
    ],
    [
      "legacy_state_1_or_2",
      "no_old_staging"
    ],
    [
      "both_legacy_triggers",
      "no_wally_battle"
    ],
    [
      "north_exit_bypass",
      "league_guard_blocks"
    ],
    [
      "retreat",
      "allowed"
    ],
    [
      "all_five_warps",
      "unchanged"
    ],
    [
      "field_log",
      "read_only"
    ],
    [
      "repeat_interaction",
      "no_reward"
    ],
    [
      "old_champion_save",
      "migration_review_no_trap"
    ]
  ]
}
```
Next: verify successor ancestry, actual rival constants and gender/starter dispatch, consolidated continuity, collision and object capacity. H2 League room transition audit after H1. No runtime edits, compile or emulator test.
