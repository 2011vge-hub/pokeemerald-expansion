# G2 — Concealed Annex
Design-only continuation of G1 commit 53f5f845d9ded36f82a615ffdad31e5940366f5f (verified blob d330359f3c0f56a43410f3c5fa001ce995576676). Canon override verified blob 97c6b21693244bb42db5a69bac4c3ac19b901af5. Candidate runtime ancestry unverified; no release dependency.

## Source binding
Verified data/maps/SootopolisCity_Gym_1F/scripts.inc on neo-emerald/build-26-production-sprint, blob 22fae5922c3cf07c0c4fe87892008983e54810d0. OnTransition resets VAR_ICE_STEP_COUNT; OnResume installs STEP_CB_SOOTOPOLIS_ICE; OnLoad changes stair metatiles; OnFrame can warphole MAP_SOOTOPOLIS_CITY_GYM_B1F. Isolate all four handlers when converting interior, audit basement and reciprocal warps, replace ice collision with safe floor. JuanDefeated sets FLAG_BADGE08_GET and VAR_SOOTOPOLIS_CITY_STATE=6; GiveWaterPulse and GiveWaterPulse2 award ITEM_TM_WATER_PULSE. Remove reachable legacy Gym reward paths without clearing imported flags. Existing TRAINER_JUAN_1 is not a free slot. Do not reuse trainer IDs. Map geometry, current asset library and consolidated continuity not reverified this run; staging remains conditional.

## Scene contract
Entry requires G1 reported and badge8. Public HQ remains operational. Dispatch and storage records independently corroborate F3 routing code; guard victory permits archive inspection only after both records. Archive confirms concealed Null operations, not May's identity if Birch reveal has not occurred. Report to Juan points toward Phoebe at Mt Pyre. No new rank, badge or item reward. Preserve Hale/Vex separation, embedded admin anonymity and Birch's reveal. No ritual activation. Proposed guard Magnezone 77, Houndoom 78, Aegislash 79; standard trainer AI, no forced Mega, reconcile roster and species before allocation.

## Native script draft
All FLAG_NEO_G2_* and FLAG_NEO_G1_REPORTED below are UNALLOCATED symbolic placeholders. Bind after audit; guard battle callback only on actual victory. Object scripts require audited local IDs. Not assembled.

```asm
NeoG2_Entrance::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    msgbox NeoG2_Text_Entry, MSGBOX_DEFAULT
    end
NeoG2_Denied:
    msgbox NeoG2_Text_Denied, MSGBOX_DEFAULT
    end
NeoG2_Dispatch::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    setflag FLAG_NEO_G2_DISPATCH
    msgbox NeoG2_Text_Dispatch, MSGBOX_DEFAULT
    end
NeoG2_Storage::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    setflag FLAG_NEO_G2_STORAGE
    msgbox NeoG2_Text_Storage, MSGBOX_DEFAULT
    end
NeoG2_Archive::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    goto_if_unset FLAG_NEO_G2_DISPATCH, NeoG2_FieldLog
    goto_if_unset FLAG_NEO_G2_STORAGE, NeoG2_FieldLog
    goto_if_unset FLAG_NEO_G2_GUARD_WIN, NeoG2_FieldLog
    setflag FLAG_NEO_G2_EVIDENCE
    msgbox NeoG2_Text_Archive, MSGBOX_DEFAULT
    end
NeoG2_Report::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    goto_if_unset FLAG_NEO_G2_EVIDENCE, NeoG2_FieldLog
    goto_if_set FLAG_NEO_G2_REPORTED, NeoG2_FieldLog
    setflag FLAG_NEO_G2_REPORTED
    msgbox NeoG2_Text_Report, MSGBOX_DEFAULT
    end
NeoG2_FieldLog::
    goto_if_unset FLAG_NEO_G1_REPORTED, NeoG2_Denied
    goto_if_unset FLAG_BADGE08_GET, NeoG2_Denied
    goto_if_unset FLAG_NEO_G2_DISPATCH, NeoG2_LogDispatch
    goto_if_unset FLAG_NEO_G2_STORAGE, NeoG2_LogStorage
    goto_if_unset FLAG_NEO_G2_GUARD_WIN, NeoG2_LogGuard
    goto_if_unset FLAG_NEO_G2_EVIDENCE, NeoG2_LogArchive
    goto_if_unset FLAG_NEO_G2_REPORTED, NeoG2_LogReport
    msgbox NeoG2_Text_Next, MSGBOX_DEFAULT
    end
NeoG2_LogDispatch:
    msgbox NeoG2_Text_LogDispatch, MSGBOX_DEFAULT
    end
NeoG2_Text_LogDispatch:
    .string "Check the dispatch ledger.$"
NeoG2_LogStorage:
    msgbox NeoG2_Text_LogStorage, MSGBOX_DEFAULT
    end
NeoG2_Text_LogStorage:
    .string "Inspect the stored equipment.$"
NeoG2_LogGuard:
    msgbox NeoG2_Text_LogGuard, MSGBOX_DEFAULT
    end
NeoG2_Text_LogGuard:
    .string "Secure the annex corridor.$"
NeoG2_LogArchive:
    msgbox NeoG2_Text_LogArchive, MSGBOX_DEFAULT
    end
NeoG2_Text_LogArchive:
    .string "Inspect the concealed archive.$"
NeoG2_LogReport:
    msgbox NeoG2_Text_LogReport, MSGBOX_DEFAULT
    end
NeoG2_Text_LogReport:
    .string "Report your findings to JUAN.$"
NeoG2_Text_Entry:
    .string "The service corridor is open.$"
NeoG2_Text_Denied:
    .string "Authorized personnel only.$"
NeoG2_Text_Dispatch:
    .string "These codes match the records\n"
    .string "from the expedition.$"
NeoG2_Text_Storage:
    .string "The cargo labels match, too.$"
NeoG2_Text_Archive:
    .string "TEAM NULL's insignia appears\n"
    .string "on the concealed records.$"
NeoG2_Text_Report:
    .string "JUAN: Beneath our own feet...\p"
    .string "We must follow this evidence.\p"
    .string "Speak with PHOEBE at MT. PYRE.$"
NeoG2_Text_Next:
    .string "Find PHOEBE at MT. PYRE.$"
```

