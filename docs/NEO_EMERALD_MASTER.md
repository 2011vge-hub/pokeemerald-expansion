# Pokémon: Neo Emerald — Master Development & Playtest Record

**Last reconciled:** 2026-12-27 (Central time) · **Release status:** HOLD / private testing only  
**Canonical integration branch:** `neo-emerald/build-26-production-sprint`

This is the shared entry point for every Neo Emerald session (ChatGPT, Dot, Codex, and human testers). Read this file from the latest production branch **before** planning, testing, or editing. Record progress here before ending a substantive session, even when development occurred outside GitHub. The goal is to avoid losing approved decisions, repeating completed playtests, or independently implementing the same feature twice.

## 1. How to interpret status

- **APPROVED:** design accepted by the project owner; implementation may still be missing.
- **PLAYER-REPORTED:** ordinary gameplay reported by a human on a particular build/save; credit the accomplishment. Do not assume the exact latest candidate has passed it if its identity is unknown.
- **IMPLEMENTED:** code/assets exist in an identified revision or recovered source, but acceptance is incomplete.
- **VERIFIED:** specific behavior observed in a specified executable with evidence; distinguish normal earned gameplay from staged diagnostic tests.
- **OPEN:** untested or incomplete. **BLOCKED:** confirmed defect or missing prerequisite.
- **RELEASED:** explicitly qualified and distributed; no current entry below implies this.
- A different ROM hash or a regression in relevant code may require a targeted retest, not a restart of a whole campaign. Never replace a valid playtest with a fabricated/different save, debug warp or pre-set event flag. Staged diagnostic checks are allowed when clearly labeled.
- Do not count planned, overlapping, or implemented tasks as independently verified or report an inflated completion percentage.

### Existing detailed trackers (retain every existing objective and ID)

- [Build 27 production tracker — 105 objectives](neo_emerald_build27_task_log.md)
- [Quality-of-life tracker — 100 objectives](neo_emerald_qol_task_log.md)
- [World expansion tracker — 56 objectives](neo_emerald_world_expansion_task_log.md)

These are detailed acceptance checklists, not replacements for this coordination record. Their older counts/statuses are not necessarily synchronized with private QA. Reconcile objective-by-objective as sources and evidence are recovered. Check open branches, PRs, commit history and current work before assigning new work. The project is not starting over.

## 2. Build identity and integration safety

| Workstream | Last known identity | Status |
| --- | --- | --- |
| GitHub production | `neo-emerald/build-26-production-sprint` | Inspect latest HEAD; do not assume it contains all later private work. |
| GitHub isolated QA | `neo-emerald/qa-reef-wreck-rebase` | Inspect latest HEAD and relevant commits before merging. |
| Cumulative private RC14 | ROM SHA-256 `675fdbf7f6934c5b619a8cd6df1019644e4a9ea53f53815f36fb7790d8fcf827` | Accepted private regression candidate; not final. |
| Recovered native source 287 | Compiled ROM SHA-256 `d9b768db28f16c73fb6376b80e3ef59fb6ebf2da7449d052650ba1ea001f7e59` | Independent source rebase; builds, selected native tests passed. Not yet equivalent to all RC14 content or release-qualified. |
| Next native source 288 | Samiya source asset extraction/preparation only at last checkpoint | OPEN; port native events, bridge authorization, test actual route. |
| Human playtest | Separate save/build; exact ROM hash not yet mapped to candidate | PLAYER-REPORTED progress through League and into postgame; see below. |

ROM hashes above identify executable evidence, **not Git commits**. Private proof archives and source recovery material exist; reconcile the latest authorized local archives before rebuilding anything from scratch. Do not publish personal save files, ROM binaries, private links, account details or unpublished evidence. Do not silently use an older build because it is easier to compile. Maintain stable species/item/move/map IDs, flags, event variables, save compatibility, existing art and accepted lore. Back up and use copies of saves; never overwrite a human's original.

## 3. Human playtesting — retain across conversations

Owner/player reports, cross-reconciled 2026-12-27:

