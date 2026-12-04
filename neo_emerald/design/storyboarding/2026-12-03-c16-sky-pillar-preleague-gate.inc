@ C16 source-reconciled candidate; NOT included in runtime build.
@ C15 predecessor blob 71709c1f5b962d36a38e85bfe95ad8f5fe4a7c96.
@ Runtime data/maps/SkyPillar_Outside/scripts.inc blob
@ 35750091ca5251052d93ab80fec382f52b761eaf.
@ Existing OnLoad opens door only on FLAG_SYS_GAME_CLEAR.
@ Existing Wallace talk also tests only FLAG_SYS_GAME_CLEAR.
@ Replace those two dispatch points together, not the map IDs.
@ NEO_C16_PYRE_COMPLETE is an UNRESOLVED symbolic binding.
@ Do not allocate a numeric flag here or include until resolved.
@ Preserve postgame access and require debrief for new access.
@ Existing OpenDoor changes tiles (14,4) and (14,5).
@ Existing guide object LOCALID_SKY_PILLAR_WALLACE; no new art.
@ Do not activate until C14 containment, C15 confrontation,
@ collision and interior progression have been qualified.

NeoC16_PillarOnLoad::
    goto_if_set FLAG_SYS_GAME_CLEAR, NeoC16_Open
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC16_Closed
    goto_if_set NEO_C16_PYRE_COMPLETE, NeoC16_Open
NeoC16_Closed:
    end
NeoC16_Open:
    call SkyPillar_Outside_EventScript_OpenDoor
    end

NeoC16_PillarGuide::
    lock
    faceplayer
    goto_if_set FLAG_SYS_GAME_CLEAR, NeoC16_Postgame
    goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, NeoC16_Wait
    goto_if_set NEO_C16_PYRE_COMPLETE, NeoC16_Ready
NeoC16_Wait:
    msgbox SkyPillar_NeoGuideWaitText, MSGBOX_DEFAULT
    release
    end
NeoC16_Postgame:
    msgbox SkyPillar_NeoGuideReadyText, MSGBOX_DEFAULT
    release
    end
NeoC16_Ready:
    msgbox NeoC16_ReadyText, MSGBOX_DEFAULT
    release
    end
NeoC16_ReadyText:
    .string "WALLACE: PHOEBE sent you?\p"
    .string "Be careful on the upper floors.\n"
    .string "The stonework is fragile.$"

@ Field Log proposed priority: existing higher-priority missions
@ remain intact; after debrief and before completion: MT. PYRE;
@ after completion: SKY PILLAR. Dispatch symbol unresolved.
@ No reward, trainer battle, forced movement or flag mutation.
@ Completion must be set by approved Phoebe scene only.
@ Regression fixtures (unexecuted):
@ game_clear,debrief,pyre_complete -> door,guide
@ 0,0,0 -> closed,wait
@ 0,0,1 -> closed,wait (inconsistent imported state)
@ 0,1,0 -> closed,wait
@ 0,1,1 -> open,ready
@ 1,0,0 -> open,postgame
@ 1,1,1 -> open,postgame
@ Reload each state; test entry/exit and repeated guide talk.
@ Verify closed tiles and all alternate warps independently.
@ No ritual activation, Arceus, or brother reveal here.
@ Adult Phoebe art, admin identities, completion allocation,
@ asset library and consolidated continuity remain unresolved.
@ Proposed preleague access exception, not approved new canon.
