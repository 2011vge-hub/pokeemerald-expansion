# C10 — Archive report and Fortree witness guards
Supersedes C9 dispatch replacement: retain NeoEast_Log and its existing Wally-first dispatch. Source snapshots on neo-emerald/build-26-production-sprint: data/scripts/neo_east_campaign.inc blob 1636eac1ca228a6858211bc0c0aa53678c403f3a; data/scripts/neo_littleroot.inc blob c62a15be188bdc122b521be54f392fdd843be745. C9 handoff blob 924a817501c7a6f8049ca331c181f1f7c34b996d. Encounter expansion E1 supports three evidence sources and concealed allegiance. Do not revive older four-floor Fortree proposal over newer approved three-floor implementation.

## Native patch draft (not compiled)
In NeoEast_FortreeWitness, immediately after existing FLAG_NEO_FORTREE_REPORT repeat guard and before TRAINER_FABIAN check, insert:
```asm
    goto_if_unset FLAG_NEO_ARCHIVE_REPORTED, NeoC10_ArchivePending
```
Append unique label in same include:
```asm
NeoC10_ArchivePending:
    msgbox NeoC10_ArchivePendingText, MSGBOX_DEFAULT
    release
    end
NeoC10_ArchivePendingText:
    .string "WINONA: Finish investigating\n"
    .string "LITTLEROOT first.\p"
    .string "Report your findings to HALE.$"
```
In NeoArchive_Report, immediately after existing FLAG_NEO_ARCHIVE_REPORTED repeat guard, before Kleavor check, insert:
```asm
    goto_if_unset FLAG_BADGE06_GET, NeoC10_ReportBadgeWait
    goto_if_unset FLAG_NEO_NORMAN_MEMORIAL, NeoC10_ReportMemorialWait
```
Append in same include:
```asm
NeoC10_ReportBadgeWait:
    msgbox NeoC10_ReportBadgeText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC10_ReportMemorialWait:
    msgbox NeoC10_ReportMemorialText, MSGBOX_DEFAULT
    goto NeoLog_Close
NeoC10_ReportBadgeText:
    .string "HALE: Earn your sixth BADGE\n"
    .string "before filing this report.$"
NeoC10_ReportMemorialText:
    .string "HALE: Visit NORMAN's memorial\n"
    .string "before filing this report.$"
```
Keep existing three evidence and Kleavor checks, mission credit call and report flag order. No new persistent flags, trainer IDs, parties, AI or rewards. Existing completed reports remain valid; never clear flags or award retroactive duplicate credit. Loss or flight from Kleavor must not resolve it; retain existing capture/defeat handling. No new art needed for guards; existing Winona and archive assets require runtime verification. Proposed dialogue only. Verify NeoLog_Close lock ownership at all callers before integration. Do not modify Lilycove ordering or physical checkpoints without current source and latest approval.

## Acceptance fixtures (JSON; not executed)
```json
[
  {
    "id": "C1015",
    "badge6": true,
    "archiveReported": false,
    "fortreeReported": false,
    "scoutDefeated": true,
    "action": "Winona",
    "expect": "no new report or credit"
  },
  {
    "id": "C1016",
    "badge6": true,
    "archiveReported": false,
    "fortreeReported": true,
    "action": "Winona",
    "expect": "repeat dialogue, no credit"
  },
  {
    "id": "C1017",
    "badge6": false,
    "allEvidence": true,
    "kleavorResolved": true,
    "action": "report",
    "expect": "no credit"
  },
  {
    "id": "C1018",
    "badge6": true,
    "memorial": false,
    "allEvidence": true,
    "kleavorResolved": true,
    "action": "report",
    "expect": "no credit"
  },
  {
    "id": "C1019",
    "badge6": true,
    "memorial": true,
    "allEvidence": true,
    "kleavorResolved": true,
    "action": "report twice and reload",
    "expect": "one credit"
  },
  {
    "id": "C1020",
    "badge6": false,
    "badge5": true,
    "action": "Field Log",
    "expect": "Wally objective, no archive dispatch"
  }
]
```
Next: verify former Gym entrance predicates and reciprocal retreat, then reconcile current three-floor detention extraction. Production head not pinned; asset library and remaining continuity sources not verified in this pass. Storyboarding only; no runtime edits, compilation or emulator tests.
