# Neo Emerald Build 27 — Master production and QA task log

Target: continuous playable campaign through Fortree Null installation, Birch rescue and Mossdeep debrief, including Wally and Littleroot as approved. Preserve all approved lore and concurrent changes. Update individual rows in each round; never replace this log with a shortened checklist. Green requires relevant test evidence; integration tasks can be green on confirmed merge, but gameplay tasks require runtime verification. Yellow means partial or unverified implementation, red means known gap or failure, white means not started or not audited. Status labels are conservative estimates where no specific test evidence exists.

Baseline: 105 items; 1 green, 51 yellow, 43 red, 10 white.

## 1. Existing Build 26 bugs

| ID | Status | Task |
| --- | --- | --- |
| 1.1 | YELLOW | Correct reusable Escape Rope destination |
| 1.2 | GREEN | Resolve Relicrest Center first-heal graphical corruption |
| 1.3 | YELLOW | Verify Slateport beach textures and collision |
| 1.4 | YELLOW | Verify Dewford Underground textures, NPC visibility and exit warps |
| 1.5 | YELLOW | Remove unintended vanilla rival encounters |
| 1.6 | YELLOW | Verify walkable Mauville east bridge |
| 1.7 | YELLOW | Verify Slateport–Lilycove Cycling Highway and progression gates |
| 1.8 | WHITE | Audit remaining vanilla dialogue |

## 2. Lavaridge and post-Flannery

| ID | Status | Task |
| --- | --- | --- |
| 2.1 | GREEN | Merge Vs. Seeker PR #9 |
| 2.2 | YELLOW | Verify rival outside Lavaridge Gym |
| 2.3 | YELLOW | Verify existing post-Flannery saves receive Vs. Seeker |
| 2.4 | YELLOW | Verify recharge and rematches |
| 2.5 | YELLOW | Expand eligible rematch rosters |
| 2.6 | YELLOW | Verify Hale Portable PC reward and shortcut |
| 2.7 | YELLOW | Preserve Flannery challenging team |

## 3. Trainer and wild Pokémon overhaul

| ID | Status | Task |
| --- | --- | --- |
| 3.1 | YELLOW | Verify Route 117 twelve advanced trainer encounters |
| 3.2 | YELLOW | Increase Route 117 wild levels and diversity |
| 3.3 | YELLOW | Increase Route 101/102 trainer density |
| 3.4 | YELLOW | Improve Route 110–118 parties |
| 3.5 | YELLOW | Expand accessible Electric types |
| 3.6 | YELLOW | Verify Gible at least 5% desert encounter rate |
| 3.7 | YELLOW | Increase double battles |
| 3.8 | YELLOW | Reduce single-Pokémon teams |
| 3.9 | YELLOW | Expand Neo Magma Fire/Dark rosters |
| 3.10 | YELLOW | Expand Neo Aqua Water/Dark rosters |
| 3.11 | YELLOW | Expand Null Ghost/Dark/Psychic rosters |
| 3.12 | WHITE | Audit regional Pokédex and Mega Evolutions |

## 4. Stern and Wattson

| ID | Status | Task |
| --- | --- | --- |
| 4.1 | YELLOW | Reduce Stern level disparity moderately |
| 4.2 | YELLOW | Give Stern ocean-themed strategy |
| 4.3 | YELLOW | Verify Stern Gym entrance, sprite and badge |
| 4.4 | YELLOW | Refine Wattson characterization |
| 4.5 | YELLOW | Preserve Wattson challenging battle strategy |
| 4.6 | YELLOW | Verify New Mauville electrical crisis |
| 4.7 | YELLOW | Verify fifth badge and Ranger mission activation |

## 5. Eastern Hoenn

| ID | Status | Task |
| --- | --- | --- |
| 5.1 | YELLOW | Verify Route 118 bridge and access |
| 5.2 | YELLOW | Improve Route 119 trainer teams and wild encounters |
| 5.3 | YELLOW | Verify Route 119 Null scout |
| 5.4 | YELLOW | Improve Route 120 trainers and faction encounters |
| 5.5 | YELLOW | Verify Weather Institute story and remove conflicting vanilla events |
| 5.6 | YELLOW | Verify Hale Fortree briefing |
| 5.7 | YELLOW | Verify Lilycove investigation and story connection |

## 6. Fortree City reconstruction

| ID | Status | Task |
| --- | --- | --- |
| 6.1 | YELLOW | Remove civilian overworld NPCs |
| 6.2 | YELLOW | Remove vanilla Kecleon encounter |
| 6.3 | YELLOW | Implement Winona as sole outdoor resident |
| 6.4 | YELLOW | Transfer investigation dialogue to Winona |
| 6.5 | YELLOW | Reconstruct abandoned buildings |
| 6.6 | YELLOW | Add overgrowth, damaged walkways and environmental storytelling |
| 6.7 | YELLOW | Keep Pokémon Center operational |
| 6.8 | YELLOW | Remove inappropriate civilian interior dialogue |
| 6.9 | YELLOW | Verify entrances, exits and collision |
| 6.10 | YELLOW | Verify two Null guards inside former Gym |

## 7. Wally and Petalburg

| ID | Status | Task |
| --- | --- | --- |
| 7.1 | YELLOW | Verify adult Wally overworld/battle sprites |
| 7.2 | YELLOW | Verify Psychic/Fairy double battle |
| 7.3 | YELLOW | Verify sixth badge reward |
| 7.4 | YELLOW | Complete Norman memorial dialogue and trigger |
| 7.5 | GREEN | Verify Route 101 rocks disappear after badge six |
| 7.6 | YELLOW | Verify Littleroot investigation activation |

## 8. Ruined Littleroot

| ID | Status | Task |
| --- | --- | --- |
| 8.1 | YELLOW | Verify borders and entrance freeze fix |
| 8.2 | YELLOW | Complete forest overgrowth with compatible tilesets |
| 8.3 | YELLOW | Make ruined buildings convincing |
| 8.4 | YELLOW | Remove inaccessible/inappropriate vanilla interior warps |
| 8.5 | YELLOW | Complete abandoned laboratory appearance |
| 8.6 | YELLOW | Verify cabinet, journal and recorder |
| 8.7 | YELLOW | Implement May encounter with dedicated sprite |
| 8.8 | YELLOW | Add Null grunt battles |
| 8.9 | YELLOW | Replace Kleavor marker with visible encounter |
| 8.10 | YELLOW | Verify level 55 Kleavor battle/capture |
| 8.11 | YELLOW | Verify Hale report and subsequent progression |

## 9. Fortree Null B1F

| ID | Status | Task |
| --- | --- | --- |
| 9.1 | GREEN | Register independent map |
| 9.2 | YELLOW | Duplicate New Mauville native interior layout |
| 9.3 | YELLOW | Implement blue/green security switches |
| 9.4 | YELLOW | Remove generator, Voltorb and wild encounters |
| 9.5 | YELLOW | Place Null grunts |
| 9.6 | YELLOW | Implement keycard carrier |
| 9.7 | YELLOW | Implement locked security door |
| 9.8 | YELLOW | Construct first mandatory double checkpoint |
| 9.9 | YELLOW | Construct second mandatory double checkpoint |
| 9.10 | GREEN | Replace generator with descending stairs |
| 9.11 | RED | Verify puzzle and persistent battle completion |

## 10. Fortree Null B2F

| ID | Status | Task |
| --- | --- | --- |
| 10.1 | YELLOW | Construct physical layout |
| 10.2 | YELLOW | Establish combat-focused security challenge |
| 10.3 | YELLOW | Place stronger Null trainers and double battles |
| 10.4 | YELLOW | Implement B2F keycard |
| 10.5 | YELLOW | Implement locked staircase to B3F |
| 10.6 | GREEN | Verify reciprocal warps and retreat |

## 11. Fortree Null B3F

| ID | Status | Task |
| --- | --- | --- |
| 11.1 | YELLOW | Construct detention facility |
| 11.2 | YELLOW | Implement final security encounters |
| 11.3 | YELLOW | Construct Birch cell |
| 11.4 | YELLOW | Construct Menace Stan adjacent cell |
| 11.5 | YELLOW | Implement approved Stan team and dialogue |
| 11.6 | YELLOW | Implement approved cell interactions |
| 11.7 | GREEN | Implement Birch rescue |
| 11.8 | GREEN | Implement Hale emergency extraction |
| 11.9 | YELLOW | Implement Mossdeep debrief |
| 11.10 | YELLOW | Reveal approved Null backstory without premature twists |

## 12. Build integration and technical QA

| ID | Status | Task |
| --- | --- | --- |
| 12.1 | YELLOW | Consolidate feature branches |
| 12.2 | YELLOW | Resolve merge conflicts and preserve concurrent changes |
| 12.3 | YELLOW | Audit trainer IDs, flags and map registrations |
| 12.4 | YELLOW | Verify reciprocal warps and story gates |
| 12.5 | YELLOW | Audit ROM and RAM |
| 12.6 | YELLOW | Verify Build 26 save compatibility |
| 12.7 | GREEN | Compile consolidated Emerald ROM |
| 12.8 | GREEN | Run automated regression checks |
| 12.9 | YELLOW | Complete targeted emulator verification |
| 12.10 | YELLOW | Prepare downloadable Build 27 ROM and checklist |

## Round history

### Round 1 — Dec 1, 2026

- PR #9 merged: e80cfef4c0575c9069e75051721331161cf6e478. Verified main sprint branch contains Vs. Seeker flag definitions and rival script, plus Fortree B1F design and Escape Rope regression documents. No emulator validation yet. Previous separate PR CI run 46794564570 passed build-emerald, test and release; FireRed/LeafGreen failed on Relicrest flags, docs failed missing SUMMARY entry.
- This task-log commit indexes the three new project documents and this log in SUMMARY.md and guards Relicrest-only checks against FRLG builds. These CI fixes require a new build; do not mark verified.
- Next round: Fortree overworld NPC cleanup and Winona story transfer, keep working Pokémon Center and preserve map warp indices. Verify source and record changed files; do not activate invalid underground warp. Follow with encounter balance and P0 runtime regressions.

### Round 2A — Fortree outdoor evacuation and overgrowth

- Winona is the sole outdoor object at former witness position (8,10), elevation 3. Removed six civilian/Kecleon object events and retained badge-five, Fabian battle, report, mission credit and Lilycove handoff through existing NeoEast_FortreeWitness. 6.1–6.4 yellow pending runtime verification.
- Center 1F hides three evacuated civilians, retains Nurse, healing, respawn and all warp indices. 2F unchanged. Updated town/Gym/shop signage.
- Verified original native 40x20 layout against Git blob SHA a2aa40e985e487d0694d11777ae53cd225853ef1; replaced 13 existing walkable plain-grass metatiles with long grass preserving collision and elevation. No city land encounters. No outdoor warp or connection edits. Full ruined buildings and bridge artwork remain pending.
- Current counts: 1 green, 55 yellow, 39 red, 10 white (105). No consolidated compilation or emulator QA. Continue interior evacuation and warp audit in Round 2B.

### Round 2B — Fortree interior evacuation and route/warp audit

- Houses 1–5, Mart and decoration shop now hide all evacuated NPCs using map-local temporary flag; existing event indices, local IDs, scripts and warp indices retained. 10 residents hidden in houses 1–4; 11 more in House5/Mart/DecorationShop. Center 1F retains Nurse; Center 2F and former Gym guard scripts unchanged. Optional legacy tutor/trade/shop services are inaccessible in evacuated buildings and require a later relocation decision. 6.8 yellow pending playtest.
- Static audit of nine outward city warp definitions and corresponding indoor return warps found reciprocal destinations (all original indices retained); Route 119/120 connections checked reciprocal. Native map edit left warp tiles and bridge/collision/elevation bits unchanged. No new underground entrance activated; map movement, healing, re-entry and existing save behavior not emulator-tested. 6.7, 6.9, 6.10 remain yellow.
- Current task counts: 1 green, 56 yellow, 38 red, 10 white (105 total). Full damaged architecture/boardwalk visual pass and all runtime QA remain pending. Next round: Route 117 wild encounter diversification and levels, early Electric type access and Gible encounter-rate audit; then trainer teams and Stern rebalance. Preserve ongoing branch work.

