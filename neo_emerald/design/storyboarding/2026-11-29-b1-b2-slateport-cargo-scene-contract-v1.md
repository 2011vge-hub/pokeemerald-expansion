# B1–B2: The Cargo That Never Arrived
2026-11-29 | Narrative-only integration contract; uncompiled. Follows A3 contract blob f314ca73 and campaign expansion 51250b9f, world rebuild e1f84182, Hale/Vex override 97c6b216, cinematic brief 07d6bb1d, continuity 01357f60, asset library ee0391a1. Read from named preview/story branches; current commit heads not established. No newer build-26 branch returned by branch search.

## Source anchors and staging
- MAP_SLATEPORT_CITY map.json b199bbbf: harbor door (28,12), second harbor warp (40,7), shipyard (26,38), former contest/Battle Tent lobby door (10,12). Existing LOCALID_SLATEPORT_CAPT_STERN at (28,13), elevation 3, OBJ_EVENT_GFX_SCIENTIST_1 (legacy art). May position near former hall pending collision audit; do not block doorway.
- MAP_SLATEPORT_CITY_STERNS_SHIPYARD_1F map.json 915f3b2f: LOCALID_DOCK at (5,5), scientists (10,7)/(18,8), exits (2,14)/(3,14) to city warp 2, stairs (3,1) to 2F. Use Dock as manifest contact; warehouse combat map pending environment registration, not assumed to be shipyard interior. Keep reciprocal exits.
- City scripts.inc a223862e: SlateportCity_EventScript_CaptStern is legacy interview/submarine sequence; OnTransition and OnFrame can activate legacy interview/Scott. NeoSlateport_HideLegacyQueue exists. Route Neo campaign states before legacy calls; preserve ordinary services. Harbor scripts.inc 52fd04ec: SlateportCity_Harbor_EventScript_CaptStern legacy submarine/Dive/Scanner path; guard before old branches, retain later legitimate ferry functionality. Do not set old submarine flags merely to advance B2.
- Approved Stern, May, Caspian, Rill and Aqua native art required; actual new graphics/trainer IDs unresolved. No reuse of May as rival. No assumption Rill is embedded agent.

## Event order (symbolic labels/flags, not allocated)
NeoB1_Stern: require actual first three badge milestones plus A3 evidence; old early visit retains existing dispatch. If Heat Badge owned but A3 evidence missing, offer A3 recovery objective rather than fabricate completion. Brief once, then repeat current objective.
NeoB1_May: optional talk at former hall; no required battle, no sinister music or reveal. Persistent seen flag only if needed by existing exhibition logic.
NeoB2_Dock: after briefing, read manifest M-17, then crate seal and berth log in either order. Three independent flags, no bag items. Evidence interaction repeatable. After all three, unlock warehouse interception.
NeoB2_Intercept: optional guard (Pelipper35/Lanturn36/Crawdaunt36), mandatory diver (Clawitzer36/Golisopod37), then leaking pump emergency. Rival guides workers; player shuts pump and confirms worker safe. Caspian orders rescue; Rill challenges for records only after safe. Rill proposed Lanturn37/Dhelmise38/Sharpedo39, no forced Mega. Preserve battle wins separately, on loss restore control and safe return; no reset of evidence, pump or workers. On reentry reconstruct actors from persistent flags, never trap player behind NPC.
NeoB2_Record: after Rill victory and rescue, inspect duplicate shipping record; third-party destination code remains unidentified, electrical load points to Mauville. Stern certifies mission; Gym opens only now and after first three badges. No automatic badge.
NeoB2_Gym: approved Relicanth36/Golisopod37/Clawitzer38/Huntail39/Gorebyss40/Mega Sharpedo41. Preserve established moves/AI; one Mega, verify authorization. Tide Badge/Scald per consolidated proposed reward; check actual item mapping and badge semantics before allocation. Award once, independently retry TM if bag full. After badge, Field Log points to Wattson. No early Wattson challenge.

