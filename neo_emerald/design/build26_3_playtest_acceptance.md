# Build 26.3 — playtest repair and narrative acceptance

Baseline ROM: Build 26.2, 45be0b58a612739386d0efdaceead5a39e6cdff0.
Player reports: existing battery save loads, standard Mauville mart purchase/exit/save, Charcadet capture, Riolu evolution, Mega Lucario in single and double battles, directional bicycle art pass. Preserve these.

## Gameplay
- I_REUSABLE_TMS and P_CAN_FORGET_HIDDEN_MOVE enabled. Verify repeated teaching, replacement of Rock Smash by level-up or TM, and field traversal with Ranger gear after removing the move. Later Surf/Dive/Waterfall gear requirements still require review.
- Relicrest freezes: Sahir blank icon and unresponsive buy list; Bram freezes; berry list rendered but transaction not established. Ordinary Mauville mart works. The isolated diagnostic branch neo-emerald/build-26-3-merchant-diagnostics offers known-good balls in Relicrest (A), suspect items in Mauville (B), no background NPC previews (C), and no icons (D). Run one test at a time from copied battery saves and record precise freeze stage; do not merge debug menus into release. Root cause remains unproven.
- Keep existing bicycle sprites, all original trainer/map/flag IDs and save layout unless migration explicitly tested.

## Mt. Chimney
- First formal meetings: Vesta and Caspian introduce themselves. Caspian's repeat talk is separate; post-battle introduction if the approach was skipped. Existing FLAG_EVIL_LEADER_PLEASE_STOP reused. Verify both approach paths and save/reload.
- Active faction NPC dialogue and summit trainer rosters rewritten; Vesta's first battle uses Charmeleon, Magmar, Ceruledge and Camerupt. This early roster is a balancing decision, not a replacement for her approved final Turtonator/Charizard/Magmortar/Mega Camerupt team. The old Tabitha identity is replaced by Sable, using her existing custom Neo Sable battle portrait and the same female Magma overworld uniform as Relicrest. Preserve the summit trainer ID separately from TRAINER_NEO_SABLE to allow both battles. Her dialogue hints at independent motives without revealing the covert faction plot. Verify difficulty and defeat/retry behavior.
- Draft assets derived directly from the two approved concept sheets have been installed under dedicated appended graphics IDs and trainer portraits (47e58d929bf12aea16ecb3b91f7cd56d9f02eb17). Four PNG blobs match their locally generated hashes; the overworld sheets have nine 16x32 frames with provisional foot-motion edits, and battle PNGs are indexed 64x64. Vesta's battle uses Neo Vesta; Caspian's portrait is registered for later battles. Verify palette, direction/animation, cached object events when migrating a save, sprite size and actual battle rendering. Outstanding: refined animations and art, additional faction encounters, environmental reconstruction and screenshot evidence. Keep Charcadet armor rewards and existing progression flags.

## First-pass source audit, not runtime certification
| Area | Evidence from inspected source | Acceptance gap |
| --- | --- | --- |
| Lavaridge Gym 1F | Flannery battle script and Neo references; Norman comparison text remains | Inspect active dialogue and Mega roster, distinguish unused text |
| Slateport City | Team Aqua legacy strings remain | Trace active market/museum/shipyard routes; confirm Stern and beach |
| Slateport Tidal Gym | TRAINER_NEO_STERN and reward guard | Test entry, battle, reward and exit |
| Mauville | Grid report gates Wattson; Neo scripts present | Test electrical crisis and equipment/bridge; retire old Rock Smash NPC |
| Fortree | Outdoor map has seven objects, no explicitly Neo-named object scripts; one Neo script reference in map script | Trace actual investigation triggers and underground story, no assumption absent |
| Lilycove | Neo investigation/gates present; original contest and Team Aqua text remains | Audit reachable NPC dialogue and May continuity |
| Petalburg Gym | Neo Wally battle and staff bindings, Norman legacy strings remain | Verify active Wally art, team and old NPC text |
| Littleroot | Kleavor archive sign binding | Verify ruined environment, forest tiles, quest and encounters |
| Mossdeep | Storm layout and recovery worker/crates | Preserve completed work; audit remaining reachable original text |

Release gate: distinguish code present, asset bound, compile passed, and emulator tested. A vanilla encounter that functions is not creative acceptance. Audit scope is the playable opening through Littleroot; uninspected maps are not certified. Do not expand campaign or overwrite newer production/storyboard work. Reconcile branch changes before release.

## Caspian — approved signature companion
Dhelmise is Caspian's signature overworld Pokémon and recurring battle-team member, independent of his approved Mega Sharpedo fallback as ace. Mt. Chimney uses the existing companion object slot 11 at (23,19), native 32x32 species graphics, and the existing Aqua hide flag. It is removed at the summit transition; no new save flags or additional object slots. Keep Dhelmise beside Caspian in later major scenes when map clearance permits; verify idle animation, sprite overlap, collision and departure in emulator. Add Dhelmise to actual Caspian battle rosters when integrating those encounters, not to unrelated legacy Archie trainer records. No runtime test or later battle binding is claimed here.

## Vesta — approved signature companion
Ceruledge is Vesta's signature overworld companion and recurring battle-team member. Preserve the previously approved final Turtonator/Charizard/Magmortar/Mega Camerupt lineup and add Ceruledge as a fifth member when implementing later rosters. At Mt. Chimney, Ceruledge replaces Charcadet in the existing four-member trainer roster at level 25, using Flame Charge, Shadow Sneak, Night Shade and Leer; reserve Bitter Blade for later battles. Its native 32x32 overworld sprite occupies appended local object slot 31 at (12,7), with existing Magma visibility flag and removal during Vesta's retreat. Verify map entry from migrated saves, collision/approach, visibility, palette, animation, battle balance and cleanup in emulator. No existing object or trainer IDs renumbered. Later battle rosters are not yet implemented by this change.

Sable's summit roster: Numel 21, Charcadet 22, Houndour 22, Carkol 23; her earlier Relicrest roster is unchanged. Dedicated Sable overworld artwork still needs integration; compile and test both battles and her dialogue before release.