### Round 3A — Wild encounter balance

- Updated 15 route encounter tables: 101, 102, 103, 104, 110, 111, 112, 115, 116, 117, 118, 105, 106, 107, 108. Kept original encounter slot counts, global rates, all original species per edited route and encounter method, other maps, IDs and save structure. All added land species are already in the regional Pokédex. Route 117 land levels now 24–31 (12 distinct species); Electric-type slots total 35%. Route 110 adds Magnemite, Yamper, Voltorb; Chinchou added to Super Rod slots on 105–108. Gible on 111 now 15% of normal land slots, up from 5%; preserve desert access gates. Route 113/114 postgame approach and already curated 109/119/120 left unchanged this pass. 3.2 and 3.5 yellow; 3.6 source slot audit passed, runtime still yellow. Static checks only, no compilation.
- Counts: 1 green, 58 yellow, 36 red, 10 white. Next: trainer parties and retired trainer-ID reuse, preserving Route 102 badge-six gate.

### Round 3B — Route trainer expansion and double battles

- Expanded or rebalanced 31 trainer parties. Four former Mossdeep Gym trainers (Preston, Virgil, Blake, Hannah) now appear across Routes 101/102 after badge six; the retired Gym has no object events. Preserved trainer numeric IDs, defeat flag allocation, rematch table and existing object indices. Old civilian guidance remains visible before badge six; no new trainers at the Littleroot gate. Existing Build 26 saves should retain structure; old defeat flags for these formerly retired trainers may affect saves from much older versions. Full cross-reference and emulator QA still pending.
- New double battles: Virgil and Hannah on 101/102, Kaleb on 110, Shayla on 112. All use standard trainerbattle_double commands with a two-conscious-Pokémon check and matching party setting. Added/varied underdeveloped teams on 103, 110, 111, 112 and 115 without modifying Gym/faction bosses, postgame route gates or existing 117/119/120 trainer tiers. Regional species and unchanged trainer header order validated; party limit six enforced. 3.3 yellow; 3.4, 3.7, 3.8 remain yellow until full audit/runtime QA. Counts: 1 green, 59 yellow, 35 red, 10 white (105).
- Next round: Stern level/mechanic rework, audit Wattson/Portable PC and gym rewards, then P0 Escape Rope and Relicrest Center regressions. Compile consolidated branch before claiming verified gameplay.

### Round 4 — Stern and Wattson

- Stern's six-member first Gym party reduced from Lv. 36–41 to 33–38; Flannery party byte-for-byte unchanged (28–34). Pelipper (Drizzle/Damp Rock), Relicanth (Swift Swim/Rain Dance), Golisopod, Lanturn (Volt Absorb/Sitrus Berry), Clawitzer and Mega Sharpedo (pre-Mega Speed Boost). Smart Switching/Ace Pokemon added using existing AI flag syntax. Huntail/Gorebyss removed from first battle only; no encounter/Pokédex removals. Veteran sailor dialogue added. 4.1/4.2 yellow until build and playtest.
- Wattson retains six species/levels (42–48), moves and Mega; Electrode Light Clay, Manectric Lightning Rod and Smart Switching/Ace Pokemon. Rewrote battle dialogue and two Gym trainer conversations with memory decline and technical clarity; clarified grid briefing and survey lead directions. No new flags, maps, trainer IDs or save layout.
- Static audit: Slateport shipyard 1F/2F/tidal deck reciprocal warp chain, Neo Stern sprite, badge-four guard, Tide Badge/Scald and bag-full retry; Mauville badges 1–4 and grid-report gate, basement key, generator state 2, engineer report/mission credit, badge-five, Thunderbolt retry and NeoEast dispatch, Route 118 badge-five bridge trigger and Winona/Fabian handoff. Updated dispatch to name Winona. Flannery post-badge calls Neo_PortablePC_Issue; R+Start field input requires badge three/on foot/eligible map and excludes restricted modes. Portable PC script body not located in inspected includes; no claim of full runtime verification. Reward flags unchanged.
- Source validation: six members per leader, unchanged trainer header order, existing party moves and AI syntax, item constants and Pelipper/Relicanth/Lanturn/Sharpedo/Manectric abilities checked. Consolidated compilation and emulator QA pending. Counts: 1 green, 61 yellow, 33 red, 10 white (105). Next: Escape Rope destination and Relicrest Center crash/graphic corruption; trace warp and healing state before targeted fixes.

### Round 5A — targeted stability corrections

- Escape Rope/Dig: New Mauville scripted shuttle now records actual outdoor departure coordinates before warp; Dewford Underground 1F refreshes its Route 106 entrance anchor (48,17, one tile below outdoor warp at 48,16, matching standard engine convention). Corrected a destination warp array index mix-up and added a destination bounds check. Normal cave warp logic, reusable item, Teleport and whiteout untouched. Stale save already deep in a cave may require exiting/reentering; other reported cave failures not reproduced. Verify Route 106 landing and all cave entry directions in emulator. 1.1 yellow.
- Relicrest Center: found identical shared nurse wrapper to Mauville, plus irrelevant CableClub resume on a single-floor clinic with no upstairs warp. Shared heal effect contains unchecked task/sprite/palette allocation paths; root cause not confirmed. Local fallback bypasses ball/monitor effect and Union Room callback, preserves heal, music, nurse dialogue, heal statistic, follower refresh and Pokerus notice. Normal Centers unchanged; gold-card variant and ball animation temporarily absent in this clinic. 1.2 yellow, workaround not verified. No global heap/palette changes without reproducer.
- Vs. Seeker: eliminated second unchecked rematch-array write that stored full trainer ID in u8 readiness slot, guarded response/object/sprite indexing and recharge movement lookup. Portable PC full script located in data/scripts/pc.inc: one-time Hale call after badge 3, recovery for existing saves on first R+Start, normal storage special and no physical PC animation/debug menu. Both still require runtime checks.
- Source counts: 1 green, 63 yellow, 31 red, 10 white. No new flags, IDs, layout or save changes. Remaining progression gates and first-heal cause require emulator QA. Compilation separate from this commit.

### Round 5B — consolidated CI verification

- Opened CI-only draft PR #10 on pinned snapshot 02b13ccc02770a0240e595aa60ee1a908f0f996b against an isolated prior-revision base; no production merge required. CI run 46811343026. build-leafgreen: in_progress; build-firered: in_progress; test: in_progress; release: in_progress; build-emerald: in_progress; docs_validate: success.
- No emulator verification or ROM artifact retrieval yet. Build/test statuses are recorded against the pinned code revision, not future commits. Next round: inspect CI results and fix compile failures, audit existing progression blockers (Mauville bridge, Dewford exits, Slateport shoreline, Littleroot border) before remaining Littleroot story and Fortree base construction.
- Current counts: 1 green, 65 yellow, 31 red, 8 white.

### Round 6A — CI diagnostics and Littleroot progression

- CI run 46811343026: FireRed/LeafGreen fail on five Bram stock flags in shared shop.c; docs passed; Emerald/release/test still running at last query. Guarded the vendor-specific function with !IS_FRLG; no Emerald behavior changed. Fresh compile required.
- Native bytes verified against original Git blob SHA for Littleroot 20x20, Mauville 40x20, Route118 80x20 and Slateport 40x60. Littleroot border, Route101 and Granite Cave raw binaries could not be hash-verified through the connector; no edits to their existing map blocks. Replaced Littleroot border with an 8-byte 2x2 tree pattern sampled from verified compatible town map, collision bits intact. Entrance freeze root cause unconfirmed; test fresh entry and save reload.
- Route103 legacy level-five rival hidden on transition; removed obsolete Route118 Steven trigger coordinates and hide Steven on entry. Intended Rustboro rival unchanged. Littleroot house warps 0/1 blocked in engine, preserving indices and reciprocal lab warp 2. Slateport harbor alternate return now uses valid main harbor entrance 8 instead of out-of-bounds warp 9; old source index retained, shoreline texture/physical collision QA pending.
- Added visible Kleavor via existing species graphics macro at the original marker position (14,14), remove on capture or defeat, retained Lv55 and lab checks. Dedicated Neo May sprite at (12,12) on verified plain walkable grass; optional one-time non-revealing dialogue, no battle or changes to later reveal. Reserved unused flag 0x272; no save layout changes. May dialogue is an implementation proposal, not additional canon. Species graphics availability and runtime sprite palette still need compilation/playtest. 8.7 and 8.9 yellow. Null trainers not yet added: existing trainer ID 568 is Rill despite UNUSED name, and retired rival slots need full reference audit before reuse.
- Route118 native bridge rows 7/8 have elevation 3, collision 0; tile behavior and traversal still unverified. Dewford 1F/B1F–B5F/refuge/annex/survey/Center reciprocal JSON warps checked; raw cave layout not verified. New Mauville return points to Mauville warp 5 (Game Corner), needs a dedicated safe exit solution. No claim these are fixed. Counts: 1 green, 67 yellow, 29 red, 8 white, pending CI update.

### Round 6B — linker recovery and safe return destinations

- Round 5 pinned CI completed Emerald and release with linker failures: Round 4 dialogue replacement had accidentally removed 14 consecutive labels. Restored exact original text blocks from ef94583f00c79a062bd29815dc5d0af0a7a54cb3 without replacing the new dialogue or Round 5 escape anchor. All 14 unique undefined labels restored; fresh build needed.
- Appended Mauville warp index 7 at verified clear road (13,12), next to the survey lead. New Mauville exit now returns to this dedicated arrival tile instead of Game Corner. Forward shuttle remains scripted; existing seven warp indices unchanged. Slateport inactive alternate harbor source now in bounds at (39,7), a water tile, and both harbor exits return via main entrance index 8. Native map blocks unchanged. Runtime landing, boat travel and coast collision untested.
- CI 46811343026: build-leafgreen: failure; build-firered: failure; test: in_progress; release: failure; build-emerald: failure; docs_validate: success. Old build failures remain historical; repaired source awaits fresh CI. No emulator verification. Next round: compile this revision; finish trainer ID audit and add Littleroot Null battles; begin real Fortree B1F map registration/creation after build is stable.
- Counts: {"GREEN":1,"YELLOW":67,"RED":29,"WHITE":8}.

### Round 6C — fresh consolidated build initiated

- CI-only draft PR #11 pins b94dd5becb2965dd9e8a0b4fb7d0c2d4bea0b732; workflow run 46812293420 queued at last query. This is not a successful ROM build. Historical failed run 46811343026 remains recorded above. No new code in this log-only commit. Next round must retrieve new CI and test results, fix remaining failures, audit retired trainer IDs before adding Null grunts, and begin Fortree B1F native layout integration. Do not mark runtime tasks green without emulator evidence.

### Round 6D — follow-up CI and Littleroot patrols

- CI 46812293420 on b94dd5b: Emerald, release, docs passed; test in progress at last query. Old run 46811343026 also failed tests at the missing text labels since restored. FRLG still fails at link on 67 Emerald-only story flags. Do not alias these to Kanto save flags; full FRLG port is outside this milestone. Updated code requires a new compilation, so 12.7 stays yellow.
- Two optional Littleroot Null patrols at (10,6) and (6,10), clear grass on the previously verified native map. Scout single Lv49–51; guard double Lv50–52 with two-ready-Pokémon fallback. Reused retired Route103 slots 523 and 532 with aliases; disabled old entry and corresponding battle paths; no trainer ordering or save structure changes. Inspected rematch code for references; full branch-wide code search unavailable. Old saves with prior vanilla defeat flags may skip a patrol, which is intentionally optional. All seven party entries belong to existing regional species; Sableye chosen rather than out-of-dex Bisharp. May/Kleavor scripts unchanged. 8.8 yellow.
- Rechecked reciprocal New Mauville return, Dewford Gym exit, Route118 connection and retired rival scripts. No new native map edits. Shoreline visuals, bridge traversal, Dewford collision and Littleroot freeze still require emulator QA. Counts: 1 green, 68 yellow, 28 red, 8 white. Next: fresh CI and Fortree B1F map construction.