## Native text include draft (labels only; not wired)
```asm
NeoB1_Text_SternBrief:
    .string "That seal came from a shipment\n"
    .string "we logged here in SLATEPORT.\p"
    .string "M-17... That's the same vessel\n"
    .string "listed in the evacuation log.\p"
    .string "Ask DOCK for the manifest.\n"
    .string "Check the crate and berth, too.$"
NeoB1_Text_May:
    .string "This used to be a CONTEST HALL.\p"
    .string "I remember how nervous I was\n"
    .string "before stepping onto that stage.\p"
    .string "Back then, the hardest choice\n"
    .string "was which POKéMON to enter.\p"
    .string "Take care out there, RANGER.$"
NeoB2_Text_Dock:
    .string "Here's the manifest for M-17.\p"
    .string "The weight was changed after\n"
    .string "the ship reached our harbor.$"
NeoB2_Text_Crate:
    .string "The seal matches the one from\n"
    .string "MT. CHIMNEY.$"
NeoB2_Text_Berth:
    .string "Two entries share one cargo\n"
    .string "number, but different berths.$"
NeoB2_Text_Diver:
    .string "That equipment is spoken for!\n"
    .string "Stand aside, RANGER!$"
NeoB2_Text_Nessa:
    .string "I'll get the crew outside!\n"
    .string "You stop that leaking pump!$"
NeoB2_Text_Vern:
    .string "The pressure is rising.\n"
    .string "I'll clear the exit. Stop the pump!$"
NeoB2_Text_Caspian:
    .string "Leave the cargo. Help the crew!\p"
    .string "We don't need more ocean.\n"
    .string "We need the ocean we have to live.$"
NeoB2_Text_Rill:
    .string "The crew is safe. Good.\p"
    .string "But I can't let you take\n"
    .string "those research records.$"
NeoB2_Text_RillAfter:
    .string "Keep the shipping record.\n"
    .string "Our work isn't finished.$"
NeoB2_Text_SternReady:
    .string "You've brought my crew home.\p"
    .string "Now let's see how you handle\n"
    .string "the depths in a battle!$"
NeoB2_Text_SternAfter:
    .string "These power loads don't match\n"
    .string "the equipment on our manifest.\p"
    .string "Show the records to WATTSON.\n"
    .string "He'll know what to look for.$"
```
## Field Log priority
Before briefing: report to Stern. Missing manifest/crate/berth: name first missing source. Before diver win: intercept cargo removal. Before pump off: shut pump. Before rescue confirmation: account for crew. Before Rill win: confront Rill. Before record: inspect shipping record. Before certification: report to Stern. Before badge: challenge Stern. Pending reward: collect Scald. Otherwise report to Wattson. Recompute from persistent state, not one-shot dialogue.

## Acceptance fixture
```json
{"scene":"B1_B2","status":"uncompiled","cases":[{"given":"early Slateport transit","expect":"no cargo mission or Gym award"},{"given":"Heat Badge and A3 evidence","expect":"Stern briefing available"},{"given":"May skipped","expect":"mission still completable"},{"given":"crate before berth","expect":"same unlock as reverse order"},{"given":"lose Rill","expect":"pump off, crew safe, rematch available"},{"given":"save after Rill before record","expect":"record accessible without repeat battle"},{"given":"Stern victory with full bag","expect":"badge retained, TM retry"},{"given":"old post-Cayton save","expect":"existing fossil and badge preserved; A1 next"},{"given":"badge4","expect":"Wattson objective, no vanilla submarine scene"}]}
```
Development owns script integration, ID allocation, old-save migration and tests. Environment owns warehouse map, safe exit, native character art, cargo/manifest props and pump states. Optional Abandoned Ship expedition deferred until legitimate ferry/access and reward audit. No Volcanion appearance, Null identity, double-agent disclosure or Hale/Vex reveal. Next batch C1–C3 Mauville blackout and Wattson.
