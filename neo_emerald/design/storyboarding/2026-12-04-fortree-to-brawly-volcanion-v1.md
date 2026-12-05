# Build 27.3 — Fortree to Brawly / Volcanion event continuity
Date: 2026-12-04. Production script anchor: a28358c5632fd609acee7fac7b859217ceefd541.

## Authority and release boundaries
User-approved on Dec 4: Wallace receives Brendan's League attack call during the Mossdeep debrief; all three weather deities survive injured; three unidentified extraordinarily powerful Null agents lead the attack, then retreat after securing blood. Keep their names and Vex's relation to Hale unrevealed. Vex has Giratina; forme, moves, held item, level and other roster members are not fixed by this decision. Hale authorizes Strength, Surf and Fly after debrief; Ranger Nav Fly is party-independent and uses previously visited eligible destinations. Contextual abilities do not consume party move slots. Next player release ends after Brawly (badge seven); do not rush Coral or the full postgame into it. Final May battle and Lv100 Arceus capture remain postgame. Briney retires at age 104 after Brawly, directs Ranger to Coral at Pacifidlog, later grants Waterfall and Flash after Coral independently of optional Briney battle. Neo Aqua maritime chapter between badges seven and eight is next-release scope; proposed details below are not approved roster/asset changes.

## Event sequence and dependencies
| ID (design only, not allocated numeric flags) | Location | Entry requirement | Completion / handoff |
|---|---|---|---|
| C14 | Mossdeep HQ 2F | Birch rescued | Existing debrief flag and one mission credit; new call; gear authorization; Mt. Pyre assignment |
| C15 | Mt. Pyre summit | Debrief | Phoebe's defeated agents disclose Bell at Sky Pillar; existing investigation flag |
| C16 | Sky Pillar floors and summit | Debrief + C15 | Earn faction battles, summit confrontation, May departs with Bell; return to Mt. Pyre |
| C17 | Mt. Pyre summit return | C16 | Preliminary ritual crisis, Vesta/Caspian doubles, Volcanion clue, Hale orders remaining badges; no Arceus capture |
| C18 | Dewford underground Gym | Existing six badges and incident qualification (proposed new story gate; ensure retreat/old-save compatibility) | Earn seventh badge; Briney farewell |
| C19 | Southern seas / Pacifidlog | Badge seven, contextual Surf | Neo Aqua maritime mission and Coral's badge eight (next release) |
| C20 | Briney's cottage | Badge eight | One-time Waterfall and Flash; optional separate Briney challenge |
| P-VOL | Route 120 Scorched Slab sealed geothermal chamber | Postgame; empty Water Bell in Ranger custody; Vesta/Caspian expedition readiness | Volcanion cinematic and evacuation, optional battle/capture only after explicit outcome decision |

Do not allocate trainer IDs or save bits from this table. Audit existing IDs/flags before implementation. Do not make story flags set merely by approaching a tile or losing a battle. Do not require optional Stan, Winona, Briney or Volcanion battles for mandatory progression. Preserve all 205 tracker rows, approved existing rosters, NPCs, warps, save migration, retreat, and current sealed Fortree production gate.

## C14 native dialogue already committed
See data/maps/MossdeepCity_RangerBase_2F/scripts.inc (a28358c). Keep approved exchange verbatim apart from GBA pagination/capitalization. Wallace reassures Steven, receives Brendan's call, hears about the League assault and three unidentified attackers, requests meeting in Mossdeep. Birch infers blood collection, Steven asks what is missing, Birch identifies Water Bell and urgently directs attention to Phoebe. Existing scene still grants exactly one mission credit and uses original completion flag. Retest both genders, fresh and legacy saves, cancellation/whiteout assumptions, scene cleanup. The actual gear mechanics, visual phone poses and turn-to-Birch blocking are not implemented by this text-only patch.

Proposed Hale closing:
HALE: RANGER, this is now a regional emergency. I'm authorizing STRENGTH, SURF and FLY on your gear.
HALE: Use your RANGER NAV to select a destination. Your POKéMON don't need to learn a field move.
HALE: Head for MT. PYRE. WALLACE and STEVEN will coordinate with BRENDAN here.
Only show this once working context-sensitive Strength/Surf and Nav Fly are implemented, with safe cancel and destination gates. Legacy completed-debrief saves derive eligibility from the existing completion flag; do not replay mission credit.

## C15–C17: draft event script and staging
C15 already exists as explicit Phoebe interaction and earned disclosure. Keep two defeated undercover agents, not newly invented named commanders. Phoebe identifies Sky Pillar. No additional mission credit or replayed revelation on subsequent talk.

