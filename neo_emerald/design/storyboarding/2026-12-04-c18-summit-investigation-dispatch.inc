@ C18 candidate, NOT compiled. Do not include until unresolved bindings resolve.
@ C17 immutable predecessor f6f73c29e1e202c3fdd575f684ca86cddb0629ac
@ Runtime source: neo-emerald/build-26-production-sprint (head unpinned)
@ flags.h ccdebd4fdbbc9b3996263ea70d6c51f72f5e1606 lines 702-712:
@ 0x286..0x28F explicitly unused in header only; NOT allocated here.
@ Audit historical saves, raw numeric references and concurrent changes first.
@ Top scripts f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b
@ Top map c80a805dce4afe889df5335116fce223f49e96e3
@ Expert at (14,6), existing history label SkyPillar_Top_EventScript_Rayquaza.
@ Summit exit (16,14) -> MAP_SKY_PILLAR_5F warp 1; preserve.
@ No coord events; no administrator objects verified. No trainer IDs assigned.
@ Proposed explicit interaction, not map-load trigger. Preserve history script.
@ NEO_C16_PYRE_COMPLETE and NEO_C18_PILLAR_COMPLETE unresolved.
@ Only call completion after approved encounter success and safe departure.
@ No reward, no ritual, no legendary spawn, no identity reveal.
NeoC18_CommitPillarSuccess::
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC18_Return
    goto_if_unset NEO_C16_PYRE_COMPLETE, NeoC18_Return
    goto_if_set NEO_C18_PILLAR_COMPLETE, NeoC18_Return
    setflag NEO_C18_PILLAR_COMPLETE
NeoC18_Return:
    return

@ Callable from actual Field Log script dispatcher once located.
@ Caller owns lock/release. This routine is read-only.
@ Do not override later campaign objectives; caller must scope to this chapter.
NeoC18_LogDispatch::
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC18_Return
    goto_if_unset NEO_C16_PYRE_COMPLETE, NeoC18_LogPyre
    goto_if_unset NEO_C18_PILLAR_COMPLETE, NeoC18_LogPillar
    msgbox NeoC18_ReportText, MSGBOX_DEFAULT
    return
NeoC18_LogPyre:
    msgbox NeoC18_PyreText, MSGBOX_DEFAULT
    return
NeoC18_LogPillar:
    msgbox NeoC18_PillarText, MSGBOX_DEFAULT
    return
NeoC18_PyreText:
    .string "Meet PHOEBE at MT. PYRE.\n"
    .string "Investigate the disturbance.$"
NeoC18_PillarText:
    .string "Investigate SKY PILLAR.\n"
    .string "Follow PHOEBE's lead.$"
NeoC18_ReportText:
    .string "SKY PILLAR investigation done.\n"
    .string "Report to COMMANDER HALE.$"

@ Proposed report text, not approved new mission or automatic promotion.
@ Asset dependencies: adult Phoebe, approved faction actors, collision-safe
@ positions outside exit corridor. No actor movement until these are verified.
@ Loss/retreat: no callback; existing exit remains available; retry on return.
@ Tests CSV (unexecuted)
@ id,debrief,pyre,pillar,event,expected
@ C1801,0,0,0,success,no_mutation
@ C1802,1,0,0,success,no_mutation
@ C1803,1,1,0,history_read,history_only
@ C1804,1,1,0,loss,no_mutation
@ C1805,1,1,0,approved_success,pillar_set
@ C1806,1,1,1,repeat_success,no_mutation
@ C1807,1,1,1,log_repeat,report_text_no_mutation
@ C1808,1,0,1,log,pyre_text_no_mutation
@ C1809,1,1,0,retreat,exit_works_no_mutation
@ C1810,1,1,1,reload,pillar_persists_no_ritual
@ src/pokenav.c and src/pokenav_main_menu.c inspected for named Field Log
@ symbols; no matching lines. Actual dispatcher remains unresolved.
@ Authority encounter expansion blob 51250b9f044824cec06e9a0bb0aefb775d48aab2:
@ E2 optional caretaker; G2 ritual distinct. No new party or AI proposal
@ until approved actor identities and encounter ownership established.
