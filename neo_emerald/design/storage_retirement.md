# Storage retirement checkpoint

- Preserve map and layout indices, save schema, shared engine resources and 129.25 KiB heap.
- First audit (46364937183) verified old Mossdeep layout had zero map-header users and no external scanned runtime references. Alias its existing registration to the storm map/border binary paths; identical dimensions and tilesets; leave source files in Git until compile and save migration verification. This retires the old data from active layout input, not necessarily all compiled references or repository bytes. Measure linker ROM delta.
- Emerald new game starts at Mossdeep Ranger briefing room; FRLG alternate start stays untouched. Moving truck is bypassed. Expand automated reference scan to truck map, step callbacks, old introduction variables, houses and lab. Do not delete globals, heal locations, script commands or map indices based only on reachability.
- Littleroot exterior and Birch lab have Neo Archive / ruined town role. Preserve town, Route 101 connection, lab and legacy identifiers. House interiors still contain live original intro/clock/rival/TV/decoration scripts and should be isolated or repurposed before deleting shared dependencies. Preserve RTC, decoration and postgame systems until replacement paths are verified.
- Mossdeep Gym physical removal and tileset retirement require handling remaining references and old-save relocation; not included in this change.
- Runtime tests outstanding. Do not merge production until verified.

## Dewford surface retirement assessment
- Preserve surface map ID and dimensions (20x20), Route 106/107 connections, Briney's ferry and story arrival/departure, Old Rod reward, underground entrances and existing save/respawn paths. Reconstruct surface as a flooded harbor with remnants rather than delete it.
- Original surface Gym entrance is gone; original interior and dedicated gym tileset are used by Brawly on underground B2F (incoming warp index 6), and must stay. Preserve badge-seven gate, all rescue floors, merchant, refuge and underground Pokémon Center (its exit returns to Granite Cave 1F warp 5).
- Surface Hall remains reachable and holds nine NPCs including Sludge Bomb reward NPC; old trendy-phrase feature may affect other gameplay (e.g. Feebas). Consider repurposing as evacuation shelter; migrate rewards and preserve or intentionally replace dependent mechanics before retirement.
- Surface House1 and House2 still have reachable doorways, share generic house layouts, and House2 grants Silk Scarf. Repurpose as flood-damaged buildings or move useful NPCs/rewards underground, then retire legacy scripts; no unverified deletion.
- Shared Dewford secondary tileset has six registered layout users: Dewford, Routes 105/106/107, Birth Island and Navel Rock exteriors. Do not remove wholesale. Individual obsolete metatiles require binary cell, border, animation and scripted tile audit.
- Add Dewford dependency categories to automated read-only audit. No runtime asset removal performed by this checkpoint.

## Neo Littleroot retiling
User approved Petalburg Woods tilesets and shade plus Route119 long grass. Preserve 20x20 dimensions, map/layout numeric IDs, Route101 gate, lab and Kleavor investigation positions; disable obsolete exterior tutorial coordinate triggers. Generate native map from source Petalburg Woods border, Route119 long grass and Rustboro archive facade donor; no extra graphics sheets. Old Petalburg tileset stays for other maps. Refresh cached exterior map for legacy battery saves. Original house entrances remain sealed. Visual and emulator validation outstanding.

- Generator audit run 46374141679 succeeded: 400 cells, 66 long-grass cells, 185 reachable cells; lab donor door 0x77d. Store the exact generated 800-byte map in Git and switch CI to deterministic binary equality verification. Generated SHA-256 3c2d05062edb9de91bd90fa2eb497ee3f54ce9f8a5df770048919b9c923b9ead. No emulator test claimed.

## Reversible storage retirement batch 1
Baseline 249cde2a953970cc8b387361ea874efca2cd700b, ROM 26903632 B, EWRAM 242800 B, IWRAM 28400 B (run 46374334881). Retire pre-storm Mossdeep binaries, original Mossdeep Gym map/puzzle/scripts/art, moving truck map/tileset/scene, superseded relicrest_central assets, and unused old Littleroot border. Preserve stable map/layout IDs as compatibility redirects using existing Ranger briefing layout. Preserve moving box sprite (active Mossdeep/Dewford usage), shared puzzle code used by Trick House, saved variable/flag numbering, Hall of Fame house dependencies, and functional Dewford content. Archive every changed/deleted original in separate ZIP via CI, with hashes. Do not promote until compile and runtime verification. No bulk FRLG deletion or unverified metatile trimming.
