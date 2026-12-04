# C15 — Phoebe native dialogue and confrontation state contract
Predecessor C14 commit 5f3fe9daf5706551c12d6a309fbb22c8c9386163, blob 647bf96a59ec3669e13a5e169fd53a3c39450b03. Runtime branch neo-emerald/build-26-production-sprint; head not pinned. Source-reconciled draft only; do not activate public access.
## New source evidence
include/constants/event_objects.h blob 61b911e41b73bc55a1e6be0816c9b442eeb42ddf declares OBJ_EVENT_GFX_PHOEBE. This establishes a symbol, not approved adult art or sprite palette. include/constants/flags.h blob ccdebd4fdbbc9b3996263ea70d6c51f72f5e1606 declares FLAG_NEO_NULL_DEBRIEF_DONE; no named Neo Pyre/Pillar completion flag found in matching lines. Do not use FLAG_DEFEATED_ELITE_4_PHOEBE or legacy VAR_MT_PYRE_STATE as scene completion.
Summit map blob 798a3eeb98e1500f4cdba6ccc5622c18b1a665c2 and scripts blob 3366848341ab07ab0f6a90f8d768ebc6d1ffb31e: Archie and Maxie overlap at (23,6) in templates; old man (22,5), old lady (23,5), four grunts at (21,15),(25,18),(21,11),(25,11). No Phoebe object. Keep existing IDs and warp indices. Append new object only after collision and object-capacity audit; use OBJ_EVENT_GFX_PHOEBE only if approved art matches. No numeric IDs assigned.
Authority: world rebuild e1f841820194492ef5a4a8a545e2e83da7d22c02; encounter expansion 51250b9f044824cec06e9a0bb0aefb775d48aab2; Hale/Vex override 97c6b21693244bb42db5a69bac4c3ac19b901af5; cinematic handoff 07d6bb1d781c8580354aadc73fc20138f3ebbff0. Optional caretaker visit distinct from preliminary post-Birch scene and post-Coral ritual. Sable/Rill not assumed. No brother reveal or Arceus here.
## Native candidate (standalone safe dialogue; no new persistent state)
```asm
NeoC15_PhoebeTalk::
    lock
    faceplayer
    goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, NeoC15_PhoebePending
    msgbox NeoC15_MemorialText, MSGBOX_DEFAULT
    release
    end
NeoC15_PhoebePending:
    msgbox NeoC15_PendingText, MSGBOX_DEFAULT
    release
    end
NeoC15_MemorialText:
    .string "PHOEBE: Please tread carefully.\n"
    .string "Many come here to remember.$"
NeoC15_PendingText:
    .string "PHOEBE: Stay close, RANGER.\p"
    .string "We must protect the memorials.$"
NeoC15_AftermathText:
    .string "PHOEBE: Their trail leads to\n"
    .string "SKY PILLAR.\p"
    .string "I'll protect the memorials.\n"
    .string "Go, RANGER.$"
NeoC15_Movement_FaceDown:
    face_down
    step_end
```
Aftermath text is intentionally unbound until actual confrontation completion. Movement is stationary; verify face_down macro before compile. Do not use a player trainerbattle to simulate Phoebe's victory. NPC-versus-NPC choreography is proposed: face opposing admins, short dialogue, offscreen battle cue or approved visual, then departure; only mark complete after successful choreography. No player battle or party changes authorized here. If a later approved player battle is required, loss must return to retryable state and explicit victory callback alone may advance. No rewards in repeatable dialogue.
## State fixture (symbolic, not engine identifiers)
```json
{"states":["pre_debrief","pending","confrontation_complete"],"bindings":{"debrief":"FLAG_NEO_NULL_DEBRIEF_DONE","completion":null,"phoebe_object":null,"admin_objects":[null,null],"admin_trainers":[null,null],"field_log_dispatch":null},"transitions":[{"from":"pre_debrief","event":"debrief_complete","to":"pending"},{"from":"pending","event":"approved_confrontation_completed","to":"confrontation_complete"}],"field_log":{"pending":"Investigate MT. PYRE.","confrontation_complete":"Investigate SKY PILLAR."},"reward":null,"tests":[{"id":"C1501","action":"talk before debrief","expect":"memorial only"},{"id":"C1502","action":"talk after debrief","expect":"pending text, no completion"},{"id":"C1503","action":"retreat or reload pending","expect":"retryable, no reward"},{"id":"C1504","action":"complete approved NPC confrontation","expect":"one persistent transition, Sky Pillar lead"},{"id":"C1505","action":"repeat after completion","expect":"same lead, no credit delta"},{"id":"C1506","action":"load imported legacy state 2","expect":"no legacy cutscene after C14 containment"},{"id":"C1507","action":"inspect pre-Coral scene","expect":"no brother reveal, Bell ritual or Arceus"}]}
```
Asset library root lookup returned HTTP 404; consolidated continuity not retrieved. Next: locate approved adult Phoebe art and completion allocation, verify upstream gates and Field Log dispatch, then bind actual choreography and aftermath. No runtime files modified; no compile or emulator execution.
