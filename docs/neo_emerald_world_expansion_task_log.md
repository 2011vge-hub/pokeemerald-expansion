# Neo Emerald — Build 27.4 world-expansion tracker

Created 2026-12-05. Companion to the 105 master and 100 QoL objectives, neither replaced nor shortened. Overlaps are intentional; do not sum these into a whole-game percentage. Director estimate: 25–30% full-game completion, subjective and unaudited.

GREEN = executable acceptance; YELLOW = partial source/evidence; RED = confirmed defect; WHITE = pending or unaudited. Preserve approved canon, save compatibility, existing IDs and earned progression. No permanent battle-system changes or substantial new lore without approval.

## Original Pokémon

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W001 | YELLOW | Grimyena full species assets and evolution | 5c7574b passed compile/engine/harness; 904c930 adds loader regression; test link overflow corrected d8541c0 pending CI; dedicated render, follower, cry, dex outstanding |
| W002 | WHITE | Mega Grimyena full form and battle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W003 | RED | Grimyenite acquisition and missed reward recovery | Approved Littleroot vault; native item constants and definitions absent at 9aba5e7; register stone, Mega form and one-time recovery, verify old saves |
| W004 | WHITE | Mega Breloom full form and battle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W005 | WHITE | Mega Walrein full form and battle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W006 | WHITE | Other approved custom Megas | Audit source, implement approved scope, compile and verify runtime acceptance |
| W007 | WHITE | Hoennian Corsola design and native assets | Audit source, implement approved scope, compile and verify runtime acceptance |
| W008 | WHITE | Hoennian Cursola design and native assets | Audit source, implement approved scope, compile and verify runtime acceptance |
| W009 | WHITE | Regional variant prototypes and approval | Audit source, implement approved scope, compile and verify runtime acceptance |
| W010 | WHITE | Species ID and old-save compatibility | Audit source, implement approved scope, compile and verify runtime acceptance |

## Gyms

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W011 | WHITE | Cayton fossil research puzzle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W012 | WHITE | Cayton thematic trainees and rewards | Audit source, implement approved scope, compile and verify runtime acceptance |
| W013 | WHITE | Stern floodgate and cargo puzzle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W014 | WHITE | Stern maritime trainees and rewards | Audit source, implement approved scope, compile and verify runtime acceptance |
| W015 | WHITE | Wally tactical doubles trials | Audit source, implement approved scope, compile and verify runtime acceptance |
| W016 | YELLOW | Brawly trainer and authorization qualification | 641a8dd/cf5f168 roster and gate; Session 10 source audit confirms all six trainees Lv48–50, leader Lv54–59; earn authorization and verify trainers |
| W017 | WHITE | Coral tidal laboratory map and current reset | Audit source, implement approved scope, compile and verify runtime acceptance |
| W018 | WHITE | Coral veteran Poison trainers and leader encounter | Audit source, implement approved scope, compile and verify runtime acceptance |
| W019 | WHITE | Coral research exhibits and Corsola habitat | Audit source, implement approved scope, compile and verify runtime acceptance |
| W020 | WHITE | Boss-only second Mega proposal (approval required) | Audit source, implement approved scope, compile and verify runtime acceptance |

## Facilities

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W021 | YELLOW | Slateport Oceanic Museum exhibit refresh | Existing text revised; verify interaction and retreat in ROM |
| W022 | YELLOW | Lilycove Art Museum exhibit refresh | Existing text revised; verify interaction and retreat in ROM |
| W023 | WHITE | Museum commissions and one-time rewards | Audit source, implement approved scope, compile and verify runtime acceptance |
| W024 | WHITE | Stern and Coral post-Champion museum doubles | Audit source, implement approved scope, compile and verify runtime acceptance |
| W025 | YELLOW | Battle Tents and Frontier reuse | Slateport native three-win rental drill claims existing prize with bounded Merit and registered partner EXP; three weighted pools implemented in 9591343; no extra missions or new IDs; certification, AI overhaul and input-level tests pending |
| W026 | WHITE | Unused buildings and interiors inventory | Audit source, implement approved scope, compile and verify runtime acceptance |
| W027 | WHITE | Unused forms/items/battle mechanics audit | Audit source, implement approved scope, compile and verify runtime acceptance |
| W028 | WHITE | Collectibles and optional encounters | Audit source, implement approved scope, compile and verify runtime acceptance |

