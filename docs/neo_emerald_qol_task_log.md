# Neo Emerald — Build 27.2 quality-of-life and campaign refinement tracker

Created December 3, 2026. Companion to [Build 27 master tracker](neo_emerald_build27_task_log.md), not a replacement. Existing 105 master objectives remain unchanged. The 100 rows below include overlapping integration and verification work; do not treat combined entries as independent features. Build 27.2 is a planning label, not a qualified release.

## Operating rules

- GREEN = verified against objective-specific evidence; YELLOW = source implementation or partial evidence, pending full acceptance; RED = confirmed defect; WHITE = pending or unaudited. P0 release/progression safety, P1 core quality of life, P2 optional expansion. No green based on code alone.
- Preserve approved canon, trainer teams, difficulty, assets, IDs, save compatibility and concurrent work. Optional story and reward proposals require appropriate approval before major lore/economy changes. Do not open Fortree until native dungeon qualification. Do not use debug flags to claim normal campaign progression.
- Each session: read latest head and both logs, prioritize failures and executable evidence, implement/test bounded changes, commit with expected head protection, record evidence and statuses, report blockers, and finish with a copy-ready next-session prompt. Never publish user saves.

## Release qualification and progression safety

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q001 | GREEN | P0 | Qualify latest production CI | Retrieve runs 47156224024 and 47157729035; resolve compile, linker, test, validator and emulator failures; record job IDs. |
| Q002 | WHITE | P0 | Fresh-start campaign traversal | Execute Mossdeep through six badges, archive and Fortree without debug flags or impossible warps. |
| Q003 | YELLOW | P0 | Existing-save compatibility | Load private Build 26/27 saves in current ROM; preserve party, PC, inventory, badges, location and mission credit. |
| Q004 | WHITE | P0 | Mission dependency graph | Enumerate all required flags, variables, trainer victories and map gates; identify unreachable and circular states. |
| Q005 | WHITE | P0 | Alternate entry and bypass tests | Test walking, cycling, Surf, Fly, ferry, whiteout, Escape Rope and saved-position entry against each gate. |
| Q006 | WHITE | P0 | Mandatory battle failure recovery | Test insufficient usable Pokémon, loss, retreat, retry and victory persistence for mandatory double battles. |
| Q007 | WHITE | P0 | Missed reward recovery | Recover legitimate unclaimed kit, Cutter, Go-Goggles, Mega gear, Vs. Seeker and Portable PC without duplicated rewards. |
| Q008 | WHITE | P0 | One-time scene safety | Test interrupted dialogue, save/reload, reentry and repeat interaction; prevent duplicate mission EXP or credit. |
| Q009 | YELLOW | P0 | Littleroot archive completeness | Verify all three clues, Kleavor defeat/capture outcomes and explicit Hale report; confirm unfiled evidence remains actionable. |
| Q010 | YELLOW | P0 | Fortree underground release gate | Run native B1F-B3F security, battles, retreat, rescue and debrief tests; only then activate guarded entrance with approved prerequisites. |

## Ranger Nav and mission guidance

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q011 | YELLOW | P1 | Contact selection menu | Verify Mission Log, Hale, Partner, Steven, May, Exit; B cancel, both sexes, no stuck controls. |
| Q012 | YELLOW | P1 | Correct stage-specific mission log | Audit earliest and latest incomplete objectives; no obsolete directions after Wattson, archive, relay or Birch. |
| Q013 | YELLOW | P1 | Commander Hale on-demand contact | Verify reports, rank, gear and mission guidance work from every relevant safe map. |
| Q014 | YELLOW | P1 | Rival identity and location | Verify Nessa/Vern and actual encounter availability; avoid invented locations or misleading directions. |
| Q015 | YELLOW | P1 | Steven regional advice | Verify eleven existing tips against real stock, species, encounters and current map/weather. |
| Q016 | YELLOW | P1 | May's spoiler-safe contact | Verify availability and neutral check-ins before reveal; correct post-reveal silence; preserve canon. |
| Q017 | YELLOW | P1 | Hale incoming patrol call | Verify Winona report call only once, after safe completion, with correct Lilycove scout warning. |
| Q018 | WHITE | P1 | Incoming regional introductions | Add one-time optional regional tips on safe field frames; never block existing scenes or movement. |
| Q019 | WHITE | P2 | Call frequency control | Design opt-out for incidental calls, preserve mandatory dispatches and manual contacts; audit persistent storage. |
| Q020 | YELLOW | P1 | Communications regression matrix | Test transitions, weather, cancel, repeated calls, party changes, save/reload and all text widths; no flag mutation by advice. |

## Starting gear, travel and convenience

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q021 | YELLOW | P1 | Starting Running Shoes | Verify native B running after partner registration and quartermaster interaction; no movement bypass. |
| Q022 | YELLOW | P1 | Old-save running migration | Verify eligible older saves gain FLAG_SYS_B_DASH once; preserve unrelated state and restricted terrain. |
| Q023 | YELLOW | P1 | Portable PC access | Verify post-Flannery authorization and storage deposits/withdrawals; block restricted contexts. |
| Q024 | WHITE | P1 | Remove unintended debug access | Audit R+Start/R+Select and other debug shortcuts in player ROM; preserve diagnostic builds. |
| Q025 | YELLOW | P1 | Vs. Seeker gift recovery | Verify normal Gym exit, alternate approach, full Bag and older post-Flannery save paths. |
| Q026 | YELLOW | P1 | Reusable Escape Rope regression | Verify cave entrance return and no consumption, invalid-use restrictions and saved escape location. |
| Q027 | YELLOW | P1 | Eastern bridge movement | Verify post-Wattson walking/cycling, both lanes, both directions, sprites and pre-badge barrier. |
| Q028 | WHITE | P1 | Ferry and surface-return navigation | Verify Dewford/Slateport/Route104 sailing and retreat; gate first departure without blocking legitimate return. |
| Q029 | WHITE | P2 | Dungeon completion shortcuts | Add or refine return shortcuts only after objectives, preserve reciprocal paths and exploration challenge. |
| Q030 | WHITE | P1 | Ranger gear discoverability | Audit gear descriptions and unlock messages; make navigation requirements understandable without guide. |

