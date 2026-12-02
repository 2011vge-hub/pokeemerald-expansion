# C5 Hale key-item recovery and expedition dispatch
Predecessor bafdf58948270dcaf0d45ec34cb5600c50b772ea (retrieved). Runtime ref neo-emerald/build-26-production-sprint, head not pinned. Source blobs: MauvilleCity/scripts.inc 4d1ca23e1aa8e05b5a535a22611209f73964f4e7; data/scripts/neo_relicrest_progression.inc 18746da41d6c5aa28600a4e1863f9ad5975f3fe9; data/scripts/neo_field_log.inc 5e1aec2eef26c3fe34a2e862725b65526c7a6e05. Authority: Nov 28 world rebuild and existing asset library retrieved in preceding batch. No new canon.

## Native replacement draft (not compiled)
Replace ONLY the initial goto_if_set FLAG_NEO_MAUVILLE_BRIEFED target in Mauville_NeoHale with Mauville_NeoRecoverKit. Append the following labels in the same file. Keep original first-issue path and all existing IDs. Completed briefing is evidence of original stone issue; do not reissue Lucarionite on completed saves (may be held or stored). Partial first issue retains existing bag checks; audit held/storage case separately before altering that path.
~~~asm
Mauville_NeoRecoverKit:
	checkitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, TRUE, Mauville_NeoRecoverRing
	giveitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
Mauville_NeoRecoverRing:
	setflag FLAG_RECEIVED_GO_GOGGLES
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, TRUE, Mauville_NeoHaleFollowUp
	giveitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Mauville_NeoRecoverKitText, MSGBOX_DEFAULT
	goto Mauville_NeoHaleFollowUp
Mauville_NeoRecoverKitText:
	.string "HALE: Your key equipment is\n"
	.string "back in order, RANGER.$"
~~~
No new flags, no mission credit, no reset, no repeated original briefing. Verify common bag-full exit releases lock.

## Expedition reconciliation
Relicrest_Evidence already dispatches to Relicrest_NeoPyramidBrief when FLAG_NEO_MAUVILLE_BRIEFED is set. Existing brief sets FLAG_NEO_PYRAMID_REPORT and FLAG_HIDE_ROUTE_112_TEAM_MAGMA. Existing NeoLog_SummitStatus directs surveyor before report and cable car after report. Do not add another surveyor or reset Sable, crew, evidence, gym, TM, fossil flags. Existing scientist at (12,3), worker (5,6), Sable (18,6), return warp (12,18) to MAP_RELICREST warp 3. No new trainer/party/AI needed. Sable remains TRAINER_NEO_SABLE. No new assets required for recovery; actual desert expedition physical route and survey interaction must be verified independently: current report can be obtained by returning directly to excavation, so do not claim mandatory desert traversal exists. Preserve pre-goggles town access. Proposed next batch: inspect Route111 desert and pyramid map bindings, then select an existing survey interaction on actual desert path without changing prior completion states.

## Machine-readable acceptance fixtures (specified, not executed)
~~~json
[
 {"id":"C5-01","badge":false,"briefed":false,"expect":"wait; no items"},
 {"id":"C5-02","badge":true,"briefed":false,"expect":"original three-item issuance"},
 {"id":"C5-03","badge":true,"briefed":true,"missing":["ITEM_GO_GOGGLES"],"expect":"restore goggles and received flag; field log"},
 {"id":"C5-04","badge":true,"briefed":true,"missing":["ITEM_MEGA_RING"],"expect":"restore ring; field log"},
 {"id":"C5-05","badge":true,"briefed":true,"stone":"held_or_pc","expect":"no stone issued"},
 {"id":"C5-06","badge":true,"briefed":true,"bag_full":true,"expect":"safe exit; retry after space; no flag reset"},
 {"id":"C5-07","badge":true,"briefed":true,"pyramid_report":true,"expect":"current field log; no mission replay"},
 {"id":"C5-08","badge":false,"clearance":true,"goggles":false,"expect":"Relicrest reachable; actual desert blocked"},
 {"id":"C5-09","badge":true,"briefed":true,"pyramid_report":false,"expect":"surveyor sets existing report; log points to cable car"},
 {"id":"C5-10","save":"Build25 battery","expect":"preserve badges, fossil revival, trainer defeats, inventory and mission credit"}
]
~~~
Integration gate: compare current source blob before applying, compile and test fresh and imported saves. No runtime edits or emulator claims in this package.
