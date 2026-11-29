# A1 — Hale equipment authorization and independent desert access
Narrative-only integration draft, uncompiled. Preview a7322057f0f5b6c4323f6f98a69ae90417486c18; story head 26b7e4d01e6db78d7cf0b8d1c0cf6029bf3fdb9b. No build-26 branch returned by search. Reconciled world rebuild e1f84182, late override 97c6b216, encounter expansion 51250b9f, cinematic handoff 07d6bb1d, asset library ee0391a1 and continuity 01357f60. This fills the missing A1 publication; A2 remains separate. No runtime edits.

## Verified anchors
- data/maps/Relicrest_Gym/map.json: Cayton at (8,3), elevation 3, OBJ_EVENT_GFX_NEO_CAYTON, Relicrest_CaytonGym. Locate shared script definition before editing; local scripts.inc only has puzzle transition.
- include/constants/flags.h: FLAG_NEO_RELIC_BADGE 0x4D, FLAG_NEO_RELIC_TM 0x4E, FLAG_NEO_RELICREST_CLEARANCE 0x48. Preserve all. Reconcile ordinal badge flag with actual victory script; never infer victory from clearance or TM.
- data/maps/MauvilleCity/map.json (870a73b0): no Hale object. Proposed new staging adjacent to public center entrance (22,5), exact free tile pending collision audit. Do not reuse Wally/uncle or Scott object IDs. OBJ_EVENT_GFX_NEO_HALE exists in include/constants/event_objects.h, palette tag 0x11E4; native visual quality not verified.
- data/maps/Route111/map.json (1cdeee38): Relicrest warp (22,110), index 5; reciprocal Relicrest exit (14,22). Rock objects (18,101), (19,100). Actual sandstorm boundary triggers around y38–61, separate from town. Route111_EventScript_ViciousSandstormTrigger currently bypasses goggles on FLAG_NEO_RELICREST_CLEARANCE (scripts.inc 87a2415e lines 191–198). Remove that bypass for true sandstorm after checking all callers; preserve Relicrest_RouteOpen and independent town access. No new Rock Smash reward assumed. Verify walkable bypass to desert and Route112; geometry not verified.
- include/constants/items.h: ITEM_GO_GOGGLES, ITEM_MEGA_RING, ITEM_LUCARIONITE (not Z). src/battle_util.c b274c388 CanMegaEvolve explicitly checks Mega Ring for player positions, not enemy positions. Therefore player ring is necessary in normal battles; enemy timing requires trainer/AI audit, not an invented global permission flag.

## Native-format dialogue draft
Cayton after victory, repeatable:
    .string "Commander HALE is waiting in\n"
    .string "MAUVILLE. I've sent my readings.\p"
    .string "Speak to him before you head\n"
    .string "deeper into the desert.$"
Hale initial:
    .string "Good work in RELICREST, RANGER.\p"
    .string "Something is moving deeper in\n"
    .string "the desert. I need you to look.\p"
    .string "First, take this equipment.$"
Hale after successful delivery:
    .string "The GO-GOGGLES protect your eyes\n"
    .string "from the blowing sand.\p"
    .string "Your KEY STONE lets a partner\n"
    .string "respond to its MEGA STONE.\p"
    .string "Use that power wisely.\p"
    .string "Find the survey camp on ROUTE 111.\n"
    .string "Make sure the crew is safe.$"
Hale pending stone:
    .string "Make room in your BAG, RANGER.\n"
    .string "I'll keep the stone here for you.$"
Hale repeat:
    .string "Find the survey camp on ROUTE 111.\n"
    .string "People come before equipment.$"

## Script control contract (pseudocode; proposed symbols not allocated)
Neo_A1_Hale: lock, faceplayer; if no verified Cayton victory -> ordinary briefing, release/end. If badge3+ imported, allow missing equipment recovery without resetting later objectives. For each reward in order Goggles, Ring, Lucarionite: if its persistent delivered flag set, skip; else if item already in bag, mark delivered; else invoke existing giveitem macro, check success, only then set delivered. On failed delivery, explain bag space and release/end; no loss of previous grants. Audit PC storage and held Lucarionite on imported saves before marking or granting; never use current bag absence to regrant a previously delivered stone. If ownership cannot be established, use explicit migration policy approved by integration owner, not silent duplication. After all three grants, set symbolic A1_COMPLETE once; activate A2 only if no later mission already active/completed. Field Log derives highest incomplete required objective. No battle, no rank award, no Gym eligibility change. Hide or replace briefing object after later campaign only if pending reward recovery remains accessible. No forced Lucario ownership. No new numeric IDs.
Proposed persistent states: A1_GOGGLES_DELIVERED, A1_RING_DELIVERED, A1_STONE_DELIVERED, A1_COMPLETE. Allocate only after flag collision audit; prefer existing equivalent state. Preserve save structure. Existing FLAG_RECEIVED_GO_GOGGLES may be reused only after auditing vanilla callers and semantics.
## Machine-readable acceptance fixture
```json
{
  "scene": "A1",
  "status": "uncompiled",
  "tests": [
    {
      "id": "fresh_pre_cayton",
      "expect": "Relicrest reachable; true desert denied; no Hale rewards"
    },
    {
      "id": "import_cayton_win",
      "expect": "Hale available; no replay or fossil reset"
    },
    {
      "id": "bag_full_stone",
      "expect": "goggles and ring retained; stone retry only"
    },
    {
      "id": "repeat_after_stone_held",
      "expect": "no duplicate stone"
    },
    {
      "id": "import_badge5",
      "expect": "recover missing gear without objective regression"
    },
    {
      "id": "no_lucario",
      "expect": "A2 accessible"
    },
    {
      "id": "desert_boundary",
      "expect": "goggles required independently of clearance"
    },
    {
      "id": "rock_blockage",
      "expect": "legitimate reciprocal route without assumed gear"
    },
    {
      "id": "mega_player",
      "expect": "ring required; compatible stone; once per battle"
    },
    {
      "id": "mega_enemy",
      "expect": "no early Mega; Caspian and Flannery eligible after A1"
    },
    {
      "id": "early_wattson",
      "expect": "Gym remains gated"
    },
    {
      "id": "save_reload",
      "expect": "all delivery states and fossil records preserved"
    }
  ]
}
```
## Handoff
Development: implement A1 and route geometry first; validate actual shared Cayton script, giveitem result convention, storage migration, trainer Mega timing and Field Log. Environment: reuse approved Hale native ID, verify free staging tile and directional frames; no new concept art required. Next objective A2 survey camp: rescue researchers, stop drill, confront Sable, recover readings toward Mt Chimney. No Volcanion reveal here. No compile/emulator claims.