## Ranger contracts

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W029 | YELLOW | Ranger Nav mission state and reward idempotency | Contract 001 induction and read-only HQ receipt use existing ferry state and single reward path; Nav reconstruction and runtime pending |
| W030 | YELLOW | Pokémon rescue and missing-person missions | First native Mossdeep rescue contract wraps existing earned ferry boarding state; repeat/reload and ordinary-input qualification pending |
| W031 | YELLOW | Ecology and rare sighting contracts | Native base land survey reads current public surface route and aggregates species slot weights; Roxanne gated by earned Cutter and badge; other methods and executable acceptance pending |
| W032 | WHITE | Rogue trainer investigations | Audit source, implement approved scope, compile and verify runtime acceptance |
| W033 | WHITE | Archaeological research contracts | Audit source, implement approved scope, compile and verify runtime acceptance |
| W034 | WHITE | Marine research and underwater rescue contracts | Audit source, implement approved scope, compile and verify runtime acceptance |
| W035 | WHITE | Advanced rank and postgame contracts | Audit source, implement approved scope, compile and verify runtime acceptance |

## Underwater

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W036 | YELLOW | Dive and surface reciprocal transition audit | Native Route124 reciprocal surface mappings recovered and statically audited (47705947412); runtime Dive/emerge pending. |
| W037 | WHITE | Coral reefs and native habitats | Audit source, implement approved scope, compile and verify runtime acceptance |
| W038 | YELLOW | Submerged ruins and shipwrecks | Isolated reef-to-wreck reciprocal scripted prototype 476fbd9, static CI 47705947412; compile and runtime pending. |
| W039 | WHITE | Deep-sea caves and facilities | Audit source, implement approved scope, compile and verify runtime acceptance |
| W040 | WHITE | Underwater legendary investigations | Audit source, implement approved scope, compile and verify runtime acceptance |
| W041 | YELLOW | Dive access, collision and retreat verification | Native passage destination/collision words and reciprocal gated coordinates statically validated in 476fbd9; field access, retreat and reload pending. |

## Postgame

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W042 | WHITE | Nox, Nihl and Vex earned encounters | Audit source, implement approved scope, compile and verify runtime acceptance |
| W043 | WHITE | Commander Hale battle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W044 | WHITE | May finale and approved reward | Audit source, implement approved scope, compile and verify runtime acceptance |
| W045 | WHITE | Legendary encounter qualification | Audit source, implement approved scope, compile and verify runtime acceptance |
| W046 | WHITE | Gym/E4/Champion rematches | Audit source, implement approved scope, compile and verify runtime acceptance |
| W047 | WHITE | Postgame exploration and facility rewards | Audit source, implement approved scope, compile and verify runtime acceptance |
| W048 | YELLOW | Weighted training-facility prize pools | 9591343 and d8d8ff3 source plus successful CI 47712593310; ordinary-input reward acceptance and previous-prize exclusion pending |
| W049 | YELLOW | Persistent previous-prize exclusion | b465bcf passed CI 47719447852; three cold-load samples preserved, older candidates blank; literal storage audit corrected 4c1d0bf, actual claimed record reload pending |
| W050 | YELLOW | Facility completion and milestone rewards | b465bcf passed 51-claim regression pipeline; 705182e adds full-bag fifth milestone and cross-facility test; new engine CI pending; actual earned delivery/reload pending |
| W051 | YELLOW | Network-wide Ranger Merit and partner EXP | dcf61de/c38de07 share bounded claim-once credit; c97c776 adds native lobby feedback; engine and ordinary-input qualification pending |
| W052 | WHITE | Lilycove Ranger Combat Academy native facility | Distinct exterior/interior, safe map IDs and bidirectional warps; native asset and executable acceptance |
| W053 | WHITE | Academy competitive formats and certifications | Singles/doubles, 3/5/10 battles, gated competitive teams and advanced certificates |
| W054 | WHITE | Hoenn Ranger Championship and Master Ranger challenges | Cross-facility qualification and postgame replay; persistent earned achievements |
| W055 | WHITE | Exclusive and unique training rewards | Audit existing acquisition, progression and item IDs; prevent duplicate unique rewards |
| W056 | YELLOW | Wildlife Conservation Reserve expansion | Isolated prototype changes two native map binaries, visit rules, entrance and engine code; reconcile and qualify traversable habitats, starters and conservation contracts before integration |

## Session 1 evidence

Baseline cf5f1684b6a81e9c5146998e3d9ebb31f63ac1b9: CI 47529761477 passed all three jobs. Existing trackers G17/Y145/R2/W41 (205). This batch only changes existing exhibit and patron text; no new flags, warps, inventory, species or battle mechanics. New ROM compilation and exhibit interaction verification pending. World tracker G0/Y3/R0/W44 (47 objectives).

## Session 2 evidence

Session 1 CI 47535036533 passed compile, regression and emulator-harness jobs; museum interaction and retreat still need dedicated ROM acceptance. W001 partial native implementation verified by source; gameplay branch ec72fc1 adds Fire Fang at evolution and Flare Blitz at 57, not yet integrated. W003 confirmed missing registration, RED. W016 remains YELLOW: gate visibility now also requires debrief and final authorization for six-badge players; seventh-badge legacy bypass preserved. No authorization setter added. World tracker G0/Y4/R1/W42 (47); original and refinement unchanged G17/Y145/R2/W41 (205). New CI and in-game gate/retreat tests pending.