## Dewford and multilevel dungeon navigation

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q031 | YELLOW | P1 | Floor arrival labels | Verify DEWFORD 1F and B1F-B5F labels survive width fitting and display on both directions. |
| Q032 | YELLOW | P1 | District labels | Verify Refuge Hall, Survey Room and Residences display without clipping or wrong floor identification. |
| Q033 | WHITE | P1 | Ascending ladder artwork | Produce native upward ladder tiles, preserving warp coordinates, collision and palette. |
| Q034 | YELLOW | P1 | Descending ladder artwork | Produce recessed downward ladder tiles, with distinct visual language and safe landings. |
| Q035 | WHITE | P1 | Dewford directional signage | Add native sign metatiles and readable background events at junctions; no invisible object signs. |
| Q036 | YELLOW | P1 | Floor route and collision audit | Inspect native floor layouts, warp pairs, elevation, collision and escape routes including B6F seal. |
| Q037 | WHITE | P1 | Rescue quest dialogue cleanup | Make rescued NPCs, warden, lab tech and Hiker acknowledge completion; avoid apparent duplicate objectives. |
| Q038 | WHITE | P1 | Briney dispatch negative tests | Check incomplete crew/reading reports, chapter-step and legacy paths, and older saves; never bypass required evidence. |
| Q039 | YELLOW | P2 | Fortree dungeon wayfinding | Apply ladder/door directions, floor labels and security signs to Null B1F-B3F without changing approved puzzles. |
| Q040 | YELLOW | P2 | University and pyramid wayfinding | Audit floor labels and sign placement in Rustboro University and Relicrest pyramid; preserve approved layouts. |

## Merchants, evolution and economy

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q041 | GREEN | P0 | Compile merchant source | Verify duplicate Relicrest labels resolved; compile/link all shop and fossil scripts. |
| Q042 | YELLOW | P1 | Relicrest stone vendor | Verify all ten stones, ₽3,000 price, accessible visible NPC and repeat purchases. |
| Q043 | YELLOW | P1 | Relicrest fossil vendor | Verify Skull/Armor ₽35,000 and Jaw/Sail ₽50,000, prices and affordable legitimate transaction paths. |
| Q044 | YELLOW | P1 | Four fossil revival paths | Verify Cranidos, Shieldon, Tyrunt and Amaura gift, nickname, party/PC placement and full storage recovery. |
| Q045 | YELLOW | P1 | Lavaridge Charcadet armors | Verify elderly Mart seller, both armors ₽10,000, correct Charcadet evolution and item consumption. |
| Q046 | YELLOW | P1 | Route119 rare evolution merchant | Verify 49 current products, prices, visible house-side NPC and menu scrolling. |
| Q047 | YELLOW | P0 | Two-unit permanent stock | Audit seven allocated saved vars against full history/references; test 0/1/2 purchases across saves and reentry. |
| Q048 | YELLOW | P0 | Shop transactional safety | Test bag full, insufficient funds, cancellation, max quantity, sold-out and sell-back; no money/stock duplication or Bram regression. |
| Q049 | WHITE | P1 | Evolution availability audit | Trace actual regional species evolution methods, held items and conditions; close missing item/evolution sources. |
| Q050 | YELLOW | P2 | Economy and merchant discoverability | Add durable signage/hints; evaluate money from trainers and item scarcity, preserve expensive fossils and stock caps. |

## Battle balance, rematches and encounters

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q051 | WHITE | P1 | Badge difficulty curve | Audit levels and teams from Roxanne through Coral against legitimate EXP; preserve approved teams unless explicit evidence supports changes. |
| Q052 | YELLOW | P1 | Vs. Seeker route coverage | Verify supported ordinary trainer rematches, eligibility, recharge and reward scaling before/after Wattson. |
| Q053 | WHITE | P1 | Vs. Seeker rematch integrity | Prevent story trainers from rematching or duplicating mission flags; test singles, doubles and repeated wins. |
| Q054 | WHITE | P1 | Trainer roster diversity | Audit single-Pokémon overuse, type synergy, abilities, held items, moves and post-Wattson challenge. |
| Q055 | WHITE | P2 | Wild encounter variety | Audit routes 101-120 and later accessible routes; distinct habitats and useful counterplay before Gyms. |
| Q056 | YELLOW | P1 | Gible and Scyther availability | Verify intended Gible rate >=5% and actual Scyther encounter table; test legitimate evolution item access. |
| Q057 | YELLOW | P1 | Null faction battle naming | Implement TEAM NULL GRUNT and appropriate admin class; audit Neo Aqua/Magma names and preserve IDs. |
| Q058 | WHITE | P2 | Optional rival practice battles | Design stage-scaled, nonmandatory rival rematches; avoid conflicting with scripted rival meetings. |
| Q059 | WHITE | P2 | Optional elite trainer encounters | Prototype difficult, clearly signposted, nonmandatory battles with bounded item/EXP rewards. |
| Q060 | WHITE | P2 | Battle strategy accessibility | Use hints to teach doubles, weather, counters and abilities; do not disclose complete opposing teams or nerf fights. |

