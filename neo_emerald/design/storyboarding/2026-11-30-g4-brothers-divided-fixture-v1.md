# G4 — Brothers divided / May challenge
Status: bounded script draft; not compiled. Follows G3 commit 22f0ebf430277a95a93d272391b3e27637f07014. Build26 release remains Wally. Authority: Nov28 Hale/Vex override, encounter expansion G1/G2, Nov29 cinematic handoff. Birch already revealed May. Hale is honorable, Vex his distinct brother and voluntary Null member. No death, redemption, unmasking, capture or ritual outcome fixed.

## Runtime reconciliation
Candidate branch neo-emerald/build-26-production-sprint (ancestry unverified), data/maps/MtPyre_Summit/map.json blob 798a3eeb98e1500f4cdba6ccc5622c18b1a665c2; scripts.inc inspected. Existing Archie and Maxie objects overlap at (23,6), so do NOT reuse their positions as simultaneous staging. Six old coordinate triggers at x22–24 y7/9 must be detached; legacy transition SetArchieMaxiePositions must not run. Preserve three exit warps x22–24 y31, hidden items, old flag values and existing local IDs. Four legacy sight trainers must not intercept new scene. No verified collision geometry. Use explicit interaction rather than forced coordinate trigger; place distinct Hale, Vex and May objects on audited walkable tiles, with clear exit. Before G3 report hide all three from this scene; after reveal reconstruct visibility from durable state, not transient movement. Never bind old Archie/Maxie sprites. Asset library neo_emerald/design/ASSET_LIBRARY.md blob 179f6158f63466cbf96cf2c450a54935c5e143be specifies approved character art, not proof of runtime bindings.

## State contract
Proposed unallocated FLAG_NEO_G4_BROTHERS_SEEN, FLAG_NEO_G4_MAY_BRIEFED, FLAG_NEO_G4_MAY_WIN. Require badge08 and G3_REPORTED for every interaction. Stage brothers together before first dialogue, then May's challenge. On loss keep reveal and briefing; retry May without replaying brothers. No rewards, badge, rank or League unlock here. Only actual battle victory sets MAY_WIN. May party must use consolidated approved roster including Norman's Slaking; do not substitute or assign levels/moves without verifying roster. Proposed difficulty ace 82+ per encounter expansion, smart AI and existing Mega rules only if approved roster supports them. No forced healing or party ownership requirement. Battle callback must be verified against native macro and trainer flag behavior, including imported saves; no numeric allocations. Do not infer Norman death disclosure timing from this draft; leave it to approved later dialogue. G5 ritual gated by MAY_WIN, not triggered by this script.

## Native draft (symbolic, uncompiled)
~~~asm
NeoG4_Brothers::
    lockall
    goto_if_unset FLAG_BADGE08_GET, NeoG4_Early
    goto_if_unset FLAG_NEO_G3_REPORTED, NeoG4_Early
    goto_if_set FLAG_NEO_G4_BROTHERS_SEEN, NeoG4_LogLocked
    @ Both distinct objects must be visible before binding.
    msgbox NeoG4_Text_Hale, MSGBOX_DEFAULT
    msgbox NeoG4_Text_Vex, MSGBOX_DEFAULT
    msgbox NeoG4_Text_Brother, MSGBOX_DEFAULT
    msgbox NeoG4_Text_VexChoice, MSGBOX_DEFAULT
    setflag FLAG_NEO_G4_BROTHERS_SEEN
    releaseall
    end
NeoG4_May::
    lockall
    goto_if_unset FLAG_BADGE08_GET, NeoG4_Early
    goto_if_unset FLAG_NEO_G3_REPORTED, NeoG4_Early
    goto_if_unset FLAG_NEO_G4_BROTHERS_SEEN, NeoG4_LogLocked
    goto_if_set FLAG_NEO_G4_MAY_WIN, NeoG4_LogLocked
    goto_if_set FLAG_NEO_G4_MAY_BRIEFED, NeoG4_Challenge
    msgbox NeoG4_Text_May, MSGBOX_DEFAULT
    setflag FLAG_NEO_G4_MAY_BRIEFED
NeoG4_Challenge:
    msgbox NeoG4_Text_Challenge, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, NeoG4_Leave
    releaseall
    @ Bind audited trainer battle here; draft stops safely.
    @ Victory-only callback must invoke NeoG4_MayVictory.
    end
