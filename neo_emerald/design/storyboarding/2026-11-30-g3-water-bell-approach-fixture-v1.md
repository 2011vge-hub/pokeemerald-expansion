# G3 — The Water Bell: approach and memorial protection
Status: proposed integration fixture, not compiled. Follows G2 (d9c3d06544a9074277eb113b2451890ddab9ead7). G3 here is a local scene label, not the League G3 in encounter expansion. Build26 remains through Wally.
Authority: late-campaign override, encounter expansion G2, legendary cinematic handoff A01–A05. Birch already identified May; no repeat reveal. Phoebe caretaker; no invented acquisition method, duration, resurrection, casualty or outcome. Hale/Vex meet only in subsequent climax.
Candidate runtime source (build-26-production-sprint; ancestry not verified): data/maps/MtPyre_Summit/scripts.inc blob 3366848341ab07ab0f6a90f8d768ebc6d1ffb31e; map.json blob 798a3eeb98e1500f4cdba6ccc5622c18b1a665c2. Six legacy coord triggers at x22–24 y7/9 use VAR_MT_PYRE_STATE 0/2; detach from reachable map, not reset imported state. Transition calls SetArchieMaxiePositions; isolate. TeamAquaExits grants ITEM_MAGMA_EMBLEM and sets FLAG_RECEIVED_RED_OR_BLUE_ORB, FLAG_HIDE_JAGGED_PASS_MAGMA_GUARD; prevent execution. OldMan/OldLady dialogue uses legacy awakening flags; replace public interactions without modifying flags. Existing three exit warps x22–24 y31 to exterior warp 1 and Zinc/Rare Candy hidden items remain. Preserve object IDs; audit visibility and all callers before repurposing. Collision not verified. Asset library is specification, not runtime proof.
## Binding contract
All FLAG_NEO_G3_* and trainer/object bindings below are proposed, unallocated. G2_REPORTED is prior draft symbol. Require badge08 plus G2 report for mission, but allow early memorial visits and exits. Two independent objectives: guide visitors to safe exit (interaction only after safe route verified), inspect disturbed memorial equipment. Guard battle after both; proposed Null guard Spiritomb 78, Drapion 79, Corviknight 79, standard smart AI if verified; no leader roster change. Use audited trainerbattle_single callback and set GUARD_WIN only on victory; on loss no mission reset. Guard object visibility reconstructed on load, never blocks exit. Report unlocks climax staging only; no automatic ritual, item or League unlock. No forced movement until geometry validated.
## Native event draft
~~~asm
NeoG3_Phoebe::
    lock
    faceplayer
    goto_if_unset FLAG_BADGE08_GET, NeoG3_Early
    goto_if_unset FLAG_NEO_G2_REPORTED, NeoG3_Early
    goto_if_set FLAG_NEO_G3_ACCEPTED, NeoG3_LogLocked
    setflag FLAG_NEO_G3_ACCEPTED
    msgbox NeoG3_Text_Brief, MSGBOX_DEFAULT
    release
    end
NeoG3_Early:
    msgbox NeoG3_Text_Early, MSGBOX_DEFAULT
    release
    end
NeoG3_Visitors::
    lock
    goto_if_unset FLAG_NEO_G3_ACCEPTED, NeoG3_Early
    setflag FLAG_NEO_G3_VISITORS_SAFE
    msgbox NeoG3_Text_Safe, MSGBOX_DEFAULT
    release
    end
NeoG3_Memorial::
    lock
    goto_if_unset FLAG_NEO_G3_ACCEPTED, NeoG3_Early
    setflag FLAG_NEO_G3_MEMORIAL
    msgbox NeoG3_Text_Memorial, MSGBOX_DEFAULT
    release
    end
NeoG3_Report::
    lock
    goto_if_unset FLAG_NEO_G3_ACCEPTED, NeoG3_Early
    goto_if_unset FLAG_NEO_G3_VISITORS_SAFE, NeoG3_LogLocked
    goto_if_unset FLAG_NEO_G3_MEMORIAL, NeoG3_LogLocked
    goto_if_unset FLAG_NEO_G3_GUARD_WIN, NeoG3_LogLocked
    goto_if_set FLAG_NEO_G3_REPORTED, NeoG3_LogLocked
    setflag FLAG_NEO_G3_REPORTED
    msgbox NeoG3_Text_Report, MSGBOX_DEFAULT
    release
    end
