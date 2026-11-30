# Storage retirement checkpoint

- Preserve map and layout indices, save schema, shared engine resources and 129.25 KiB heap.
- First audit (46364937183) verified old Mossdeep layout had zero map-header users and no external scanned runtime references. Alias its existing registration to the storm map/border binary paths; identical dimensions and tilesets; leave source files in Git until compile and save migration verification. This retires the old data from active layout input, not necessarily all compiled references or repository bytes. Measure linker ROM delta.
- Emerald new game starts at Mossdeep Ranger briefing room; FRLG alternate start stays untouched. Moving truck is bypassed. Expand automated reference scan to truck map, step callbacks, old introduction variables, houses and lab. Do not delete globals, heal locations, script commands or map indices based only on reachability.
- Littleroot exterior and Birch lab have Neo Archive / ruined town role. Preserve town, Route 101 connection, lab and legacy identifiers. House interiors still contain live original intro/clock/rival/TV/decoration scripts and should be isolated or repurposed before deleting shared dependencies. Preserve RTC, decoration and postgame systems until replacement paths are verified.
- Mossdeep Gym physical removal and tileset retirement require handling remaining references and old-save relocation; not included in this change.
- Runtime tests outstanding. Do not merge production until verified.
