@ C17 candidate: completion callback and interior layout dispatch.
@ NOT compiled; do not include until symbolic binding and continuity resolved.
@ Predecessor C16 blob 34b724a51d41291fd1d15ddfbbe37e8997f59cfb.
@ Runtime branch neo-emerald/build-26-production-sprint, head unpinned.
@ flags.h blob ccdebd4fdbbc9b3996263ea70d6c51f72f5e1606:
@ FLAG_NEO_NULL_DEBRIEF_DONE exists; FLAG_NEO_SKY_HISTORY_READ
@ exists but is NOT confrontation completion. Never alias these.
@ NEO_C16_PYRE_COMPLETE remains an unresolved persistent flag.
@ Caller must be the approved scene's successful conclusion, after
@ both administrators are resolved and departure choreography ends.
@ Never call on battle loss, retreat, map load, or history reading.
@ No new reward or trainer party; Phoebe retains narrative agency.
NeoC17_CommitPyreSuccess::
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC17_Return
    goto_if_set NEO_C16_PYRE_COMPLETE, NeoC17_Return
    setflag NEO_C16_PYRE_COMPLETE
NeoC17_Return:
    return

@ Proposed floor dispatch: replace existing call_if_lt on 2F and 4F
@ with call to respective helper; retain ice counter initialization,
@ hole warp callbacks and all existing warp indices. Apply equivalent
@ pattern on 1F/3F/5F only after layout and reciprocal stairs validation.
@ Postgame preserves original VAR_SKY_PILLAR_STATE behavior.
NeoC17_Floor2Layout::
    goto_if_set FLAG_SYS_GAME_CLEAR, NeoC17_Floor2Legacy
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC17_Floor2Legacy
    goto_if_unset NEO_C16_PYRE_COMPLETE, NeoC17_Floor2Legacy
    call SkyPillar_2F_EventScript_CleanFloor
    return
NeoC17_Floor2Legacy:
    call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_2F_EventScript_CleanFloor
    return
NeoC17_Floor4Layout::
    goto_if_set FLAG_SYS_GAME_CLEAR, NeoC17_Floor4Legacy
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC17_Floor4Legacy
    goto_if_unset NEO_C16_PYRE_COMPLETE, NeoC17_Floor4Legacy
    call SkyPillar_4F_EventScript_CleanFloor
    return
NeoC17_Floor4Legacy:
    call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_4F_EventScript_CleanFloor
    return

@ Repeatable Field Log candidate text; dispatcher not located.
NeoC17_LogPyre:
    .string "Meet PHOEBE at MT. PYRE.\n"
    .string "Investigate the disturbance.$"
NeoC17_LogPillar:
    .string "Investigate SKY PILLAR.\n"
    .string "Follow PHOEBE's lead.$"

@ Source evidence:
@ data/maps/SkyPillar_2F/scripts.inc a530e01113ffa9f8c1043490728bca52364483db
@ data/maps/SkyPillar_4F/scripts.inc 603144f04bd1194580ff8a5bb4861f4f7b09606f
@ data/maps/SkyPillar_Top/scripts.inc f3ecf9ae3c69efb1e6bc4972afc5c7eb9119fd7b
@ data/maps/SkyPillar_Top/map.json c80a805dce4afe889df5335116fce223f49e96e3
@ Top has expert at (14,6), history script named Rayquaza, no coord
@ events; transition hides both Rayquaza flags. Preserve history
@ interaction and do not infer encounter completion from it.
@ 1F/3F/5F also select clean layouts only for legacy state < 2.
@ Asset dependency: clean layouts exist by symbol; actual collision,
@ adult Phoebe and administrator graphics unverified.
@ Continuity conflict: Nov28 G2 and Nov29 cinematic handoff place
@ ritual after Coral; preliminary preleague visit is distinct and
@ must not be treated as authorization to activate ritual or reveal
@ Hale/Vex. Consolidated continuity still missing.
@ Fixtures (unexecuted, CSV fields):
@ id,debrief,pyre,league,legacy_state,event,expected
@ C1701,0,0,0,2,success_callback,no_flag_change
@ C1702,1,0,0,2,loss,no_flag_change
@ C1703,1,0,0,2,approved_success,pyre_set
@ C1704,1,1,0,2,repeat_success,no_duplicate_reward
@ C1705,1,1,0,2,floor2_or_4,clean_layout
@ C1706,1,1,1,2,floor2_or_4,legacy_layout
@ C1707,1,0,0,2,history_read,history_only
@ C1708,1,1,0,2,reload,pyre_persists_and_exit_works
@ C1709,0,1,0,2,floor2_or_4,legacy_layout
@ C1710,1,1,0,2,top_visit,no_ritual_or_legendary_spawn
@ C1711,1,1,0,2,field_log_repeat,pillar_text_no_mutation
@ C1712,1,0,0,2,field_log_repeat,pyre_text_no_mutation
@ Next: locate actual dispatcher and allocate flag only after full
@ flag alias/save migration audit; verify all clean layouts in emulator.