NeoG3_FieldLog::
    lock
NeoG3_LogLocked:
    goto_if_unset FLAG_NEO_G3_ACCEPTED, NeoG3_Early
    goto_if_unset FLAG_NEO_G3_VISITORS_SAFE, NeoG3_LogVisitors
    goto_if_unset FLAG_NEO_G3_MEMORIAL, NeoG3_LogMemorial
    goto_if_unset FLAG_NEO_G3_GUARD_WIN, NeoG3_LogGuard
    goto_if_unset FLAG_NEO_G3_REPORTED, NeoG3_LogReport
    msgbox NeoG3_Text_Next, MSGBOX_DEFAULT
    release
    end
NeoG3_LogVisitors:
    msgbox NeoG3_Text_LogVisitors, MSGBOX_DEFAULT
    release
    end
NeoG3_LogMemorial:
    msgbox NeoG3_Text_LogMemorial, MSGBOX_DEFAULT
    release
    end
NeoG3_LogGuard:
    msgbox NeoG3_Text_LogGuard, MSGBOX_DEFAULT
    release
    end
NeoG3_LogReport:
    msgbox NeoG3_Text_LogReport, MSGBOX_DEFAULT
    release
    end
NeoG3_Text_Early:
    .string "Please respect the memorials.$"
NeoG3_Text_Brief:
    .string "PHOEBE: Visitors are still here.\p"
    .string "Help them reach the safe path.\p"
    .string "Then inspect the memorial.$"
NeoG3_Text_Safe:
    .string "The visitors are safe.$"
NeoG3_Text_Memorial:
    .string "Equipment surrounds the shrine.\n"
    .string "It matches the annex records.$"
NeoG3_Text_Report:
    .string "PHOEBE: We remember the lost.\p"
    .string "That does not mean we must\n"
    .string "erase the lives we have now.\p"
    .string "Go carefully. I'll stay here.$"
NeoG3_Text_LogVisitors:
    .string "Guide visitors to safety.$"
NeoG3_Text_LogMemorial:
    .string "Inspect the memorial equipment.$"
NeoG3_Text_LogGuard:
    .string "Secure the summit approach.$"
NeoG3_Text_LogReport:
    .string "Report to PHOEBE.$"
NeoG3_Text_Next:
    .string "Investigate the summit shrine.$"
~~~
Guard binding must check accepted, both objectives, and not GUARD_WIN before native battle; callback sets GUARD_WIN then releases. Visitor interaction is a completion hook, not proof of physical escort; bind only after validated safe path. No numeric allocations.
## Cinematic dependency handoff
A01 Bell idle/steam, A02 halo/light, A03 Arceus sprite plus aura, A04 battle background, A05 memorial/sky cleanup. Keep all hidden in this approach; no global weather changes. Next scene stages distinct Hale/Vex objects, May battle, then ritual and separate Arceus encounter; finite control, no outcome fixed. Static fallback and restrained effects required.
## Acceptance fixture (not executed)
~~~json
{"scene":"G3-approach","tests":[{"id":"01","given":"badge7","expect":"early dialogue; exits open"},{"id":"02","given":"badge8 without G2","expect":"no mission"},{"id":"03","given":"badge8 and G2","expect":"accepted once"},{"id":"04","given":"memorial first","expect":"visitor objective remains"},{"id":"05","given":"visitors first","expect":"memorial objective remains"},{"id":"06","given":"one objective","expect":"guard unavailable"},{"id":"07","given":"guard loss","expect":"retry; objectives retained"},{"id":"08","given":"guard win then reload","expect":"guard cleared; report available"},{"id":"09","given":"report twice","expect":"no duplicate reward"},{"id":"10","given":"legacy Mt Pyre state 0","expect":"no Aqua trigger or emblem"},{"id":"11","given":"legacy state 2","expect":"no Archie/Maxie return"},{"id":"12","given":"early or late visit","expect":"three exits and hidden items preserved"},{"id":"13","given":"field log repeat","expect":"no flag mutation"},{"id":"14","given":"G3 reported","expect":"climax lead only; no Arceus or League unlock"},{"id":"15","given":"imported Build25 save","expect":"no flag reset or ID changes"}]}
~~~
Next: G4 brothers confrontation and May battle staging; keep ritual separate. No runtime edits or tests claimed.
