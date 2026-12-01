# G6 — The Future of Hoenn
Status: unbound integration draft; no runtime registration. Follows G5 commit 102136d1d4f4556606677d5d1955f140f26ff78f (verified blob ef43908fde241c60215370f47f22f507f09652c4). Authority: late-campaign override blob 97c6b21693244bb42db5a69bac4c3ac19b901af5. Build26 remains through Wally.
## Resolution contract
Require all eight ordinal badges, FLAG_NEO_G4_MAY_WIN and FLAG_NEO_G5_ENCOUNTER_WON (proposed). Final resolution, May/Vex fate, Arceus departure and Bell disposition remain approval-dependent. Do not infer them from battle victory. Proposed FLAG_NEO_G6_RESOLVED commits only after approved resolution and cleanup; FLAG_NEO_G6_REPORTED commits after Hale report. No reward or rank advancement invented. Restore controls, palette, camera, audio and previous weather; preserve global weather flags. Interrupted resolution resumes safely; no repeat battles or duplicate reward. Field Log read-only, no early spoilers.
## Verified baseline anchors (neo-emerald/build-25-preview; successor not verified)
- data/maps/EverGrandeCity/map.json blob 0502a9f5271f6d8ab5a4afbf3b51d37bbfcf4043: four warps, index 0 League lobby (18,5), index 1 Center (27,48), indices 2/3 Victory Road entrances (18,41)/(18,27). Preserve indices and exits. Route128 connection. No object events. Do not use visited triggers as admission.
- data/maps/EverGrandeCity/scripts.inc blob de1ad9189d8c7af547584fd28d1fcba32a73a6a5: transition weather handler, visited flag, signs; no crisis gate.
- data/maps/EverGrandeCity_PokemonLeague_1F/scripts.inc blob 743ad42676c9d0002988df3464cd0637616658e0: DoorGuard and NeoValidateAdmission already check all eight badges, but not crisis. Both must use shared predicate before FLAG_ENTERED_ELITE_FOUR shortcut. Existing NeoRevokeAdmission clears flag; do not expand destructive behavior for imported saves without migration policy. Block forward access, retain exit/heal; audit interior entry and existing champion saves. Preserve guards, nurse, clerk and respawn.
- data/maps/VictoryRoad_1F/scripts.inc blob 3b16f26d909433dd0039d8b4fb4d4800ffffed47: two legacy Wally triggers, TRAINER_WALLY_VR_1, TRAINER_WALLY_VR_2, FLAG_DEFEATED_WALLY_VICTORY_ROAD, VAR_VICTORY_ROAD_1F_STATE. Adult Wally is badge 6 leader; do not reuse his IDs for Nessa/Vern. Isolate legacy triggers only after checking map bindings; final rival trainer IDs and gender selection unresolved. Preserve optional adult Wally rematch if continuity approves.
## Native draft (symbols unallocated; do not register)
```asm
NeoG6_CheckAdmission::
    setvar VAR_RESULT, FALSE
    goto_if_unset FLAG_BADGE01_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE02_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE03_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE04_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE05_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE06_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE07_GET, NeoG6_CheckDone
    goto_if_unset FLAG_BADGE08_GET, NeoG6_CheckDone
    goto_if_unset FLAG_NEO_G4_MAY_WIN, NeoG6_CheckDone
    goto_if_unset FLAG_NEO_G5_ENCOUNTER_WON, NeoG6_CheckDone
    goto_if_unset FLAG_NEO_G6_RESOLVED, NeoG6_CheckDone
    goto_if_unset FLAG_NEO_G6_REPORTED, NeoG6_CheckDone
    setvar VAR_RESULT, TRUE
NeoG6_CheckDone:
    return
NeoG6_Report::
    lockall
    goto_if_unset FLAG_NEO_G6_RESOLVED, NeoG6_Blocked
    goto_if_set FLAG_NEO_G6_REPORTED, NeoG6_Ready
    msgbox NeoG6_Text_Hale, MSGBOX_DEFAULT
    setflag FLAG_NEO_G6_REPORTED
NeoG6_Ready:
    msgbox NeoG6_Text_Ready, MSGBOX_DEFAULT
    releaseall
    end
NeoG6_Blocked:
    msgbox NeoG6_Text_Blocked, MSGBOX_DEFAULT
    releaseall
    end
NeoG6_Text_Hale:
    .string "HALE: We have much work\n"
    .string "ahead of us.$"
NeoG6_Text_Ready:
    .string "Your assignment is complete.\p"
    .string "The road to the LEAGUE awaits.$"
NeoG6_Text_Blocked:
    .string "Your RANGER assignment is\n"
    .string "not yet complete.$"
```
Report must be bound only to post-resolution Hale; actual resolution callback intentionally absent. Shared predicate called before forward warps/guard admission, never on retreat. Final rival encounter after admission, victory-only persistent flag, retry on loss, no forced roster or AI until actual IDs verified. Preserve existing parties; proposed League levels Giovanni 83–85, Wallace 85–87, twins 87–89, Steven 89–91, Brendan 92–95 per override, not approved exact tuning. Assets: existing Hale and rival sprites, A05 cleanup; no new art assumed. Verify collision, guard positions, rival movement and sprite bindings.
## Machine-readable acceptance (authored not executed)
```json
{
  "scene": "G6",
  "tests": [
    {
      "given": "badge8_only",
      "expect": "locked"
    },
    {
      "given": "missing_any_badge",
      "expect": "locked"
    },
    {
      "given": "may_win_only",
      "expect": "locked"
    },
    {
      "given": "arceus_win",
      "expect": "resolution_available"
    },
    {
      "given": "unapproved_resolution",
      "expect": "locked"
    },
    {
      "given": "interrupted_resolution",
      "expect": "safe_reentry"
    },
    {
      "given": "resolved_unreported",
      "expect": "locked"
    },
    {
      "given": "report_complete",
      "expect": "eligible"
    },
    {
      "given": "repeat_report",
      "expect": "no_duplicate_reward"
    },
    {
      "given": "legacy_entered_elite_four",
      "expect": "no_forward_bypass"
    },
    {
      "given": "old_champion_save",
      "expect": "migration_review_no_trap"
    },
    {
      "given": "both_victory_road_entrances",
      "expect": "same_gate"
    },
    {
      "given": "retreat",
      "expect": "always_possible"
    },
    {
      "given": "lobby_heal",
      "expect": "available"
    },
    {
      "given": "rival_loss",
      "expect": "retry"
    },
    {
      "given": "rival_win",
      "expect": "no_repeat"
    },
    {
      "given": "field_log",
      "expect": "read_only"
    },
    {
      "given": "summit_exit",
      "expect": "effects_restored"
    }
  ]
}
```
Next: verify successor ancestry, consolidated continuity and asset bindings; audit final rival actual trainer allocation and League room entry scripts. No runtime changes or compilation.
