# C4 Dewford regression patch draft and fixture — 2026-11-29
Source: neo-emerald/build-25-preview, exact blobs below. Storyboarding only; not compiled. Preserve existing flags and trainer IDs.

## Confirmed defects
* DewfordTown warp index 1 at (6,9) targets GraniteCave_1F index 5, which is the clinic entrance, not a surface return. Index 2 at (8,12) targets 1F index 0, whose return is Route106 index 0. Preserve index ordering; inspect terrain and choose canonical dry entrance; do not repurpose clinic index 5. Route106 index 0 and 1F index 0 are reciprocal. Town blob 6e99633d; 1F 439e81a4; Route106 a25aebf9.
* SurveyStation object (7,4) binds DewfordUnderground_SurveyIdle, which always says speak to Brawly, even after rescue. Existing GraniteCave_NeoRefugeSurveyor is unsafe to bind unchanged: it sets assistant-safe and readings without Rill. Station blob 077484cc; 1F scripts 17dcf525; rescue scripts 210a411e.
* GraniteCave_NeoReadingMissing displays no message and releases no lock (ends directly). Replace body with msgbox GraniteCave_NeoReadingMissingText, MSGBOX_DEFAULT; release; end.
* Existing B5 assistant checks TRAINER_GRUNT_UNUSED and sets both assistant-safe and readings. Preserve this behavior for imported saves. Do not clear flags or force replay of already completed survey.

## Proposed native script replacement (apply to existing label, not duplicate)
```asm
DewfordUnderground_SurveyIdle::
    lock
    faceplayer
    goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
    goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, DewfordUnderground_StationMissing
    goto_if_unset FLAG_NEO_C4_READING_CHECKED, DewfordUnderground_StationMissing
    msgbox GraniteCave_NeoReadingText, MSGBOX_DEFAULT
    release
    end
DewfordUnderground_StationMissing:
    msgbox DewfordUnderground_StationMissingText, MSGBOX_DEFAULT
    release
    end
DewfordUnderground_StationMissingText:
    .string "Find the assistant on B5F.\n"
    .string "Recover the pressure readings.$"
```
Draft uses verified labels; new labels require collision check. Do not add flags. Existing 1F warden is directions only; roster is RefugeHall (6,6), GraniteCave_NeoRefugeCrew, which requires all three rescue flags. Hiker final report requires crew and readings; Briney offers Slateport only after FLAG_NEO_C4_SURVEY during step 9. Repeatable log: Brawly B2F -> worker B3F -> courier B4F -> Rill B5F -> assistant B5F -> roster RefugeHall -> Hiker 1F -> Briney -> Stern shipyard. No new battle or party proposed; trainer table not retrieved.

## Verified warp and object fixtures
B2F index 5 <-> B3F index 0; B3F index 1 <-> B4F index 0; B4F index 1 <-> B5F index 0. B3/B4 entry (3,2), exit (20,15); B5 entry (3,2). Worker and courier each (11,7), elevation 3, hidden by respective SAFE flag; B5 assistant (11,7), Rill (19,13), both flag 0. B5 descent is sign at (20,15), not warp; keep sealed. B2F index 6 (20,14) leads Gym index 0; both Gym exits return index 6. Gate object same coordinate, FLAG_TEMP_1; transition calls DewfordTown_NeoGateVisibility, sets metatile 0x3B0 when locked. Brawly battle script independently checks badges 1–6 and awards badge 7. Preserve. Verify collision and gym trainer bypass in emulator; no surface gym warp in inspected town JSON.
Blobs B2F eec0b329, B3F c288c55f, B4F de012202, B5F e9bef6bc, Gym 521f2d6c, Gym script c217e170, B2F script ecefe79d, RefugeHall 598ab2d1.

## Machine-readable acceptance fixture
```json
{
  "cases": [
    {
      "id": "C4-01",
      "given": "fresh step 9",
      "action": "walk ferry to cave and back",
      "expect": "dry reciprocal route; no clinic misroute"
    },
    {
      "id": "C4-02",
      "given": "no brief",
      "action": "talk station and lower residents",
      "expect": "brief guidance; no rescue flags"
    },
    {
      "id": "C4-03",
      "given": "brief",
      "action": "decline worker then accept; reload",
      "expect": "worker flag only after accept; hidden on reload"
    },
    {
      "id": "C4-04",
      "given": "worker safe only",
      "action": "talk Rill",
      "expect": "courier guidance; no battle"
    },
    {
      "id": "C4-05",
      "given": "both safe",
      "action": "lose to Rill then return",
      "expect": "both safe flags retained; retry available"
    },
    {
      "id": "C4-06",
      "given": "Rill undefeated",
      "action": "talk station",
      "expect": "no assistant or readings flags granted"
    },
    {
      "id": "C4-07",
      "given": "Rill defeated",
      "action": "talk B5 assistant then station",
      "expect": "both flags set; station acknowledges report"
    },
    {
      "id": "C4-08",
      "given": "crew checked only",
      "action": "talk Hiker",
      "expect": "readings guidance; movement restored"
    },
    {
      "id": "C4-09",
      "given": "all checks",
      "action": "report then sail",
      "expect": "survey set; Slateport offered; repeat safe"
    },
    {
      "id": "C4-10",
      "given": "0–5 badges",
      "action": "attempt B2F gym entry",
      "expect": "no Gym challenge or badge"
    },
    {
      "id": "C4-11",
      "given": "6 badges",
      "action": "enter and exit gym",
      "expect": "reciprocal route; Brawly eligible"
    },
    {
      "id": "C4-12",
      "given": "imported completed survey or Cayton victory",
      "action": "visit Dewford and reload",
      "expect": "no reset or duplicate rewards"
    }
  ]
}
```
Assets: approved Brawly and Rill native sprites, dry boardwalk, refuge signs, support braces, Aqua equipment; collision and palette not validated. Trainer table paths src/data/trainers.h, src/data/trainers/trainers.h and src/data/trainer_parties.h returned 404; B6F map also 404, consistent with sealed sign but not proof of absence elsewhere. Next: development applies script replacements and audits blockdata/warp anchors, then emulator tests; story next ruined Littleroot after Wally.