- Patrol compilation: CI-only draft PR #12 pins 995d950a5237a758daf65f145d6e0300d6520c0e. Labels run 46813403037: skipped; CI run 46813402865: in_progress. No artifact retrieval or gameplay testing. Prior Emerald/release success applies only to b94dd5b. Next prompt: retrieve new CI results and begin actual Fortree B1F construction; do not repeat completed rounds.

### Round 7A — native Fortree B1F foundation

- CI 46813402865 on 995d950: Emerald, release and docs passed; FireRed/LeafGreen failed; automated test still in progress at last query. This is not a build of the new B1F revision. No Emerald compilation correction required for that pinned revision.
- Registered FortreeNullBase_B1F at the end of the existing Fortree map group and appended an independent layout. Exact original New Mauville map and border blobs duplicated by SHA (3362-byte 41x41 map and 8-byte border); original paths, events, generator and Wattson mission unchanged. B1F retains nine native switch triggers, with isolated one-way blue/green circuits using map-local VAR_TEMP_1/2. Both initialize closed; each button opens only its own circuit; map load/resume restores both local states. Reentry intentionally resets the puzzle. No copied item balls, Voltorb, red switch, generator dialogue or encounter entries; generator artwork remains in the duplicated block data until native collision edits can be verified.
- One staged return warp uses the original native entrance coordinate (32,33) and valid Fortree Gym warp 0. The Gym entrance is deliberately not activated; the return is not yet reciprocal. No B2F destination or invalid warp added. Binary connector cannot supply the original bytes losslessly for collision inspection, so no guessed staircase, door or guard positions were committed.
- Trainer table has all 864 Emerald slots occupied; former Fortree trainer slots 401,402,404,654,655,803 are candidates only. Former Gym scripts no longer battle, and inspected match-call/Vs. Seeker files showed no direct references, but branch-wide reference search was inconclusive. Unused flag candidates 0x273–0x276 likewise require complete reference and save audit. No trainer IDs, flags or save structures changed. Mandatory guard waves, keycard and locked door remain red; do not reuse retired IDs until audited and handle old defeat flags before mandatory battles.
- Counts: 1 green, 72 yellow, 24 red, 8 white (105 total). Source-only implementation; compile and emulator tests pending. Next: verify native map collision via lossless checkout, audit retired IDs/flags, build door/keycard and two sequential mandatory double battles, then B2F landing/reciprocal warps. Keep entrance sealed until all three floors and return paths exist.

### Round 7B — Fortree B1F security and B2F landing

- CI 46814579757 (d45a7c8): Emerald, release, docs passed; FireRed/LeafGreen failed; automated test still running. Previous 46813402865 Emerald/release/docs passed; test still running. No new Emerald compiler failure identified. Audit-only PR #14 and workflow 46815076592 passed; read actual Git checkout bytes, matching New Mauville native 3362-byte SHA 78d1e39ce9fbbc08b4863afc9775788a92f7deb1 and exact grid. Connector binary issue resolved via lossless base64 CI logs.
- Native collision and elevation simulation established solvable blue-then-green path (58/173/410/648 reachable tiles for four switch states before NPC/geometry edits). Modified only generator alcove x30–39 y1–8; original New Mauville data untouched. B1F independent circuit activation now persists using 0x27A/0x27B for safe retreat and reentry. Door at (30,5) opens with keycard flag; carrier at (27,6) accessible before the door. One-tile corridor, automatic waves at (32,5)/(35,5), blocking guards at (33,5)/(36,5), gated native stairwell doorway at (38,4). No actual stair-art metatile exists in inspected BikeShop attributes; native doorway is a functional placeholder for the stairwell, not final descending-stair artwork. Static flood-fill with six NPC collision positions confirmed key accessibility, each wave order, final doorway and retreat. Native behavior 0x60 nonanimated door verified; emulator traversal remains untested.
- Repository-wide git grep on candidate symbols found only original constants, party headers and six legacy settrainerflag calls in FortreeCity_Gym_SetGymTrainers; removed those six calls while retaining label. Reused IDs 401,402,404,654,655,803 as six Null guards, 21 Pokémon Lv50–57 including two four-Pokémon doubles. Party order and MAX_TRAINERS_COUNT unchanged. Audited unused 0x273–0x27B before allocation; separate persistent clear/key/door/wave flags; clear stale original trainer flag immediately before a not-yet-cleared encounter, mark independent flag only after confirmed victory, no clearing completed fights. Keycard is a persistent mission credential (no inventory ID added). All NPCs hide on defeat; two-conscious-Pokémon fallback, no automatic healing. No save struct changes; old saves and battle scripts require emulator QA.
- Appended B2F to Fortree group/layout list; built 17x13 native BikeShop combat hall foundation with valid native door tile, return warp 0 -> B1F warp 1, B1F warp 1 -> B2F warp 0. No B3F warp or combat on B2F yet. Former Gym remains sealed; original B1F exit warp 0 is staged and not reciprocal until entrance enabled. Added structural audit step before Emerald compile. No random or static wild encounters on either floor. New map scripts Emerald-only guard added to avoid new FRLG script-link references. Counts: 1 green, 82 yellow, 16 red, 6 white (105 total); no gameplay task green without emulator proof. Next: compile, fix failures, verify corridor and battle execution, finish stairwell art and B2F combat/keycard/B3F; preserve sealed entrance until all retreat paths are tested.

### Round 7C — lower-floor security and detention foundation

- CI 46813402865 and 46814579757: Emerald, release, automated test, docs passed; FRLG failed. CI 46816002201: Emerald, release, structural checks and docs passed; test pending at initial check. No new Emerald compile failure to repair.
- Dedicated lower-floor audit PR #16 / run 46817530460 passed; recovered B1F/B2F and native BikeShop metatile/attribute bytes; git grep identified retired Mossdeep trainer references confined to old Gym battle scripts, set_gym_trainers helper, headers and parties. Reused six of eight candidates (245,246,575,582,583,584); removed their legacy battle commands and settrainerflag calls, retained other slots. Party order 864 unchanged. Reserved unused flags 0x27C–0x282. Explicit victory callbacks and engine HasEnoughMonsForDoubleBattle precheck now apply to B1F and lower floors; follower hidden in narrow corridors. No emulator/save test performed. Trainer flags cleared only immediately before first uncleared fight.
- B1F native door placeholder replaced by dedicated staircase metatile 0x2F8 (MB_LADDER). Independent NeoNullFacility secondary tileset uses original BikeShop graphics/palettes/animation, duplicates original 248 metatile definitions and adds two stair-tread composites built from native floor/edge tiles; New Mauville untouched. Artwork is native composite, visual appearance still needs emulator inspection. B2F/B3F return stair 0x2F9. No new tile graphics or palette allocations.
- B2F 17x13 map rebuilt with five Null guards (Lv56–61; two mandatory doubles), accessible keycard carrier, independent physical gate, two blocking combat rows and gated staircase. B3F 17x13 detention layout with final double guard Lv60–62, two adjacent barred cells, Birch and Menace Stan NPCs. Guard victory opens both cell entrances; placeholder non-revealing dialogue only. Stan approved team, battle, interactions, rescue/extraction/debrief remain unimplemented. B2F warp 1 <-> B3F warp 0 registered; B1F/B2F warp indices preserved. Static collision flood-fill passed on gate/key access, mandatory wave order, retreat and both cell approaches. No wild encounters. Gym entrance remains sealed. B1F/B2F/B3F all need emulator testing.
- Counts: 1 green, 90 yellow, 8 red, 6 white (105). Next: compile, verify runtime and stairs, implement Stan approved encounter/interactions, Birch extraction and Mossdeep debrief; keep entrance sealed until full progression and retreat safe.

### Round 7D — detention narrative and emergency debrief

- CI 46818355984: Emerald, structural checks and docs passed at initial query; release/test pending. Audit PR #18 / 46819052572 passed. Native B3F/HQ maps and all three floors/stair tileset recovered losslessly. HQ landing (7,7) and cast positions are walkable; emulator traversal not executed.
- Reclaimed retired Mossdeep trainer 585 (Nicholas), removed legacy battle and Gym-completion flag references. Stan optional single: female Gardevoir/Lopunny/Vaporeon/Muk (Minimize), male Kirlia. Scoped opponent-only refusal script for Gardevoir/Lopunny, appended message ID; others act normally. Explicit victory flag, safe movement further inside cell, no main-story prerequisite. Five approved inspections, native prop placeholders and actual Pikachu Doll; bed/tray/trash artwork needs polish. Fixed bottom partition gap between cells; static flood fill confirms cell approaches. Flags 0x283–0x285 allocated after reference audit. No trainer count/save structure changes.
- Birch guarded rescue, emergency Ranger Nav radio dialogue, optional extraction confirmation to Mossdeep command floor (7,7), independent rescue/debrief flags. Physical cast Birch/Hale/Roxanne/Steven/Wallace/rival (opposite gender), player. Debrief reveals May leadership/motivation, Norman pursuit (circumstances reserved), Water Bell/three legendary blood/MT PYRE ring/temporary Arceus control. No Vex/Hale relationship, covert admins or Sootopolis HQ reveal. Archive Log updated after rescue/debrief. Guests hidden outside scene; normal Hale rank progression retained. Fortree Gym entrance remains sealed pending safe full traversal. No New Mauville edits. Nox encounter remains separate unimplemented story work; no administrator twist added.
- Counts: 1 green, 96 yellow, 2 red, 6 white (105). Next: compile, test refusal and scene execution, visual polish, verify full retreat/save reload and entrance, audit Nox and remaining progression; enable entrance only after safe.

### Round 7D integration hardening

- Concurrent production ff9442f already implemented the approved rescue and May leadership reveal while the isolated rescue commit 71ad424 was being created. Preserved concurrent story, full dialogue, gendered cast, Stan party/always-refusal behavior and native map data; no forced update or replacement. Integrated narrower runtime improvements: explicit YES confirmation for optional battle/extraction; opponent refusal excludes recorded link and dead battlers; HQ scene initializes on load, hides guests on resume outside pending rescue, guards debrief against absent rescue, and Birch explains his imprisonment.
- Extended CI static audit to reconstruct blue/green circuits and gates from actual setmetatile scripts, verify both mandatory wave choke points on B1F/B2F, both cell approaches and props, Stan retreat tile, internal reverse paths, 13 explicit victory callbacks and original shared metatile attributes. These checks do not substitute for emulator validation. Keep former Gym entrance sealed; native audit confirms staged B1F exit 0 leads to valid Gym warp but outer reciprocal entrance still missing. Planned prerequisite: six badges, Fortree and archive report; no entry activation until runtime tests prove safety. Counts unchanged: 1 green, 96 yellow, 2 red, 6 white. New CI requested; 46818355984 Emerald/release/docs passed, automated tests pending at check, FRLG failed. Concurrent run 46819992253 pending.

### Round 7D compiler hotfix

- Concurrent CI 46819992253 Emerald and release failed in src/data/trainers.party:11392: excess elements in gTrainers[1][585].trainerName. Root cause is the 11-character MENACE STAN label exceeding the fixed trainer name array. Shortened battle name to STAN, preserving Pokemaniac class/portrait and full MENACE STAN overworld title/dialogue. No trainer/save structure expansion. Added regression assertion for the shortened battle name.
- Consolidated run 46820555737 passed expanded Fortree static collision, gate ordering, cell approach, retreat and 13 explicit victory callback checks before compilation. All gameplay remains emulator-untested; outer entrance sealed. New CI requested for this hotfix.

### Round 8A — rematch repair and memory audit

