# C5 desert field sample — integration handoff
Predecessor dc3a55d529c85851b3f33786a15d476ad3303d30 (package retrieved on storyboarding branch). Runtime ref neo-emerald/build-26-production-sprint; head not pinned. Source blobs: Route111/map.json d7839b90e56a016d89b95611488c61ab423f915d; Route111/scripts.inc d695c91bc1a4c52120818884029230bb1279ec8e; data/scripts/neo_relicrest_progression.inc 18746da41d6c5aa28600a4e1863f9ad5975f3fe9; data/scripts/neo_field_log.inc 5e1aec2eef26c3fe34a2e862725b65526c7a6e05. World rebuild Relicrest section retrieved. No new major lore.

## Implementation
Reuse existing nontrainer desert hiker at (14,56), elevation 3, Route111_EventScript_Hiker. Add a dispatch at its entry BEFORE its existing lock: goto_if_set FLAG_NEO_MAUVILLE_BRIEFED, Route111_NeoSurveySample. Preserve original hiker logic for earlier saves. This is a proposed field contact, not a new trainer or asset. Verify physical access and both Route111 layouts before integration; do not move existing objects. Route111 town warp (22,110) remains independent, reciprocal Relicrest warp 0 -> Route111 warp 5. Existing southern desert triggers at (11..14,61) require goggles. Do not use weather or VAR_TEMP_3 as persistent proof. Do not use the sealed Desert Ruins warp or Mirage Tower as a mandatory entrance.

One new symbolic persistent flag is required: FLAG_NEO_DESERT_SAMPLE (UNALLOCATED; developer must audit unused save-compatible slot and all writers, never guess numeric value). Existing completed pyramid report or summit/badge progression bypasses new requirement. Do not clear any existing flags. No new items or battle rewards. Existing Sable battle remains unchanged.

```asm
Route111_NeoSurveySample:
	lock
	faceplayer
	goto_if_set FLAG_NEO_PYRAMID_REPORT, Route111_NeoSurveyDone
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, Route111_NeoSurveyDone
	goto_if_set FLAG_BADGE03_GET, Route111_NeoSurveyDone
	goto_if_unset FLAG_NEO_RELIC_BADGE, Route111_NeoSurveyWait
	checkitem ITEM_GO_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Route111_NeoSurveyWait
	goto_if_set FLAG_NEO_DESERT_SAMPLE, Route111_NeoSurveyDone
	msgbox Route111_NeoSurveySampleText, MSGBOX_DEFAULT
	setflag FLAG_NEO_DESERT_SAMPLE
	goto Route111_NeoSurveyExit
Route111_NeoSurveyDone:
	msgbox Route111_NeoSurveyDoneText, MSGBOX_DEFAULT
	goto Route111_NeoSurveyExit
Route111_NeoSurveyWait:
	msgbox Route111_NeoSurveyWaitText, MSGBOX_DEFAULT
Route111_NeoSurveyExit:
	release
	end
Route111_NeoSurveySampleText:
	.string "HALE sent you? Good timing.\\p"
	.string "I've collected ash from the\\n"
	.string "sand here. Take these readings\\l"
	.string "to the RELICREST surveyor.$"
Route111_NeoSurveyDoneText:
	.string "The readings are in your log.\\n"
	.string "Stay safe out there, RANGER.$"
Route111_NeoSurveyWaitText:
	.string "Get your expedition kit from\\n"
	.string "HALE before entering the sand.$"
```

At Relicrest_NeoPyramidBrief, retain existing first check for FLAG_NEO_PYRAMID_REPORT. Insert before existing msgbox: goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, Relicrest_NeoPyramidRepeat; goto_if_set FLAG_BADGE03_GET, Relicrest_NeoPyramidRepeat; goto_if_unset FLAG_NEO_DESERT_SAMPLE, Relicrest_NeoPyramidNeedSample. Existing report and Route112 hide flag writers remain unchanged. Append:
```asm
Relicrest_NeoPyramidNeedSample:
	msgbox Relicrest_NeoPyramidNeedSampleText, MSGBOX_DEFAULT
	release
	end
Relicrest_NeoPyramidNeedSampleText:
	.string "Find our field contact in the\\n"
	.string "ROUTE 111 desert first.\\p"
	.string "Bring back the ash readings.$"
```
Field Log: in NeoLog_SummitStatus after existing report check, add goto_if_unset FLAG_NEO_DESERT_SAMPLE, NeoLog_DesertSample. Append label with msgbox then goto NeoLog_Close. Text: "Enter the ROUTE 111 desert.\\n" / "Find the hiker near the tower.$". Update first-time Hale briefing destination accordingly, retaining equipment instructions. No new art required; existing hiker sprite. No loss callback needed; optional existing route trainers retain original parties and AI. Retreat/blackout/reload preserves sample; no forced warp.

## Acceptance fixtures (not executed)
```json
[
  {
    "id": "D01",
    "state": "pre-Cayton",
    "expect": "town accessible without goggles; original hiker behavior"
  },
  {
    "id": "D02",
    "state": "briefed, no sample",
    "expect": "surveyor refuses report; log points desert"
  },
  {
    "id": "D03",
    "state": "briefed, goggles, desert hiker",
    "expect": "sample flag set once"
  },
  {
    "id": "D04",
    "state": "sample, blackout or reload",
    "expect": "sample retained; report available"
  },
  {
    "id": "D05",
    "state": "sample, surveyor",
    "expect": "existing report and Route112 hide flags set"
  },
  {
    "id": "D06",
    "state": "old save report already set",
    "expect": "no replay or new gate"
  },
  {
    "id": "D07",
    "state": "old save summit or badge3 set",
    "expect": "no regression or forced sample"
  },
  {
    "id": "D08",
    "state": "both Route111 layouts",
    "expect": "hiker reachable and retreat safe; no collision with tower"
  },
  {
    "id": "D09",
    "state": "briefed, missing goggles",
    "expect": "recover via Hale; no sample until equipped"
  }
]
```
Integration blockers: allocate audited flag, verify all report consumers and actual map collision, verify text width in engine, compile and emulator-test. No runtime edit or compiled claim. Next batch: Mt Chimney existing dual-faction scripts and explicit Volcanion objective.
