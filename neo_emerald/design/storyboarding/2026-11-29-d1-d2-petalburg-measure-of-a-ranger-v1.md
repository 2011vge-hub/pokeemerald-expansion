# D1–D2 — The Measure of a Ranger
2026-11-29. Narrative-only, uncompiled. Preview a7322057f0f5b6c4323f6f98a69ae90417486c18; story parent 7a59adff6b976f2a6e6c9022f939ec862680f1f0. No Build26 branch returned by search. Follows C1–C3 (blob 53c52ced) and campaign expansion 51250b9f; world rebuild e1f84182 and continuity 01357f60. Approved Wally roster and rewards below; staging and flags proposed.

## Source anchors
- data/maps/PetalburgCity/map.json af8d2595: MAP_PETALBURG_CITY, Gym warp (15,8), Center (20,16), Mart (25,12), Wally house (7,5). Existing LOCALID_PETALBURG_WALLY and LOCALID_PETALBURG_WALLYS_DAD overlap (15,10), both legacy hidden objects with script 0x0. Keep hidden; do not unhide both. LOCALID_GYM_BOY uses PetalburgCity_EventScript_NeoGymNotice. City coord_events empty. Existing family interaction PetalburgCity_EventScript_NeoWallyFamily; city scripts 3e03dfe1. Update notice dynamically; preserve family and services.
- data/maps/Route102/map.json 41ea7d5f: west connection to Petalburg, east Oldale, no coord events; scripts 6131ef9e contain legacy Wally tutorial text. Route102 is a candidate rescue approach, not a verified mandatory route. Prefer existing accessible west approach via Rusturf/Rustboro/Woods/Route104 if actual gear and route audit permits; place mandatory rescue at Petalburg city edge or public park accessible from either approach. No forced teleport, no Strength requirement before reward. Exact new coordinates pending collision audit.
- data/maps/PetalburgCity_Gym/map.json 08cfae9e: LOCALID_PETALBURG_GYM_NORMAN at (4,107), graphics OBJ_EVENT_GFX_WALLY, script PetalburgCity_Gym_EventScript_NeoWally. Preserve local ID and TRAINER_NORMAN_1 compatibility; verify actual adult graphics before use, not merely symbol name. Hidden child Wally at (4,111) stays hidden. Gym scripts 3f27e013: existing NeoWally checks badges01–05 then battles TRAINER_NORMAN_1, sets FLAG_BADGE06_GET and FLAG_DEFEATED_PETALBURG_GYM, awards ITEM_TM_CALM_MIND with FLAG_NEO_RECEIVED_TM_CALM_MIND and bag-full retry. Add D certification gate before battle only, retain existing badge6 branch first. Existing postbattle text sends player straight to Dewford: replace next objective with ruined Littleroot after reward. Audit actual Strength gear symbol and delivery; do not substitute HM or set unrelated legacy flags. Legacy Norman tutorial, rematch, family and door scripts remain in file; inspect reachable references, preserve door traversal and suppress child/father dialogue, never fake trainer victories to open doors.

## D1 staging and triggers
After C3 badge5, Hale assessment per existing rank system. Report to Petalburg relief contact (reuse notice NPC for directions; proposed new relief worker in park). Early visitors may heal/shop and hear relief notice but cannot activate mission. Accept D assignment once. A fallen branch blocks a footpath to a stranded child and partner Pokemon; use owned Cutter on a valid small obstruction, not Strength boulder. Alternative safe pedestrian path if Cutter absent, with Field Log directing recovery of legitimate Cutter. Player clears access, rival escorts child, player checks Pokemon and reunites family. A Null courier attempts to remove a sealed relay case left near damaged corridor; battle mandatory per proposed campaign encounter if no newer approved replacement. Evidence is unauthorized equipment transit, not proof of Norman's fate or May's involvement. No Hale/Vex meeting. Courier withdraws after loss; case recovered via independent interaction, report to Wally. Do not require capture or consume party slots. Optional trainer/park history visit separate.

Proposed labels (allocate only after symbol audit): NeoD_Brief, NeoD_ClearPath, NeoD_Rescue, NeoD_Courier, NeoD_Case, NeoD_Report, NeoD_FieldLog. Symbolic persistent states D_ACTIVE, D_PATH_CLEAR, D_FAMILY_SAFE, D_COURIER_WIN, D_CASE_RECOVERED, D_CERTIFIED, D_STRENGTH_DELIVERED. No numeric allocations. Reconstruct objects on load; never hide courier before win, never require repeating rescue after loss. Courier battle Zoroark48/Skarmory49/Absol50 from campaign proposal; use existing safe trainer slot only after audit, AI competent, no forced double battle. Rival variants use approved native purple Nessa/blue Vern assets; exact IDs unresolved.