- CI 46818355984 Emerald/release/docs/test passed; 46820555737 Emerald/release failed Stan trainer name overflow (already fixed); 46820685726 Emerald and expanded structural checks passed; release/test pending at first check. Linker reported ROM 26941012/33554432 B (80.29%), EWRAM 226424/262144 B (86.37%), IWRAM 28392/32768 B (86.65%). Remaining 6613420 ROM, 35720 EWRAM, 4376 IWRAM bytes. Static link allocation only, no peak heap or runtime instrumentation. No memory layout edits.
- Route 117 active Dylan/Maria/Lydia/Isaac/Anna & Meg use _2 trainer identities, but old rematch scripts/table required hidden _1 flags. Rebound their existing five rematch table rows and active scripts to _2 -> _5, retained badge-five rematch gate, numeric rematch indices, party ordering, and all repurposed _3/_4 slots. Prior _2 defeat flags now qualify; old hidden _1 scripts no longer form the active rematch identity. Expanded five _5 rosters (Lv42–45, 4–6 mons) and 12 existing Dusty/Rose/Edwin rematch tiers (Lv28–50, 3–4 mons) using existing species; base parties unchanged. No new trainer IDs, flags or saved rematch entries. Static regression checks added, emulator rematch selection and old saves still untested.
- Prior three-floor collision/victory, Stan roster/refusal scope, rescue and debrief source checks retained; outer Gym entrance remains sealed pending runtime proof. No furnishing graphics change or Build 26 runtime fixes this round. Add internal QA ROM artifact on successful Emerald build (not a playtest-ready release), hash and exact revision; no public release until required checks pass. Counts: 1 green, 98 yellow, 1 red, 5 white (105).

### Round 8B — detention/debrief QA contracts and entrance staging

- Production parent 01f227e110548e022f4ab01b5b05ca29356e8c6d directly descends from 43618d5 and retains concurrent rematch/QA packaging work. CI 46818355984 Emerald, release, docs, test passed (5458 passed, 23 known failures, 9 expected failures). 46820555737 failed Emerald at trainers.party:11392, already repaired by STAN name hotfix; 46820685726 Emerald and structural audit passed; release/test pending at first check. FRLG failures remain out-of-scope for Emerald milestone. Link allocation unchanged from Round 8A measurement; new revision requires fresh linker report.
- Extended structural test to cover exact Stan party, opponent-only refusal scope, actual prop interactions and retreat tile, Birch confirmation/flag/warp ordering, HQ cast visibility/gender selection, guarded one-time mission credit, Mt. Pyre orders and Ranger Nav archive transition. These are source contracts, not emulator evidence.
- Both former Gym guards now use explicit six-badge, Fortree report and Littleroot archive-report prerequisite branches. Dialogue staging only; no warp added or rotating-gate layout edited. Entrance remains sealed until actual runtime traversal, reverse paths, battle callbacks, and save/reload are proven. Native detention furnishing art remains unchanged; no verified new pixels. No new flags, trainer slots, map IDs, save structures or edits to New Mauville. No new rematch changes beyond concurrent 8A. No Build 26 runtime fix claimed.
- Tracker row recount: {"GREEN":1,"YELLOW":98,"RED":1,"WHITE":5}. No gameplay status promoted. Next: run consolidated CI on this revision; obtain internal QA candidate and checksum, use isolated emulator/debug entry for full three-floor tests, verify old saves and all Build 26 regressions, then activate a reciprocal Gym entrance only on demonstrated safety. Audit physical Mt. Pyre access independently of dialogue orders.

### Round 8B follow-up — battle text regression hotfix

- CI-only PR #24 / 46823420818 pins 06a17029412d976ac3d8982fd1becf562e646f53, queued at retrieval. The previously pending 46820555737 test completed with one unexpected failure, test/text.c:601 (battle string width 227 > 208 pixels, string 851 Stan refusal). Shortened the actual refusal string to two narrower lines, preserving the disgust/refusal meaning and unchanged scoped battle behavior. Latest 46820685726 release passed; test still pending at last check and no artifact was listed for that older workflow. New corrected code must pass the existing full text-width regression and full Emerald suite; do not waive the test. No gameplay or tracker status promoted.

### Round 8C — internal QA artifact and engine-level map tests

- CI 46823420818 Emerald, structural, docs and QA packaging passed; artifact 15577297860 downloaded and SHA-256 independently matched ZIP e3895400542797143bf761ad86f79e05fc792ceb6ee1d7bc0e2cdddacbe1d9b7 and 32 MiB GBA 81a9fa63d79252d558e0689fca96567b8d07a879a21af9fe0a95f2ba029e77d4 (CI checkout 7e57625751a05610ce93db0c9d274927098e0852). Earlier candidate predates refusal text fix. CI 46823567308 on 0ff949b Emerald/release/docs/structural and QA packaging passed. Artifact 15576169496 downloaded, ZIP SHA-256 de7bdf667ffeaa82e35ababb209dd56fd3c4f08f748bd9ffa3a51dd658985d6f; GBA SHA-256 df9fbff8400c2ea2faecf9ee757b476d6c7f48cee0f3f15db8357fe16d185c2e matches manifest; checkout 24081a794c0d43a26620931e4303cf9946228b56. Full regression test pending at retrieval. Neither artifact qualifies as approved continuous playtest release.
- Actual fix: after Stan's successful retreat movement, copy coordinates to saved object template; on fresh B3F transition after cleared flag, restore him to (12,10). Existing player-at-destination safety guard remains. No save layout changes, new flags or trainer IDs. Static assertion checks safe retreat with moved Stan.
- Added five emulator-backed C test cases in test/neo_null.c for actual native map load/transition/resume event bytecode, collision, saved flag gates, ladder behavior, direct reciprocal warp resolution and HQ transition gender flags. They execute under existing make check/mGBA test runner, not a full input-driven playthrough; test compilation/results pending. No local mGBA installed. No claim that these exercise battle execution, real battery save load, full debrief or player stepping onto stairs. Entrance remains sealed, native prop art unchanged, no new Build 26 runtime fixes. Next: run targeted engine tests, correct any failing tests or underlying behavior; follow with isolated input-driven playtest and art pass. Tracker counts unchanged: 1 green, 98 yellow, 1 red, 5 white; all 105 rows preserved.

### Round 9A — stabilization, saved viewport and legacy cast

- CI 46823567308 completed Emerald/release/docs/structural and test successfully, 5458 passed, 23 known failures and 9 expected failures; Stan refusal width regression cleared. CI 46824868428 passed Emerald/release/docs/structural and uploaded artifact 15577363015; five new tests pending at initial query. 46823420818 passed Emerald/release/docs/structural/artifact; test pending at query (pre-text fix). FRLG jobs failed and remain outside Emerald target. Verified actual downloaded 32 MiB GBA SHA-256 231ff3ffb82acce4ab1629127bc5f47535c4fb962764426fab008e907978bc25 matches manifest; ZIP ceebfaf8add8b9a5465ad8643d51ed06892f552346a641748029547bca524c83; CI checkout 6aa86a6b1d33f9b4662eb23fecd9325a7a2e2f79. ROM 26942132 bytes, EWRAM 226424, IWRAM 28392, +1120 bytes ROM from previous measured build. No public release approval.
- Saved game continuation now refreshes native object templates on Littleroot, Fortree, former Gym, Mossdeep HQ2F and Route101, whose object rosters were changed. Null floor templates preserved so Stan's saved position survives. Ignore stale cached map blocks on Littleroot and three flag-driven Null maps; add saved viewport bounds guard before writes. No save structure edits; invalid player positions themselves are not relocated by this guard. This addresses a plausible migration issue, not proof of original freeze root cause. Two new engine tests for stale B1F cache and Route103 cast; pending CI. Oldale, Route101, Littleroot town/lab, Route103 and Route118 now suppress retired NPCs on load as well as transition. Four remaining unreachable legacy Route103 battle entry labels disabled without trainer-ID reuse changes; Route118 reachable Surf advice now describes the bridge and grid clearance. Existing story, New Mauville, native map assets, roster and flags preserved. No emulator input traversal or Build26 battery save tested; detention furnishings and environmental art not completed. Keep entrance sealed. 105 tracker rows retained, 1 green, 98 yellow, 1 red, 5 white pending latest engine evidence.

### Round 9B — deterministic Dewford escape and targeted runtime suite

- 46826925756 Emerald/docs/structural and QA artifact passed, test/release pending on retrieval. 46824868428 Emerald/release/docs/structural passed, individual five new engine test results pending on retrieval. Actual ZIP 15577209578 independently verified SHA-256 9b30b82020ec66dcc32a120c36805d721c471528fd6871f77ac4cd98ffd7ea28; GBA f98f3534e877eb94082a108ad955b75e79eb427159f72fb36548c2c905afeef4 matches manifest; 33554432 bytes, checkout c18c5cc539e3bb46784187f4c0d8c4baab090eeb. Linker ROM 26942124, EWRAM 226424, IWRAM 28392 bytes. No new final release designation.
- Dewford 1F sets escape anchor only on transition. At escape use, now force the registered outdoor Route106 (48,17) for all ten existing GraniteCave maps (including refuge and annexes); ordinary maps retain their existing saved escape warp. Actual Route106 layout decoded to expected 3200 bytes, landing block 0x3124 (collision bits zero, elevation 3), adjacent to reciprocal cave entrance at (48,16). Two engine-level tests cover stale escape warp on every registered floor and unaffected ordinary warp. No new IDs, save layout, or maps. Tests pending. CI runs targeted Neo prefix separately before full suite, with full suite still running on targeted failure.
- Playtest screenshot shows Lv31 female Gabite facing Lv42 Electrode, consistent with Wattson lead; trainer identity, battle outcome, and exact ROM not established. No badge credit inferred. Native B3F and Littleroot map connector binary responses did not match declared dimensions; no unsafe binary changes made, no artwork completion claim. No actual Build26 battery save or input-driven emulator available this round. Public Gym entry still sealed. All 105 rows preserved; counts remain 1 GREEN, 98 YELLOW, 1 RED, 5 WHITE.

### Round 10 — production CI reconciliation, battery-save intake and entry-gate hardening

- CI 46828105519 (production ancestry 93896ca): Emerald build/structural checks/artifact upload and dedicated Neo 9/9 passed; full engine 5467 passed, 23 known failing, 9 expected failing, 419 TODO (5918 total). FRLG failed. Production workflow 46828076873 compiled but campaign validator rejected the flag-only Littleroot load hook. Commit 1ff4d54 narrows the allowlist to the exact registration, transition operations, and two-instruction flag-only body. Production CI 46901691316 still in progress at inspection; no success claim.
- Independently downloaded archive 15578387941; ZIP SHA-256 b5573208e0e92765ead16ee46b7756a9c286873b7fcc3ff097726e094fcb4696 matches provider digest. Extracted 33554432-byte GBA SHA-256 936804d7e759609595a7a521f9d9e7b684891179669c79f1d7cd0baf87574c02 matches manifest. Manifest revision 82b9106ea7779da45999fa9f733034d0c4e2d438 (not identical to workflow head); internal diagnostic candidate only. No release approval. Rows 12.7, 12.8 remain yellow pending latest head, 12.10 moves white to yellow.
- Actual user-uploaded Build 26 battery save recovered locally (131072 bytes). Both 14-sector slots have complete IDs and signatures, counters 56 and 57; 22/22 full-length data-sector checksums pass. No player data modified or committed. Partial final sectors require compiled struct sizes; no emulator load or full save integrity claim. Row 12.6 moves white to yellow. Local mGBA unavailable and external package host DNS resolution failed; row 12.9 remains white.
- Rows 7.5, 8.1, 12.4: enforce incoming Littleroot connection at engine level with FLAG_BADGE06_GET, while keeping Route101 rocks as visible barrier and retaining northbound retreat for old saves. Existing Fallarbor rule unchanged. Add two targeted mGBA ROM runner tests: badge-six connection/retreat and Littleroot saved viewport/legacy cast. Both pending CI; no claim of input traversal or original freeze resolution.
- Rows 1.1, 1.5, 9.1–9.11, 10.1–10.6, 11.1–11.10: preserve confirmed earlier engine evidence for escape target, retired Route103 cast, security flags, reciprocal internal warps, Stan position, and HQ rival selection; player-controlled battles, physical movement, extraction, artwork, and real save migration remain unverified. Keep former Fortree Gym entrance sealed; 9.11 remains red. All other previously tracked visual and progression issues remain open. 105 rows retained; 1 GREEN, 100 YELLOW, 1 RED, 3 WHITE (subject to later runtime evidence).