## Optional Ranger gameplay and discovery

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q061 | WHITE | P2 | Side-assignment framework | Prototype optional mission selection with explicit accept/decline, completion, retry and one-time rewards. |
| Q062 | WHITE | P2 | Weather Institute research proposal | Design optional weather observation assignment tied to existing research and Castform; no vanilla siege or main-plot diversion. |
| Q063 | WHITE | P2 | Rare Pokémon field reports | Prototype location-aware habitat clues using actual encounter tables; no free rare Pokémon or guaranteed captures. |
| Q064 | WHITE | P2 | DexNav discovery integration | Verify DexNav supports intended rare hunts; useful tutorial/hints without inflated odds or encounter exploits. |
| Q065 | WHITE | P2 | Relicrest excavation side work | Design optional fossil survey/collection tasks consistent with Cayton and existing excavation lore. |
| Q066 | WHITE | P2 | Dewford welfare follow-up | Design optional post-rescue resident check-in or supply delivery; no extra mandatory return trip. |
| Q067 | WHITE | P2 | Slateport coastal research | Design optional marine survey with Stern and actual coastal ecology; preserve Gym and story order. |
| Q068 | WHITE | P2 | Ranger commendations | Design bounded optional recognition/rewards, no badge bypass or excessive mission EXP. |
| Q069 | WHITE | P2 | Revisit incentives | Add stage-appropriate optional dialogue/encounters/rewards to cleared locations, not mandatory fetch quests. |
| Q070 | WHITE | P2 | Optional content balance audit | Measure time, reward value and EXP versus rematches; avoid grind inflation, reward duplication or story gates. |

## Environmental art and presentation

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q071 | YELLOW | P1 | Visible Norman tribute | Replace invisible Petalburg marker with native visible map art/background interaction; preserve FLAG_NEO_NORMAN_MEMORIAL and save access. |
| Q072 | YELLOW | P1 | Norman directions and lore | Verify Wally and Ranger Nav distinguish Petalburg tribute from Littleroot memorial; actual Littleroot monument needs asset/story placement. |
| Q073 | WHITE | P1 | Adult Wally redesign | Create approval-ready sprite concepts and native battle/overworld art; preserve character and team, do not ship unapproved redesign. |
| Q074 | RED | P1 | Slateport shoreline concrete | Correct coastline land/water transitions and textures without breaking new causeway or collisions. |
| Q075 | WHITE | P2 | Lavaridge identity | Verify traditional dojo, cherry blossom and petals; correct visual/animation collisions and signage. |
| Q076 | WHITE | P2 | Rustboro University fidelity | Compare exterior to approved reference and dedicated interior; verify floor transitions and NPC positions. |
| Q077 | YELLOW | P1 | Littleroot visual regression | Preserve user-approved ruined town; verify map border, lab entry, overgrowth and visible encounter after reload. |
| Q078 | YELLOW | P1 | Fortree evacuation visuals | Preserve user-observed Winona, overgrowth, empty buildings and functioning Center; verify no legacy NPCs or clips. |
| Q079 | YELLOW | P1 | Signpost rendering audit | Find invisible/clipping signs regionwide; prefer native background interactions and real metatiles where appropriate. |
| Q080 | YELLOW | P2 | Sprite and UI polish | Audit portraits, faction uniforms, naming, text overflow, overlapping messages and native palettes on real ROM. |

## Late campaign integration and recovery

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q081 | YELLOW | P0 | Winona and Route119 scout | Verify required double battle, dialogue, mission credit and report persistence with actual save. |
| Q082 | WHITE | P0 | Lilycove relay and Route120 scout | Verify contact (15,18), required scout, repeat dialogue and former Gym handoff; no bypass. |
| Q083 | YELLOW | P0 | Null B1F security | Verify switches, keycard, locked door, two double battles, retreat and reload; no unintended activation. |
| Q084 | YELLOW | P0 | Null B2F security | Verify stronger guards, keycard, door, double battles and B3F stairs persist and cannot be bypassed. |
| Q085 | YELLOW | P0 | Null B3F detention | Verify Stan's approved party/genders, refusals, return-to-cell, furnishings, guard and Birch interaction. |
| Q086 | YELLOW | P0 | Emergency extraction and debrief | Verify one-time rescue, Mossdeep destination, correct cast, flags and Mt. Pyre handoff. |
| Q087 | YELLOW | P0 | Post-rescue campaign continuity | Audit approved Sky Pillar/Mt. Pyre sequence and return paths, without rewriting May's lore or ritual. |
| Q088 | WHITE | P0 | Seventh and eighth Gym progression | Verify Brawly six-badge requirement, Coral and correct badge/reward order; test alternate travel. |
| Q089 | WHITE | P0 | League qualification | Verify Victory Road, Elite Four and Champion access, approved teams, retreat and save continuity. |
| Q090 | WHITE | P1 | Postgame unlock audit | Verify approved rematch leads, final Ranger gear, sealed locations and May confrontation without premature access. |

## Integration, regression and release discipline

