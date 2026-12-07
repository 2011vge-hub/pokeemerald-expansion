# Reef-to-wreck: isolated executable QA, 2026-12-07

## What passed on the certified prototype

Baseline: `f668c1e8e3097cccced3584f354fb48ca135c462`; GitHub Actions build [47734829939](https://github.com/2011vge-hub/pokeemerald-expansion/actions/runs/47734829939), ROM artifact `16023304097`, mGBA/input harness `16023004425`. Both archives and the ROM were hash-checked before use. Independently reran the native passage validator.

Using a fresh game and a separately labeled synthetic battery fixture to position the player on Route 124 and toggle gate flags, mGBA controller inputs verified:

- A and Yes deploy the Deepwater Suit at the Route 124 anchor. The destination is the underwater reef. Omitting certification prevented new descent.
- The reef passage accepts Yes, while explicit No and B both leave the player in the reef and allow the prompt to be used again.
- The wreck lands at (3,4); the native Save menu wrote battery counter 2, map group 24, map 60. A fresh core loaded that battery via Continue and landed back in the wreck.
- The wreck passage returned to the reef; B then returned to the Route 124 surface. Ordinary swim movement and Start worked afterward.
- Omitting each requirement individually (Null debrief, badge 7, Brawly authorization, Deepwater certification) denied the new passage on both sides: 8 denials observed. Without certification, the reef still permitted surfacing to Route 124, and the wreck's legacy surface path reached the ship interior. The original wreck room-to-room warp also worked on the no-certificate fixture.

This is real controller-driven passage/persistence evidence with synthetic starting prerequisites. It is NOT an earned Brawly win or certification, real historical save migration, a Neo Aqua quest or combat test, or release qualification.

## Scoped candidate and remaining acceptance

The certified branch was 11 commits ahead and 49 behind production at `ad9499aab99ef71062cc30573cf3f3cf9959c488`. The isolated candidate carries only the two maps' event/script changes, the validator and an isolated CI trigger. Native layout bytes, original warp IDs, field-move code, tracker statuses and production are unchanged. The validator and `git diff --check` passed on the candidate source; runtime results above are for the certified ROM, not the candidate ROM.

Build the candidate, retrieve its matching ROM and core, repeat the pass/deny/save/exit cases, then verify with an independently earned Ranger certification via ordinary controller inputs. Entry sign events are visually subtle; address discoverability with existing approved art only after confirming no collision or behavior changes. Report exact artifacts/checksums, images, and expected vs. observed cases. Keep public release on hold and do not wholesale-merge the old prototype.