#### Round 10 follow-up — successful production validator and encounter audit

- Production CI 46901691316, commit 1ff4d54: compile, strict campaign source/ROM validator, packaging and artifact upload passed. Full engine job remained in progress at retrieval. Actual archive 15616182476 SHA-256 5604f0970c478875a861e6d147491161428aaffe725e145c4348b3eeb64a14f9 matches provider digest; SOURCE-COMMIT.txt records 1ff4d547fd46079ff3a07f0f0e7a83785f5b76a6 and extracted GBA SHA-256 936804d7e759609595a7a521f9d9e7b684891179669c79f1d7cd0baf87574c02 matches both manifest and earlier internal ROM. No release approval. New gameplay commit 98addff (Littleroot hard connection gate plus 2 new engine tests) CI 46903028467 in progress. Rows 12.7, 12.8, 12.10 remain yellow because latest gameplay commit not yet validated.
- Rows 3.1, 3.7: Route117 native events register 12 distinct advanced battle scripts and 13 advanced trainer objects (Anna/Meg share one double battle), gated by FLAG_BADGE03_GET; four unique advanced scripts use trainerbattle_double. Older cast and advanced cast use opposing temporary flags on transition. No claim of player-input completion or old-save spawn refresh. Rows remain yellow.
- Row 3.6: Route111 land encounter weights for Gible are 10% + 5% = 15% of ordinary land encounter slot selection; levels 22–24. This exceeds approved 5% minimum; actual emulator encounter sampling pending. Row stays yellow.
- Row 3.12: legacy check_ecology_expansion.py reports failure; comparing its 64 historical slot replacements against actual source finds 18 differences across Routes104/111/116/119/120; no duplicate regional dex names or missing manifest-added species; Riolu researcher object and script still present. The older manifest is not automatically rewritten and current encounter balance is not reverted. Audit intentional versus accidental changes, then add a versioned current ecology contract. Other 18 validator scripts in production report passed. No visual asset or full runtime completion inferred.

### Round 11 — executable QA harness and versioned ecology contract

- Production CI 46901691316 and 46903028467 compile/campaign validation/package/upload jobs passed; full engine jobs still in progress at inspection. Downloaded 15617656197 for 98addff: ZIP SHA-256 bf7d69981189d7626193fe1f2d9fbbb0bee68b0656705253dfca5fdeb3dd5cbc, GBA SHA-256 530e8229af7dc8c67d9f9c183eef6e8d38808e761d4ee0f8677f5d099b214db7, source manifest 98addff7682fc374291701c5fd143eb4489227f4; both digest comparisons passed locally. 32 MiB ROM. Row 12.7/12.8 remain yellow pending current-head verification. User save original SHA-256 rechecked locally; no bytes published or changed, full-sector checks repeated; no emulator migration claim.
- Row 3.12: preserve original Phase 1 manifest and current wild data, explicitly version all 18 observed differences with design-review status. Extend validator to reject new unrecorded changes, unused/stale overrides, require Gible >=15% and 12 advanced Route117 scripts. One current Murkrow encounter on Route120 is outside the historical regional dex; narrowly recorded exception pending design review, not broad suppression. No species/level tables changed. CI validation pending.
- Row 12.9: implement local-only ctypes/libretro frame-input replay with isolated ROM copy, save RAM size verification, original ROM/save hash checks, frame screenshots and report. CI job installs mGBA libretro core, bundles dependencies, executes actual compiled production ROM without user save, uploads reusable Linux x86-64 harness. No private save committed/uploaded; runner and core build/smoke still awaiting CI. No user gameplay, migration or environmental art completion claimed. Row 12.9 moves white to yellow for implementation, 105 rows remain (1 GREEN, 101 YELLOW, 1 RED, 2 WHITE). Public Fortree entrance remains sealed.

### Round 12 — saved-script pointer bounds correction

- Production head 5517478 on entry; requested runs 46901691316, 46903028467, 46903361602 compile/strict campaign validation/package/upload passed, engine jobs still running; 46904749522 compile and engine jobs still running, emulator job has not started (depends on compile), artifact list empty. No new test result or emulator execution claim. Previously downloaded 98addff ROM and original 128 KiB battery save independently rechecked; ROM manifest verified, 28 sector signatures and 22 full-length checksums valid. No changes to original save and no private save uploaded. Local Debian environment still has no mGBA/libretro core; no actual continuation or gameplay verification.
- Rows 1.5, 8.1, 12.6, 12.8: inspected map generator and Continue path. Generated native event arrays contain only objectEventCount entries (zero objects uses NULL), but LoadSaveblockObjEventScripts read OBJECT_EVENT_TEMPLATES_COUNT entries unconditionally. Bound script-pointer repair to actual native count, clear unused script pointers, preserve other saved object fields; handle NULL map events/objects. Two new dedicated tests use one-object Relicrest center and zero-object Underwater Route126. Pending CI; no assertion that this caused original freeze/text issue. Separately identified Route117 transition-only phase flags and saved active-object restoration as further migration investigation, not changed in this round. No layout, story, flag IDs, save format or artwork changes. Former Fortree entrance remains sealed. All 105 rows preserved (1 GREEN, 101 YELLOW, 1 RED, 2 WHITE).

#### Round 12 follow-up — production source checks and ROM verified

- CI 46901691316 completed successfully: nine Neo tests passed individually, 5467 full-suite passes, 23 known failures, 9 expected failures, 419 TODO, 5918 total. 46903028467 and 46903361602 compile passed, engine results pending at final inspection; two Littleroot tests not yet certified. 46904749522 compile/strict source validation/packaging/upload passed; all 19 individual source validators passed including ecology. Artifact 15615953028 ZIP SHA-256 15215b00d16395b6776c888f1b32114ccec4d8b82176b9439e7ef9ef49a2eaf4 independently matches provider digest; extracted GBA verified against manifest, SHA-256 530e8229af7dc8c67d9f9c183eef6e8d38808e761d4ee0f8677f5d099b214db7, byte-identical to 98addff, SOURCE-COMMIT 5517478f11d80887e1139dc3d728f23cd9cc5458. New pointer repair 83a7a1c not included in this ROM. Rows 12.7 and 12.8 remain yellow pending latest revision.
- Row 3.12: current ecology validator passes; artifact report confirms 18 versioned differences, Gible 15%, 12 advanced Route117 battles, one explicit regional-dex exception (Murkrow). Design review/runtime sampling still pending. Row 12.9: emulator-harness job 143547169007 started, downloaded compiled ROM and is installing core; no emulator bundle or screenshots at final inspection. Original save remains unmodified, no user save published. No changes to approval gates or row statuses.


### Round 13 — local input-driven production ROM and private-save replay

- Requested CI 46901691316, 46903028467, 46903361602 and 46904749522 all completed compile and engine-regression successfully. The last run's emulator job 143547169007 was cancelled during the large apt dependency download; no harness artifact from that attempt. Concurrent production CI 46905992802, source f62692f94990897c8c78d9fbe83388bf06757d35, completed all three jobs; artifact IDs 15618681104 (ROM) and 15616094001 (emulator core). Retrieved both archives locally, matched source manifests and verified extracted 32 MiB ROM against checksum manifest: 1efcc20c6ecc780c67ac632ce7d3ea329b3a229185fe605504ab948135a6240a. All 19 campaign validators passed. Engine log contains all 13 Neo test PASS lines including both Littleroot and both saved-object pointer bounds tests; full suite 5471 passed, 23 known failing, 5922 total; job success. Rows 12.7 and 12.8 GREEN for this tested candidate only; later revisions require requalification.
- Rows 12.6/12.9: locally extracted bundled Linux x86-64 mGBA and loaded with LD_LIBRARY_PATH pointing to its lib directory. Executed the actual ROM via gba_input_qa.py with a private duplicate of the original 128 KiB Build 26 battery save. Visually inspected Continue screen (two badges, 12:48), Route111 field, movement, Start menu opening/closing, six-member party screen including existing HP/faint status, Bag item list, return from both submenus, save confirmation and overwrite on the isolated copy, successful saved-game message. Fresh emulator process loaded resulting SRAM and displayed the same location, badge count and party/HP. Original input and ROM hashes unchanged. No private save, screenshots, personal identifiers or save hash uploaded to repository. Scope is one existing save at Route111; full inventory/flags byte-for-byte semantics, healing, Relicrest first-heal, later badges, route traversal and alternate legacy saves remain unverified. Both rows stay yellow.
- Rows 7.5/8.1: compiled badge-six connection/retreat and stale viewport/legacy cast engine tests pass; original entrance freeze has not been reproduced or cleared with player-driven traversal. Fortree circuit, gate, B3F restoration, internal reciprocal warp and HQ rival-selection engine tests pass; no input-driven B1F–B3F battle, Stan, extraction or debrief certification. Keep public Fortree Gym entrance sealed; 9.11 remains RED. No new map, art, script or save-format changes in this local QA round. Other previously open runtime blockers remain open.
- 105 rows retained: 3 GREEN, 99 YELLOW, 1 RED, 2 WHITE. Build 27 remains HOLD. Do not mistake historical artifact Build-26 filename for release qualification.


### Round 14 — deterministic checkpoint implementation and targeted player-input QA

- Production branch entered at 2e9056f (QA log-only revision). Reused checksum-verified f62692f production ROM and core from 46905992802, with 13/13 dedicated engine tests and 19/19 source validators previously passed. CI 46909858949 and 46912089746 still in progress at retrieval; no new compile or regression count claimed. Harness commit e194799 adds steps-file, checkpoint serialization/resume, ROM/core/state hash verification, separate battery SRAM sidecar and read-only memory hash inspection. Local tested file blob f621bfbd509dfeb8128af9ee3492041d60a7e7e9 matches committed blob. Core did not expose system/video RAM via standard memory API; SRAM only. Two independent 7-step replays from the same field checkpoint yielded identical frame hashes and byte-identical SRAM sidecars. Deliberately mismatched ROM, core, state and SRAM hashes rejected. mGBA state alone did not retain battery RAM; separate sidecar required. Default CI smoke still compatible; no checkpoint or private save added to repo.
- Rows 1.2/3.6/12.6/12.9: original unmodified save replay moved on Route111 and encountered a wild Lv24 Gible. Continuous Route111-to-Relicrest route not finished (wild encounter interruption); no 15% sampling claim. An initial coordinate-only private diagnostic fixture had stale viewport/invisible player, so rejected it and used the existing native Continue warp flag and validated sector checksums for controlled map entry. Two fresh-process healing runs (one uninterrupted 49-step replay) on a private Relicrest fixture walked from town arrival to center, interacted with the nurse, accepted healing, cleared dialogue, restored all six party members to full HP, moved, opened and closed menus. Persistent overlay not reproduced; also saved normally inside the center and restarted from the resulting isolated battery copy with full HP preserved. Native Ranger Nav displayed rank/mission status, called Hale, provided the current objective and restored field control. The original save remained byte-identical; no private save, derived fixture, checkpoint, frame, player data or private hash published. Row 1.2 remains yellow for normal approach/alternate legacy state coverage; no speculative healing-script edit.
- Rows 7.5/8.1: privately modified five-badge and six-badge diagnostic battery copies used the existing Continue warp to Route101. Five badges: rocks visible, southward movement triggers restriction, northward retreat works. Six badges: rocks absent, separate Norman memorial requirement displayed. Six badges plus synthetic memorial flag: actual southward map connection entered Littleroot without freeze, arrival objective dialogue ran, player moved and returned north to Route101. No claim of earned badges, actual memorial visit, original freeze reproduction on old ROM, or complete archive campaign. Row 7.5 GREEN; row 8.1 remains yellow for broader legacy-save and border/visual QA.
- Rows 9.1/9.3/9.10/10.6/11.7/11.8/11.9: private Continue-warp fixtures directly entered B1F, B2F, B3F. B1F physical blue button interaction changed the rendered circuit state. With explicitly synthetic security-clear flags, actual player inputs traversed B1F to B2F and back, and B2F to B3F and back. Actual Birch interaction from a guard-cleared fixture triggered emergency Nav exchange, extraction confirmation, Mossdeep HQ warp and complete debrief through Mt. Pyre assignment, NPC cleanup, restored movement/menu. Row 9.1 (registered independent map), 9.10 (descending stairs), 10.6 (reciprocal warps and retreat), 11.7 (Birch rescue) and 11.8 (Hale emergency extraction) GREEN for their targeted scope; 11.9 remains yellow pending one-time mission credit/reload and opposite gender path. Synthetic security flags are not battle victories. Keycard acquisition, both circuits as continuous puzzle, mandatory combat, insufficient-party handling, Stan fight/refusals/retreat, full mission prerequisites and one-time credit remain unverified; 9.11 remains RED and public entrance stays sealed. Visual detention placeholders still need native artwork; no graphics changes made.
- Open items: actual Escape Rope, Dewford exits, Slateport collision, Mauville east bridge, cycling road, Fortree full battles, native artwork and end-to-end campaign. No gameplay scripts changed in Round 14; tangible code commit is the tested QA harness. 105 rows retained: 9 GREEN, 93 YELLOW, 1 RED, 2 WHITE; 102/105 progressed, release HOLD. Requalify latest CI when complete.