| ID | Status | Priority | Objective | Acceptance criteria |
| --- | --- | --- | --- | --- |
| Q091 | WHITE | P0 | Concurrent branch integration | Read current head and diffs before edits; lease-protect atomic commits; preserve all approved concurrent work. |
| Q092 | YELLOW | P0 | Persistent ID audit | Audit flag/var/trainer/map/menu IDs and save layout; no shifting existing IDs or reused occupied storage. |
| Q093 | YELLOW | P0 | Runtime state invariants | Add focused tests for movement unlock, mission flags, lock cleanup, menu cancel, shop transaction and call one-shot behavior. |
| Q094 | YELLOW | P0 | Native map validation | Validate warp pairs, collisions, elevations, object event capacity, map bounds and saved position migration. |
| Q095 | GREEN | P0 | Build and regression qualification | Run full Emerald compile/link, engine regression, campaign validators and emulator harness; inspect actual individual results. |
| Q096 | GREEN | P0 | Executable evidence capture | Run native ROM input sequences; capture screenshots/frame traces and record actual vs expected, not source-only claims. |
| Q097 | WHITE | P0 | Private save handling | Test copies only; never publish personal saves or save-derived sensitive data; preserve original and verify checksums. |
| Q098 | WHITE | P1 | Delta/Lemuroid playtest matrix | Publish revision-specific human checklist for both playtesters; separate verified, failed and untested. |
| Q099 | GREEN | P0 | ROM release artifact | Retrieve successful immutable compiled GBA and SHA-256, verify provenance, no unqualified release claim. |
| Q100 | WHITE | P1 | Session handoff and tracker | Maintain both logs, counts, exact commits and evidence; every response ends with next copy-ready continuation prompt. |

## Initial snapshot

- GREEN 0; YELLOW 35; RED 2; WHITE 63. Source/partial progress is not runtime qualification.
- Baseline source commit: 3d3759c35430c79ad1561614d4e1e52a1fa62653. CI 47157729035 in progress when read; prior 47156224024 also pending review. Merchant CI 47145771785 failed duplicate symbols, corrected in 62846a6, not yet qualified.
- Initial evidence: user reports save compatibility, reusable Escape Rope, Relicrest healing, Wally victory, Littleroot entry and Winona relay handoff, Vs. Seeker positive impact. Invisible Norman marker and concrete shoreline remain defects. Cayton confirms no Dewford quest skip; ladder orientation and wayfinding remain requests. No objective is promoted to GREEN at creation because the full acceptance criteria have not been executed.

## Next production session

Retrieve current CI and fix failures; qualify Running Shoes, native Ranger contact menu, floor popups, progression hints and merchant transactions first. Then audit and fix Norman marker, Null class, Dewford wayfinding and Lilycove/Fortree gates. Advance native dungeon qualification before optional content. End with the next continuation prompt.

### Dec 3 — Build 27.2 refinement session 1

- Baseline ef6e60fa42266542f6e1a749b1c53a83ab9366fc. Runs 47156224024, 47157729035, 47159043485 all compile/engine-regression/emulator-harness success. Latest jobs 144441046435 (compile), 144441046414 (engine), 144444678113 (harness); 19 campaign validators PASS, harness smoke scope input-driven frames only. Downloaded artifact 15753052184 and harness 15753526160; extracted 32 MiB GBA, source manifest matches baseline, SHA256SUMS verified locally: 4dc45dcb34bcd509c8abd81feef0992a4b60294a0a72c8f51e618ffc4cf374ed. This is pre-session code, not a full campaign qualification.
- Local mGBA: privately copied existing five-badge save into core RAM, Continue displayed five badges and loaded Route112; Start menu, all six Ranger Nav menu labels, Steven default call and restored field controls directly observed. Same checkpoint, 24 DOWN frames versus 24 DOWN+B frames (+10 settling): B moved farther along path. Original input save untouched; no save files or player-specific data committed. Fresh-start registration, every other contact/region, cancel/reload, merchant transactions and Fortree native semantic playthrough remain unverified. No assertion of comprehensive save/party/inventory preservation.
- Source changes: exact 16 NULL GRUNT trainer IDs receive display-only TEAM NULL / GRUNT labels, preserving names in party source, trainer/class IDs, music, teams and payout mechanics. Concealed UNKNOWN portrait untouched. Neo Aqua/Magma existing grunt display already uses faction names; dormant legacy admins and named Neo admins audited but new admin/leader display changes deferred to avoid changing unverified identities. Petalburg tribute at (12,14) now uses existing GYM_SIGN object sprite, and nearby boy provides same tribute script after Badge06. Existing flag, object order and warps preserved; old-save template refresh includes Petalburg. Wally and Ranger Nav point to fallback boy. Permanent metatile monument remains unqualified: connector binary length did not match declared layout dimensions; no blind binary patch. Verify new object rendering and repeat interaction in actual ROM.
- Mission Log selection now goes directly to late-campaign status rather than opening duplicate Hale prompt; existing Hale report branch preserved. Dewford B3/B4/B5 direction text explicitly labels UP/DOWN; checked source reciprocal floor pairs B1F-B5F (not native collision/elevation qualification). Existing sign placements, warp IDs and B6F seal unchanged; directional tile artwork and permanent signs still require verified native asset data. No Fortree entrance activation or difficulty/roster changes. All new source requires CI and targeted runtime testing.

- Current companion counts: GREEN 5, YELLOW 37, RED 1, WHITE 57. Green CI/artifact/evidence rows are specifically qualified against baseline, rerun against every new revision. Q071 partial sprite/fallback repair, not verified monument. Next prioritize new compile, native sign/class rendering, actual transactions and floor/fortree tests.

### Dec 3 — Build 27.2 Session 2: real shop regression and native marker