### Build 27.4 Production Session 4

- W016 remains YELLOW: all six trainee scripts now require the same earned authorization as entry (63d50e3/8286a1d); unauthorized automatic sight battles suppressed (312853e), native regression added (defb005). Runtime and old-save retreat pending.
- W001 remains YELLOW: gameplay branch 5c87c27, run 47542281642 compile/focused engine/emulator pass, full suite not yet confirmed; no merge or original-art completion claimed.
- All 47 objective statuses retained. No new trainer ID or Mega Stone allocated pending qualification.


### Build 27.4 Production Session 5

- W001 remains YELLOW: independently qualified gameplay branch 5c87c27 (47542281642 all three jobs passed); a8b33d2 and f23d342 integrate dedicated Grimyena learnset and Fire Fang regression only. Actual evolution acquisition, original graphics/cry/icon/dex and new production qualification pending.
- W016 remains YELLOW: six legacy Gym script guards and entry predicates executed successfully; 7f3ad61 removes obsolete Petalburg mutation. Legitimate final handoff and physical retreat still outstanding.
- W021 remains YELLOW: 3dc3042 adds replayable Oceanic Museum pressure exhibit field check, both response branches release player, no new flags or repeatable rewards. Compilation/runtime pending. No major canon or relationship reveal changed.
- All 47 objectives preserved. Grimyenite remains RED; no new species/item IDs, allocation, or placeholder art completion claimed.

### Build 27.4 Session 5 continuation

- W001 remains YELLOW: integrated Grimyena Dual Fang tests passed in 47544293397 and 47544495667; c23afa9 adds level-37/38 evolution threshold and Fire Fang learning routine regression, awaiting execution. Original graphics/cry/icon/dex remain incomplete.
- W021 remains YELLOW: Oceanic Museum pressure exhibit included in successfully compiled e3cc33e (47544495667); interaction/retreat still need input-level testing.
- W022 remains YELLOW: ebd53c8 adds replayable stone tablet conservation question to existing Lilycove exhibit. Both paths release all objects, no persistent reward or new flag. Compilation/runtime pending.
- W016 remains YELLOW: native authorization regressions passed, no earned campaign handoff or physical legacy-save proof. Preserve all 47 objectives; no original asset completion or new ID claimed.

### Operation Hoenn Reborn Master Initiative — Session 1
- Authoritative specification: storyboarding d37a65e2ae9a8e77a3d9bac158e6321587292752; mirrored without rewriting earlier canon. All 252 objective IDs retained.
- W029/W030 source partial: existing Mossdeep evacuation is Contract 001, induction dialogue, stage board and read-only completion receipt. Merit is existing career XP; no new save fields or reward setters. Existing partner EXP mechanism unchanged. Static guard extended; CI and ordinary-input acceptance pending.
- W025/W031/W036–W041 and reserve overlay assigned in master spec; no native facility/Nav/ecology or map prototype completion claimed. No new flags/trainer IDs; Fortree release remains closed until earned evidence.
- Prior continuation workflows 47546698924, 47546760438, 47546787934, 47546922703, 47546983642 all completed successfully; none alone establishes current-head executable acceptance.
- World tracker G0/Y6/R1/W40 (47). Original G12/Y91/R1/W1; QoL G4/Y56/R1/W39 at inspected baseline; combined G16/Y153/R3/W80 (252). Preserve row status unless current evidence justifies change.

### Master Initiative Session 2 — native ecology and contact eligibility
- Session 1 production 47568475336 and QA 47568572508 both passed all three jobs. Concurrent fa606bf boarding state guard retained. No ordinary-input acceptance claimed.
- W031 source partial: native land-table survey, exact cumulative weights and denominator, restricted public routes, earned Roxanne channel and native aggregation regression. Hale contact requires first debrief or later earned clearance. Other methods, menu hiding and input-level testing remain pending. No persistent allocations.
- World G0/Y7/R1/W39; original and QoL unchanged at inspected baseline.

- W025 source partial: native Slateport rental course reuses existing three-win prize receipt; item delivery precedes clearing receipt and granting capped Merit/EXP. 25 Merit and 100 partner EXP are provisional tuning, not a permanent certification. Native claim test covers repeat and cap, no new flags or missions. Full bag and input-level win/loss/save verification pending. World G0/Y8/R1/W38; combined G16/Y155/R3/W78 (252).

- W001 remains YELLOW: independently qualified gameplay revision 7c7cf4782f84d04aaf9db0d4f21c5615677bbe04 (workflow 47554555310 success) supplies only level-40 Flame Charge; integrate that scoped learnset change and add native level-up regression. Original art, form, cry, dex and Grimyenite remain incomplete; W003 RED and Littleroot vault acquisition unchanged.