| Milestone or feedback | Evidence/status | Next action |
| --- | --- | --- |
| Wattson cleared; five attempts, Rotom toughest; grinding felt fair | PLAYER-REPORTED | Credit victory. Preserve challenge; no arbitrary nerf. |
| Wally cleared on second try; double battle, Mega Gallade/Swords Dance and Garchomp were meaningful threats | PLAYER-REPORTED | Credit victory. Preserve tactical doubles. |
| Pokémon League completed on a separate save, including Elite Four; player reports reaching gym rematches and some Team Null admin fights | PLAYER-REPORTED | Do not ask player to replay League just to establish this fact. Capture exact build/save if needed for regression and continue postgame from existing eligible save. Specific rematches/admin identities and full ending remain unconfirmed. |
| Vs. Seeker rematches do not scale sufficiently with acquired badges | OPEN: new request | Preserve recharge/eligibility; design and test badge-tier trainer parties/levels (notably at 3, 5 and 8 badges), compatible old saves and sensible difficult teams. |
| Bitter Blade animation not satisfying | OPEN: visual polish | Review current animation and improve readability/impact; preserve move behavior. |
| Lilycove 4F Z-Crystal / Z Mega Stone shop unavailable before Fortree | INTENDED GATE, verified on exact RC14 event script and source284: FLAG_NEO_HALE_PROMOTION_WON (0x2C0), earned after Champion defeats Hale at Mossdeep Ranger HQ 2F; ring awarded there. | Do not remove the progression gate; consider explicit locked-shop dialogue/guide to explain the requirement. |
| Core story is enjoyable and campaign substantially playable; story clarity and presentation could improve | PLAYER-REPORTED | Improve guidance, dialogue, transitions and environmental polish, not wholesale story rewrite. |
| Regis storyline still expected for next test build; Heralds not yet completed by owner | OPEN | Prioritize cumulative postgame qualification. Second tester will deliberately seek bugs; do not call candidate final prematurely. |

The above reports are independent of the following private automated/controller QA lanes. They are real progress, not proof that every production regression or optional branch is clear.

## 4. Private QA/recovered source evidence (latest known 2026-12-27)

| ID | Feature | Evidence and current boundary |
| --- | --- | --- |
| NE-M01 | Fortree Gym/B1F entry and retreat | VERIFIED on RC13: original eight rotating gates kept, genuine two Gym guards and B1F progression. Fixed return stair to front mat; exit, Center healing, reentry, progress retained. Guarded source equivalent compiled. |
| NE-M02 | Fortree B1F and B2F | VERIFIED on RC13: circuits, keycard and barrier, scout/tech/patrol, both double waves, B2F entry, B2F scout and patrol; retreat preserved wins. OPEN: B2F key guard onward, B3F/Birch/debrief on this particular private lane. Resume earned checkpoint, not Mossdeep. |
| NE-M03 | League private lane | VERIFIED on RC8: legitimate Giovanni victory after ordinary training and battle prep; remaining members/champion not yet won on this QA lane at checkpoint. Distinct from the human's accomplished League clear. Targeted current-build qualification remains useful; don't invalidate human report. |
| NE-M04 | Regi quest | VERIFIED on RC11 coherent private lane: five actual captures (Registeel, Regieleki, Regidrago, Regirock, Regice), saved and cold Continued; earlier eligibility/Drago setup staged and disclosed, later captures earned. OPEN: sixth Regi and continuous eligibility/quest route on final candidate. |
| NE-M05 | Native Sphinx and Regigigas (Unleashed) | VERIFIED separately: source279 two HP phases, shield break, Attack rise, signatures, no catch during boss; source285 diagnostic six barriers, Cayton PC event, second-bar victory and ordinary Regigigas capture/cold reload. Diagnostic party preconditions staged; not seven earned captures. |
| NE-M06 | Native Sealed Chamber | VERIFIED source285 genuine Route134 Dive → tablet → surface seam/excavation → inner room; wrong party correctly rejected; exit/Surf/Dive/return/Center safe. OPEN: earn Wailord and Relicanth, activate inner event and continue normal progression. |
| NE-M07 | New Regi vault native source | Source282/283 Dragon Fang Vault and Soul Crypt ported; map/asset/flag checks completed. Controller qualification of all native paths still needed. |
| NE-M08 | Tidewatch Reef | RC14 VERIFIED five-byte flag separation (ledger/hatch vs old Ranger Cache), positive and negative controls, dialogue/cold persistence. Native source287 compiled four maps, original tiles/trainer data and separate flags; dry-deck ledger/Mara evacuation diagnostic verified. OPEN: complete native traversal and survey/rescue chain. |
| NE-M09 | Mega Manaphy | VERIFIED native286 isolated actual equipped Manphetite, normal Route102 encounter/mega toggle, custom sprite, Water/Fairy and stats, revert on battle exit, cold save; existing Samiya completion from earlier earned checkpoint. Native Samiya port itself still OPEN. |
| NE-M10 | Source recovery | Exact executable baseline recovered from source; later work reintroduced in discrete source ports. Do not substitute ROM-only patches for maintained source. RC14 and native287 are different lines; complete source integration and compare relevant behavior before final release. |
| NE-M11 | Housing | Nine-home registry and transactions previously passed native purchasing/save/cold tests, with latest RC12 housing additions privately qualified. OPEN: full final-candidate regional furnishing/adoption, pet appearances, NPC/door/old-save sweep. |
| NE-M12 | World/NPCs | Earlier targeted audit fixed multiple invisible interactions (including Relicrest worker and Battle Tent merchants); many early gym/route NPCs tested visible. OPEN: complete later regions and final candidate graphics, collisions, animations, warp, interruption, reentry and dialogue consistency. |
| NE-M13 | Conservation | Native Lucky Egg acquisition privately verified. OPEN: full zone encounter tables, gates, conservation exhibits, and all final-build reward regressions. |

