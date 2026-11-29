# A3 — Mt. Chimney: competing pressure surveys
2026-11-29. Narrative integration handoff only; uncompiled. Preview head a7322057f0f5b6c4323f6f98a69ae90417486c18; story parent observed c286ef93c36bfd0ce95a1d3626a8b8ab9b66fe83. Canon sources: 2026-11-28-campaign-encounter-expansion-v1.md A3 (blob 51250b9f), late-campaign-hale-vex-override (97c6b216), legendary-cinematic-asset-handoff (07d6bb1d), ASSET_LIBRARY (ee0391a1). Supersedes vanilla meteorite summit scene, not other approved story.

## Verified anchors
Preview data/maps/MtChimney/map.json blob 2bf97fd4: MAP_MT_CHIMNEY, elevation 3; LOCALID_MT_CHIMNEY_ARCHIE at (24,19), LOCALID_MT_CHIMNEY_MAXIE at (13,6), LOCALID_MT_CHIMNEY_TABITHA at (12,11). Existing graphics are vanilla Archie/Maxie/Magma member; preserve local IDs but replace visual identities with approved native Caspian/Vesta assets once registered. Do not assign Tabitha identity to an embedded agent. scripts.inc blob cf0fde97 lines 1–85 contains vanilla Archie/Maxie sequence, TRAINER_MAXIE_MT_CHIMNEY, meteorite awakening and Cozmo flag changes. Replace reachable calls, not numeric IDs; audit all callers of FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY before using as compatibility bridge. Retire MeteoriteMachine reward path for this mission. Keep ordinary ash callback and cookie vendor if safe. Exact control positions and new art/trainer IDs unresolved pending collision and registry audit.

## Scene order and state
All NEO_A3_* names symbolic, not allocated. Entry requires desert report and equipment handoff; no replay of Cayton or fossil revival. Cable car and Jagged Pass must remain reciprocal and usable without unowned upgrades. On transition reconstruct objects from flags, not transient cutscene position.
1. Arrival: Flannery at safe staging near southern approach (coordinate pending). NEO_A3_BRIEFED after dialogue. Rival guides workers, no mandatory rival battle. Field Log: Clear a path for the summit crew.
2. Magma veteran and Aqua guard on separate approaches. Proposed parties from A3: Salazzle30/Torkoal31/Houndoom32; Lanturn30/Crawdaunt31. Use existing approved trainer IDs if available, otherwise allocate without renumbering. Set separate victory states only after wins. Rescue interaction after both wins sets NEO_A3_WORKERS_SAFE. Field Log: Shut down both survey controls.
3. Red and blue labeled controls independently set NEO_A3_RED_OFF and NEO_A3_BLUE_OFF; order independent. Each repeats safe status; no guessing. No forced movement into blocked tiles. Steam effect optional V01, no legendary sprite, silhouette or cry.
4. Both controls and rescue complete: Vesta and Caspian dialogue, then Caspian challenges player for survey access. First explicit Volcanion name here. Set NEO_A3_REVEAL_SEEN after dialogue; on loss retain reveal and offer rematch. Proposed expedition party Pelipper30/Dhelmise31/Mega Sharpedo33, not final roster. Verify Mega Ring permission, compatible stone and AI; one Mega. No Vesta battle here. NEO_A3_CASPIAN_WON only after victory.
5. Interact with independent survey printout/cargo seal; NEO_A3_EVIDENCE after successful interaction (journal state, no invented mandatory bag item). Flannery debrief sets NEO_A3_COMPLETE only if all prerequisites true. Field Log: Challenge Flannery in Lavaridge. After Heat Badge, direct to Stern for cargo manifest. Preserve approved Gym roster/ace34. No automatic badge or item award on summit.

## Native dialogue include draft
Text labels below are proposed; register in map script after collision/asset audit. ASCII punctuation; engine text controls shown literally. Not compiled.
```asm
NeoA3_Text_FlanneryBrief:
    .string "The vents are getting worse!\p"
    .string "My survey crew is still up there.\n"
    .string "Please clear a path for them!$"
NeoA3_Text_Nessa:
    .string "I'll guide the workers down.\n"
    .string "You clear the path, okay?$"
NeoA3_Text_Vern:
    .string "I'll mark a safe route down.\n"
    .string "You secure the survey stations.$"
NeoA3_Text_MagmaGuard:
    .string "These readings are our work!\n"
    .string "You can't just shut us down!$"
NeoA3_Text_AquaGuard:
    .string "MAGMA won't share its readings.\n"
    .string "We need them for our own survey!$"
NeoA3_Text_ControlRed:
    .string "The red survey unit is offline.$"
NeoA3_Text_ControlBlue:
    .string "The blue survey unit is offline.$"
NeoA3_Text_Vesta:
    .string "My father wanted more land.\p"
    .string "I want the land we already have\n"
    .string "to survive.$"
NeoA3_Text_Caspian:
    .string "You think VOLCANION belongs\n"
    .string "to the land?\p"
    .string "Its power is steam. The sea has\n"
    .string "as much at stake as your mountains.$"
NeoA3_Text_VestaReply:
    .string "Then stop interfering with my\n"
    .string "survey. We need reliable readings.$"
NeoA3_Text_CaspianChallenge:
    .string "My crew will help the workers.\p"
    .string "But those readings matter, RANGER.\n"
    .string "Show me what you can do!$"
NeoA3_Text_CaspianLoss:
    .string "You've earned my respect.$"
NeoA3_Text_CaspianAfter:
    .string "Keep your own readings.\n"
    .string "I'll find another way.$"
NeoA3_Text_Evidence:
    .string "The survey unit bears a cargo seal\n"
    .string "from SLATEPORT.$"
NeoA3_Text_FlanneryAfter:
    .string "Everyone's safe. Thank you!\p"
    .string "Meet me at the LAVARIDGE GYM.$"
NeoA3_Text_FlanneryBadgeLead:
    .string "Show that seal to CAPTAIN STERN.\n"
    .string "He knows the SLATEPORT shipments.$"
```
No claim Volcanion is present or caused this event. No Null, May, double-agent or Hale/Vex reveal. Caspian prioritizes civilians without abandoning pursuit. Vesta retains agency. Optional repeatable survey sign describes damp scorched rock and pressure fluctuations; no additional mandatory encounter.

## Acceptance fixture (JSON)
```json
{"scene":"A3","status":"uncompiled","cases":[{"given":"desert report absent","expect":"no summit mission bypass"},{"given":"old post-Cayton save","expect":"Hale then desert then summit; fossil revival preserved"},{"given":"lose second guard","expect":"first guard remains defeated"},{"given":"blue then red controls","expect":"same unlock as red then blue"},{"given":"lose Caspian","expect":"workers safe, controls off, rematch available"},{"given":"win then save before evidence","expect":"no repeated battle, evidence available"},{"given":"complete summit","expect":"Flannery challenge, no legendary appearance"},{"given":"Heat Badge","expect":"Stern objective, no Wattson bypass"}]}
```
Implementation owner: development. Environment dependency: native Vesta/Caspian and faction assets, two control objects, worker staging, optional steam V01; approved concepts are not runtime IDs. Validate map collision, old-save object reconstruction, battle AI, text pixel width, flag allocation, compile and emulator separately. Next batch: Slateport cargo seal investigation and May Contest Hall nostalgia, Stern badge 4.