- Baseline 71fcc70f3966e0b47cdc360431cbf9f6f8176739; run 47165842975 all three jobs passed (compile 144465576194, engine 144465575631, emulator 144468641879); 19 source validators passed. Artifact 15757550199 ROM SHA-256 05c24b77ab4421b165e6686cb717e915f6188d5d5bc1b328d30094294e6ab477 locally matched manifest. Input QA artifact 15757225146. Actual unmodified private save copy continued at Route112 with five badges. Separate isolated diagnostic Continue warps used only for focused tests, not campaign completion.
- Route119 merchant (31,109): diagnostic budget 100000, native interaction, first Fire Stone stock 2, quantity changed to 2 and further right input did not exceed 2, purchase cost 6000, balance 94000, SOLD OUT and third purchase refused. Left buy list and reentered; still sold out. Native SAVE and overwrite confirmation completed; cold core restart from resulting battery save, Continue, reopened merchant; Fire Stone SOLD OUT and balance 94000. Other items still priced normally. Did not test cancellation before purchase, full Bag, insufficient funds, sell-back, independent item stock bit boundaries, other vendors or fossils. Source review confirms stock cap, price and transaction paths; no full variable history audit. No GREEN promotion for whole stock feature yet.
- Petalburg: diagnostic pre-sixth-badge approach reproduced invisible replacement Gym sign despite actual inscription working. Extracted native layout from verified ROM at 0xE359A8, exactly 1800 bytes, Git blob SHA1 bbcafb62b2cf0744292317a0745e98f6becb3b92 matching repository blob. Native sign at (8,9) is 0x0403; target (12,14) is 0x3001. Attempted binary upload produced an unexpected hash and was rejected before any branch mutation. Implemented safe native map-load replacement using setmetatile 12,14,0x403,FALSE (preserves elevation and copies collision bit, including saved viewport path). Original last object replaced by background event at same coordinates (earlier object IDs and all warps preserved); retain boy fallback and exact original flag gating. Shared script uses lockall/releaseall for background interaction. Existing save on exact target relocates one tile north to known pavement. Custom stone monument art remains pending; next ROM must verify rendering, approach, six-badge trigger, repeat and saved-location migration. No binary committed. Added source regression validator.
- Route119 Scyther exactly 4% grass, Lv32-35, Route120 absent; no encounter-rate changes. Steven hints now clarify Scyther level/location and Black Augurite source; add twelfth regional hint for Route120. Fortree B1F diagnostic warp loaded native entry area; no victories, circuit persistence or full safe retreat certified. Source audit confirmed B1F/B2F wave/key guards, former Gym remains staged and sealed, Lilycove relay report is required by narrative but not by existing staged guard; reconcile before activating. Preserve three existing prerequisites and no activation now. No Gym team, badge order or economy changes. No private save or screenshots committed.
- Remaining: merchant corner cases, actual Null intro, native marker runtime, permanent custom monument artwork, ladders, Slateport, Fortree B1F–B3F semantics, save/PC/party/inventory and all contacts. Current source changes require CI and targeted execution.

- Session 2 counts GREEN 5, YELLOW 41, RED 1, WHITE 53. Prior five green objectives requalified against 71fcc70; subsequent source changes not yet compiled. No new whole objective promoted.


### Dec 4 — Build 27.3 Operation: Fortree Infiltration, Session 1

- Player reports completed Wally, Winona and Lilycove relay, then arrived at two former Gym Null guards; no entrance. Confirmed intentional public release lock, not a missing player step. Baseline 7e7c2eff01a4b4f5f36482647363c913cbea99ee, run 47370113366: compile job 145170408226 and harness job 145173659324 passed, engine job 145170408775 still running at last check. ROM artifact 15860225375 and harness 15860215690 downloaded; manifest ROM SHA-256 520f9d511f1aa37955c78b5199c42d909b248ffd8ec5cc4e49a68205695b3b99 matched locally. 19 existing source validators passed. Local 362-frame smoke replay passed. This ROM predates Session 1 changes.
- Private six-badge Dec 3 Scyther/Augurite battery save loaded on baseline via normal Continue at Route120; Start menu opened and closed. Original save unchanged. Separate copies with only diagnostic Continue destination edits tested Route121 at (24,7) across the original trigger area: no Aqua cast or legacy dialogue observed; B1F (32,34) to Gym via return stair worked, arriving at Gym exit-side warp 0, not a reciprocal platform entrance. Gym native 20x25 blockdata decoded to exactly 1000 bytes; guards (15,4)/(16,4) on elevation-3 walkable blocks 0x3202, two existing exit warps at (15,24)/(16,24) preserved. B1F binary transfer yielded wrong size, not trusted for native edits.
- Real B1F scout combat via diagnostic Continue at (32,26), no combat or security flag injection. Actual player interaction started custom Null trainer battle. Existing Lucario defeated Lv50 Mightyena, Chandelure defeated Lv52 Grumpig, Gabite defeated Lv51 Sableye. Normal EXP and Rampardos level-up, victory text, 1040 prize money, scout removal and field control observed. Native Save/overwrite followed by cold core restart and Continue restored B1F with scout still absent; walking into former scout tile succeeded. This qualifies one encounter and persistence, not full floor, door, mandatory waves, Stan or campaign. No private save, screenshots or personal details committed.
- Source commits: f6b4395 requires Lilycove relay alongside prior three Gym guard conditions, still no entrance; 3b88909 retires original Mt Pyre summit triggers/old orb reward entry paths and old lady present-day dialogue; 3ffbe64 detaches six coordinate events and changes four retired Aqua NPCs to nontrainers while preserving all eight objects and three warps; d59efd6 and e923ae7 remove retired actors on resume/legacy fallback without new reward or save fields; 6ea9b30 requires both B1F security circuits and keycard before newly unlocking the door (previously unlocked doors preserved); 3ddda99 adds source-only staging regression validator. New code CI not qualified at this point. No native new art or trainer IDs allocated. 864 existing slots remain occupied; candidate retired vanilla IDs require complete branch-wide reference/rematch and stale-save defeat audit before reassigning. Existing rotating gates still enabled because map geometry/traversal must be requalified after removal. No public entrance activation.
- Mt Pyre/Sky Pillar audit: original summit cast/trigger cleanup implemented; Sky Pillar summit has historical dialogue but no complete new ritual sequence. Approved full storyboard not recovered in this session; retain all lore, no replacement ritual invented. Remaining art: platform hatch/stairs, switch/keycard terminals, directional signage, detention furniture and Water Bell/ritual metatiles. Next: qualify latest CI, continue earned B1F keycard and mandatory double waves, test both circuits and door prerequisites, B2F/B3F combat/persistence, Stan and Birch/debrief, audit two safe guard IDs and native platform entrance/return, then release gate. Preserve all 205 rows. No additional objectives green.