NeoG4_MayVictory::
    @ Callback only, never bind to public object.
    lockall
    goto_if_unset FLAG_BADGE08_GET, NeoG4_Early
    goto_if_unset FLAG_NEO_G3_REPORTED, NeoG4_Early
    goto_if_unset FLAG_NEO_G4_MAY_BRIEFED, NeoG4_Early
    goto_if_unset FLAG_NEO_G4_BROTHERS_SEEN, NeoG4_Early
    setflag FLAG_NEO_G4_MAY_WIN
    goto NeoG4_LogLocked
NeoG4_FieldLog::
    lockall
NeoG4_LogLocked:
    goto_if_unset FLAG_BADGE08_GET, NeoG4_Early
    goto_if_unset FLAG_NEO_G3_REPORTED, NeoG4_Early
    goto_if_unset FLAG_NEO_G4_BROTHERS_SEEN, NeoG4_LogBrothers
    goto_if_unset FLAG_NEO_G4_MAY_WIN, NeoG4_LogMay
    msgbox NeoG4_Text_Next, MSGBOX_DEFAULT
    goto NeoG4_Leave
NeoG4_LogBrothers:
    msgbox NeoG4_Text_Approach, MSGBOX_DEFAULT
    goto NeoG4_Leave
NeoG4_LogMay:
    msgbox NeoG4_Text_FaceMay, MSGBOX_DEFAULT
    goto NeoG4_Leave
NeoG4_Early:
    msgbox NeoG4_Text_Early, MSGBOX_DEFAULT
NeoG4_Leave:
    releaseall
    end
NeoG4_Text_Hale:
    .string "HALE: We promised to protect\n"
    .string "the people of HOENN.$"
NeoG4_Text_Vex:
    .string "VEX: I want a world where they\n"
    .string "never need saving again.$"
NeoG4_Text_Brother:
    .string "HALE: Then let them choose the\n"
    .string "world they live in, brother.$"
NeoG4_Text_VexChoice:
    .string "VEX: I followed MAY on my own.\p"
    .string "I saw what she was trying to do.\p"
    .string "I chose to stand with her.$"
NeoG4_Text_May:
    .string "MAY: I remember this region\n"
    .string "before all the suffering.\p"
    .string "I cannot accept this future.$"
NeoG4_Text_Challenge:
    .string "Will you stand against MAY?$"
NeoG4_Text_Early:
    .string "The memorial path is quiet.$"
NeoG4_Text_Approach:
    .string "Investigate the summit shrine.$"
NeoG4_Text_FaceMay:
    .string "Confront MAY at the summit.$"
NeoG4_Text_Next:
    .string "Investigate the WATER BELL.$"
~~~
No battle is implemented by this draft: YES deliberately releases control until trainer binding is supplied. Do not ship stub as playable. On load reconstruct scene after blackout; no lock across battle or warp. Keep G5 assets A01–A05 inactive until separate ritual; no global weather or legacy awakening flags touched. Dialogue line widths need native font verification.

## Machine-readable acceptance fixture (not executed)
~~~json
{"scene":"G4","tests":[{"id":"01","given":"badge7","expect":"no reveal or battle"},{"id":"02","given":"badge8 without G3","expect":"no reveal"},{"id":"03","given":"G3 reported","expect":"distinct Hale and Vex simultaneously visible"},{"id":"04","given":"first interaction","expect":"brotherhood explicit once"},{"id":"05","given":"May before reveal","expect":"challenge unavailable"},{"id":"06","given":"decline challenge","expect":"exit available; no win flag"},{"id":"07","given":"May loss","expect":"retry; reveal retained"},{"id":"08","given":"reload after reveal","expect":"no repeated reveal"},{"id":"09","given":"May victory","expect":"win flag only; G5 eligible"},{"id":"10","given":"repeat May interaction","expect":"no duplicate battle or reward"},{"id":"11","given":"legacy Mt Pyre state 0 or 2","expect":"no old triggers"},{"id":"12","given":"field log before reveal","expect":"no brotherhood spoiler"},{"id":"13","given":"all scene states","expect":"three exits and hidden items intact"},{"id":"14","given":"imported save","expect":"existing IDs and flags preserved"},{"id":"15","given":"May victory","expect":"no automatic Arceus capture or League unlock"},{"id":"16","given":"May battle","expect":"approved roster including Slaking; no replacement"}]}
~~~
Next: G5 Water Bell ritual and separate Arceus encounter, finite binding/refill rule, safe cleanup, no unapproved outcome. Missing: consolidated roster, current branch ancestry, trainer/object bindings, collision and assets. No runtime edits.
