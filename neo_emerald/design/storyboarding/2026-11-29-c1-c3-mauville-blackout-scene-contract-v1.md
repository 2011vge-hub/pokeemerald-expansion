# C1–C3 — The Blackout Protocol: integration contract v1
2026-11-29. Narrative-only, uncompiled. Preview a7322057f0f5b6c4323f6f98a69ae90417486c18; story parent 901d20e574818dc1524b0ac486782a6ad42d0ae3. No build-26 branch returned by search. Follows B1–B2 cargo contract f311267a and campaign expansion 51250b9f; continuity 01357f60 and Hale/Vex override 97c6b216. Approved Wattson active, badge five, Wally next, ruined Littleroot after Wally. Detailed staging below proposed.

## Source anchors and conflict resolution
- MAP_MAUVILLE_CITY map.json 870a73b0: Wattson object at (29,9), elevation 3, OBJ_EVENT_GFX_WATTSON, MauvilleCity_EventScript_Wattson; Gym door (8,5), Center (22,5), Mart (23,14), bike shop (35,5). Preserve warps and services. Legacy child Wally and uncle at (8,6)/(9,6), LOCALID_MAUVILLE_WALLY and LOCALID_MAUVILLE_WALLYS_UNCLE; suppress their original battle/Scott chain on Neo campaign, including transition scripts, without granting fake victory.
- City scripts 9774ca0c: existing Mauville_NeoGridWait/Offer/Assigned/Report explicitly post-badge5, FLAG_NEO_GRID_ASSIGNED, FLAG_NEO_GRID_REPORTED, NeoOffice_MissionCredit. KEEP this as separate post-badge diagnostic mission. Do not move its credit earlier or set its flags to simulate rescue. Audit the existing Wattson dispatch and survey contact before inserting new labels.
- MAP_NEW_MAUVILLE_ENTRANCE map 7b82c298: exit (4,6) to Route110 warp0; interior door (4,1) to inside warp0; trigger (4,2) VAR_NEW_MAUVILLE_STATE=0. Entrance scripts 3b039538 check ITEM_BASEMENT_KEY. Route110 approach must be audited for actual pre-badge access: if water traversal unavailable, provide temporary escorted round-trip via existing entrance, not a permanent Surf unlock.
- MAP_NEW_MAUVILLE_INSIDE map 3f98c28f: return (32,33) to entrance warp1; red switch trigger (33,6), VAR_NEW_MAUVILLE_STATE=1. Existing blue/green controls at (30,38)/(18,36) and other tiles are transient barrier puzzle controls, NOT persistent substations. Do not overwrite them. Proposed substations and relay NPC placements require collision/warp audit and environment handoff; no invented coordinates.
- Inside scripts f7b911d5: NewMauville_Inside_EventScript_RedButton calls NewMauville_NeoDiagnostic if GRID_ASSIGNED else NeoLegacyStop; sets VAR_NEW_MAUVILLE_STATE=2. Insert explicit C2 routing before legacy path. Keep post-badge diagnostic available via interaction independent of old red trigger state; do not reset legacy generator state or item/Voltorb flags. Pre-badge stabilization and post-badge isolation are distinct operations.
- Gym scripts a63cc407: MauvilleCity_Gym_EventScript_Wattson already checks BADGE01–04, uses TRAINER_WATTSON_1, sets FLAG_DEFEATED_MAUVILLE_GYM and FLAG_BADGE05_GET; Thunderbolt retry uses FLAG_NEO_RECEIVED_TM_THUNDERBOLT. Add blackout certification guard for first challenge only; preserve existing victories, rematches and TM retry. Audit legacy Petalburg state increment and Scott flags; do not let those bypass D mission.

## C1 briefing and access
After B2 certification and badge4, Wattson examines Slateport record. Early transit/post-Cayton equipment handoff remain separate and cannot start C1. Accept assignment, authorize temporary safe access. If key already owned reuse; if delivery fails keep retry. Hale assessment conveyed by radio or prior briefing, Hale absent from C2 Vex scene. Existing post-badge survey NPC remains available later.

## C2 event ordering
Symbolic labels/flags below are proposed, not allocated constants. NeoC1_Brief -> C_ACTIVE; NeoC1_Access -> C_ACCESS; NeoC2_SubstationA/B -> independent C_A/C_B after respective local technician confirmation; NeoC2_Rescue -> C_CREW_SAFE after both confirmations. Rival assists evacuation; no partner battle dependency. Scout blocks offline relay, then officer; use separate trainer victory flags (resolve existing IDs first). Scout Rotom42/Klang43/Houndoom43; officer Corviknight44/Magneton44/Absol45, proposed campaign parties. Standard competent trainer AI, no mandatory Mega. On loss preserve rescue and station flags; return through safe entrance, no repeat defeated trainer. Vex brief appearance after officer win; no Hale on map, no family/May reveal, no final Vex battle. Recover duplicate shipping code and unauthorized Ranger-format credentials; not proof of any named Ranger. Vex orders withdrawal before further worker risk. Central control stabilization requires both stations, crew safe, both wins and evidence. Set C_STABLE once, reconstruct lights and NPC placement on load. Report to Wattson -> C_CERTIFIED. Do not claim all outages caused by Null.