#### Round 14 follow-up — latest compiled candidate retrieved

- CI 46912089746 for harness commit e194799: Emerald compile, campaign validation, packaging and artifact upload completed successfully; engine-regression and emulator-harness jobs still running. Retrieved actual artifact 15624650622, SOURCE-COMMIT e194799bd3ce32a9057f3723ed56e4f507b28f38; extracted 33554432-byte ROM SHA-256 1efcc20c6ecc780c67ac632ce7d3ea329b3a229185fe605504ab948135a6240a matches manifest and is byte-for-byte identical to the f62692f ROM exercised in Round 14. All 19 validator report rows passed. No new full engine or CI harness result claimed. Tracker statuses unchanged; release HOLD.


### Round 15 — Delta playtest intake: flooded Slateport, Dewford and Route103

- Player reports cycling bridge remains locked, Route103 trainer levels/teams and Trick Master's house need modernization, Rustboro dialogue appears fixed. Four Delta screenshots show Dewford cave interiors with isolated window/crate-like blocks on bare dirt, repeated ladders and disconnected facade pieces; Slateport arrival shows a broad blue-gray patterned walkable area, surviving beach facilities and Briney arrival dialogue. Screenshots support a visual defect and arrival, not complete traversal or collision certification. No crash reported in these screenshots. Do not claim entire Rustboro dialogue audit complete; rows 1.4, 1.7 and 1.8 remain open.
- Source inspected at 572b1e9: NeoCoastal_SlateportGate and NeoCoastal_LilycoveGate both require FLAG_BADGE05_GET, FLAG_NEO_FORTREE_REPORT, FLAG_VISITED_LILYCOVE_CITY and either bicycle. Early denial is expected under existing gate rules, but exact gate/flags at player's encounter not confirmed. Do not silently bypass campaign gates; test exact player stage and improve gate-specific feedback. Route103 still registers vanilla Daisy, Amy/Liv, Andrew, Miguel, Marcos, Rhett, Pete and Isabelle battle scripts. Trick House physically belongs to Route110 at warp (11,66); entrance still runs vanilla puzzle state machine. Audit level curve and trainer ID sharing before changes; redesign Trick House to fit 25-year setting without breaking existing saves or puzzle rewards until replacement behavior is chosen.
- User's revised environmental direction: Route109 former beach should be genuinely submerged, not a broad recolored walkable beach. Preserve Briney's functional docking, safe dry access into Slateport and reciprocal coastal navigation where intended; remove displaced beach trainers from flooded land, reskin and redeploy them elsewhere at appropriate campaign difficulty, preserving stable IDs where safe and auditing rematches/scripts. Do not strand player or remove story-critical Briney object. Dewford rebuild must use coherent cave-compatible structures, wall/window/floor metatiles, connected ladders and credible underground residential areas; verify native tile/palette allocation and actual rendered frames. Rows 1.3/1.4 remain yellow (known visual deficiencies, broader objectives not complete). No binary/layout or gameplay edits in this intake round. Keep existing 105 rows and status counts, record additional work under related rows 1.3, 1.4, 1.7, 1.8 and 3.3/3.4 without adding duplicate objectives. Build 27 remains QA/HOLD.


### Round 15 follow-up — Delta healing confirmation

- Player explicitly reports Relicrest Nurse Joy now functions properly on Build 27 Delta playtest. Together with Round 14's two successful controlled first-heal replays, restored HP, normal text dismissal, menu restoration and save/restart, this qualifies row 1.2 GREEN for the reported defect; reopen if it recurs. No additional gameplay edits. 105 objectives retained; ferry expansion discussed only, not approved for implementation. Build 27 remains HOLD.


### Round 15 follow-up — Vs. Seeker and ferry approval

- Player confirms Vs. Seeker works on current Build 27 Delta playtest; observed rematches appear limited to trainers registered in PokéNav. Source src/vs_seeker.c confirms nearby visible objects with recognized trainer battle scripts must have been defeated, resolve a nonzero GetRematchTrainerIdVSSeeker result, and have a valid ordinary gRematchTable index; actual PokéNav registration is not directly checked in the response loop. Existing rematch-table overlap explains observation. Row 2.4 remains yellow until explicit recharge and completed rebattle verification; rows 2.2/2.3 remain yellow until reward delivery path and old post-Flannery save migration are confirmed; 2.5 remains yellow for broader roster coverage. Do not make all story bosses, grunts or special encounters repeatable.
- Player approves expanded Briney ferry concept, specifically Lilycove route unlock only after natural first arrival. Preserve existing Petalburg/Route104–Dewford–Slateport service; proposed Pacifidlog service after Brawly's seventh badge; reciprocal routes, safe dry docks, persistent boat/NPC location and return trips, no first-visit bypass of Fortree/Weather Institute story. Build ferry extension as a separate gated feature; no implementation or new route qualification in this intake. Record under transport/warp integration objectives without expanding 105-row denominator. Existing counts unchanged; release HOLD.


### Round 15 follow-up — Route117 Day Care first-double playtest

- Player reports positive battle availability and strength at the first Route117 battle west of Mauville beside the Day Care. Delta screenshot shows opposing female Lv35 Linoone and male Lv36 Hariyama against player Lv23 Cranidos and Lv27 Floatzel; actual double-battle entry and displayed enemy levels confirmed. Player approves the opening difficulty. Battle outcome, remaining roster, other eleven encounters, experience payout and full route completion not yet confirmed. Keep rows 3.1/3.7 yellow; preserve this opening matchup and current difficulty pending further testing. No gameplay edits.


### Round 15 follow-up — HM replacement

- Delta screenshot confirms Cranidos Lv28 cannot replace Rock Smash with Slam because vanilla HM protection is enabled. Source inspection shows both battle level-up learning and summary-screen replacement use CannotForgetMove, controlled by P_CAN_FORGET_HIDDEN_MOVE. Commit 6d97aec enables that existing configuration switch, preserving move IDs, field behavior and save structures. No badge/equipment authorization changes. Compile and runtime replay (level-up and TM replacement, plus field traversal without HM moves) pending; do not award additional completion credit or declare fixed in the already distributed ROM. Track under integration/regression and existing player bug objectives; 105 rows retained.


### Round 15 follow-up — Mauville Gym trainee balance

- Player screenshot shows Lv17 Electrike/Meditite in a Mauville Gym double encounter and requests Lv35–39 parties appropriate to badge five. Commit 50311a8 replaces only five existing trainer-party records: Kirk (Manectric 35, Magneton 36, Electabuzz 37), Vivian (Medicham 35, Plusle 35, Minun 36), Ben (Linoone 35, Swalot 36, Flaaffy 36), Angelo (Volbeat 37, Illumise 37, Manectric 38), Shawn (Electrode 37, Lanturn 38, Magneton 39). Each now has three Pokémon, four explicit moves per Pokémon, 18 IVs and Basic Trainer AI; existing IDs, singles/paired battle setup, all other trainer definitions including Wattson, and save structures preserved. Structural comparison shows exactly five changed blocks, same total block count; move spellings already occur in party source. Compilation, actual battle behavior, shared-ID audit beyond Gym scripts and difficulty tuning remain pending. Keep existing objective status counts; no runtime credit awarded. Previously defeated trainer flags are not reset.


### Round 15 follow-up — Wattson defeat crash

- Delta player reports freeze followed by entire app crash during/around Wattson's victory dialogue. Screenshot shows Lv38 female Gabite at 43/106 HP and Wattson's custom defeat text. Badge/TM delivery and overworld restoration not observed. Cause undetermined: emulator fault versus ROM battle teardown/reward script. Player plans retry. Source review of MauvilleCity_Gym_EventScript_WattsonDefeated confirms badge fanfare, flags, gym trainer update, puzzle deactivation/redraw, Thunderbolt reward, Match Call registration and NeoEast_IncomingDispatch follow the battle. No causal defect established, no speculative patch. Treat as potential P0 pending repeat; use isolated pre-battle battery fixture to replay and inspect callback, reward sequence and bridge gate. Preserve user save and existing trainer flags. No tracker color changes.


### Round 15 follow-up — Wattson successful retry

- Player retried Wattson in Delta and reports the earlier app crash was an emulator issue. Screenshots confirm completion of custom defeat dialogue with Lv31 Floatzel at 7/101 HP, successful battle-to-field transition and Dynamo Badge receipt message. Earlier crash did not recur; root cause not independently established. Downgrade suspected reproducible progression blocker to monitored intermittent issue, no speculative code patch. Thunderbolt reward, persisted badge flag, puzzle deactivation, incoming Hale dispatch and east bridge traversal remain to be confirmed. No tracker status change until broader criteria are verified.


## Build 27.1 — approved progression and release checklist

Scope: targeted playability/polish candidate, preserve completed Wattson/grid and earlier campaign; user approved Wally-first eastern progression. Planning intake only; no gameplay changes in this commit. 105 objective denominator unchanged. P0 required for candidate; P1 target if safely integrated, otherwise disclose deferral; Fortree public entrance remains sealed until legitimate battle progression and retreat proven.