- W029/W030 remain YELLOW: export original guarded boarding label solely for native stale-entry regression, testing seven invalid/completed states with no saved reward changes. Repair exact-name matching in check_rescue_once.py (the new BoardingUnavailable suffix previously inflated the count); this is not ordinary-input completion. All 47 world rows preserved.

- Workflow 47573619511 engine focused/full builds failed at test/neo_null.c:54–55: generated encounter thresholds are private, not accessible to test translation unit. Replace test-only macro references with API-based disjoint slot partition check; no encounter behavior change. New workflow pending; Q001 remains YELLOW at recorded baseline, release HOLD.

### Master Initiative Session 3 — earned contact filtering
- Baseline f94734b corrective run 47574009435 passed compile, engine regression and emulator harness; 47572872310 also passed; earlier 47573844833/47573946214 failed engine regression. No ordinary-input acceptance inferred.
- W029 remains YELLOW: native contact panel filters unavailable entries while mapping visible row to original script index; Steven registration uses existing flag after actual Devon dialogue, with earned Null debrief recovery. May is removed after reveal or debrief, not merely unreachable on call. Added 512-mask regression. No new save fields, flag numbers or trainer allocations.

- W031 remains YELLOW: native row iterator aggregates unique species and level ranges across land/water/individual rod tables with engine thresholds; equipment and public-route checks, method selector and paged species display. Water deliberately gated to actual Neo debrief authorization; rock/hidden/special encounters excluded. New native fixture pending CI. No new persistent state.

- W025/W029/W030/W031/W001 remain YELLOW: corrective 47574009435 engine log 145843085482 explicitly passes stale Contract 001 entry, bounded one-time Slateport prize, native ecological aggregation and Grimyena Flame Charge in focused and full runs. Compile job 145843085245 ROM SHA256 d753a694dccdad0620984c9d77cd47f86c09755e97dd22b5f61423e70caf4dbf; artifact 15955242491. Emulator job 145844506734 smoke report has no input battery save; not earned playthrough. Added native full-bag receipt/retry and pre-induction no-credit fixture; new run pending.
- Conservation isolated native commit 363e014e5631233c6df8549d88a8c836f15dd05b expands existing Southeast from 40x40 to 80x40 with native Southwest donor blockdata and seam; six-zone zero-collision cell proxy 5091 to 5899; 344 extension elevation-3 cells connected from seam. No new IDs or production integration, no runtime or 3x completion claim. Underwater binary retrieval failed size validation (Route105 6713 bytes vs 6400, Route124 13932 vs 12800, wreck room 192 vs 128); leave underwater branch unchanged pending byte-exact retrieval. Existing world objectives unchanged; conservation is master-spec overlay.


### Master Initiative Session 3 — earned Contract 001 evidence
- Independent local mGBA ordinary-input fresh-game replay on production f94734bd51ac9897324d803b8386762a306051b5, CI 47574009435, ROM artifact 15955242491; ROM SHA256 d753a694dccdad0620984c9d77cd47f86c09755e97dd22b5f61423e70caf4dbf. Selected Spheal, received June's assignment, checked in with sailor, rescued child and Poochyena, returned for boarding and earned mission reward. No diagnostic warp, save editing or injected flags. Repeat crew interaction before and after native save/cold-boot Continue did not pay again. Mission board read twice after reload: 1 mission, 100 Merit. Checksum-validated battery sectors 1/2, save counter 1: state 5, missions 1, merit 100, reserved partner EXP 250, personality low 18041/high 28705. Synthetic battery SHA256 71cfb759a40031598e1f2925733ab49b695164225c0a53626a77839ea984cb3f. 34 replay reports and screenshot sheet retained in session evidence package; no save uploaded to repository. Actual partner EXP consumption in battle remains pending. This evidence qualifies the rescue sub-path on that ROM, not all W029/W030 or current-head release; no GREEN promotion.
- Native contact filtering commit e2f562a208192f90c474ffc547573f6f3b5541a6 passed workflow 47582453175 all three jobs. Expanded survey fddf2ccf6e17d93b2f66b134ab84bd2604263690 and full-bag test 7e380a49fee9958fd9fba3ad319567c84884fb9e compile and emulator harness passed; full regression was still running at verification. Fortree earned completion, Slateport ordinary-input three wins, historic save ABI, Mega Grimyena/Grimyenite and underwater native blockdata remain outstanding. All 252 tracked objectives retained.

