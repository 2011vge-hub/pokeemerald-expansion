# Build 26.3 — playtest repair and narrative acceptance

Baseline ROM: Build 26.2, 45be0b58a612739386d0efdaceead5a39e6cdff0.
Player reports: existing battery save loads, standard Mauville mart purchase/exit/save, Charcadet capture, Riolu evolution, Mega Lucario in single and double battles, directional bicycle art pass. Preserve these.

## Gameplay
- I_REUSABLE_TMS and P_CAN_FORGET_HIDDEN_MOVE enabled. Verify repeated teaching, replacement of Rock Smash by level-up or TM, and field traversal with Ranger gear after removing the move. Later Surf/Dive/Waterfall gear requirements still require review.
- Relicrest freezes: Sahir blank icon and unresponsive buy list; Bram freezes; berry list rendered but transaction not established. Ordinary Mauville mart works. The isolated diagnostic branch neo-emerald/build-26-3-merchant-diagnostics offers known-good balls in Relicrest (A), suspect items in Mauville (B), no background NPC previews (C), and no icons (D). Run one test at a time from copied battery saves and record precise freeze stage; do not merge debug menus into release. Root cause remains unproven.
- Keep existing bicycle sprites, all original trainer/map/flag IDs and save layout unless migration explicitly tested.

## Mt. Chimney
- First formal meetings: Vesta and Caspian introduce themselves. Caspian's repeat talk is separate; post-battle introduction if the approach was skipped. Existing FLAG_EVIL_LEADER_PLEASE_STOP reused. Verify both approach paths and save/reload.
- Active faction NPC dialogue and summit trainer rosters rewritten; Vesta's first battle uses Charmeleon, Magmar, Charcadet and Camerupt. This early roster is a balancing decision, not a replacement for her approved final Turtonator/Charizard/Magmortar/Mega Camerupt team. The old Tabitha identity becomes a generic officer pending approved admin assignment; retain trainer IDs. Verify difficulty and defeat/retry behavior.
- Outstanding: dedicated Vesta and Caspian overworld and battle graphics from original approved concepts (library: Vesta: Neo Magma Leader Profile.png; Caspian: Neo Aqua’s Stormy Leader Sheet.png), palette/animation integration, additional faction battles, environmental reconstruction, and screenshot evidence. Never mark finished based on renamed legacy asset IDs alone. Keep Charcadet armor rewards and summit progression flags.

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
