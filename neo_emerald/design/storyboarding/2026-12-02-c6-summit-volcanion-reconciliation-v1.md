# C6 summit — bounded runtime reconciliation
Prior deliverable 085cae8ed82c529fa0fd24afe07719ef97471e67 (retrieved). Runtime branch neo-emerald/build-26-production-sprint, scripts blob 386a65141778d62973bdc2392ee32ad59681b19f, map blob e60333e6961d6cc94c7cb385a0f9c4680ceb2d5b. Authority: 2026-11-28-campaign-encounter-expansion-v1.md A3; ASSET_LIBRARY.md. Existing Vesta battle and Caspian encounter supersede speculative encounter roster; no new battle or IDs in this batch.

## Exact patch draft (not compiled)
In data/maps/MtChimney/scripts.inc replace only the following text labels, not their callers. Vesta must explicitly name the shared objective, Caspian must distinguish marine restoration from destruction, and neither confirms a sighting. Native wrapping draft:
```asm
MtChimney_NeoVestaText:
    .string "VESTA: Open the main vent.\p"
    .string "CERULEDGE, guard the controls.\p"
    .string "We're tracking VOLCANION.\n"
    .string "The signal matches RELICREST.\p"
    .string "NEO AQUA wants the same readings.\n"
    .string "We can't let them take our work.$"

MtChimney_NeoVestaRetreatText:
    .string "VESTA: Close the vent.\n"
    .string "Get everyone off the summit.\p"
    .string "We found a signal, not VOLCANION.\n"
    .string "We're leaving with our chart.$"

MtChimney_NeoCaspianText:
    .string "CASPIAN: We seek VOLCANION too.\p"
    .string "The pressure matches readings\n"
    .string "we've taken beneath the sea.\p"
    .string "We need the ocean we have\n"
    .string "to survive, not a larger one.\p"
    .string "But a signal isn't proof.\n"
    .string "Neither team has found it here.\p"
    .string "The vent is closed. Get the\n"
    .string "workers down to LAVARIDGE.\p"
    .string "Tell HALE to check the harbor.\n"
    .string "Our equipment came via SLATEPORT.$"

MtChimney_NeoAlreadyResolvedText:
    .string "The summit operation is over.\n"
    .string "Check your RANGER FIELD LOG.$"
```
In MtChimney_EventScript_Archie, replace the two consecutive call_if lines with a mutually exclusive dispatch:
```asm
    goto_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_NeoCaspianRepeatDispatch
    call MtChimney_EventScript_ArchieGoStopTeamMagma
    goto MtChimney_NeoCaspianApproachDone
MtChimney_NeoCaspianRepeatDispatch:
    call MtChimney_EventScript_ArchieBusyFighting
MtChimney_NeoCaspianApproachDone:
```
Keep original closemessage through end immediately after new Done label. Existing intro helper does not set flag; existing common tail sets it. Preserve after-battle fallback intro and all hide flag writes. Existing completion path sets FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY only after Caspian dialogue; no completion on loss. Preserve FLAG_NEO_PYRAMID_REPORT gate and add FLAG_NEO_MAUVILLE_BRIEFED check immediately after it for unresolved encounters only, using existing MtChimney_NeoWait (update wait text to mention Hale). Existing completed saves bypass both. Do not add a mandatory Caspian battle without approved roster reconciliation.

## Verified bindings and dependencies
Caspian (24,19) LOCALID_MT_CHIMNEY_ARCHIE uses OBJ_EVENT_GFX_NEO_CASPIAN; Vesta (13,6) LOCALID_MT_CHIMNEY_MAXIE uses OBJ_EVENT_GFX_NEO_VESTA; Sable (12,11) LOCALID_MT_CHIMNEY_TABITHA; Dhelmise (23,19) and Ceruledge (12,7) already bound. Existing removeobject lists match all 16 Magma and 7 Aqua objects (including leaders); no renumbering. Cookie vendor and Aqua grunt share (19,39), verify mutually exclusive visibility on reload. Preserve armor salvage and meteorite rewards. Existing TRAINER_MAXIE_MT_CHIMNEY in src/data/trainers.party: Charmeleon23, Magmar24, Ceruledge25, Camerupt26 @ Cameruptite; Basic Trainer / Smart Switching / Ace Pokemon, single battle. Preserve current party and AI; no claim Mega activation tested. Caspian battle absent from this scene; A3 proposed battle remains separate approval/reconciliation dependency. Existing asset references are not proof of visual rendering. No new art needed for this text patch. Physical approach/exit movements currently branch on VAR_FACING east/north only; test all reachable interaction sides before changing choreography. No forced teleport. Field Log should use existing summit completion dispatch to Lavaridge before badge3, then Slateport after badge3; exact shared log labels not retrieved this pass, do not invent. Evacuation/control interactions from A3 remain separate physical implementation dependency.

## Machine-readable regression fixture (specification only)
```json
[
  {
    "id": "C6-01",
    "pre": "report absent",
    "action": "talk Vesta",
    "expect": "no battle or completion"
  },
  {
    "id": "C6-02",
    "pre": "report set, briefing absent, summit unresolved",
    "action": "talk Vesta",
    "expect": "no battle; Hale recovery"
  },
  {
    "id": "C6-03",
    "pre": "eligible",
    "action": "lose Vesta battle",
    "expect": "no completion; both factions remain; retry"
  },
  {
    "id": "C6-04",
    "pre": "eligible, Caspian never spoken to",
    "action": "win Vesta",
    "expect": "Caspian introduction then objective dialogue before removal"
  },
  {
    "id": "C6-05",
    "pre": "eligible",
    "action": "speak Caspian twice",
    "expect": "intro once; repeat once"
  },
  {
    "id": "C6-06",
    "pre": "eligible",
    "action": "win Vesta from each reachable side",
    "expect": "no movement lock; both factions removed after dialogue"
  },
  {
    "id": "C6-07",
    "pre": "summit complete imported save",
    "action": "reload summit",
    "expect": "no replay; vendor accessible; flags preserved"
  },
  {
    "id": "C6-08",
    "pre": "summit complete",
    "action": "recover meteorite and armor; repeat",
    "expect": "existing one-time reward behavior unchanged"
  },
  {
    "id": "C6-09",
    "pre": "summit complete, badge3 absent",
    "action": "read Field Log",
    "expect": "Lavaridge; after badge3 Slateport"
  },
  {
    "id": "C6-10",
    "pre": "eligible",
    "action": "observe battle and dialogue",
    "expect": "Vesta Mega behavior tested; no Volcanion sprite, capture or confirmed sighting"
  }
]
```
Next: reconcile Flannery gym gate, reward and Field Log, then Slateport manifest. This is a storyboard-only draft; no runtime edit, compile or emulator test.