## Native text draft (labels proposed)
```asm
NeoC1_Text_Wattson:
    .string "Ah! You're the RANGER!\\p"
    .string "STERN sent you, didn't he?\\p"
    .string "These records show a load\\n"
    .string "our grid wasn't built to carry.\\p"
    .string "Two substations are offline.\\n"
    .string "Get my technicians out safely.$"
NeoC1_Text_Early:
    .string "The GYM? Oh, yes, the GYM!\\p"
    .string "Come back when your assignment\\n"
    .string "brings you here, RANGER.$"
NeoC2_Text_Tech:
    .string "The relay is isolated.\\n"
    .string "I can reach the exit now!$"
NeoC2_Text_Nessa:
    .string "I'll get them out of here.\\n"
    .string "You keep the route clear!$"
NeoC2_Text_Vern:
    .string "Both stations are isolated.\\n"
    .string "I'll guide the crew outside.$"
NeoC2_Text_Scout:
    .string "This relay is under our control.\\n"
    .string "Turn around, RANGER.$"
NeoC2_Text_Officer:
    .string "You have no idea what is at stake.\\p"
    .string "Those records cannot leave.$"
NeoC2_Text_Vex:
    .string "Leave the equipment.\\n"
    .string "The workers come first.\\p"
    .string "Secure the exit. Withdraw.$"
NeoC2_Text_Evidence:
    .string "The shipment code matches.\\p"
    .string "The access record uses a format\\n"
    .string "issued to RANGERS.\\p"
    .string "The operator is unidentified.$"
NeoC3_Text_Ready:
    .string "Lights are back on! Ha ha!\\p"
    .string "Now, where did I put my BADGE?\\p"
    .string "Never mind. I remember how\\n"
    .string "to battle! Come to my GYM!$"
NeoC3_Text_After:
    .string "You earned that victory!\\p"
    .string "Take the diagnostic module.\\n"
    .string "We'll study the old grid later.\\p"
    .string "Report to HALE for assessment.\\n"
    .string "PETALBURG needs a RANGER.$"
```
Text width must be checked in engine; no compile claimed.

## C3 Gym and reward
Approved TRAINER_WATTSON_1 target: Electrode42, Magnezone43, Ampharos44, Rotom-Wash45, Electivire46, Mega Manectric48. Preserve approved moves/AI and verify Mega authorization. Dynamo Badge, Thunderbolt, 9600 prize, diagnostic module, Rank4 Specialist eligibility; Hale administers assessment/promotion, not automatic rank. Module actual item/flag unresolved; do not invent numeric constant. Manectite postgame rematch only. Independently retry TM/module, never repeat badge or prize. Existing badge5 saves skip first challenge and preserve prior rewards; missing C evidence can be recovered without revoking badge. Post-badge grid diagnostic remains available, not mandatory before Wally unless existing approved progression explicitly requires it.

## Field Log priority
Before badge4: existing B objective. Before C_ACTIVE: report to Wattson. Before access: obtain authorization. Missing A/B: name missing substation. Before crew safe: escort technicians. Before scout/officer wins: clear relay. Before evidence: inspect records. Before stable: restore controls. Before certified: report to Wattson. Before badge5: challenge Wattson. Pending rewards: collect them. Rank assessment pending: report to Hale. Then Petalburg field mission. Repeatable state-derived text, no one-shot dependency.

## Acceptance fixture
```json
{"scene":"C1_C3","status":"uncompiled","cases":[{"given":"badge2 Hale visit","expect":"no blackout or Wattson challenge"},{"given":"badge4 B2 complete","expect":"briefing and safe access without badge5 or Surf"},{"given":"station B then A","expect":"same rescue unlock"},{"given":"lose officer","expect":"stations and crew persist"},{"given":"reload after evidence","expect":"central stabilization available"},{"given":"red switch before C prerequisites","expect":"no legacy completion or certification"},{"given":"badge5 old save","expect":"victory retained and diagnostic available"},{"given":"full bag after Wattson","expect":"badge and prize once, TM/module retry"},{"given":"postbadge diagnostic","expect":"existing grid credit once, no C reset"},{"given":"C3 complete","expect":"Petalburg objective, no child Wally or Scott cutscene"}]}
```
Development owns flag allocation, route access, trainer parties, save compatibility, script integration and compile/test. Environment owns two distinct station props, technician staging, safe relay arena, lights states and approved Vex/Null/rival/Wattson native art (exact new graphics IDs unresolved). Do not show legendary cinematics here. Next D1–D2 Petalburg corridor rescue and adult Wally; no mandatory Littleroot before badge6.