Evidence recorded in prior private checkpoints is not automatically available to every tool. If a proof cannot be accessed from the current workspace, log it as *reported existing evidence* and ask for the exact authorized archive only when necessary; don't invent a test, don't publish the checkpoint, and don't duplicate long training solely to recreate it.

## 5. Approved canon and persistent design decisions

- Timeline is 25 years after Emerald; player is a rookie Ranger. Rank, badges, Ranger gear and mission gates drive progression instead of ordinary HM progression. No accidental bypass from naturally learned field moves.
- Neo Magma led by Vesta; Neo Aqua by Caspian; Team Null by May, admins Nox/Nihl/Vex. Hale directs the Ranger campaign; Vex is Hale's brother. Professor Cayton leads fossil research. Champion Brendan; modernized League progression.
- Badge order: Rustboro/Roxanne (Rock), Relicrest/Cayton (Fossil), Slateport/Stern (Water), Lavaridge/Flannery (Fire), Mauville/Wattson (Electric), Petalburg/Wally (double), Dewford/Brawly (Fighting), Pacifidlog/Coral (Poison). Preserve difficulty; Brawly requires six prior badges; no unintended vanilla events.
- Fortree Null base and Birch rescue → Mossdeep debrief → Sky Pillar encounter → Mt. Pyre → Hale clearance → seventh/eighth badges → League. Keep plot gates explicit; do not add unapproved compulsory side quests. Preserve original eight Gym gates. Story and later ritual/Herald arcs must be reconciled against approved scripts, not rewritten from generic Emerald.
- Ranger Nav mission log/contacts, Go-Goggles + keystone + Lucarionite after Badge 2, Vs. Seeker and Portable PC after Flannery; portable PC restrictions and missed rewards need acceptance.
- Relicrest Gyarados Gate/Paradox Dungeon is separate from the Regi Sphinx: six floors including Koraidon/Miraidon choice and Dialga/Palkia. Sphinx has six barriers, dedicated shrine puzzles and shielded Regigigas (Unleashed) with two bars, Continental Shift/Titan's Shot, ordinary Regigigas catch after victory. Regisoul's Mt. Pyre Surf crypt accepts a party member knowing Shadow Ball without PP cost; preserve approved braille. Sealed Chamber first Wailord/last Relicanth; Deepwater and quest eligibility preserved.
- Tidewatch Reef Route124 distinct from Route108 Abandoned Ship; Remy survey, Mara/Wick rescue, Pike/Dhelmise, reef readings and Dragalgite-H. Samiya Sea Temple/Manaphy is a distinct later optional chain with earned rescue and persistent state.
- Postgame Heralds/progenitors: Gravehart (Mt. Pyre), Chordessa (sound), Mantelume (Dewford), Kyurem (Unleashed) rotating core, Ecliphane (gravity); final Valkris/Valkros double beyond Sky Pillar. Preserve approved designs, avoid speculative replacement. Validate existing endings before expanding.
- Nine eligible homes: Fallarbor, Mauville, Rustboro, Lilycove, Petalburg, Slateport lighthouse, Lavaridge, Sootopolis, Relicrest. Not Dewford, Littleroot, Oldale, Verdanturf. Rumi's real estate and adoption via Day Care, regional furniture/roaming pets, home-pet shiny chance 1/5 only (not wild shiny odds).
- Living streets and location-specific effects are a quality pillar: animals, cherry blossoms in Lavaridge, snow/fading footprints in Sootopolis, cultural fixtures, visible entrances and coherent routes. No invisible NPCs or decorative-only progression gates.
- Wildlife Conservation Reserve replaces old Safari; nine zones. Ranger training/battle tents, underwater routes, cultural institutions, optional contracts and Frontier depth are approved development directions. Avoid new scope until release blockers clear.