### Master Initiative Session 4 — explicit earned trainer victory and branch reconciliation
- Production source f1fb59d83a44651313bb2bf5adbf34ad8d53cc03 adds explicit B_OUTCOME_WON requirement to ordinary trainer and rematch persistence, rejects missing/special primary opponent IDs and removes redundant rematch flag write. Early-rival behavior, original trainer/system flag ABI, partner IDs, facility handling and save layouts preserved. Added native regression covering ten existing Fortree identities, eleven non-win outcomes, dual identity victory and missing primary identity. This is hardening, not a reproduced root-cause fix for all Fortree persistence issues. New CI 47604015419 was running at review; no new executable or earned gameplay claim.
- Baseline 73d95bdd5b711caf2ce82d86309749e361ae7012 CI 47584362890 passed all three jobs; full engine job 145875839503 reports 5512 passed. Reward revision 7e380a49 CI 47582977052, isolated QA ab7d6bc CI 47568572508, gameplay 7c7cf47 CI 47554555310 and isolated reserve 0cb05b6 CI 47601785549 successful. Existing QA bounded mapping and Grimyena Flame Charge already present in production; no redundant or divergent branch merge. Reserve remains isolated pending runtime and approved review; underwater branch has no unique changes. Original art placeholders, Grimyenite, complete Fortree earned sequence, Contract 001 partner EXP consumption and historical save migration remain open.
- All 252 objective rows retained. No status promotions, no new persistent allocations, no new assets or player save uploads. Release HOLD. Local ordinary-input emulator unavailable in this session.

### Master Initiative Session 5 — trainer identity and native EXP regression
- Starting production 5260ff4830d2595190803f5e4e3d3d691a7c1018; designated QA/gameplay/conservation/underwater/storyboard heads unchanged from Session 4. No divergent merges or new persistent allocations. Source audit follows ReturnFromBattleToOverworld, CB2_EndTrainerBattle, CB2_EndRematchBattle, script flag operations and trainer parameter writes. No reproduced identity corruption or earned Fortree root cause claim.
- Workflow 47604015419 on f1fb59d: compile job 145938413077 and emulator-harness job 145939533682 success. ROM SHA256 23aca2ee309cfbdfabfaee1ef6a1ebd60e1d4e9413d68b4d8afaa630e73831ac, artifact 15968711208. Engine job 145938413204 focused 54 passed; named explicit victory test PASS in focused and unfiltered logs. Full suite still running at review. Smoke harness is not earned campaign completion.
- Production source 0e2fcc51039b1c8fd0d0f3405b88d1a14b81f766 requires actual two-opponent battle format before secondary trainer flag credit; adds stale-secondary regression and test/battle/neo_ranger.c native battle fixtures for registered partner 250 EXP versus mismatched identity and Fortree trainer identity after actual engine win/loss. Fixtures call the same victory helper, not the full field callback, and are not ordinary-input campaign evidence. CI 47605578640 pending. No new IDs or flags; early-rival path unchanged.
- Library checkpoint search did not recover prior earned battery checkpoint, no ROM/emulator/toolchain mounted locally; no private saves published. No new earned campaign or historical-save verification, no artwork or storyline integration. Keep Fortree/Sky Pillar release HOLD; all 252 rows preserved, no status promotions.

### Master Initiative Session 6 — corrected trainer fixture and recovered native Fortree continuation
- Starting production 3868f7f837537d8e7dc6fd784e26df50fb28af52; designated QA/gameplay/conservation/underwater/storyboard heads unchanged. Workflow 47604015419 passed all jobs, focused 54/full 5513 passed (23 known failing, 419 TODO, 9 expected failures). Workflow 47605578640 compiled and smoke passed; focused 55/full 5514 passed with one INVALID Fortree identity fixture: opponent needs a valid name. Test trainer table contained IDs 0–15; production guard 23 absent from test table. Registered partner EXP and explicit victory persistence tests passed in both runs.
- Production 9cd178701fa7bc72d2923fbddb94d2a832d888fd adds test-only trainer 23 fixture, both entrance guards to Team Null battle display mapping and correct per-opponent class lookup. No production trainer/flag/save allocations. Corrective workflow 47609302354 compile and emulator harness passed, focused 56 passed, named identity, EXP and explicit victory tests PASS also in unfiltered log; full suite still in progress at review. Corrective ROM artifact 15969879080 SHA256 708aad343c3b0085dfe0ef0238d036fdf2db7b3d21f71d44fc6957608fd79a99. Not locally played yet.
- Recovered artifact 15968711208, production f1fb59d ROM SHA256 23aca2ee309cfbdfabfaee1ef6a1ebd60e1d4e9413d68b4d8afaa630e73831ac verified against manifest; mGBA libretro core from artifact 15969371944 SHA256 50a9a4c53a5ea8c9a308c6c67d5d945deabac4365b8c4d82f4b7cee325a8c334. Recovered private Session16 battery checkpoint with matching archived SHA, native cold Continue into B1F at (18,36), map (12,10), six badges. Relevant saved sectors 1/2 checksum-valid; counter 90. Original earlier isolated fixture began from diagnostic placement, not whole campaign proof. Used existing Revives on Rampardos, Chandelure and Lucario; native save counter 91, checksum-valid, original input unchanged. Independent cold Continue restored B1F and identical saved bytes. Flags 0x27A/0x27B and 0x286/0x287 set, all other 0x273–0x287 clear; no artificial combat credit.
- Ordinary controller traversal from saved green circuit through native corridors triggered B1F live patrol, correct TEAM NULL GRUNT label and Lv51 Banette. Rampardos, Chandelure and Lucario fainted; Gabite active, encounter still in progress. No victory, keycard, lower floor or rescue qualified. Private archive with pre-patrol native save, live emulator state, 41 replay reports and evidence sheet retained in conversation only, not repository. No private save, state or personal data committed.
- Recovered earned Contract 001 battery save from f94734b; normal cold Continue on f1fb59d into Mossdeep. Read-only checksum-valid saved data retains 250 pending EXP, one mission, 100 Merit and both partner personality halves unchanged. Actual native EXP test passed, but ordinary campaign EXP consumption after this load still pending. Historical compatibility partial, not full migration acceptance.
- All 252 objective rows retained; no promotions, no new assets or story integration. Release HOLD. Next: use recovered private checkpoint and exact ROM/core, finish earned patrol or retry from native save, heal legitimately, then keycard and mandatory doubles. Inspect complete corrective CI before further changes.


