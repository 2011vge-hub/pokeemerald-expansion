# C4 regression fixture — Dewford rescue and exit, 2026-12-01
Scope: storyboard only; not compiled. Baseline build-25-preview; production sprint diverged and must be reconciled before applying. H2 checkpoint c72ce1a956f167ce46bd799d984f5f652d923778.
Authority: 2026-11-28-build26-world-rebuild.md, Dewford section (genuine rescue, dry ferry access, B6 sealed, Brawly locked until six badges). No new lore.
## Verified bindings
- data/maps/GraniteCave_B4F/map.json blob de0122021efdd42746f90b1061f9a4508eea1928: courier (11,7), DewfordUnderground_Courier, FLAG_NEO_C4_COURIER_SAFE, elevation 3. Preserve visibility flag.
- data/maps/GraniteCave_B5F/map.json blob e9bef6bcf2bc09c5054b4a8480974d53a3e2c98d: assistant (11,7), DewfordUnderground_Assistant, flag 0; Aqua (19,13), DewfordUnderground_Aqua. Preserve existing objects.
- B4F warp index 1 (20,15) -> B5F index 0 (3,2) -> B4F index 1. B4F index 0 (3,2) -> B3F index 1; verify reverse separately. Collision not verified.
- B5F trigger (20,14), VAR_TEMP_2=1, and sign (20,15) both call DewfordUnderground_EventScript_B6DescentBlocked. Preserve.
- data/maps/DewfordTown/scripts.inc blob 59d810265092d51901795cb4a7fccd6fdcf5db77: DewfordTown_NeoSelectSlateportArrival called by boat flow; verify destination and dry collision before changing.
## Integration patch contract
Prior investigation reported refuge surveyor writes FLAG_NEO_C4_ASSISTANT_SAFE; shared definition not retrieved this run. Locate all writers before editing. Remove only premature refuge write if still present. Do not clear any existing rescue flags, even on imported saves. Assistant interaction must retain existing encounter prerequisites, then set existing flag once after successful rescue. Repeat interaction must not award again. Worker/courier visibility flags remain unchanged. Crew report derives completion from all three flags, never increments a counter on repeated dialogue. Preserve existing reward guard and progression state; if absent, allocate only through existing project registry after audit. No new battle or party changes.
## Native script fragment (draft; splice into existing assistant entry before first-time logic, not a replacement)
```asm
    goto_if_set FLAG_NEO_C4_ASSISTANT_SAFE, NeoC4_AssistantAlreadySafe
    @ Existing first-time rescue logic follows unchanged.
NeoC4_AssistantAlreadySafe:
    msgbox NeoC4_Text_AssistantSafe, MSGBOX_NPC
    end
NeoC4_Text_AssistantSafe:
    .string "I'm safe now, RANGER.\n"
    .string "Report back to the refuge.$"
NeoC4_Text_RefugePending:
    .string "Three crew members went below.\n"
    .string "Check the deeper galleries.$"
NeoC4_Text_RefugeComplete:
    .string "All three crew members are safe.\n"
    .string "Report to the crew coordinator.$"
```
Use existing lock/release convention: if insertion follows lock, release before end and use MSGBOX_DEFAULT instead. Refuge text must reflect actual flag state; no rescue writes. Field Log is read-only: show individual missing floor (B3/B4/B5), or report objective when all safe; after report use existing Slateport objective. No new IDs. Asset dependency: existing worker/courier/assistant sprites, walkable stair metatiles and dry ferry route; no new art required.
## Machine-readable acceptance cases
```json
[
  {
    "id": "C4-01",
    "given": "fresh rescue; all flags unset",
    "action": "talk to refuge surveyor twice",
    "expect": "no rescue flag changes"
  },
  {
    "id": "C4-02",
    "given": "courier not safe",
    "action": "rescue B4F courier; leave and return",
    "expect": "courier hidden; flag retained"
  },
  {
    "id": "C4-03",
    "given": "assistant not safe",
    "action": "complete existing B5F rescue",
    "expect": "assistant flag set once"
  },
  {
    "id": "C4-04",
    "given": "assistant safe",
    "action": "talk to assistant twice",
    "expect": "safe dialogue; no duplicate reward"
  },
  {
    "id": "C4-05",
    "given": "imported save with assistant safe",
    "action": "load and talk to surveyor",
    "expect": "flag retained"
  },
  {
    "id": "C4-06",
    "given": "one rescue missing",
    "action": "crew report",
    "expect": "no completion or reward"
  },
  {
    "id": "C4-07",
    "given": "all three safe",
    "action": "report twice; save and reload",
    "expect": "one reward; next objective retained"
  },
  {
    "id": "C4-08",
    "given": "B4F",
    "action": "walk to B5F and return",
    "expect": "reciprocal walkable exits"
  },
  {
    "id": "C4-09",
    "given": "pre-postgame B5F",
    "action": "attempt B6 descent",
    "expect": "blocked; retreat possible"
  },
  {
    "id": "C4-10",
    "given": "rescue complete",
    "action": "take Briney to Slateport",
    "expect": "dry walkable arrival; no Surf"
  },
  {
    "id": "C4-11",
    "given": "fewer than six badges",
    "action": "approach Brawly",
    "expect": "challenge blocked"
  },
  {
    "id": "C4-12",
    "given": "partial rescue",
    "action": "blackout then return",
    "expect": "completed flags retained; remaining NPCs reachable"
  }
]
```
Validation: source map JSON inspected; script fragment and cases are uncompiled proposals. Shared rescue definitions, asset library, consolidated continuity, successor ancestry and collision remain outstanding. Next batch: resolve shared script writers and apply guarded runtime patch by development owner; then verify Briney arrival.