## 6. Custom forms — approvals are not implementation claims

| Form/design | Decision and current evidence |
| --- | --- |
| Grimyena (Mightyena evolution, Lv38, Dark/Fire) and Mega Grimyena | Approved; prior native asset/compiler work exists. Verify actual evolution, form, Grimyenite acquisition/recovery, sprites, Dex and save compatibility. |
| Mega Tyrantrum | **APPROVED** by owner in Dot. Do not ask for reapproval or redesign from scratch. Recover exact accepted art/stats/type/moves before reviewing source; actual final-build status not yet reconciled. |
| Mega Ceruledge | **APPROVED** by owner in Dot; Vesta association. Same recovery/verification as Tyrantrum. Not a new proposal. |
| Mega Dhelmise | Approved Caspian concept; inspect exact source assets/stone, availability, runtime. |
| Mega Dragalge-H | Approved Coral ace; verify Remy reward and native form. |
| Mega Gallade-H / Mega Gardevoir-H | Approved concepts; audit exact existing approved designs/assets and runtime separately, not presumed complete. |
| Mega Breloom / Mega Walrein | Requested/approved development; inspect existing design and native assets, stone/reward/visual qualification. |
| Mega Manaphy | Native286 transformation/revert confirmed (NE-M09); integration with fully native Samiya still open. |
| Mega Absol Z / Mega Darkrai | Approved directions for Vex/Nox respectively; review precise prior accepted decisions and source before changes. |
| Other original forms / regional variants | Consult current design and asset catalogs first. Do not equate a sketch with implementation, or an old binary form with a source-backed one. |

For every form record species/item ID, accepted design reference, type/ability/stats/moves, front/back/icon/shiny/cry/follower/Dex assets, stone acquisition and normal battle/revert/save test. Mark each independently; no blanket completion.

## 7. Immediate release priorities (not a restart)

1. Reconcile latest GitHub HEAD, other active development, RC14/source287, and the human League/postgame checkpoint. Preserve existing progress and approved art. Claim one bounded task at a time.
2. Finish native Samiya port and remaining source equivalence rather than generate another divergent ROM. Preserve dedicated Remy authorization and distinct Tidewatch cache flags; test valid and invalid conditions, all normal warps, timer failure/success, reward, save and reentry.
3. Resume actual earned Fortree B2F checkpoint and finish B3F/Birch/debrief; use existing human post-League progress for targeted later regression checks when possible. Qualify gates, failure recovery and current candidate.
4. Complete sixth Regi/continuous Sphinx eligibility and capture, verify optional postgame and Herald access with known exact builds.
5. Audit approved custom Megas against actual source and existing approved assets; recover only genuinely missing work. Advance newest Vs. Seeker badge scaling and Bitter Blade visual polish.
6. Final native build, current-candidate smoke/regression matrix, map/NPC and story guidance polish, compatible old saves through progression, no open release-blocking defects. Then prepare a clean tester candidate. No final label merely because it compiles.

## 8. Mandatory cross-session handoff

Before work: pull/fetch latest production branch, read this document and linked trackers, check active branches/tasks, identify exact relevant revision and evidence, and select an unowned item. If another agent is already editing it, coordinate/reuse their result.