### Session 10 evidence (2026-12-06)
- Reconciled six branches against 27d6a357. Historical successful run 47706756560: compile, engine-regression, emulator-harness all passed; ROM artifact 16011069961, input harness 16011503475. New changes are not covered by this run.
- Recovered Session 9 private checkpoint with exact historical ROM/core/state/save hashes. Ordinary controller input resumed B1F, walked north past prior patrol area without retriggering during this traversal. Native battery save also cold-continued on 27d6a357. Diagnostic-placement provenance remains; keycard, lower floors and whole campaign are unqualified.
- Integrated Dual Fang cases in 28e62ad, prize pools in 9591343, native prize regression in d8d8ff3. Runs 47712164445, 47712545161 and 47712593310 respectively were in progress at observation. No GREEN promotions. Existing 252 objectives preserved, nine new rows; combined 261: GREEN 16, YELLOW 160, RED 3, WHITE 82. Progressed 179/261 (68.6%), fully verified 16/261 (6.1%). Release HOLD.

- Session 10 continuation: ordinary input from archived earned patrol state traversed north corridor to keycard carrier, interacted at (27,6), displayed clearance challenge and entered live Lv52 Sableye battle. Gabite at 1 HP, Breloom alive; used one Max Revive on Lucario and confirmed HP restored. Gabite survived Fake Out via affection. New private archive Neo-Emerald-Session10-Private-QA-Checkpoint.zip (SHA256 61cd72188ad5506d4a3735cd4caed8f1319b114a64528986534b62650f42450f) preserves original native save, exact historical ROM/core hashes, pre-keycard and live battle checkpoints and replay evidence outside repository. No keycard or further earned win. Dual Fang integration run 47712164445 compile and emulator harness passed (ROM 16013387536, harness 16013863410), engine pending at observation. No new GREEN.


### Session 11 evidence (2026-12-06)
- Session 10 runs 47712164445, 47712545161, 47712593310, 47712700085 and 47713168881 all passed compilation, engine regression and emulator harness. Historical fixture provenance still diagnostic placement; no full campaign acceptance.
- Recovered exact Session 10 private checkpoint SHA256 61cd72188ad5506d4a3735cd4caed8f1319b114a64528986534b62650f42450f. Controller-only play defeated keycard carrier Sableye Lv52, Chandelure Lv55, Grumpig Lv55, Absol Lv54, Banette Lv53 with Mega Lucario (Lv56), normal bag healing and battle commands. Native save counter 93; keycard 0x276 set, prior patrol and circuits retained. Cold Continue on matching historical ROM succeeded; gate accepted keycard via native script. Native save counter 94, B1F (29,5), map (12,10), 0x276/0x277 set, 0x278/0x279 clear, both inspected sectors checksum-valid. Native cold Continue on c38de07 production artifact 16015690521 restored open gate with identical battery-save bytes. Historical ROM/core 15968711208/15969371944; walked through gate and initiated first mandatory double (Mightyena Lv55/Dusclops Lv54 vs Lucario Lv56/Chandelure Lv50). No wave victory or subsequent progression.
- Private Session11 archive Neo-Emerald-Session11-Private-QA-Checkpoint.zip SHA256 b261f34135e1f97f53ac541b8de0d95bcd5c297f32d7ff5dfb75b14ec8d71a7c. Earned gate battery SHA256 7251728d8c04ee1c2ce83671ee11761814e3fc2120f2e0a8529d0debbde73a06. Live state SHA256 0cbfdcfe1b2bd94cbf42bbd33ee59f21ce18cc81d6cf77a4c9469fa941586b23. Archive retained outside repository; no private saves committed.
- Production dcf61de/c38de07 share receipt-based bounded Ranger Merit (25) and partner EXP (100) at all three facilities; full-bag/duplicate/non-Ranger regression added. c97c776 adds Verdanturf/Fallarbor reward messages. Builds 47715611454/47715643560 compile and harness passed, engine pending at observation; 47716923551 pending. No additional save allocation. Prior-prize exclusion, counters, milestones and Academy unresolved.
- Isolated Grimyena art branch neo-emerald/prototype-grimyena-native 95b7239: converted recovered reference into 4bpp indexed front/back, party icon mapped to existing palette index 2, normal palette and two competing shiny proposals; wired species pointers without changing stats, IDs, typing or learnset. Front/icon frames duplicated until authored animation; cry/follower/dex placeholders remain. Prototype run 47716862658 pending. No merge or final art approval. Underwater/conservation unchanged and isolated.
- All 261 objectives preserved; no GREEN promotions. W051 moves WHITE to YELLOW; combined GREEN 16, YELLOW 161, RED 3, WHITE 81; progressed 180/261 (69.0%), fully verified 16/261 (6.1%). Release HOLD.


