# Neo Emerald — Build 27.4 world-expansion tracker

Created 2026-12-05. Companion to the 105 master and 100 QoL objectives, neither replaced nor shortened. Overlaps are intentional; do not sum these into a whole-game percentage. Director estimate: 25–30% full-game completion, subjective and unaudited.

GREEN = executable acceptance; YELLOW = partial source/evidence; RED = confirmed defect; WHITE = pending or unaudited. Preserve approved canon, save compatibility, existing IDs and earned progression. No permanent battle-system changes or substantial new lore without approval.

## Original Pokémon

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W001 | YELLOW | Grimyena full species assets and evolution | Native species and Lv38 evolution exist; Mightyena assets/cry and no dex number remain; gameplay branch Fire learnset prototype ec72fc1 requires CI and runtime review |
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
| W016 | YELLOW | Brawly trainer and authorization qualification | 641a8dd/cf5f168 roster and gate; earn authorization and verify trainers |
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
| W025 | WHITE | Battle Tents and Frontier reuse | Audit source, implement approved scope, compile and verify runtime acceptance |
| W026 | WHITE | Unused buildings and interiors inventory | Audit source, implement approved scope, compile and verify runtime acceptance |
| W027 | WHITE | Unused forms/items/battle mechanics audit | Audit source, implement approved scope, compile and verify runtime acceptance |
| W028 | WHITE | Collectibles and optional encounters | Audit source, implement approved scope, compile and verify runtime acceptance |

## Ranger contracts

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W029 | WHITE | Ranger Nav mission state and reward idempotency | Audit source, implement approved scope, compile and verify runtime acceptance |
| W030 | WHITE | Pokémon rescue and missing-person missions | Audit source, implement approved scope, compile and verify runtime acceptance |
| W031 | WHITE | Ecology and rare sighting contracts | Audit source, implement approved scope, compile and verify runtime acceptance |
| W032 | WHITE | Rogue trainer investigations | Audit source, implement approved scope, compile and verify runtime acceptance |
| W033 | WHITE | Archaeological research contracts | Audit source, implement approved scope, compile and verify runtime acceptance |
| W034 | WHITE | Marine research and underwater rescue contracts | Audit source, implement approved scope, compile and verify runtime acceptance |
| W035 | WHITE | Advanced rank and postgame contracts | Audit source, implement approved scope, compile and verify runtime acceptance |

## Underwater

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W036 | WHITE | Dive and surface reciprocal transition audit | Audit source, implement approved scope, compile and verify runtime acceptance |
| W037 | WHITE | Coral reefs and native habitats | Audit source, implement approved scope, compile and verify runtime acceptance |
| W038 | WHITE | Submerged ruins and shipwrecks | Audit source, implement approved scope, compile and verify runtime acceptance |
| W039 | WHITE | Deep-sea caves and facilities | Audit source, implement approved scope, compile and verify runtime acceptance |
| W040 | WHITE | Underwater legendary investigations | Audit source, implement approved scope, compile and verify runtime acceptance |
| W041 | WHITE | Dive access, collision and retreat verification | Audit source, implement approved scope, compile and verify runtime acceptance |

## Postgame

| ID | Status | Objective | Acceptance evidence |
| --- | --- | --- | --- |
| W042 | WHITE | Nox, Nihl and Vex earned encounters | Audit source, implement approved scope, compile and verify runtime acceptance |
| W043 | WHITE | Commander Hale battle | Audit source, implement approved scope, compile and verify runtime acceptance |
| W044 | WHITE | May finale and approved reward | Audit source, implement approved scope, compile and verify runtime acceptance |
| W045 | WHITE | Legendary encounter qualification | Audit source, implement approved scope, compile and verify runtime acceptance |
| W046 | WHITE | Gym/E4/Champion rematches | Audit source, implement approved scope, compile and verify runtime acceptance |
| W047 | WHITE | Postgame exploration and facility rewards | Audit source, implement approved scope, compile and verify runtime acceptance |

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
