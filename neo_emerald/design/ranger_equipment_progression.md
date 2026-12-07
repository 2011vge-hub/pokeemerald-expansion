# Ranger equipment progression — Build 26 and onward
Status: design directive; Cutter and Rock Breaker exist in source; remaining upgrades require implementation and emulator acceptance. Preserve Build 26 stability scope through Littleroot; do not extend the playable campaign just to implement late gear.
Canonical badges: Roxanne, Cayton, Stern, Flannery, Wattson, Wally, Brawly, Coral.

## Acquisition and field use
| Gear | HM replacement | Required acquisition | First demonstration / dependency |
|---|---|---|---|
| Ranger Cutter | Cut | Roxanne after badge 1; preserve FLAG_NEO_PLAYER_CUTTER | Existing Rustboro field certification |
| Ranger Floodlight | Flash | Briney after Coral and eighth badge; FLAG_NEO_BRINEY_FINAL_GEAR | Dark caves; no party move |
| Ranger Rock Breaker | Rock Smash | Hale after Cayton, with existing expedition kit / FLAG_NEO_MAUVILLE_BRIEFED | Route 111 boulders before Route 112/cable car |
| Ranger Hydraulic Lift | Strength | Mossdeep post-Fortree debrief | Move boulders without a party move |
| Ranger Aqua Glider | Surf | Mossdeep post-Fortree debrief | Controlled maritime access; route-specific gates remain |
| Ranger Flight Beacon | Fly | Mossdeep post-Fortree debrief | Visited eligible locations only |
| Ranger Deepwater Suit | Dive | Tech Remy at Mossdeep HQ after Brawly badge seven, debrief and Mt. Pyre handoff; FLAG_NEO_DEEPWATER_CERTIFIED | Survey deepwater wrecks and passages; safe resurfacing even for legacy saves |
| Ranger Hydro Booster | Waterfall | Briney at his Route 104 cottage after Coral; FLAG_NEO_BRINEY_FINAL_GEAR | Ascend waterfall before Ever Grande; verify safe exits |

Wattson's badge 5 opens eastern dispatch and walkable bridge; no Surf or Flight Beacon needed to reach Fortree. Wally badge 6 and Norman memorial precede Littleroot; neither requires later maritime equipment. Dewford's gym remains seventh badge, with six previous badges required, distinct from early rescue. Do not make early Dewford rescue depend on Surf, Dive, or Brawly's badge. The exact late-game maritime mission locations and dialogue are provisional pending approved chapter design.

## Runtime contract
- Permanent equipment capabilities, not consumables or mandatory party moves. Existing HMs may remain optional battle moves; do not require a compatible party member or legacy badge mapping to use issued gear.
- Keep existing persistent flags and numeric values intact. Allocate new flags only after collision audit; use explicit story prerequisites and idempotent award/recovery paths for imported battery saves. Do not derive all equipment automatically from generic badge count if story clearance is separate.
- Mandatory acquisition on progression path, before the first mandatory obstacle; visible NPC/event and clear field log directions if missing. An already-qualified imported save must have a reachable recovery issuer or safe migration, never a repeated battle requirement.
- Audit object scripts and C interaction dispatch together. In current source data/scripts/field_move_scripts.inc still uses checkfieldmove for Strength, Waterfall, Dive and underwater surfacing. src/field_control_avatar.c checks IsFieldMoveUnlocked and PartyHasMonWithSurf, plus water/follower/warp conditions. src/party_menu.c uses IsFieldMoveUnlocked; Flight Beacon needs an independent overworld/field-menu path and valid destination checks. Locate Flash darkness setup, Surf execution, and all other movement/warp/gate consumers before changing them. Do not simply grant every legacy badge flag.
- Reuse native field effects only if independent of party index/follower state; avoid stale arguments, preserve safe follower transitions, collision, encounter behavior, elevations, return warps, and underwater escape. Field logs should show owned gear and next issuer. No story bypass via Surf/Fly/Dive or early Gym access; preserve normal optional HM interactions where safe.
- Treat the existing Route 111 custom rock script and generic Rock Breaker path as separate regression cases. The flag grants existing eligible saves the upgrade; no new bag item was added in the hotfix.
- Audit vanilla NPC dialogue, HM rewards, roadblocks, map scripts, badge consumers, optional Rock Climb/other expansion moves and every route along the required campaign. Optional expansion moves should not become mandatory until an equipment equivalent is designed.
- Keep map IDs, flag IDs, save layout and approved assets stable. No compile-success-only gameplay claims.

## Acceptance matrix
For each upgrade test fresh save, eligible imported Build 25/26 battery save, missing gear, acquisition, repeat talk, cancellation, field use with a party that knows no corresponding HM, follower enabled/disabled, map reload, save/reload, return journey, and intentional pre-clearance denial. Verify no reward duplication, no softlocks, no incorrect party animation, and no bypass of story gates. Test consecutive checkpoints from Cayton to Hale/Route 111/112/Mt. Chimney/Flannery/Stern/Wattson/Fortree/Lilycove/Wally/Littleroot, then later Dewford/Brawly/Pacifidlog/Coral/Ever Grande/Victory Road as implemented. Preserve existing validators and record actual emulator results separately from source review and compilation. Prioritize mandatory obstacles in current playable scope; later gear is roadmap, not a claim of implemented gameplay.

Session 14 supersedes obsolete early HM acquisition dates. 0x28A and 0x28B are unused declarations on all nine reconciled branches; use only after literal-reference audit and legacy battery inspection. Implemented award scripts do not depend on rank, bag capacity, or party moves. Coral's Gym and post-Coral travel still need implementation/qualification; avoid treating the late reward as playable before its prerequisites exist.
