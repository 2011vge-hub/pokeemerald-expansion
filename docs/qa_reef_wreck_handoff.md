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

## Caspian and Vesta: first wreck story beat

Caspian leads Neo Aqua; Vesta leads Neo Magma. The player's approved direction is an ongoing Neo Aqua presence under Hoenn and a later alliance between these two leaders to challenge and seek to capture Volcanion (Unleashed). The wreck's optional cargo now starts with a waterproof order from Caspian: chart the way back, leave relief supplies alone, and retrieve old tide charts to compare with “V.”'s vent readings. This makes the first wreck provide a reason to explore, establishes visible Neo Aqua activity without a new NPC or flag, and gives the alliance an early clue without moving the climax up. No battle, layout, original warp or release branch change from this dialogue edit.

Design direction: Volcanion's Unleashed form should read as an ancient deep-sea titan, taking the recognizable but changed silhouette of the Hoopa and Giratina alternate forms as a reference. The first concept keeps Fire/Water, a low red/obsidian armored body, and divides the signature back ring into two raised open arcs over a creature that hovers just above the wreck floor. Fire/Water, reversibility and how the player can catch or change forms are design proposals, not implemented mechanics. Preserve the players' ability to discover the later reveal rather than spelling it out in the first cargo log.

Next acceptance: build the isolated candidate and play the optional cargo on ordinary input. Observe the readable log, explicit No and B with no battle, one Yes that enters normal combat, the outcome and retry paths, and a working exit. Keep the main navigation and original wreck loops intact. Build onward from the one meaningful reef-to-wreck loop before expanding the map: use visible route clues, give each encounter a purpose, and make Caspian's role feel like Emerald exploration rather than a long empty crossing. Test balance with a real seven-badge party separately from a small diagnostic sample; a static validator is not runtime proof.

### Updated visual direction

Use the recognizable red shell, gold claws and cyan markings from Vernon's reference. The two back arms unfold and splay outward and low rather than forming a new crown. The original red dorsal peak visibly grows into a craggy undersea volcano with an open crater and bubbles/plume; the crater is the main silhouette change. The second concept illustration applies these changes. A massive, bear-like upright variant with front paws as forelimbs is being explored; the stance is not finalized and neither version is a committed battle sprite.

## Earned-save Caspian cargo playtest

The gameplay tree at `349a25a0d459b411454c90203cab8c3fed170540` built locally with `make -j8 all`; the targeted validator passed. ROM SHA-256: `3b077f0d8a8d38cd78b18bacd4bff608d82d20571de30e2144d16e6005502002`. mGBA core SHA-256: `50a9a4c53a5ea8c9a308c6c67d5d945deabac4365b8c4d82f4b7cee325a8c334`.

- Cold-continued from a copy of an earned, unmodified campaign battery save (counter 120; SHA-256 `20e7f41e5d3937ea7af57fdac1acdd0c219473608775ced19c694dea665e0750`). Loaded underwater Route 124 at (70,64). Surfaced, navigated 72 surface tiles and fled three wild encounters using the battle menu, then dived at (30,32). No flag injection or position edits.
- Accepted the passage and arrived in the wreck at (3,4). From (4,4), read the full Neo Aqua log bearing Caspian's orders and the initials “V.” Both No and B dismissed the optional cargo encounter without starting combat. Interacting again reopened the prompt from both outcomes.
- Yes launched the normal Level 42 Crawdaunt battle. Running returned control and the next Yes relaunched the battle. On a separate input branch from the same encounter, the campaign's Level 66 Lucario defeated Crawdaunt with Aura Sphere and received 936 EXP. The log and encounter prompt remained accessible afterward.
- Returned from the victory branch via the wreck passage to the reef at (30,32), then surfaced to Route 124 at the same coordinates. This verifies the first optional story and battle loop, not challenge balance (the lead was overleveled for Crawdaunt), catch or blackout behavior, or release readiness.
- No production changes, release, or private battery publication. The current at-level balance and a visual hint for the wreck remain follow-up design items.

## Next campaign gate: Remy's Dive trial

Player direction: After Brawly and the existing campaign prerequisites, Remy should battle the player as a Grass-type trainer. Defeating Remy earns the Deepwater Suit and Dive authorization. This is an approved design requirement, not implemented in the previously verified ROM. A maritime rain team with a Ludicolo ace is a roster proposal, not final canon.

Acceptance for a private candidate: no trial before authorization; defeat or decline leaves Dive locked and allows normal retry; win grants the suit and authorization exactly once; cold Continue preserves the win; Route 124 Dive, wreck access, return and safe resurfacing still work; saves with genuinely earned existing Dive retain it. Keep existing badge, story, save and warp protections intact. No public release.