After work: update this master document **and** relevant detailed tracker rows in the same change where practical, with an accurate status and evidence. Use a documentation-only commit for new player reports or decisions from chat. Preserve prior history in Git. Do not treat the chat's context window as the canonical task tracker. If a conflict occurs, re-read latest content and merge new facts; never overwrite a concurrent handoff. Avoid publishing private save/archive links or personal details to this public repository.

Append a concise handoff below (or update relevant section) every substantive session:

```
Date/time UTC:
Session/workstream:
Task IDs / scope:
Base commit → resulting commit, build ID/ROM SHA-256 if applicable:
Approved decisions / player reports:
Implemented:
Verified (earned play / diagnostic / static; evidence and exact build):
Remaining / blocker / next checkpoint:
```

## 9. New Charcadet branch — Argentedge (design checkpoint, 2026-12-28 CT)

**IMPLEMENTATION AUTHORIZED by the owner on 2026-12-28 00:15 CT / no implementation claim yet:** Argentedge, the Regal Armor Pokémon, Fire/Steel. Third Charcadet evolution uses **Regal Armor**. Owner-approved pearl-white/silver and royal-blue armor, gallant crown-like helmet, blue fire, one arm-mounted shield and one integrated tapered **lance**, not dual swords. The owner favored thrusting and shield-led charges; retain approved silhouette and art direction when making native front/back/icon/shiny/follower assets. Base stats (owner's preferred spread): HP 90, Attack 115, Defense 95, Sp. Attack 75, Sp. Defense 85, Speed 65 (BST 525).

**Signature move direction:** Regal Lunge — physical Steel, 100 power, 100 accuracy, 8 base PP, ignores target stat stages and recovers 25% of damage dealt. Specify Defense/evasion stage behavior, ordinary type matchups/Protect and zero-damage healing checks in acceptance. Owner suggested max 15 PP; standard PP Max formula does not yield 15 from base 8, so clarify whether to use standard progression or a narrow custom cap before implementation. Proposed Royal Temper ability: Fire immunity; opposing Fire attack triggers +1 Attack and +1 Speed once per battle (not yet approved as final exact mechanics). Flash Fire/Battle Armor alternatives were discussed.

**Accepted thematic movepool:** Regal Lunge, Meteor Mash, Sacred Sword, Leaf Blade, Psycho Cut, Night Slash, Aerial Ace, X-Scissor, Slash, Swords Dance, Smart Strike, Drill Run, Lunge, Iron Head, Poison Jab, King's Shield, Wide Guard, Quick Guard, Iron Defense, Body Press, Metal Burst, Counter, Protect, Flare Blitz, Flame Charge, Blaze Kick, Fire Punch, Flamethrower, Will-O-Wisp, Sunny Day, Noble Roar, Retaliate, Reversal, Endure, Helping Hand, Coaching, Close Combat, Brick Break, Bulk Up. Keep thrusting/lance animation identity; slashes legal but secondary. Proposed progression for review: on evolution Smart Strike; Lv16 Protect, 18 Flame Charge, 22 Noble Roar, 26 Slash, 28 Quick Guard, 30 Lunge, 34 Iron Head, 36 Wide Guard, 38 King's Shield, 42 Leaf Blade, 44 Me First, 46 Regal Lunge, 50 Swords Dance, 54 Sacred Sword, 58 Meteor Mash, 62 Flare Blitz, 66 Metal Burst; remaining moves via TM/tutor/relearn as appropriate. Owner specifically requested protection-style and Me First moves; proposed Feint and Crafty Shield as further tutor options. Preserve inherited Charcadet moves; design needs actual engine compatibility and playtest.

**Mega design direction approved in principle:** Add Mega Argentedge and Mega Armarouge to complement existing Mega Ceruledge, not supersede it. Proposed Mega Argentedge Fire/Steel, 90/145/135/75/110/70 in HP/Atk/Def/SpA/SpD/Spe order (625), Filter. Owner-directed Mega art: keep the beloved base silhouette and one-arm lance/one-arm shield, replace white/silver with blackened steel and gunmetal gray, blue accents and flames with metallic gold/golden fire; subtle sharper crown, longer tapered lance and more ornate gold-inlaid shield. First concept rendered and explicitly approved by the owner (black and gold art direction). No native sprite implementation yet. Proposed Mega Armarouge Fire/Psychic, 85/60/125/170/105/80 (625), new Siege Engine ability (30% cannon/pulse boost, exact list and balance pending), golden artillery armor and dual flame cannons. Both proposed Mega stat/ability concepts are pending owner feedback. Armarouge concept artwork remains unfinished. Owner's 2026-12-28 marked-up native sprite direction: retain the original gold/red armor design, enlarge the existing round magical cannon-shaped arm, extend the helmet's two gold ear/horn fins upward/outward (front and back), add blue flame from the marked vent on the upper back between the shoulder sections, and replace all flame plumes with white-core blue-hot flames in Mega form. Source front/back graphics/pokemon/armarouge/front.png and back.png are 64x64; preserve 64x64 pixel-art silhouette and matching front/back detail. Marked concept draft not rendered. Owner explicitly requested Dot-cloud implementation and actual in-game sprites for both Argentedge and Mega Armarouge at 00:23 CT, 2026-12-28, without desktop Codex approvals. Active isolated Dot cloud art/game test workstream; native desktop Codex should not duplicate this feature while it is active. Preserve RC14. Implement source-backed where possible, use exact native emulator screenshots rather than mockups, and record exact stats/ability status and any diagnostic staging. Existing Mega Ceruledge private Build 226 was previously reported compiled and runtime transformation/reversion verified, Fire/Ghost, 165 Attack, 120 Speed, Speed Boost, Ceruledgite sold Lilycove 4F at ₽24,000; recover that exact existing implementation and approved art before new work. Argentedge implementation is now explicitly authorized for a separate native development candidate; base and approved Mega artwork should be used, with proposed ability/stat mechanics reviewed as needed. Mega Armarouge remains design-only while the owner considers it. These designs are not in RC14; preserve RC14 and do not make the new feature a release blocker for the existing candidate. Never invent or reuse overlapping IDs.


### Charcadet forms native V1 proof — 2026-12-28 CT
- Isolated combined native source287-derived development build successfully compiled: ROM SHA-256 `c2259985e999e649e20f3954610dc2968aeff039f1bbac2c393cca776d9ada0b`. Source-backed form IDs 1597 Argentedge, 1598 Mega Argentedge, 1599 Mega Armarouge; new item slots 900 Regal Armor, 901 Argentedgite, 902 Armarougite (moved away from RC14 existing housing keys 886–894); Regal Lunge move 954. These are reserved in this workstream, not released. Do not migrate personal saves to this source-only candidate; RC14 housing and other cumulative source equivalence still incomplete.
- Actual native emulator encounters from explicitly staged Trainer A fixtures demonstrated base Argentedge, Mega Argentedge and Mega Armarouge: real movement/battle, FIGHT→START and Mega transformation confirmation, both new back sprites displayed. Front views displayed via native diagnostic summary. Source 64×64 front/back images are linked. Base Flash Fire and Mega Armarouge Flash Fire are provisional; Mega Argentedge uses Filter. Custom Royal Temper/Siege Engine not implemented; Dex number, full implementation and acquisition checks remain. Private source and native evidence archived; no user saves or ROM published.
- Owner rejected V1 Argentedge art as insufficient relative to approved concept and base Armarouge/Ceruledge; V2 refinement active. Preserve V1, improve crown, royal anatomy, faceted white armor and slim articulations, dynamic lance and iconic shield; compare native 64×64 with existing forms. Mega palette retains black/gold. Do not finalize V1 art.


### V2 / V2.1 qualification and V3 art direction — 2026-12-28 CT
- Native V2 compiled SHA `dc11e1eb6e738026a6ff0e573f7d5c8f4a78a7edffe8f5b3f5db9b3022408048`. Actual item evolution from staged Charcadet (Bag→Regal Armor), actual Mega Argentedge battle transformation, native battle exit/reversion and normal Flash Fire, front/back display passed. V2.1 linked SHA `b635a7811beed2b78f5788256c2d3daa584d18086f98d704cd18c8d97ea3163e` fixed signature name; actual Regal Lunge selected Steel PP8/8, damage/KO/EXP and healing HP100→106 observed. Full PP Max and target-defense-stage acceptance remain open; custom abilities, final Dex and unique item art, cumulative release regression remain open. Private overlay and emulator proof archived, no release ROM or personal save sent.
- Owner's specific next art pass: use the actual regular Ceruledge helmet/head pixels recolored silver/blue to match Argentedge, then blend in Argentedge's crown. This is head-only first pass with V2 body/legs/lance/shield left unchanged; show side-by-side source art at native scale for iterative owner approval before changing further or promoting. No final sprite approval yet. V3 front-only first pass is now authored and shown to the owner: uses original regular Ceruledge helmet pixels recolored into Argentedge's existing indexed palette with V2 crown overlay, 120 changed native pixels and all rows 24–63 unchanged, new source front PNG SHA-256 `482931244b588971971aec0b0de4201f5884c3e0bc8403dcddb270e85aeda2be`. No compile, back sprite or Mega changes; await owner feedback before further passes. V2.1 remains verified and preserved. Owner clarified V4: intact regular Ceruledge helmet and face (recolored silver and blue), mount three existing crown prongs above it with no overlay on face. V4 front-only prototype rendered for comparison; source PNG SHA-256 `2458a46d0fadcf913d7a94bf00f5cea45f030ee438cc36de2a76939c4d78148f`, preserved V2 rows 24–63 and every recolored Ceruledge helmet pixel below crown mount. Await iterative approval, no compile. V5 owner requested a more slender helmet and considered pose as a potential issue. Head/crown layer narrowed from 26 to 22 pixels (nearly 15%); V4 lower-body pixels preserved, front artwork SHA-256 `fc1ed28461178817f36a2838913461bcb07b6cea7d69b4ddb797111f3c38515c`. V5 comparison submitted, no compile; possible next pass a more dynamic shield-led lance stance after feedback. Owner supplied three pixel-art references favoring compact, asymmetrical and dynamic shield-led poses, rejected the stiffness of prior passes. V6 fresh pose concept: silver/blue lancer at three-quarter angle, bent legs, raised shield and lance, flowing blue mantle/plume; converted to original 64×64 16-color source palette for comparison, PNG SHA-256 `c9ad7eccad3898e90c23009c0ea7098e3a97fc1294ec6e721f1e00d80add1715`. Owner explicitly approved V6 regular front at 01:14 CT: 'Yes v6 is perfect.' Keep exact approved PNG SHA unchanged. Matching regular back and black/gold Mega pair rendered into native 64×64 16-color source assets; regular back SHA `c028c57c498bc3957302baf951d33773da891eb1fa97cff3301bf25c4b655dee`, Mega front `80a08b72ed2ca9ca6eae41e29c344c6284bf52309d4cc458c990aa28b11e906d`, Mega back `8bfede1c1f9cd84a687677c58686052675822aa4822378db8dee77432de98cc1`. Front/back + Mega comparison shown for visual approval; artwork source privately archived. Still not compiled into game, no previous version overwritten. Owner liked V6 except anatomically ambiguous rear lance/waist. V6.1 rear-only correction shows continuous raised right shoulder/forearm/gauntlet/lance with negative space from torso, flat upper-body crop eliminating lower armor ambiguity. Both approved front PNGs preserved unchanged. Revised regular rear SHA `cc47c2f4ed552cf91297588e2e8a4a1ca524f1d6a8e97ec08823c296fc797db1`, Mega rear `ad29ab089d4498f794c7feed4460ed1c027a9ba116ea3d216814c938709442b0`; comparison privately delivered, source art privately archived. Owner approved the corrected rear on 2026-12-28 16:04 CT ('Much better'). V6.1 regular and Mega front/back are the accepted art set; stop iterating the silhouette. Native compilation and actual battle display of this exact set remain to be verified. Preserve RC14 and all personal saves; use isolated native source-backed candidate and diagnostic fixtures only.

### Reconciliation log
- 2026-12-27 CT: Initial cross-chat consolidation. Owner-reported League victory and postgame progress incorporated; approved Mega Tyrantrum and Mega Ceruledge recorded; Vs. Seeker scaling and Bitter Blade noted; RC14 and native287 distinguished from GitHub production; native and private QA checkpoints preserved. All existing trackers retained. This is documentation, not a newly compiled or release-qualified build.