C16 proposed floor identity: 1F opposing faction scouts; 2F coordinated doubles; 3F historic murals and route relief; 4F Null elite resistance; 5F final blocking challenge; summit May and three admins. Preserve clean floor geometry and safe reciprocal stairs. Distinguish actual opponent victories from observing NPC combat. No final May battle here. Do not imply an additional wild Rayquaza, because Brendan owns Rayquaza.
MAY: Tell me, RANGER. How many people have you rescued since joining us?
MAY: And how many more will need rescuing tomorrow? Next year?
MAY: You treat the symptoms. I intend to cure the disease.
MAY: One day, you'll understand why I had to do this.
[May and administrators depart with Water Bell for Mt. Pyre; no capture, no binding, no battle victory credit. Proposed cinematic staging. Summit Bell placement and removal require native metatiles/object state, not merely dialogue.]
RANGER NAV: Return to MT. PYRE. PHOEBE may be in danger.

C17 proposed event structure: player finds Phoebe defeated; stronger Null forces defend approach. Vesta and Caspian are present, exhausted from fighting Null. Retain the previously discussed double battle (Vesta: Ceruledge, Mega Camerupt; Caspian: Dhelmise, Mega Sharpedo; audit approved party data and multi-Mega legality before allocation). Don't fabricate earned battle outcomes. Bell resonance occurs only as proposed refinement, not established cause of every environmental incident. No successful Arceus binding here; exact reason ritual is interrupted and who leaves with Bell remain unresolved and must be reconciled before coding final scene.
VESTA: You think we came here for ARCEUS? No. That was never our goal.
CASPIAN: There's something beneath ROUTE 120. Beneath SCORCHED SLAB.
VESTA: The ancient chamber is sealed. The carving at its entrance matches the WATER BELL.
CASPIAN: The empty BELL is the key. We need it if we're ever going to reach VOLCANION.
VESTA: It has been shaping these waters for longer than anyone realizes.
CASPIAN: This isn't over, RANGER. But we're in no condition to go after it now.
HALE (RANGER NAV): Return to your field qualification. You still have two badges to earn.
These lines are a draft consistent with earlier Scorched Slab concept, not a new claim that every disaster was caused by Volcanion. Keep ancient original / other-region fragment concept as writer-facing prior design; don't add unrelated legendary lore.

## P-VOL: postgame cinematic event script (draft, not runtime)
Location: beneath Scorched Slab, Route 120. Ancient sealed hydrothermal chamber, basalt, boiling pools, steam vents, circular recess for the empty Water Bell. Earlier Mt. Chimney research is foreshadowing; Mt. Pyre reveals purpose; first physical appearance later, not before seventh/eighth badge. Do not spawn Volcanion at Mt. Pyre, Seafloor Cavern or a second random location.

1. Approach: check postgame, earned Bell custody and empty state; before eligibility the recess remains inert and no encounter is awarded. Vesta and Caspian accompany Ranger once authorized. No one permanently loses Bell or is stranded on decline.
VESTA: The temperatures are rising. The vents are still active.
CASPIAN: The tides outside are changing with every pulse. Whatever is down here, it's awake.
VESTA: This is the carving. The WATER BELL fits here.
[Prompt to place empty Bell; No leaves state unchanged. Yes opens chamber only after valid requirements; persist open state after animation.]
2. Entrance: controlled steam sound, short screen shake, stone opening, clear safe path back.
CASPIAN: So that's what's been hiding beneath HOENN all this time...
VESTA: VOLCANION.
[Volcanion emerges. Factions disagree about containment. Pressure builds; no implication the creature is malicious.]
VESTA: We have to regulate the pressure before the chamber ruptures!
CASPIAN: Forget the equipment! Get everyone out!
3. Evacuation: actual reachable route and interactions, no timer death/softlock. Vesta and Caspian cooperate. Ranger clears escape route. Record completion only after safety conditions. Allow retreat/save/reload and retry.
CASPIAN: I spent years thinking the sea was the answer to everything.
VESTA: And I thought the land was. Look at this place. Neither of us can control it alone.
4. Encounter: after evacuation, Volcanion can be approached for a battle if final battle/capture design is approved; no ownership, permanent disappearance, catch requirement or forced defeat until decided. Return path, Bell custody, loss, run, capture and retry policy must be established and tested.
5. Aftermath: acknowledge cooperation without falsely absolving faction crimes or asserting that capturing Volcanion reverses Hoenn's geography. Exact capture/reward and Bell custody after event are open decisions.

## Acceptance
Native playthrough: Fortree -> rescue -> expanded HQ debrief -> gear usage -> Mt. Pyre -> Sky Pillar -> return crisis -> Dewford -> badge seven, with private natural save and independent loss/retreat/legacy tests. No public ROM until CI and earned route qualification; no private save committed. Volcanion cinematic/map/encounter is a separate postgame work package. Keep a source-vs-runtime evidence ledger and update both trackers.