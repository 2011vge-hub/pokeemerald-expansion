# Fortree — Team Null Base B1F: New Mauville adaptation

Status: Owner-approved core design, Dec 1 2026. Runtime implementation and QA pending. Exact trainer parties, tile positions and collision edits below remain design proposals until verified in source/playtest.

## Approved core
- Preserve the former Fortree Gym as the entrance to the separate three-floor underground Null installation.
- Copy the physical New Mauville interior layout and its blue/green alternating barrier puzzle for B1F. Do not repurpose or modify actual New Mauville: Wattson's electrical crisis remains independent.
- No random wild encounters or static wild encounters. Use strategically positioned Null grunt trainer battles.
- Replace the generator with a descending staircase to B2F, behind a locked security door.
- A grunt on the accessible side of the door drops the keycard; no key is located behind the door it unlocks.
- After the key door, two sequential mandatory double battles form a security gauntlet; walking into each pair's trigger begins the battle.
- Maintain established B2F/B3F prison/rescue narrative and floor-specific keycard progression. Do not move May's actual headquarters out of Sootopolis.

## Source inspection
- data/maps/NewMauville_Inside/map.json has nine blue/green switch triggers and a red generator switch at (33,6). Existing entrance warp is (32,33); generator occupies the region around x32–35, y2–4. Exact positions and collision require inspection of native map data before placing stairs/door/guards.
- data/maps/NewMauville_Inside/scripts.inc defines the alternating barrier metatiles in SetBarrierStateBlueButton and SetBarrierStateGreenButton. Clone these routines with unique labels and local temporary vars. Preserve original New Mauville scripts, generator state, static Voltorb flags and mission.
- data/maps/FortreeCity_Gym currently has two Null guard NPCs and an entrance-staging comment explicitly saying not to enable the warp until destination maps and guard battles exist. Current map group listing does not register Null B1F/B2F/B3F; do not enable an invalid warp.

## Implementation proposal
1. Create independent map, layout, map scripts and warp registration; reuse New Mauville's existing tilesets and border data. Duplicate native block data only where editing is necessary. Disable cycling, escape warps and wild encounters in the base. Keep legal walking exit.
2. Retain the blue/green switch logic and remove all original item-ball/Voltorb events, red generator trigger, generator signs and Wattson-specific state/dialogue. Check barrier reset and redraw on map entry and battle return.
3. Distribute roughly 4–6 regular grunt encounters through the maze, including the keycard carrier. Use distinct trainer IDs and balanced Ghost, Dark and Psychic teams consistent with the approved Null faction identity. Keep keycard carrier reachable through either properly solvable puzzle path, never behind locked door.
4. Retile generator footprint as a stair landing using compatible native assets. Place a visually obvious door and independent persistent unlock state. Reserve two sequential, physically non-bypassable double-battle stations in the approach; extend corridor if necessary. Two visible guards per wave preferred. Trigger each automatically when player crosses the lane; no duplicate after victory. Do not move the player into collision or trap the player if fewer than two conscious Pokémon remain.
5. Tune waves for resource management and tactics rather than overleveling: e.g. Ghost/Dark pressure followed by Psychic support plus Dark attacker. No automatic healing between victories, but allow retreat to heal; cleared checkpoints persist on reentry. Final parties/levels are to be calibrated against actual badge/story progression.
6. Require both wave wins and door unlock to reach B2F. Register valid reciprocal stairs only when B2F exists. Allow the player to return upstairs. Keep B1F independent of the Wattson flags, New Mauville item flags, and Gym rematch system.

## Acceptance tests
- New Mauville and Wattson's event are unchanged.
- No Null base encounter slots, static wild battles, vanilla generator text or generator art remain.
- Switches toggle correct barriers; puzzle has solvable path after entry, battle return, save/reload and retreat.
- Keycard cannot be obtained or consumed twice; closed door cannot be bypassed; keycard is accessible before door.
- Both automatic double battles are unavoidable, use appropriate trainers, trigger once each and allow recovery if the player has fewer than two battle-ready Pokémon. Losing a wave does not mark it cleared.
- Stair warp only activates with valid destination and return warp; both floors can be revisited without soft-lock.
- No overlap with existing trainer IDs, story flags, map layouts or save layout. Compile and test in emulator before declaring playable.