### Session 12 evidence (2026-12-06)
- Reconciled seven branches against f247dfc; no concurrent head changes at initial inspection. Session 11 workflows 47715611454, 47715643560, 47716862658, 47716923551 all passed compile, full engine regression and emulator harness; 47717237928 compile/harness passed, engine pending at observation. Grimyena prototype 95b7239 ROM artifact 16015642022; production f247dfc ROM 16015188820.
- Recovered Session 11 archive SHA256 b261f34135e1f97f53ac541b8de0d95bcd5c297f32d7ff5dfb75b14ec8d71a7c; matching historical ROM/core/state/save SHA256. Ordinary controller replay defeated first wave Mightyena Lv55, Dusclops Lv54, Absol Lv55; Lucario Lv57, Chandelure Lv51. After Chandelure and Breloom fainted, Mega Lucario lost to Banette Shadow Sneak. Spiritomb Lv56 and Banette Lv56 remained. Native whiteout to Fortree Center; normal healing sequence and native save counter 95, map (12,2), position (7,4), two inspected sectors checksum-valid. All 21 inspected Fortree flags identical to earned gate counter 94; both waves clear. Cold Continue on f247dfc and 95b7239 restored Center with byte-identical battery bytes. No wave victory, no reentry qualification or lower floor credit. Earlier diagnostic-placement provenance remains.
- Private Session12 archive Neo-Emerald-Session12-Private-QA-Checkpoint.zip SHA256 2cb0023d8a82d6e69b4a1fe7279dc7ee55f70288499454a12f8682b4a2e20783, native recovered save SHA256 b7e0d7ce4e04fa57e32f5462116434c79c8083eebdd43bc6a21a3a0b58197c55. Contains prior gate saves, pre-wave state and recovered historical/production/Grimyena state checkpoints, 47 input replay reports. Exact historical ROM/core artifacts 15968711208/15969371944. No private saves committed.
- Isolated native Grimyena 5c7574b: one-pixel vertical second frame (not full authored animation), strict indexed PNG, palette, frame and icon ABI validator required in compile job. Local dimensions, transparency, shared normal palette and distinct front frames passed; new CI 47719344407 pending. Earlier 95b7239 fully compiled, engine/harness passed and historical Center battery cold Continue passed; dedicated species rendering and remaining Mega assets, cry, follower and dex unresolved.
- Isolated training branch neo-emerald/prototype-training-records 0222537/b465bcf: guarded first 20 bytes of retired 52-byte SaveBlock1 filler1; no save layout, flag or variable changes. Four closely related inspected saves show blank candidate bytes; nonblank unknown contents unchanged and fall back to existing reward behavior. Per-facility previous-prize exclusion and saturating successful claim counters; milestone receipts replace regular reward at 5/10/25/50 claims (HP Up/Zinc/PP Up/PP Max). 51-claim regression added. 47718610056 compile/harness passed, engine pending; 47719447852 pending. Complete storage reference audit, independent old-save migration, true persistence and reward loop input QA still required. No prototype merge. Underwater/conservation and Academy unchanged.
- W049/W050 WHITE to YELLOW for isolated source implementation only; all 261 rows retained. Combined GREEN 16, YELLOW 163, RED 3, WHITE 79; progressed 182/261 (69.7%), fully verified 16/261 (6.1%). No GREEN promotions. Release HOLD.


