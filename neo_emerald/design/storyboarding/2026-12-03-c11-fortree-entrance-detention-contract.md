# C11 — Fortree entrance release gate and detention retry contract
Supersedes older four-floor E3 geometry only; preserve current three-floor installation and concealed identities. C10 predecessor retrieved, blob 10e1d09d28df626e0edb639c72e841694a02bb83. Runtime branch neo-emerald/build-26-production-sprint, not pinned to immutable head. Source snapshots:
- data/maps/FortreeCity_Gym/scripts.inc bcef2bcd538d0f0d42315fdbf6fde426206384fe
- data/maps/FortreeCity_Gym/map.json 67383f0a31d905d87aebeb978933bca076deb01d
- data/maps/FortreeNullBase_B1F/map.json 5f0e7dade29ae46c754c4434bf1936aab87e1dbb
- data/maps/FortreeNullBase_B2F/map.json fbff77207962177ff0250fd7a1f448ee5d088452
- data/maps/FortreeNullBase_B3F/map.json 03a7f9601784a8bb6bb866f2c459d5dceb3f8769
- data/maps/FortreeNullBase_B3F/scripts.inc 0de42a490e20a0a6b4a781d8061a6b921a9f0847
- docs/neo_emerald_build27_task_log.md 9b8a56c340c698c61cfabd14450c8f71ee958e91

## Entrance: keep sealed until release qualification
Existing FortreeCity_Gym_NeoNullPrerequisites checks FLAG_BADGE06_GET, FLAG_NEO_FORTREE_REPORT, FLAG_NEO_ARCHIVE_REPORTED. Guards at (15,4),(16,4) use OBJ_EVENT_GFX_NEO_NULL_M. No entrance warp exists. Gym warps 0 and 1 at (15,24),(16,24) return to town warp 2. B1F warp 0 at (32,33) currently returns to Gym warp 0 (not reciprocal). B1F warp 1 (38,4) <-> B2F warp 0 (8,1); B2F warp 1 (8,10) <-> B3F warp 0 (8,1). Preserve all existing indices. Do not activate public access on this handoff. Tracker reports input-driven internal stairs with synthetic clear flags and Birch extraction/debrief, not full combat qualification. RotatingGate_InitPuzzle and RotatingGate_InitPuzzleAndGraphics remain active in Gym; inspect native layout before choosing entrance or removing puzzle callbacks.

## Immediate native dialogue draft (safe staging only, uncompiled)
Replace text body of FortreeCity_Gym_NeoNullGuard2Text only, after rechecking current blob; existing MSGBOX_NPC ownership unchanged:
```asm
FortreeCity_Gym_NeoNullGuard2Text:
    .string "Keep away from the platform.\p"
    .string "No one gets through here.$"
```
Optional proposed wording, not necessary for release. Do not introduce a battle or reward at these guards until approved roster and retired-slot audit. No new IDs. Future activation must use all three existing flags at the actual entry interaction, not just guard dialogue; any physical bypass fails acceptance. Unknown entrance coordinate and metatile behavior must be determined from native layout, not guessed. Existing retreat must remain available even if imported flags are inconsistent.

## Detention: preserve existing script, test specific edge
FortreeNullBase_B3F_STAN uses TRAINER_NEO_MENACE_STAN and explicit victory callback. Current victory sets FLAG_NEO_NULL_STAN_CLEAR before checking whether player occupies (12,10); if occupied, releases without moving Stan. On new map transition, StanRestorePosition unconditionally places Stan at (12,10). This is a possible overlap/reentry defect, not reproduced. Do not add persistent state. Test from south, save/reload in place, then leave/reenter; if overlap occurs, use a verified free tile or defer relocation until player leaves target tile. Preserve optional battle, approved party/refusal behavior, no credit on loss, no extra reward. Birch uses FLAG_NEO_NULL_B3F_GUARD and FLAG_NEO_NULL_BIRCH_RESCUED; declining extraction releases all without setting rescue; accepting warps to MAP_MOSSDEEP_CITY_RANGER_BASE_2F (7,7). Do not rewrite working rescue. Repeat Field Log must retain archive/patrol objective before entry and current Mt. Pyre assignment after debrief; no premature identity reveals.

## Acceptance fixtures (not executed)
```json
[
  {
    "id": "C1101",
    "flags": [
      false,
      true,
      true
    ],
    "action": "attempt entry",
    "expect": "denied"
  },
  {
    "id": "C1102",
    "flags": [
      true,
      false,
      true
    ],
    "action": "attempt entry",
    "expect": "denied"
  },
  {
    "id": "C1103",
    "flags": [
      true,
      true,
      false
    ],
    "action": "attempt entry",
    "expect": "denied"
  },
  {
    "id": "C1104",
    "flags": [
      true,
      true,
      true
    ],
    "action": "attempt public entry before release",
    "expect": "sealed"
  },
  {
    "id": "C1105",
    "action": "future qualified entry then retreat",
    "expect": "reciprocal landing, no collision or forced battle"
  },
  {
    "id": "C1106",
    "action": "lose mandatory double then return",
    "expect": "no clear flag; retreat available"
  },
  {
    "id": "C1107",
    "action": "challenge mandatory double with one usable mon",
    "expect": "denied; movement restored"
  },
  {
    "id": "C1108",
    "action": "defeat Stan while standing at 12,10; save/reload; reenter",
    "expect": "no overlap, no replay, retreat available"
  },
  {
    "id": "C1109",
    "action": "decline Birch extraction then retry",
    "expect": "rescue flag unset until acceptance"
  },
  {
    "id": "C1110",
    "action": "accept extraction then reload HQ and repeat report",
    "expect": "one mission credit, correct rival, Mt Pyre objective"
  }
]
```
Assets: existing guard graphics bound; detention furnishings and entrance tile rendering still require native visual QA. Asset library lookup neo_emerald/ASSET_LIBRARY.md returned 404; no new art claimed. No runtime edits, compilation or emulator execution in this storyboarding batch. Next: reconcile HQ debrief credit/reload and Stan south-side fixture with development, then qualify actual entrance only after full combat and retreat evidence.