## Native text draft (.inc syntax, not compiled)
    NeoD_Text_Brief:
        .string "A family is stranded near town.\p"
        .string "The footpath is blocked.\n"
        .string "Can you help us reach them?$"
    NeoD_Text_Nessa:
        .string "I'll take them to the park.\p"
        .string "Make sure their POKéMON\n"
        .string "can follow us safely.$"
    NeoD_Text_Vern:
        .string "The path is clear now.\p"
        .string "I'll escort the family.\n"
        .string "Check on their POKéMON.$"
    NeoD_Text_Child:
        .string "My POKéMON was scared.\p"
        .string "Thank you for coming back\n"
        .string "for both of us!$"
    NeoD_Text_Courier:
        .string "That case is not yours.\p"
        .string "Stand aside, RANGER.$"
    NeoD_Text_CourierDefeat:
        .string "The case isn't worth this.$"
    NeoD_Text_Case:
        .string "The seal matches a code\n"
        .string "from the MAUVILLE records.$"
    NeoD_Text_WallyReport:
        .string "Everyone is safe? Thank you.\p"
        .string "NORMAN helped me when I was\n"
        .string "a young TRAINER.\p"
        .string "He taught me that strength\n"
        .string "isn't something you wait to feel.\p"
        .string "You discover it when someone\n"
        .string "needs you.\p"
        .string "I'd like to see that strength\n"
        .string "in a battle. Come to my GYM.$"
    NeoD_Text_WallyWait:
        .string "The relief work comes first.\p"
        .string "Please check with our workers\n"
        .string "near the park.$"
    NeoD_Text_WallyAfter:
        .string "You fought with compassion.\p"
        .string "Take this field upgrade.\n"
        .string "It will help move heavy debris.\p"
        .string "The old road to LITTLEROOT\n"
        .string "needs a RANGER's attention.$"
    NeoD_Text_Legacy:
        .string "NORMAN taught many TRAINERS.\p"
        .string "We still hope for news of him.$"

## D2 reward and reentry contract
Approved Wally: Roserade48, Azumarill49, Magnezone50, Garchomp51, Gardevoir52, Mega Gallade53. Retain approved abilities/moves/AI; verify Galladite and Mega permission. Balance Badge, Calm Mind, Strength gear and eligibility for Dewford. No extra rank or prize specification invented. Existing badge6 save bypasses certification and battle; independently recover missing gear/TM without replaying prize. Do not infer mission evidence from badge; optional recovery remains possible. Gate new Littleroot mission on badge6 and actual gear capability, not on TM delivery. Field Log priority: C pending → Hale assessment → Petalburg relief contact → clear path → reunite family → confront courier → inspect case → report Wally → challenge Gym → collect pending gear/TM → ruined Littleroot. Dewford seventh eligibility remains six badges; no mandatory early Mt Pyre. Do not reveal Norman death, May identity, or embedded admin identities.

## Acceptance fixture
~~~json
{"scene":"D1_D2","status":"uncompiled","cases":[{"given":"badge2 old save","expect":"no D mission or Wally battle"},{"given":"badge5 and assessment complete","expect":"reachable Petalburg relief contact without Strength"},{"given":"enter city from either side","expect":"same mission state"},{"given":"lose courier after rescue","expect":"family safe, courier retry"},{"given":"reload after courier win","expect":"case available without rematch"},{"given":"five badges without certification","expect":"Gym battle blocked, exit usable"},{"given":"Wally win with full bag","expect":"badge once, Calm Mind and gear independently recoverable"},{"given":"import badge6 save","expect":"no repeat battle, missing rewards recoverable"},{"given":"all D rewards complete","expect":"Littleroot objective and actual Strength capability"},{"given":"both rival variants","expect":"correct art and no vanilla tutorial"},{"given":"visit Dewford with five badges","expect":"Brawly locked"},{"given":"visit Dewford with six badges","expect":"Brawly eligible, no premature B6 cave unlock"}]}
~~~

Development owns route/gear audit, persistent flags, trainer party, actual script integration and compile/test. Environment owns garden city relief park, small Cutter obstruction, safe family staging, sealed relay case, adult Wally native sprite and optional Norman legacy room; no concept-only implementation claims. Next E1 ruined Littleroot archive, future scope only; do not block Build26 release on E1.