### P0 — story and traversal (implement atomically)
- [ ] Move post-Wattson Hale dispatch to outdoor Gym exit (one-shot, including already-badge-five saves); direct to Petalburg/Wally; update Ranger Nav log and Call Hale for every relevant stage. Preserve earned badges and existing mission credit.
- [ ] Remove Wally's current FLAG_NEO_LILYCOVE_REPORT prerequisite while retaining first five badges. Fifth badge opens Route118 footbridge; sixth badge clears eastern Fortree/Lilycove blockade. Place stationary, non-battling Neo Aqua and Neo Magma grunts at user-indicated progression choke point; exact native coordinates to be verified. No mandatory Weather Institute siege or Steven/Wallace battle. Prevent bypass through Route123, other land connections, ferry, cycling and Fly; preserve retreat for legacy saves already east of blockade.
- [ ] Reconcile post-Wally objective order: memorial, Littleroot archive, Fortree/Lilycove investigation, later infiltration; preserve six badges + Fortree report + Littleroot archive prerequisite. Audit all scripts/validators using old pre-Wally Lilycove ordering and suppress conflicting vanilla Weather Institute/rival events without prematurely introducing new story arcs. Do not delete prior earned evidence.
- [ ] Fix native Route118 footbridge deck/approach elevation, behavior and collision in both directions, walking/bike; verify pre-/post-badge gating. Delta screenshots show inaccessible-looking deck and grid-crew closure text; actual collision root cause not yet established.
- [ ] Relocate Relicrest entrance to user-approved approach beside utility entrance shown in prior screenshot; inspect exact map/coordinates, retain New Mauville grid access, reciprocal destination/return warp, old-save safe exit and clear NPC/sign/Hale directions. Remove obsolete entrance only after migration test.
- [ ] Rebuild Dewford underground environmental metatiles/structures and validate all ladders, NPC visibility, seventh-badge Gym gate, retreat and Escape Rope destination.
- [ ] Submerge Route109 beach with ocean, preserve safe dry Briney dock/landing and passage into Slateport, remove obsolete beach facilities/trainers. Reskin/redeploy displaced trainers on suitable dry maps with stable IDs where feasible; verify boat scripts both directions.
- [ ] Verify HM-forgetting fix 6d97aec (level-up and TM; field gear remains authorized independently), Lv35–39 Mauville trainee rebalance 50311a8, prior healing fix, portable PC reward/shortcut, existing post-Flannery Vs. Seeker reward, rematch and recharge, save compatibility, Wattson post-battle reward/dispatch, Wally double battle and badge.

### P1 — content and polish targets
- [ ] Rebalance Route103 parties and wild encounters against actual access stage; audit Route110 Trick House, optional Ranger training concept remains proposal, preserve original puzzle/reward state pending design approval.
- [ ] Expand ordinary overworld Vs. Seeker roster eligibility and badge-scaled rematches; preserve one-time story/faction bosses and independent Gym rematches. Preserve approved Route117 opening matchup and Flannery/Wattson teams.
- [ ] Validate coastal cycling road after new gates; improve specific denial messages; retain existing inland first-arrival restriction for Lilycove.
- [ ] Extend Briney ferry after dock fixes, Lilycove only after natural first arrival and sixth-badge progression, Pacifidlog after seventh badge. Safe reciprocal travel and persistent NPC/boat state; no premature access. Can defer if not safe.
- [ ] Verify Fortree abandoned surface and Littleroot native art, archive, May, Kleavor; retain underground entrance seal until combat QA. Audit Route119/120 and remaining vanilla dialogue, Rustboro University, Stern entrance/sprite/reward. No unapproved major lore changes.

### Candidate qualification
- [ ] Retrieve concurrent production head and CI, merge non-conflicting changes, compile and run full engine suite and campaign validators; verify updated gates in tests (four/five/six badge and legacy east-side retreat). Inspect screenshots and executable inputs rather than source alone.
- [ ] Privately replay current five-badge player save if supplied, plus synthetic fixtures and fresh progression checkpoints. Verify Continue, badges/party/inventory, earned story flags, saving/restarting, no forced repeat battles or stranded players. Never upload private saves/frames.
- [ ] Execute actual Wally battle/reward, memorial access, eastern gate opening, route crossing and retreat, all modified docks/warps and menus. Report untested scopes explicitly. Do not expose Fortree base until earned security/combat, retreat, Stan and extraction/debrief tests pass.
- [ ] Produce checksum-verified .gba named Build 27.1 QA, changelog, exact commit and focused Delta playtest checklist only after P0 qualification. Not final release certification. Current tracker 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE; no completion credit for planning.

### Build 27.1 production session 1 — Wally-first source integration (Dec 2, 2026)

- Production gameplay commit 87f2a09c4af5bd62f1f45632ccd09a9c9d3ed825 (nine modified source files). Removed Lilycove report from Wally prerequisites, retained five badges and double-battle defeat check/reward, moved one-shot dispatch to outdoor Mauville frame hook, directed to Petalburg, rewired Ranger Nav/Call Hale and archive handoff to eastern investigation. Existing delivered dispatch flag is honored; older five-badge saves with old dispatch already delivered get new guidance through Ranger Nav. No new persistent IDs or save structure edits.
- Added directional field connection gates (Route119 east to Fortree, Route123 north to Route122) and Lilycove destination gate, badge-six checks at cycling entries and Lilycove exit, Fly destination and icon checks. The Route119-to-Fortree and Route123-to-Route122 boundary gates are provisional, not the exact approved visible blockade. Retreat from old eastern saves, sea route edge cases and cycling recovery require gameplay verification. Existing SS Tidal harbor scripts require game clear; new Briney routes are not implemented. No Weather Institute siege or Steven/Wallace battle added. Fortree public entrance remains sealed; three prerequisites unchanged.
- Source checks against the committed revision and staged icon correction passed 11/11; added source invariants to existing check_build26_stabilization.py for CI. Not compiled or emulator-tested in this session. Latest retrieved historical CI run 46904749522: compile success, all 19 validators passed, full regression 5469 passed, 23 known failing, 9 expected failing; emulator-harness canceled. These results are not proof of new 27.1 source. New CI required.
- Prior context recovered the Route118 eastern approach and utility approach intent but no precise screenshot coordinates. Do not guess grunt placements or Relicrest warp coordinates. Bridge physical collision, map art, trainer/rematch/ferry expansions, private save replay, and Fortree combat verification remain outstanding. No tracker row promoted. 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE (105); release HOLD.

### Build 27.1 production session 2 — legacy retreat and Weather Institute cleanup

- PR #25 exists and is mergeable; no retrievable workflow runs or combined status on its head or merge SHA at inspection. No new ROM qualification. Recovered historical f62692f ROM and matching mGBA core artifacts (15618681104/15616094001); checksum matches previous manifest. Original private 128 KiB Build26 save recovered, duplicated, historical ROM booted and Continue displayed two badges, not the current five-badge playtest. No private data published. New production ROM not yet available.
- Added pre-sixth-badge one-way Lilycove-to-Slateport retreat via existing cycling-road attendant; normal Slateport entry and Lilycove exit remain badge-six gated. Added Littleroot Fly selection and icon gates for badge six and Norman memorial, preserving visited flag. Weather Institute now hides legacy siege participants on load/transition, displays quiet research dialogue and retains optional Castform and postgame research without granting a trainer victory or changing the weather-story variable. Added native map-template reload for both Institute floors. Existing exact blockade screenshot remains unavailable; no guessed placements or binary map edits.
- Added compiled engine tests for eastern border connections at four/five/six badges and retreat, and quiet Institute flags; updated existing source validator. New tests unexecuted until CI. All 105 tracker rows unchanged; 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE. Release HOLD.

- Session 2 follow-up: actual historical f62692f ROM input replay succeeded on private duplicate: Continue two badges, Route111 field, Start menu open/close, rightward movement. Inspected 15 frame captures; original input save/copy byte-identical. This is not new 27.1 verification; no private screenshots or save data committed. CI 46912089746 (e194799 harness revision) compile and engine regression success, emulator-harness canceled. PR #25 and 423246b have no retrievable new runs at final query. Source tests for new revision remain pending. No objective promoted.

### Build 27.1 production session 3 — current ROM qualification and native Route118 repair

- CI 46935569158 (8024446) and 46935475687 (423246b) completed all three jobs successfully. Current 8024446 full engine suite: 5473 PASS, 23 KNOWN_FAILING, 9 EXPECT_FAILING, zero unexpected failures. Both added eastern-boundary and Weather Institute tests explicitly PASS. All 19 campaign validator rows PASS. Both artifact ZIPs and their source manifests matched 8024446; ROM 33554432 bytes, SHA-256 4bc6ab08f6bbfbaaf2891be23f9f7f07f50202287533c9594ab52bc37ef1fc52. Current production workflow works; no trigger change justified. PR #25 remains CI-only.
- Executed current 8024446 ROM on matching mGBA core: private duplicate original SRAM continued with two badges on Route111, menu opens/closes and movement resumes. Isolated four/five/six-badge Route118 fixtures used legitimate Continue warp and checksums, not battle completion flags. Four-badge eastward input triggered grid closure; five/six crossed upper bridge to eastern dry ground; leftward movement demonstrated return onto bridge (not complete city-to-city trip). Five-badge lower lane reproducibly stalled under sustained right input until moving up; actual lower-lane endpoint (36,8) native block 0x04C6 has collision and wrong elevation. Upper landing (36,7) and adjacent lower (37,8) use 0x300E. Native binary repair replaces exactly the one blocked block with 0x300E, plus saved-viewport repair scoped to that tile and an engine test covering both lanes. Fresh compilation and actual post-fix walk/bike traversal still required. No private SRAM, fixture, checkpoint, hash or frames committed.
- Route103 land rosters rebalanced 15–21, swimmers 22–24, grass retains 6–11 with duplicate Wingull slots replaced by Surskit, Marill, Taillow. Expanded existing Amy/Liv rematches to four and Miguel rematches to two while preserving tier levels, trainer IDs, scripts, rematch indices and defeat flags. No new eligibility slots, since inserting ordinary entries ahead of existing special rematch IDs risks saved-index migration. Added source assertions. Exact approved blockade/Relicrest coordinates not recovered; no guessed placements, no changes to Fortree public seal or approved leader/Route117 teams. No tracker rows promoted; 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE. Release HOLD pending new ROM and runtime QA.

- Current-ROM gameplay follow-up (8024446, not the newly edited bridge revision): isolated four-badge Wally fixture received the five-badge requirement. Five-badge fixture received the approved introduction and entered an actual double battle, opposing Azumarill/Roserade; battle not won and no Balance Badge claimed. Five-badge fixture exited Mauville Gym through native warp, received the outdoor Hale call directing Petalburg and recovered field movement. Six-badge Route101 fixture without memorial flag was denied. Interacted with Norman's Petalburg memorial through normal input: first-time Wally note and inscription, then repeat inscription only. Saved through normal menu; checksum-valid latest SRAM contained the earned memorial flag. Relocated only the private fixture's Continue warp to Route101 (badge six diagnostic, not earned) and entered Littleroot by actual southward input. Arrival dialogue completed; movement and Start menu open/close restored, no entry freeze observed in this fixture. Original private save byte-identical. No private data published. Wally victory/reward, Wattson victory/reward, Ranger Nav on this fixture, full travel and old-save edge cases remain unverified. Latest repair commit 170863d9 lacks retrievable CI at follow-up; no new-ROM release. Keep statuses unchanged pending full campaign qualification.

### Build 27.1 production session 4 — native Dewford partitions and Briney causeway

- 170863d and e4e0b76 push CI queries returned no runs at inspection; no post-repair compiled ROM yet. Reused the checksum-verified 8024446 baseline only for diagnostic input replays. Seven isolated map fixtures successfully loaded Annex, Refuge Hall, Survey Station, Route109 dock, Weather Institute 1F/2F, and Lilycove. Inspected actual frames: Dewford renders scattered props on bare cave floor, Route109 dry route visually resembles shallow water, Institute floors loaded without visible occupation in sampled view. No battle victories or user progress assigned; no private data committed.
- Verified original native binary dimensions and Git blob SHA-1 before editing. Nine cave layout retrievals were transit-reencoded as UTF-8 codepoints; reversible decoding to original big-endian byte pairs matched every original blob hash. This was not repository corruption.
- Native Annex divided into two pairs of residential bays with paired doorway openings and central aisle; reused cave wall blocks and relocated existing props locally. Refuge Hall received shelter partitions, preserving all three ladder blocks, residents and paths. Route109 three-wide dry causeway x20–22 y0–25 connects north boundary to Briney's existing dock; uses native Slateport pavement, retains boat water at (21,26), NPC and warp IDs, and scripts. This is staged reconstruction, not full coast submersion/trainer relocation. Added scoped saved viewport repair and safe relocation for saves inside new partitions; added two engine tests and source flood-fill anchor checks. No exact approved faction blockade/Relicrest screenshots recovered; no guessed locations or Fortree seal changes. Counts unchanged (10 GREEN, 92 YELLOW, 1 RED, 2 WHITE), release HOLD. New native rendering, collision, ferry round trips and tests require fresh build.

