# C4 ferry arrival and return — integration fixture
Baseline: neo-emerald/build-25-preview; production successor not reconciled. Predecessor 05e1cff9d9333a09ec3d1bb11ac13a5e0911696a. Authority: 2026-11-28-build26-world-rebuild.md, Dewford section: preserve boat coordinates/paths and dry access. Storyboard only, uncompiled.
## Source bindings
- data/maps/Route109/scripts.inc blob ec81b4fe7e4086f25a83d8e1788758809a86a8b0: Route109_EventScript_MrBriney, Route109_NeoReturnOffer, Route109_EventScript_ChoseNotToSail, Route109_EventScript_SailToDewford.
- data/maps/Route109/map.json blob a60aaf7d89f165075bc5d47eb879e6b1d26d8b99: boat (21,26) elevation 1; Briney (21,24) elevation 3; north connection offset 0.
- data/maps/DewfordTown/scripts.inc blob 59d810265092d51901795cb4a7fccd6fdcf5db77: DewfordTown_NeoSelectSlateportArrival, DewfordTown_NeoTravelOffer, DewfordTown_NeoReturnOffer. Arrival explicitly sets Briney to (21,26) then walks up twice; player exits by walking up three times. Preserve movement and object visibility flags. 
- data/maps/SlateportCity/map.json blob b199bbbf626edef7a6bd4c2320a5f4b38150c6a7: reciprocal south connection offset 0; shipyard warp (26,38).
- include/constants/flags.h blob 47bceb9bb9dcd68a48def077d4002cacc38c8973: FLAG_NEO_C4_SURVEY and FLAG_NEO_C4_REPORTED persistent. Do not allocate IDs.
## Native patch draft
At each of the three existing exact CH3 step 9 dispatches, insert the following line immediately before the existing comparison, respectively. Do not replace entire scripts. Confirm current successor bindings and all writers/clearers of REPORTED before integration; this is a candidate persistent eligibility guard, not verified on imported saves. Existing step-9 behavior remains unchanged.
```asm
@ Route109_EventScript_MrBriney, after lock/faceplayer:
    goto_if_set FLAG_NEO_C4_REPORTED, Route109_NeoReturnOffer
@ Dewford Briney interaction, after lock/faceplayer:
    goto_if_set FLAG_NEO_C4_REPORTED, DewfordTown_NeoTravelOffer
@ DewfordTown_NeoSelectSlateportArrival:
    goto_if_set FLAG_NEO_C4_REPORTED, DewfordTown_NeoSlateportArrival
```
Keep existing SURVEY gate in NeoTravelOffer. Audit whether report implies survey and whether legacy saves can have inconsistent flags; do not silently grant survey or report. No change to vanilla fallback for pre-Ranger eligibility. No battle, reward, flag writes or new art. Existing arrival text directs north to Stern; repeat Field Log should instead use existing current objective after Stern review, never reset to first visit. Proposed neutral repeat arrival text (use only if existing objective dispatch supports it):
```asm
NeoC4_FerryRepeatText:
    .string "BRINEY: SLATEPORT, safe and sound!\\p"
    .string "I'll wait here if you need me.$"
```
## Physical integration
Preserve dock footprint, verify player disembark endpoint from actual movement trace (not assumed from boat coordinate). Test return approach tiles north/west/east of Briney, scripted boarding, and dry corridor to north seam and shipyard warp. Check elevation transitions, metatile behavior, object blockers, and reverse path. No Surf or new warp workaround. If geometry changed, environment owner restores compatible native dock/walkway; asset library location and current collision unverified.
## Acceptance fixtures
```json
[
  {
    "id": "F01",
    "given": "step 9, survey unset",
    "action": "ask Dewford Briney",
    "expect": "no Slateport offer"
  },
  {
    "id": "F02",
    "given": "step 9, survey set",
    "action": "sail Slateport",
    "expect": "Ranger arrival; player and Briney visible; dry exit"
  },
  {
    "id": "F03",
    "given": "reported, step differs from 9",
    "action": "talk Route109 Briney",
    "expect": "Ranger return offer, no Devon Goods"
  },
  {
    "id": "F04",
    "given": "reported and survey set, step differs from 9",
    "action": "Dewford to Slateport",
    "expect": "Ranger travel and arrival dialogue"
  },
  {
    "id": "F05",
    "given": "pre-eligibility",
    "action": "interact with ferry",
    "expect": "existing gate unchanged"
  },
  {
    "id": "F06",
    "given": "Route109 Briney visible",
    "action": "decline then walk away",
    "expect": "controls released, no state change"
  },
  {
    "id": "F07",
    "given": "Route109 Briney visible",
    "action": "board from north",
    "expect": "movement completes; Dewford arrival and controls restored"
  },
  {
    "id": "F08",
    "given": "Route109 Briney visible",
    "action": "board from west",
    "expect": "movement completes; Dewford arrival and controls restored"
  },
  {
    "id": "F09",
    "given": "Route109 Briney visible",
    "action": "board from east",
    "expect": "movement completes; Dewford arrival and controls restored"
  },
  {
    "id": "F10",
    "given": "fresh Slateport arrival, no Surf",
    "action": "walk to shipyard and back",
    "expect": "dry continuous path both directions"
  },
  {
    "id": "F11",
    "given": "imported save at dock",
    "action": "load, travel both ways, save/reload",
    "expect": "no flag reset, duplicate boat or lost NPC"
  },
  {
    "id": "F12",
    "given": "Stern reviewed",
    "action": "return to Slateport and read Field Log",
    "expect": "current objective retained"
  }
]
```
Validation: source text and JSON bindings inspected; fixture syntax generated as JSON; no compilation, emulator or collision verification. Next: development owner reconciles successor and verifies flag writers, then applies guarded dispatch edits and tests physical path.