# C12 — Mossdeep debrief resume contract
Status: source-reconciled draft, not compiled or integrated. Predecessor C11 blob 9e3695f21531005b670b4e2e96bce2a4494a638d.
Runtime branch neo-emerald/build-26-production-sprint; immutable head not established.
Source: data/maps/MossdeepCity_RangerBase_2F/scripts.inc blob 820d885f1da519f162a58e57556ffb756589714e; map.json blob 24f8ac3cc6a9d330c3c70ed20f5ddef718a9de69.
Authority: encounter expansion E3 and Hale/Vex override (blobs 51250b9f044824cec06e9a0bb0aefb775d48aab2 and 97c6b21693244bb42db5a69bac4c3ac19b901af5). Later three-floor C11 contract supersedes older four-floor text. Birch identifies May here; no Hale/Vex brother reveal.
## Minimal candidate patch
NullTransition already initializes FLAG_TEMP_1/2/3 and VAR_TEMP_1, selects opposite-gender rival, and is registered on transition AND load. NullResume hides guests if rescue absent or debrief done, otherwise ends. This is not proof of a bug: test pending-save load first. If frame trigger is missing on resume, replace only NullResume with:
```asm
MossdeepCity_RangerBase_2F_NullResume:
    goto_if_unset FLAG_NEO_NULL_BIRCH_RESCUED, MossdeepCity_RangerBase_2F_NullHideGuests
    goto_if_set FLAG_NEO_NULL_DEBRIEF_DONE, MossdeepCity_RangerBase_2F_NullHideGuests
    setvar VAR_TEMP_1, 1
    end
```
Do not blindly add objects: transition/load already configures visibility, and resume may run after other UI transitions. Verify callback ordering and that pending guests are present before applying; if absent, inspect engine object restoration and use idempotent reconstruction. Keep direct Commander fallback, lockall/releaseall, existing dialogue, completion flag before NeoOffice_MissionCredit, and both rival removals. No new flags, trainer IDs, battles, rewards or dialogue. Preserve completed imported saves. Existing rival graphics IDs are OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL and OBJ_EVENT_GFX_RIVAL_MAY_NORMAL; verify rendered Vern/Nessa rather than rename blindly. Asset library root lookup returned 404. Field Log must direct Mt. Pyre after debrief, but actual dispatch and mission credit subroutine not inspected in this batch.
## Machine-readable fixtures (unexecuted)
```json
[
  {
    "id": "C1201",
    "action": "decline extraction",
    "expect": "rescue unset; retry possible"
  },
  {
    "id": "C1202",
    "player": "male",
    "action": "accept extraction",
    "expect": "female rival and four guests present"
  },
  {
    "id": "C1203",
    "player": "female",
    "action": "accept extraction",
    "expect": "male rival and four guests present"
  },
  {
    "id": "C1204",
    "rescued": true,
    "debrief": false,
    "action": "load HQ pending fixture",
    "expect": "briefing accessible; correct guest roster"
  },
  {
    "id": "C1205",
    "action": "finish debrief then talk to Hale twice",
    "expect": "mission credit delta exactly one"
  },
  {
    "id": "C1206",
    "rescued": true,
    "debrief": true,
    "action": "reload and revisit HQ",
    "expect": "all six guest templates absent; no replay"
  },
  {
    "id": "C1207",
    "action": "open Field Log after debrief",
    "expect": "Mt. Pyre assignment"
  },
  {
    "id": "C1208",
    "action": "render both rival variants",
    "expect": "approved Vern/Nessa appearance"
  },
  {
    "id": "C1209",
    "rescued": true,
    "debrief": false,
    "action": "resume after menu if possible",
    "expect": "no duplicate objects or repeated credit"
  }
]
```
Next: locate mission credit and post-debrief Field Log dispatch, reconcile Mt. Pyre/Sky Pillar against latest approved cinematic handoff. No runtime edit or emulator test in this batch.
