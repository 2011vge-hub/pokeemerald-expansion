# H2 — League and Hall of Fame integration fixture
Status: source-audited draft, not runtime integrated. Predecessor H1 immutable commit eb1637ef78d4ea5de966b15eadcfcfbcca94f7af, blob 1f137102a184db882f943d54b049a405b8188def verified. Runtime reference neo-emerald/build-25-preview only; successor ancestry and consolidated continuity unverified. Late override blob 97c6b21693244bb42db5a69bac4c3ac19b901af5. Build26 through Wally unaffected.

## Existing bindings (do not reallocate)
All paths below under data/maps/EverGrandeCity_<room>/scripts.inc:
- SidneysRoom: TRAINER_NEO_GIOVANNI, FLAG_DEFEATED_ELITE_4_SIDNEY, state 1.
- PhoebesRoom: TRAINER_WALLACE, FLAG_DEFEATED_ELITE_4_PHOEBE, state 2.
- GlaciasRoom: TRAINER_TATE_AND_LIZA_1, FLAG_DEFEATED_ELITE_4_GLACIA, state 3; double battle already implemented. Tate (6,5), Liza (7,5), LOCALID_NEO_LIZA bound to EverGrandeCity_GlaciasRoom_NeoWithdraw. Preserve warps (6,13) Hall2 and (6,2) Hall3.
- DrakesRoom: TRAINER_STEVEN, FLAG_DEFEATED_ELITE_4_DRAKE, state 4.
- ChampionsRoom: TRAINER_BRENDAN_PLACEHOLDER; active entry calls legacy-named Wallace script, then direct Hall of Fame warp (7,16). Preserve trainer allocation and verify actual party and portrait before changing.
- HallOfFame: LOCALID_HALL_OF_FAME_WALLACE is currently OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL at (6,16); champion room uses same graphic at (6,5). Bind approved adult Brendan artwork, not young rival. Keep local IDs. Legacy rival and Birch objects overlap (6,12) in champion room; leave dormant unless collision and canon verified.
- HallOfFame calls EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags then gender-specific respawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F or HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F, then special GameClear. **Critical:** ruined Littleroot makes these respawns suspect. Verify actual safe Ranger HQ heal location and GameClear behavior; do not invent ID or remove native Hall of Fame recording.

## Admission and recovery
PokemonLeague_1F already has NeoValidateAdmission and NeoRevokeAdmission, checking badges only. Extend both transition and forward guard using G6 predicate and H1 victory; old FLAG_ENTERED_ELITE_FOUR must not bypass. Never block lobby exit/healing. Preserve completed historical Hall of Fame records. In-progress imported saves inside League must have safe recovery without forced narrative completion. No new flags allocated here.
Existing Liza withdrawal clears four Elite Four flags, resets VAR_ELITE_4_STATE to 0 and warps lobby (9,9). Verify trainer defeated flags are reset by native engine as well; reuse verified native reset routine if required. Do not clear H1, badges, story flags or historical champion records. Loss in any room must reset current attempt through native blackout; test rather than assume. Champion entry must require four current-attempt wins; no Hall of Fame warp on loss. Guard direct Hall of Fame entry with verified current-attempt champion victory semantics (unbound). Preserve repeat championships.

## Native text draft (replace text bodies only after binding review)
```asm
NeoH2_Text_AdmissionBlocked:
    .string "Your RANGER assignment is\n"
    .string "not yet complete.$"
NeoH2_Text_RivalBlocked:
    .string "Your rival awaits you in\n"
    .string "VICTORY ROAD.$"
NeoH2_Text_ChampionIntro:
    .string "BRENDAN: Welcome, RANGER!\p"
    .string "You've protected HOENN. Now\n"
    .string "show me your strength.$"
NeoH2_Text_ChampionVictory:
    .string "You've earned your place in\n"
    .string "the HALL OF FAME.$"
NeoH2_Text_FieldLog:
    .string "Challenge the POKéMON LEAGUE.$"
```
Field Log read-only; before admission defer to G6/H1; after native game clear show postgame objective only when approved. No additional item or rank reward. Proposed levels Giovanni 83–85, Wallace 85–87 (Milotic ace), twins 87–89 double, Steven 89–91, Brendan 92–95. Preserve species, moves and AI until actual parties audited; smart move choice/switching and one Mega per battle proposed, no new roster approval. Asset library retrieved but no specific adult Brendan binding verified. Art dependency: approved adult black-haired Brendan battle sprite and overworld, existing Elite Four designs, distinct twin sprites.

## Machine-readable regression specification
```json
{
  "scene": "H2",
  "status": "uncompiled",
  "tests": [
    [
      "eight_badges_only",
      "blocked"
    ],
    [
      "legacy_entered_flag",
      "cannot_bypass"
    ],
    [
      "g6_without_h1",
      "blocked"
    ],
    [
      "g6_and_h1",
      "admitted"
    ],
    [
      "giovanni_win",
      "state_1_forward"
    ],
    [
      "wallace_win",
      "state_2_forward"
    ],
    [
      "twins_one_usable",
      "no_win_liza_exit_available"
    ],
    [
      "liza_decline",
      "state_unchanged"
    ],
    [
      "liza_accept",
      "lobby_attempt_reset"
    ],
    [
      "twins_two_usable",
      "double_battle"
    ],
    [
      "steven_win",
      "champion_access"
    ],
    [
      "loss_each_room",
      "native_blackout_attempt_reset"
    ],
    [
      "champion_loss",
      "no_hof"
    ],
    [
      "champion_win",
      "hof_once_per_attempt"
    ],
    [
      "direct_hof_without_win",
      "blocked_safe_exit"
    ],
    [
      "game_clear_both_genders",
      "safe_respawn"
    ],
    [
      "old_champion_save",
      "records_preserved"
    ],
    [
      "repeat_league",
      "new_attempt"
    ],
    [
      "field_log",
      "no_mutation"
    ],
    [
      "build25_import",
      "ids_preserved"
    ]
  ]
}
```
Next: verify current successor, actual trainer parties and reset routine, safe respawn, consolidated continuity; prioritize immediate Build26 blockers over late integration. No compile/emulator claims.