- Session 4 actual baseline input follow-up (8024446, not the new map binaries): resumed independent checkpoints. Annex ladder used by walking up then down; returned to Refuge Hall and moved/opened/closed Start menu. Five-badge Lilycove attendant offered the legacy return, YES transported to Slateport; talking to the Slateport gate refused eastbound cycling and movement remained available. Weather Institute 2F scientist gave Castform without siege battle; declined nickname, received PC Box1 transfer and research explanation, exited dialogue and moved. Both Institute floors rendered in isolated fixtures; no full continuous floor-to-floor journey or repeat gift/save tested. No private data committed. 170863d/e4e0b76 and new reconstruction still require matching ROM and CI. Source connectivity checks passed for 14 preserved native event anchors (5+5+4); no new runtime or tracker promotion. Release HOLD.

### Build 27.1 production session 5 — environmental qualification, Annex contact correction and coastal submersion

- CI 46947436975 (170863d) and 46947518951 (e4e0b76) completed successfully; latter engine suite 5474 PASS, 23 KNOWN_FAILING, 9 EXPECT_FAILING, 5925 total discovered; new Route118 clear landings test explicitly PASS. CI 46949403167 (7ee8a73) compile and emulator-harness jobs passed; full engine regression still running at inspection. Its ROM and matching core artifacts 15644730938 and 15642229896 were recovered, source manifests match 7ee8a73, and the ROM SHA-256 verified 0c1ba41ec840a42a7c529d57bc15680df3fbb98e19f138be555adcbe5934dd5a. ROM validator report exposes a real check_chapter3_continuity.py failure: Annex supplies contact (3,7) inaccessible. No suppression or false all-validator PASS claim.
- Actual 7ee8a73 input replays: Route118 upper lane crossed east and west; two attempted lower west approaches interrupted by trainer encounter. Isolated lower landing fixture starts (29,8), camera pans east and west, but player sprite obscured by deck; initial camera evidence alone did not establish crossing. Route109 new paved causeway rendered and traversed north; turned left at existing stairs and walked into Slateport market, Start menu opened/closed. Reconstructed Annex and Refuge Hall rendered; Annex ladder return to Refuge Hall succeeded. No earned Gym victories. Private fixtures and screenshots not committed. Old-save migration and biking remain unqualified.
- Fixed Annex sign anchors to reachable existing furnishing blocks (3,8) and (18,5), verified every Annex NPC and both background contacts reachable with NPC occupancy excluded. Native Route109 north wharf pavement retains Seashore House and original signs; southern former beach strip x8–34 y12–25 submerged in elevation-one ocean/shore except three-wide causeway. 477 native blocks changed. Relocated Huey, Edmond, Hailey, Lola and two children to northern dry wharf; preserved object order, all trainer IDs, defeat flags, rematch index, item flag identities and Briney/boat coordinates; three hidden items relocated to dry ground. Rebalanced Huey/Edmond/Hailey, reskinned Hailey and children, revised flood dialogue. Added Route109 native viewport/template refresh and conservative relocation of old saves in newly submerged strip or at six new NPC locations (including surf saves in strip). Southern islands and their trainers remain unchanged; further submersion/relocation and both ferry directions pending. Added source and engine assertions.
- Scoped Route118 fixed-elevation deck draw-layer correction (COVERED for 0x2FA/0x302 only on Route118), preserving shared Route110 multilevel crossing and coastal cycling bridge attributes. Requires new rendering test. Exact faction blockade and Relicrest screenshots still not recovered. No guessed coordinates or Fortree seal changes. 105 objective statuses unchanged: 10 GREEN, 92 YELLOW, 1 RED, 2 WHITE. Release HOLD.

- Session 5 follow-up: 46949403167 completed all three jobs successfully, engine suite 5476 PASS, 23 KNOWN_FAILING, 9 EXPECT_FAILING, 5927 discovered. Route118 landing, Dewford partitions and Route109 dry causeway engine tests explicitly passed. 46949251008 compile and regression success, emulator job canceled. Campaign validator report for 7ee8a73 still has real Annex contact failure; do not equate overall CI success with all validators passing. New 3b684db3 push CI run 46955101118 in progress at inspection.
- Lower-lane actual QA strengthened with normal in-game save and SRAM verification: starting (29,8), encountered Gabby/Ty and saved (32,8); this did not cross repaired block. Isolated fixture starting (35,8) walked east and saved (37,8), then restarted from that battery SRAM, walked west and saved (35,8); both latest section-1 checksums valid. This verifies repaired tile (36,8) crossing in both directions on 7ee8a73, not full uninterrupted lower deck or biking. Native object inspection found six Gabby/Ty variants at (33,8)/(34,8) and Good Rod fisherman at (28,8); these physically occupy deck. Moved all seven templates to reachable elevation-three eastern dry ground (39,10)/(40,10), fisherman (43,10), keeping all original order, scripts, flags, local IDs, rematch and Good Rod access after bridge. Added Route118 native template refresh and safe old-position migration, plus engine/source no-deck-NPC checks. A Cut tree at (38,8) beyond the bridge remains unchanged. Static dry connectivity checked from east approach; new runtime verification pending. Tracker unchanged, release HOLD.

### Build 27.1 production session 6 — CI qualification and append-only Vs. Seeker pilot

- 99a1af8 CI 46956039558 compile and emulator-harness success; full engine regression in progress at inspection. All 19 source validators explicitly PASS, including the previously failing Chapter 3 Annex check. Recovered ROM artifact 15647151399 and core artifact 15645253481; both source manifests match 99a1af8. Independently verified ROM SHA-256 aa3c540a7de7e4c67d56d92c842d93c1497e845434d0075ce83f23d4fad9ee2c. Private Build 26 SRAM copy successfully continued with two badges on Route111 and moved east; original input byte-identical. No private data or derived screenshots committed. Prior 3b684db CI still in progress at inspection. Full bridge, wharf, ferry, and Gym runtime checks remain open.
- Append-only Vs. Seeker pilot: preserve legacy phone count/sentinel 78, leave slot 78 empty, append Daisy and Andrew at 79/80 within the existing 100-byte readiness array. Explicit ordinary eligibility predicate excludes Wally, Gym/E4 and sentinel. Keep legacy phone registration and enumeration limits unchanged; guard direct phone update/registration reads. Rematch-ready checks require badge three, device, charging flag and saved readiness for the appended slots; map reset/recharge and battle completion clear their readiness without touching special indices. Route103 scripts gain native rematch branches, using original parties for now. All 864 existing trainer identities remain unchanged. New party IDs deferred because the trainer defeat flag range immediately precedes system flags and capacity/mapping needs further audit; no widening or flag aliases. Added compiled regression test for appended indices, phone exclusion and badge gate; unexecuted until new CI. No Gym or faction team edits. No exact approved blockade/Relicrest coordinates recovered, no guessed locations or Fortree seal changes. Tracker stays 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE; release HOLD.

### Build 27.1 playtest follow-up — Route117 Day Care Vs. Seeker

- User reports Day Care route trainers cannot be triggered by Vs. Seeker in Build27. Confirmed five legacy advanced encounters excluded before badge five by device eligibility and seven advanced encounters missing rematch entries/scripts altogether. Changed the five legacy entries to repeat their approved pre-Wattson parties after Heat Badge, retaining their Lv42–45 rematch tier after Wattson. Added append-only device-only indices 81–87 for Derek, Melina, Brandi, Aisha, Mira, Finn and Tess; all reuse existing parties and IDs, with existing singles/doubles preserved. Anna/Meg share one identity/slot. All twelve advanced encounters now have native rematch branches and readiness-based eligibility, not unconditional repeat battles. Legacy phone scheduling gate, original 864 trainer identities, special rematch indices, 100-byte array, map objects and progression flags unchanged. New compiled regression covers distinct indices, phone exclusion and Dylan tier/badge selection; pending compilation and actual device/battle QA. No objective promoted; 10 GREEN / 92 YELLOW / 1 RED / 2 WHITE. Release HOLD.

### Build 27.1 production session 7 — Route118 runtime evidence and scoped deck render repair

- CI run 46959749320 (2ab32d2): compile and emulator-harness jobs passed, all 19 campaign validators explicitly PASS; engine-regression still running at inspection. ROM artifact 15649620953 and harness 15648184152 have matching source manifests; verified SHA-256 246cd812a8d9dbc8cce9a8534b9292b743cadf0062745408ebdcfa09665ab027. Prior 3b684db engine job passed 18 dedicated Neo cases including bridge, wharf and Annex. Private original Build26 save copied without modification, continued with two badges at Route111 and moved. No private save/checkpoint/screenshots published.
- Native Continue warp diagnostic copies (not earned progression) exercised actual Route118 upper westbound lane across both landings; player lower sprite partially obscured on deck. Lower eastbound lane interrupted by Dalton's three-tile sight from (17,11) into y8. Route109 wharf and dry causeway southbound reached Briney; no ferry conversation or Surf completed. Direct map-coordinate-only fixture produced stale viewport and was discarded; native continue warp successfully loaded intended geometry. Verified compiled ROM tileset data at actual layout pointers: 0x2FA contains identical quadrant pairs 0x24F/0x24F/0x23F/0x23F, 0x302 identical 0x23F quadrants. Scoped camera draw flattens only those elevation-three duplicate deck tiles to BG3, clears BG2/BG1, and otherwise retains native layer behavior. Existing bridge metatile IDs, collision/elevation, cycling-road underpasses, and all trainer IDs/teams preserved. Dalton sight reduced 3→2, retains trainer location/party/rematch. Added compiled map test for duplicate quadrants and shore sight. Pending fresh compile and input replay; no promotion. Release HOLD, 105 rows unchanged (10 GREEN / 92 YELLOW / 1 RED / 2 WHITE).

### Build 27.1 production session 7 — second runtime cycle and bounded rematch expansion

- Input-driven 2ab32d2 diagnostic with synthetic Heat Badge, device ownership/full charge and Dylan defeat flag: Select caused actual double-exclamation animation; approach/dialogue entered Triathlete Dylan battle with Lv34 Swellow. On compiled 0e539d8, synthetic five-badge fixture selected Lv42 Swellow; synthetic Tess defeat flag and charged device produced actual response and Lass Tess double battle with Lv37 Pelipper/Lv38 Raichu. No earned victories or repeat-win proof. On 2ab32d2 actual Briney round trip Slateport→Dewford→Slateport completed via native menu, sailing animation and arrival dialogue. On 0e539d8, two-badge lower lane reaches intended pre-Wattson closure without Dalton interrupt; five-badge diagnostics crossed lower eastbound and upper westbound, both landings. ROM SHA-256 63d6ee4d4a21a3a007f54d857d831dfc8bf9a75c08a76558ab058b80e9f192ec; compile and harness passed CI 46962328598, engine regression in progress. Enlarged frame inspection still showed upper rail covering hat; scoped native layer correction for 0x2F2 at y6 x19–27 added. No shared tileset changes. Pending final render replay.
- Static direct-script audit Routes102/103/110/116/118: uncovered ordinary encounters 5/4/6/8/5 respectively. Route102 trainers gated until Wally; prioritize current Route103/110 training. Append indices 88–97 for Rhett, Marcos, Isabelle, Pete, Edward, Jaclyn, Dale, Timmy, Kaleb (double), Joseph; all preserve existing IDs/teams and native script battle formats. Keep legacy phone sentinel 78, special indices, flags, original save structure. Only indices 98–99 remain unused in 100-byte array; don't allocate beyond capacity. Wider coverage requires a separately tested save-compatible design, and remaining routes still need audit. New native regression for actual Bag ownership, readiness, 100-step recharge/expiry, map reset and new indices, pending compile and engine execution. All 105 rows unchanged, 10 GREEN/92 YELLOW/1 RED/2 WHITE. Release HOLD.