- Q087 WHITE to YELLOW: partial post-rescue source audit and retirement of old summit event; approved ritual and full path remain unimplemented/unqualified. Q010, Q085, Q086 remain YELLOW; no new whole objective GREEN. Current companion counts GREEN 5, YELLOW 42, RED 1, WHITE 52.

- Final CI follow-up: baseline 47370113366 all three jobs passed. Code revision 3ddda99 run 47374063950 statuses engine-regression: in_progress; compile: success; emulator-harness: success. ROM artifact 15861565949 downloaded, manifest matched SHA-256 2d2ad5ffccd753224444875dadde1700da5897108ef6c33ae117825ee6f20ea8; new staging validator PASS. Local cold Continue of earned scout-cleared battery save on this newer ROM retained six badges and absent scout; ordinary movement executed. Public entrance remains sealed; this is a limited QA candidate, not a new playable campaign release. Tracker counts unchanged.

## Build 27.3 — Operation Fortree Infiltration, Session 2 (2026-12-04)

- Construction-first round; no public QA release. Baseline run 47374063950 completed all three jobs successfully. Intermediate runs 47381318782 and 47381812872 also passed compile, engine-regression and emulator-harness. Internal ROM revision 60d40ade98f6b3cec29ae1bffdc5e601e4db9fde artifact 15863079237 SHA-256 52275d8feec4ee74b0edffb83ba4fc048ab3f03b87853598b147141185a34ed8 verified against manifest. Local emulator diagnostic Continue-warp entries into B2F/B3F rendered distinct NULL BASE B2F and NULL BASE B3F banners and loaded the maps. Diagnostic positioning is not earned combat or campaign progression. Private source save was not uploaded or committed.
- 64b6454, 3d8e0ba, de33882, a5f5dd6: centralized 142 layout-specific Hoenn floor/room names and transition/Continue eligibility, including Dewford, Null, University, Ranger HQ, major towers/caves/buildings and alternate layouts. Map IDs, saved layouts and save structure unchanged. Shortened several names to fit. add2f07 extends existing text-width engine tests; c9bc873 adds floor name and stale lower-floor lock regression coverage. Full 142-label runtime sweep remains pending.
- 612efa2, 04dde1c, ef1dca9, 60d40ad, 3bd7b0a, 1ee635b, e5b4771, 032eb51, 8e16b58, 9250aba: explicitly restore B2F locked door (8,5) and B3F locked cells (4,7)/(12,7) when flags are absent; bind seven interactive wall-mounted panels to existing blocked wall positions across B1F–B3F. Green/orange native directory panels and clearance-dependent downward directions. Preserved original objects, stairs, warp coordinates, battle callbacks and puzzle flags. Original three native layouts recovered from ROM and byte hashes matched repository. Final panel art/interaction and full combat remain runtime-unqualified.
- 3c61535458f30e08716a3900985fd9f806acf060: dedicated Null indexed 4bpp tile sheet (12 previously unused non-animated slots), three new metatiles 0x2FA–0x2FC for bin/bed/food tray on existing B3F prop positions, native attributes and header wiring. All three uploaded binary blobs matched locally calculated Git hashes. Original BikeShop graphics, palette and animation remain unchanged. New furnishings pending compile and in-ROM visual/interaction verification.
- Audited 864 unique occupied trainer slots; retired Mt Pyre IDs 23/24 are candidates only, not reassigned. Need exhaustive reference/rematch and stale-save defeat audit, independent guard completion flags, native entrance art/reciprocal warp and rotating-gate movement qualification. No guard battles or entrance activated. No new earned B1F–B3F combat this round. Session 1 scout victory evidence retained. Recovered canon from neo_emerald/design/continuity_2026_11_26.md (Water Bell, three deity blood samples without killing, temporary control, May's motives, Phoebe at Mt Pyre); did not invent missing full ritual sequence or override current B1F–B3F scope.
- CI at close of code work: 47382525402 compile success, other jobs running; 47383435445 running; furnishing commit run 47384938694 in progress. Do not claim latest full build qualification. Public entrance remains sealed. Continue construction and focused internal testing before broader user QA.
- Q039 and Q040 WHITE to YELLOW for source wayfinding; Q031/Q085/Q010 remain YELLOW. Q033/Q034 remain WHITE: dedicated up/down ladder artwork not yet made.
- Counts: GREEN 5, YELLOW 44, RED 1, WHITE 50; 100 rows retained.

## Build 27.3 — Operation Fortree Infiltration, Session 3 (2026-12-04)

- Baseline 14c30af9fdcef6f388f0e13d0c0cebb325b2f0c9 matched production at start. Runs 47382525402, 47383435445 and 47384938694 completed all three CI jobs successfully. Furnishing revision 3c61535458f30e08716a3900985fd9f806acf060, artifact 15869560499, manifest SHA-256 ba1d48f13e098c9d62eba4d8cb8d4fc5b69823c5cceb27ad18b6d43c9d84deb9 verified locally. Private diagnostic Continue entries into B2F/B3F show both native arrival banners and wall panels; additional B3F view confirms custom bin, bed, tray and existing doll render. These are diagnostic positions, not earned combat, and no private save or diagnostic derivative was uploaded to the repository.
- Ranger Nav: c58be90, 755596d, ec3df82, efb5e8a, 9fcff53. Appended four menu constants without renumbering existing IDs. Native Home -> Mission Log / Communications / Regional Tips / Exit; Communications has Hale and gender-correct Nessa/Vern; Regional Tips has Steven/May, with May unavailable after the debrief. Floor-specific B1F-B3F objective dispatch reads existing circuit, key, door, wave and guard flags without granting clearance. Added HQ partner guidance and Lilycove store advice. Intermediate revision efb5e8a failed CI; corrected escaped dialogue strings in 9fcff53. Run 47391091763 compiled successfully and harness built; engine regression still running at inspection. Artifact 15871041244 manifest SHA-256 dfb4c1e3654f5186dfa8cca763bfd2df5b40a270a878b552f8082c1a720ae5cc verified. Actual inputs opened new home, male-player Communications (Hale/Nessa), cancelled to home, opened Steven/May tips, cancelled out, and moved right in B3F. Female path, individual call dialogue, mission-stage matrix, flag preservation and full graphical Nav remain unqualified.
- Retail wayfinding: 0228755 adds Mauville Game Corner 1F popup (143 layout cases total); f2c1023 updates existing NPC directions. 654c447, 118f704, e068f59, 4ab42d3, 68f74e5 update Lilycove greeter and store floor service dialogue without changing shop lists, prizes, prices, minigames, lift or warp destinations. Recovered and Git-blob-hash-verified all five native 18x8 store maps from prior compiled ROM, with actual 1F lift floor indicator visible. Original 1F sign (0,8) was outside native map bounds. 68a1a98, 7aa0eb9, 2440556, b98a864, 8139354, 6794a4d, b3c6297, d3ff62b, 46c096a bind five read-only directory interactions to existing elevator-side indicators at (2,2), approachable from (2,3); direction text follows actual stair destinations. No new art claimed for these panels; interaction runtime qualification pending. Mossdeep Game Corner's existing 1F/B1F labels retained. Retail request interpreted as navigation; no economic changes made.
- Campaign: 97628a5 and f70573d append approved Mt Pyre caretaker Phoebe with native existing sprite, using a retired hidden patrol position; neutral dialogue before debrief and investigation dialogue afterward, no reward, battle, ritual or mission flag. Existing eight object indices and summit warp indices preserved; new actor is ninth. Full ritual, double-agent sequence, native Water Bell art, Sky Pillar redesign and post-incident badge transitions not implemented. New NPC placement and older saves at summit require runtime qualification. Approved canon not rewritten.
- Source tests 944101e and c3b2df5 cover new menu dispatch, read-only Null guidance, Phoebe gating, five directory positions and native approach collision, plus symbolic reference reporting for candidate trainer IDs 23/24. IDs not reassigned; audit results, indirect numeric references and stale defeat flags still needed. No new entrance guard encounters, hatch, reciprocal public entrance, dedicated ladders or legitimate additional combat this session. Public Fortree entrance remains sealed and rotating gates unchanged. Session 1 earned scout victory remains only new earned dungeon battle evidence.
- At close of code work: 47391145474 compilation success, other jobs pending; 47392479391 queued; 47392944599 queued. No final Session 3 release ROM distributed. Latest code commit c3b2df512a77ef50c80f018ddc6a30aa001c849c. Preserve construction-first scope, complete latest compile and internal focused tests before public qualification.
- Q079/Q092/Q094 WHITE to YELLOW: scoped sign, menu ID, candidate trainer reference and map-boundary audit; Q011–Q017/Q020/Q031/Q039/Q050/Q085/Q087 remain YELLOW; no new GREEN.
- Counts: GREEN 5, YELLOW 47, RED 1, WHITE 47; 100 rows retained.

## Build 27.3 — Operation Fortree Infiltration, Session 4 (2026-12-04)

- Explicit user decision: retain the former Fortree Gym's original rotating-gate puzzle. It is an intentional infiltration challenge, not obsolete functionality to remove. Supersedes earlier removal instruction. Preserve all eight gate positions, orientation rules, initialization and gate-owned TEMP vars. Do not remove it during later entrance or retreat work.
- Production started at 3c7433079cae9b24de46a69a11d0fdcec91edf5a. Prior runs 47391091763, 47391145474, 47392479391, 47392944599 all passed compile, engine regression and emulator harness. Retrieved artifact 15871324697 (c3b2df512a77ef50c80f018ddc6a30aa001c849c); its regression report confirms retired trainer slots 23 and 24 were referenced only by original constant declarations, generated trainer data and party source. No active symbolic battle/rematch reference found; indirect numeric-ID audit remains limited.
- 0381d80cf703a80ad5dbe059f65e3feabb318856: atomic six-file change implementing two individually persistent Null entrance battles in retired slots 23 and 24. Existing numeric trainer IDs unchanged. Independent flags 0x286/0x287 previously marked unused. Guard 1 proposed Houndoom 48/Hypno 49/Banette 50; Guard 2 Absol 49/Dusclops 50/Xatu 51. Team choice delegated within Dark/Ghost/Psychic roster direction, subject to balance. All four story prerequisites required, explicit stale defeat-bit clear before challenge, victory callback verifies actual trainer defeat before committing independent flag and removing guard. Reload removal and original object order preserved. New hatch interaction checks both flags, but remains sealed with no outgoing warp. No gate temp vars modified. Run 47399144045 compiled, harness passed; artifact 15873299765 downloaded and checksum verified, staging validator PASS. Actual guard battles, whiteout, migration and stale-defeat runtime behavior remain unqualified.
- 19299889df6b00699c33de5f77149dc121560478: new dedicated closed hatch (0x250) and recessed stair (0x251) indexed 4bpp graphics, eight formerly unused secondary tile positions 64–71, two appended metatiles and attributes, existing Fortree palette 06. Original three binary assets matched Git blob hashes before editing; all three replacement blobs matched locally calculated hashes before atomic integration. Original 80 metatiles and original used tile pixels retained. Closed hatch restored at (15,2) on load and resume, collision enabled, with sign interaction from platform. Open stair art exists but is not activated. No public entry warp or new reciprocal return implemented; existing B1F escape to Gym lower exit retained. Run 47399829932 in progress at inspection. Native artwork preview is not actual ROM rendering.
- fecf46252bf4d537c5148bb4cfefa3e40b026d0d: dedicated native graphical Ranger Nav field panel scoped to four custom menu IDs: title/header, signal icon, row icons, read-only Ranger rank and mission count, existing cursor and cancellation task, no new save fields or palette allocation. Added former Gym region dispatch, guard/hatch objective hints and real Hale call message before read-only mission guidance. Run 47400164850 in progress. New visual layout, female path, individual calls and movement restoration need actual runtime checks; prior Session 3 menu evidence remains valid only for prior revision.
- No additional earned dungeon victories, no new ritual or Water Bell assets, no new general ladder assets, no further live store/Phoebe tests this session. No private save published. Fortree public descent stays locked. Next focus: finish new CI and correct failures; verify hatch rendering and retained gate movement; prove guard completion from earned gameplay including stale flags and whiteout; implement and qualify reciprocal hatch/B1F arrival and retreat; complete B1F-B3F rescue/debrief; continue approved Mt Pyre/Sky Pillar production. No player-facing ROM distributed.
- Q080 WHITE to YELLOW for native Nav panel and hatch pixel assets. Q010/Q011/Q012/Q013/Q039/Q092/Q094 remain YELLOW. Q033/Q034 remain WHITE for general ladder work. No new GREEN.
- Counts: GREEN 5, YELLOW 48, RED 1, WHITE 46; 100 rows retained.

## Build 27.3 — Operation Fortree Infiltration, Session 5 (2026-12-04)

- Original eight rotating gates remain untouched, per permanent user-approved design. All three Session 4 runs (47399144045, 47399829932, 47400164850) completed compile, engine regression and emulator harness successfully. Retrieved artifact 15875929035 for fecf46252bf4d537c5148bb4cfefa3e40b026d0d; manifest SHA-256 matched locally.
- fa7d75d8337cae29ae32f424f01a89e8284c7476: appended former Gym warp 2 at (15,2) to B1F warp 0 at (32,33), made B1F warp 0 reciprocal to Gym warp 2; existing Gym exit indices unchanged. Native recessed stair metatile 0x251 attribute changed to 0x1062 (MB_LADDER), hash verified. Central NeoFortreeHasClearance checks all four story conditions and both independent guard flags. NeoFortreeCanDescend additionally checks build-time NEO_FORTREE_DESCENT_RELEASED FALSE. Hatch restores closed state on map load/resume; activation path exists for qualified release; engine warp lookup denies stale open tiles while sealed. B1F return redirects to prior lower Gym warp 0 while release/clearance false. No new save storage, public debug switch, gate TEMP changes or gate geometry edits. Added compiled engine test of native pair and six-condition matrix, plus updated source validator. Run 47407402381 compile/harness passed, engine regression status at inspection: in progress.
- Actual local mGBA input QA on fecf462: graphical Nav home, Communications (Hale/Nessa), Regional Tips, B return, B exit and rightward overworld movement rendered/operated normally in B3F diagnostic save. Rank 1 and mission count 8 displayed; no female path, call dialogue matrix or full rank/mission audit yet. Closed hatch visibly rendered on former Gym platform. Guard interaction denied the unmodified-prerequisite diagnostic fixture because Lilycove relay absent.
- Separate private diagnostic fixture added ONLY missing relay flag and stale vanilla trainer 23 defeat bit; both independent entrance guard flags clear. Real Guard 1 encounter initiated (stale bit not treated as victory). Earned normal-input victory over Houndoom Lv48 (Rampardos Ancient Power, Gabite Dig), Banette Lv50 and Hypno Lv49 (Chandelure Shadow Ball); Rampardos gained Lv45, prize 1000, guard removed; Guard 2 remained visible. Normal in-game save and cold Continue confirmed Guard 1 absent, Guard 2 present and hatch closed. Read-only checksum-verified latest SRAM sector confirmed 0x286 set and 0x287 clear; no new guard victory flags injected. Diagnostic entry/prerequisite is NOT continuous legitimate campaign completion. Original private fixture unchanged and no private save uploaded.
- New fa7d75d artifact 15881565050 downloaded, SHA-256 954e78f2639aa1d15f23a358dd4bbb51fd10f2e6d78edd66b8c4d2650498250c verified against manifest; source staging validator PASS. Cold Continue of earned Guard 1 clear save on new revision preserved both guard states and sealed hatch. Actual B1F diagnostic save input moved onto return stair and landed safely at lower former Gym exit on newest revision (fallback regression pass). Open staircase release-on native traversal, full rotating-gate movement, Guard 2 battle, whiteout, further earned dungeon progression, Birch rescue/debrief remain unqualified. No public ROM distributed.
- No new Water Bell, ritual, general-purpose upward ladder or retail/Phoebe implementation this session; focus was entrance connection and runtime verification. Q034 progresses to YELLOW for the scoped recessed descent metatile ladder behavior; general multi-floor artwork not complete. No new GREEN. Preserve release hold.

- Counts: GREEN 5, YELLOW 49, RED 1, WHITE 45; all existing rows retained.