### Session 13 evidence (2026-12-06)
- All eight branch heads reconciled against a0b546a. All five Session12 workflows 47717237928, 47718610056, 47719344407, 47719447852, 47719643159 completed compile/engine/harness successfully (15 jobs). Production ROM artifact 16017491285; Grimyena 5c7574b artifact 16017007298; training b465bcf artifact 16016778352.
- Recovered Session12 archive 2cb0023d8a82d6e69b4a1fe7279dc7ee55f70288499454a12f8682b4a2e20783, exact historical ROM/core 15968711208/15969371944. Confirmed six full-HP party members, reordered Lucario Lv57 and Chandelure Lv51 to lead positions via native party menu. Ordinary inputs traversed Fortree city elevated walkway and entered Gym; manual and controller-only snapshot route search, selected route replayed sequentially to Gym upper corridor (5,1), map (12,1). Normal save counter96, SHA256 09e4369258561992140eaa57d55dac8522ed2c6d996c32b5329b2b14d4a9324d; both inspected sectors checksum-valid and all 21 Fortree flags unchanged from counter95 (0x274/0x276/0x277/0x27a/0x27b/0x286/0x287 set; both wave flags clear). No hatch/B1F reentry, no new combat victories. Earlier diagnostic-placement provenance remains. Do not claim Gym puzzle impossible; upper route unresolved.
- Private Session13 archive Neo-Emerald-Session13-Private-QA-Checkpoint.zip SHA256 a06063751c3d21f68ddd4cdf25e3c5edf06c8607d7f42500fb3e8c29cd1bdbf0, contains recovered Center baseline, upper native save, historical states before/after save, middle gate and prepared party, 46 replay reports, cold Continue states/screenshots. Latest historical state SHA256 6631c4fa0408278c6dc6bce938b2b49238a3ab2c8a4d60dcac76690803433d57; no private saves committed. Resume exact historical artifacts only. Upper native cold Continue not tested.
- Cold Continue of counter95 on a0b546a, 5c7574b and b465bcf passed, battery bytes identical. Two older user-library samples (Nov29 counter24, Dec1 counter57) cold-loaded on b465bcf with identical bytes, both inspected sectors checksum-valid and candidate filler1 region blank. Samples may share player lineage; not independent-player migration or real training record save/reload.
- Training 705182e adds full-bag fifth-milestone and cross-facility isolation engine test plus mandatory literal source inventory. Initial CI 47724290178 compile blocked on three unrelated filler1 declarations; inspected BattleFrontierTrainer, contest runtime and UnionRoomChat declarations. 4c1d0bf corrects allowlist using exact path+declaration only; audit step passed in 47725962026, compile/engine pending at observation. No save layout changes, no merge. Real receipt persistence and whole-struct/external writer audit remain.
- Grimyena 904c930 adds actual engine loader/decompression/palette/icon regression; 47725093743 native art validator, ROM compile and emulator smoke passed (ROM 16019258895), engine link failed IWRAM overflow 6120 bytes from static buffers. d8541c0 uses existing heap AllocZeroed/Free as upstream compression tests, new CI required. No on-screen species rendering, unique animation/follower/cry/dex or Mega implementation acceptance. No merge. Academy, underwater and conservation unchanged; no new trainer AI edits.
- All 261 objectives retained, no status promotions: GREEN 16, YELLOW 163, RED 3, WHITE 79. Progressed 182/261 (69.7%); fully verified 16/261 (6.1%). Public release HOLD.

- Session 13 continuation: read-only static gate solver modeled all eight original rotating-gate configurations and native tile collisions. Selected 55-direction route replayed through ordinary controller inputs from upper Gym (5,1); reached hatch west tile (14,2), then approached from south (15,3). Native interaction displayed "The hatch is still sealed. The security lock is engaged." Current production and historical ROM share NEO_FORTREE_DESCENT_RELEASED FALSE; existing six-condition earned clearance is unchanged. No gate geometry edits. Created private current-production QA branch neo-emerald/qa-fortree-session13-current at 67aa90cdbc614d7dd7ed124a099bd05c008d77f9, parent 415292231625aea83a09bf2a649b98fdbc791f33, with release switch TRUE only in QA and workflow branch trigger. Workflow 47727025340 pending. Production release switch remains FALSE. Native save counter97, map (12,1), position (15,3), SHA256 78d8f2719fa90c811274c05894987d1e8d7e614b7ac9b884c69ece15d892f81c; both inspected sectors valid, all 24 enumerated campaign flags unchanged from counter96, both wave flags clear. New private archive Neo-Emerald-Session13-Hatch-QA-Checkpoint.zip SHA256 c6884ca7a284f72e49ee5a6e4a0146b1b60ecb3d4f3a4a93c2a42f2dfc61b30b; historical state SHA256 1824e03db82e7b73f82e1921bc8560ec151abdb93e2cb2db5a23c76bfd96ea08. Use native battery only for QA-ROM migration. No B1F reentry or new battle victory yet. Corrected training 47725962026 compile/audit/harness passed (ROM 16019822726); corrected Grimyena 47726197902 compile/art validator/harness passed (ROM 16018919350); production 47726305267 compile/harness passed (ROM 16020240305). All three engine jobs pending at observation. No GREEN promotions; all 261 objectives retained; release HOLD.
