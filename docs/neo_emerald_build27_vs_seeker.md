# Build 27 — Vs. Seeker (approved)

After defeating Flannery, the rival waits outside Lavaridge Gym, gives the Vs. Seeker and explains trainer rematches. The encounter is one-time and also available to existing post-Heat Badge saves by revisiting Lavaridge and speaking to the rival. Hale's existing Portable PC reward is unchanged.

- Enable the existing key item and 100-step recharge; three-badge unlock.
- Use existing rematch table entries only; exclude special trainers and indoor Gyms. Preserve the Route 117 post-Wattson rematch gate and separate Gym rematch system.
- Existing five-slot trainer tables unlock further variants at badges 3, 5, 7 and Champion. Audit and rebalance individual parties, and expand rematch coverage in a separate change.
- Preserve save layout and item IDs; allocate two previously unused flags 0x270 and 0x271. No new map assets.

## Required QA before release
- Fresh save: no gift before Heat Badge; exit Gym, rival appears, dialogue and item receipt, movement restored, no duplicate on re-entry.
- Both player genders; existing post-Flannery save, bag full and retry; verify Portable PC reward and Go-Goggles unaffected.
- Confirm exact rival tile elevation/visibility and no obstructed path; automatic scene and NPC fallback.
- Walk 100 steps; use near defeated eligible Route 112 trainer, battle, experience and reward, recharge and repeat; save/reload; test no-trainer and indoor Gym rejection.
- Verify postgame Gym rematches and badge-gated Route 117 circuit remain intact; audit trainer level curve and all newly added route trainers for rematch support.
- Build and emulator test required; source changes are not evidence of a verified playable ROM.