Guard binding: use native trainerbattle_single with audited new trainer constant and victory callback setting FLAG_NEO_G2_GUARD_WIN; require entry gate before battle, no flag on loss. Reconstruct guard visibility on load from victory state; never block exit. No forced movement or cinematic until geometry verified. Asset dependencies: approved Juan, Null guard, archive terminal, crates, safe dry corridor tiles and reciprocal exits; bindings unknown.

## Acceptance fixture
```json
{
  "scene": "G2",
  "bindings": "unallocated",
  "entry": [
    "G1_reported",
    "badge8"
  ],
  "requires": {
    "evidence": [
      "dispatch",
      "storage",
      "guard_win"
    ],
    "reported": [
      "evidence"
    ]
  },
  "tests": [
    {
      "id": "G2-01",
      "given": "early visit",
      "expect": "no clues or battle"
    },
    {
      "id": "G2-02",
      "given": "G1 without badge8",
      "expect": "denied"
    },
    {
      "id": "G2-03",
      "given": "badge8 without G1",
      "expect": "denied"
    },
    {
      "id": "G2-04",
      "given": "records reverse order",
      "expect": "both persist"
    },
    {
      "id": "G2-05",
      "given": "guard loss",
      "expect": "retry; no victory"
    },
    {
      "id": "G2-06",
      "given": "guard win then blackout",
      "expect": "victory persists"
    },
    {
      "id": "G2-07",
      "given": "archive before records",
      "expect": "hint only"
    },
    {
      "id": "G2-08",
      "given": "report before archive",
      "expect": "hint only"
    },
    {
      "id": "G2-09",
      "given": "report twice",
      "expect": "no reward duplication"
    },
    {
      "id": "G2-10",
      "given": "Field Log repeated",
      "expect": "no state mutation"
    },
    {
      "id": "G2-11",
      "given": "old ice count zero",
      "expect": "no fall"
    },
    {
      "id": "G2-12",
      "given": "old ice count 67",
      "expect": "no forced stair changes"
    },
    {
      "id": "G2-13",
      "given": "Juan interaction",
      "expect": "no badge or TM award"
    },
    {
      "id": "G2-14",
      "given": "old save in basement",
      "expect": "safe exit"
    },
    {
      "id": "G2-15",
      "given": "archive discovery",
      "expect": "no brother or leader spoiler"
    },
    {
      "id": "G2-16",
      "given": "report complete",
      "expect": "Phoebe lead only"
    }
  ]
}
```
Next G3 Phoebe and Mt Pyre; verify latest continuity and cinematic handoff before staging. No runtime changes, compile or emulator test.
