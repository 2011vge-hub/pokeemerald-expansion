# C4 Rill trainer identity gate
Predecessor: 68a0d2f143d80c05f9cde784c7f7bb0744d01b7e, rescue reconciliation blob 09a89e5c3dddbb77f0a9c1143ba2782b808263b2, retrieved this pass. Runtime named ref neo-emerald/build-26-production-sprint; branch head/ancestry not independently established. Prior authority and asset references retained from predecessor; no new lore or assets.

## Verified runtime evidence
- include/constants/opponents.h blob fd4e5433483d7198d4ec3b6a11ae7df51a2c18ac defines TRAINER_GRUNT_UNUSED as 568. Preserve this ID.
- src/data/trainers.party blob ec936528f89a8c53bb83f6b0a7545895895a8809 contains exactly one matching party header: RILL, Team Aqua, Neo Rill, male, Aqua music, single battle, Check Bad Move / Try To Faint. Wailmer Lv15 (Water Gun, Rollout, Growl), Carvanha Lv16 (Bite, Aqua Jet, Focus Energy). Preserve unchanged.
- data/scripts/neo_dewford_rescue.inc blob 2cd60dd10bbbff5b2706ebad6496446294ce27e0 matches predecessor. Three references to TRAINER_GRUNT_UNUSED: assistant defeat guard, Aqua defeat guard, trainerbattle_no_intro. Global uniqueness not proven by party uniqueness.
- Prior draft assistant guard branches to Rill-specific dialogue saying "before we battle"; replace those two branches with assistant-specific guidance below to avoid speaker mismatch.

## Native draft supplement (not compiled)
In DewfordUnderground_Assistant, after brief and existing assistant-safe checks, insert:
```asm
    goto_if_unset FLAG_NEO_C4_WORKER_SAFE, DewfordUnderground_AssistantMissingRescues
    goto_if_unset FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_AssistantMissingRescues
```
Retain existing defeat guard and wait path. Append unique label after checking no collision:
```asm
DewfordUnderground_AssistantMissingRescues:
    msgbox DewfordUnderground_AssistantMissingRescuesText, MSGBOX_DEFAULT
    release
    end
DewfordUnderground_AssistantMissingRescuesText:
    .string "Check the worker on B3F and\n"
    .string "the courier on B4F first.$"
```
For imported assistant-safe saves, retain the predecessor's early jump to AssistantSafe, preserving readings recovery. Do not clear trainer defeat or any rescue flags. No new reward or trainer.

## Required integration gate
On an actual checkout of the production ref run:
```sh
git grep -n -w TRAINER_GRUNT_UNUSED -- data src include
git grep -n -w FLAG_NEO_C4_ASSISTANT_SAFE -- data src include
git grep -n -E '(^|[^0-9])568([^0-9]|$)' -- include/constants/opponents.h
```
Review all results including generated/rematch references if applicable. Do not treat numeric matches alone as trainer references. If another reachable battle shares 568, stop before merging defeat-based gating; preserve existing IDs and obtain a separate save migration decision. Do not force replay for completed imports. Existing local signs remain repeatable guidance; PokéNav binding unresolved.

## Additional regression fixture
```json
[
 {"id":"C4-RILL-01","initial":"brief set; worker unset; courier set; trainer defeated; assistant unset","action":"talk assistant","expect":"assistant-specific missing rescue text; no flags changed"},
 {"id":"C4-RILL-02","initial":"brief set; worker and courier safe; trainer undefeated","action":"lose Rill battle then return","expect":"same Rill party; assistant remains unset; retry available"},
 {"id":"C4-RILL-03","initial":"imported assistant safe; readings unset","action":"talk assistant","expect":"readings restored; no forced battle"},
 {"id":"C4-RILL-04","initial":"fresh save before Dewford","action":"inspect all reachable trainer 568 references","expect":"only Rill battle can set its defeat flag"}
]
```
Assets: retain Neo Rill battle art and existing map objects; no new art. Runtime changes, compile and emulator validation: none. Next: production checkout global reference gate, then guarded integration of predecessor plus this supplement. If checkout unavailable, advance post-Cayton Hale source reconciliation independently.
