# G5 — The Summoning of Arceus
Status: bounded integration draft, not compiled. Follows G4 6f9a9f3f28dc4b5cca9a2152f2c7052dd02f0494 (retrieved blob e6da45aa5e0021c82968796e1deb41c4cff744ea). Authority: Nov29 cinematic handoff blob 07d6bb1d781c8580354aadc73fc20138f3ebbff0, Nov28 Hale/Vex override, encounter expansion and world rebuild. Build26 release remains Wally.
## Canon and staging
After actual May trainer victory, the Water Bell contains blood of all three surviving weather deities; its ringing at Mt Pyre summons Arceus. Steam signals finite control; replenishment is required to sustain it. No exact duration, acquisition method, refill quantity, capture, resurrection or final outcome established. Do not show injury or add player collection quest. May's defeat and Arceus encounter are distinct. Proposed dialogue and pacing below; no new lore.
## Runtime anchors
Verified baseline neo-emerald/build-25-preview data/maps/MtPyre_Summit/scripts.inc blob 3366848341ab07ab0f6a90f8d768ebc6d1ffb31e: MtPyre_Summit_EventScript_SetArchieMaxiePositions and ArchieMaxieReturnOrbs are legacy handlers, not suitable for ritual; fadescreenswapbuffers FADE_TO_BLACK / FADE_FROM_BLACK and fadedefaultbgm appear in native script. Preserve existing IDs and flags, isolate legacy triggers; do not call old orb handlers. Current integrated successor ancestry, map geometry, consolidated continuity and actual object/battle bindings not verified. No numeric IDs assigned.
## State contract
Proposed FLAG_NEO_G5_INTRO_SEEN, FLAG_NEO_G5_ENCOUNTER_WON; require FLAG_BADGE08_GET and proposed FLAG_NEO_G4_MAY_WIN. Intro flag commits only after visual sequence finishes and cleanup returns control. On interruption before commit, reconstruct safe idle staging; after commit, skip intro on retry. Encounter victory flag set only by verified battle-result callback; loss, flee or abort never counts as victory. Capture must be disabled using a verified supported encounter mode before integration, not by confiscating balls. No reward, League unlock or final outcome in G5. Binding weakness is narrative, not a timer that persists across menus, saves or blackout. No automatic refill or invented mechanic. Preserve party, inventory and global weather; visual cleanup must restore prior scene state rather than blindly reset global flags.
## Native draft (unallocated symbols; no runtime registration)
```asm
NeoG5_Bell::
    lockall
    goto_if_unset FLAG_BADGE08_GET, NeoG5_Early
    goto_if_unset FLAG_NEO_G4_MAY_WIN, NeoG5_Early
    goto_if_set FLAG_NEO_G5_INTRO_SEEN, NeoG5_Log
    msgbox NeoG5_Text_Bell, MSGBOX_DEFAULT
    @ Bind A01 steam, A02 halo, A03 descent here.
    @ Commit INTRO_SEEN only after verified effect completion.
    @ Deliberate safe stub: no state advancement.
    releaseall
    end
NeoG5_Log::
    goto_if_set FLAG_NEO_G5_ENCOUNTER_WON, NeoG5_After
    msgbox NeoG5_Text_Weak, MSGBOX_DEFAULT
    releaseall
    end
NeoG5_After::
    msgbox NeoG5_Text_After, MSGBOX_DEFAULT
    releaseall
    end
NeoG5_Early::
    msgbox NeoG5_Text_Early, MSGBOX_DEFAULT
    releaseall
    end
NeoG5_Text_Bell:
    .string "The WATER BELL releases\n"
    .string "a plume of steam!$"
NeoG5_Text_Descent:
    .string "ARCEUS descended in\n"
    .string "a golden light!$"
NeoG5_Text_Weak:
    .string "The binding power trembles...$"
NeoG5_Text_After:
    .string "Return to the summit party.$"
NeoG5_Text_Early:
    .string "Continue the investigation.$"
```
Do not ship this stub as playable. Integration must supply separate NeoG5_Encounter interaction, victory-only callback, and shared cleanup on every exit. No trainer ID needed if supported non-capturable scripted species encounter; verify engine behavior first. Preserve existing Arceus species data and approved artwork; level, moves, ability, form and AI are unresolved, no invented boss mechanics. Field Log read-only: before May win show G4 objective; after win investigate Bell; after intro confront Arceus; after victory return to summit party pending G6. No spoilers early.
## Asset handoff
A01 Bell idle/steam; A02 halo and light; A03 existing Arceus overworld plus separate aura; A04 divine battle background; A05 summit cleanup. Cinematic handoff verifies base species assets on preview, not these effects. Use static low-motion fallback; verify palette slots, sprite limits, collision, background memory and effect teardown. Never use global legendary weather flags as effect state. No forced camera movement without verified clear tiles.
## Acceptance fixtures (authored, not executed)
```json
{"scene":"G5","tests":[{"id":1,"given":"badge7","expect":"no ritual"},{"id":2,"given":"badge8 without May win","expect":"no ritual"},{"id":3,"given":"May loss","expect":"no ritual"},{"id":4,"given":"May win","expect":"Bell interaction available"},{"id":5,"given":"first Bell interaction","expect":"steam then descent; no battle until intro complete"},{"id":6,"given":"interrupted intro","expect":"safe idle and retry"},{"id":7,"given":"reload after intro","expect":"no repeated cinematic"},{"id":8,"given":"encounter loss","expect":"retry without intro"},{"id":9,"given":"flee or abort","expect":"no victory flag"},{"id":10,"given":"capture attempt","expect":"unsupported until safe noncapture mode verified"},{"id":11,"given":"actual encounter win","expect":"victory flag only"},{"id":12,"given":"repeat interaction","expect":"no reward or repeat battle"},{"id":13,"given":"all exits","expect":"restore effects and controls"},{"id":14,"given":"low motion","expect":"static equivalent"},{"id":15,"given":"imported save","expect":"legacy flags untouched"},{"id":16,"given":"field log early","expect":"no Arceus spoiler"},{"id":17,"given":"post victory","expect":"no League unlock until G6"}]}
```
Next: G6 resolution/League gate contract; leave permanent character and legendary outcomes for approval. Runtime integration blocked on verified successor, continuity, object/effect/battle bindings and collision. No runtime changes.
