# A2 — The Buried Furnace
Narrative integration contract; uncompiled. Preview a7322057f0f5b6c4323f6f98a69ae90417486c18; story parent observed 30a50995e439c38e6fd43d62a54f1f2fcd0dc095. Build-26 branch search returned none. A1 prerequisite: 2026-11-29-a1-hale-equipment-save-safe-contract-v1.md (3ed343e9). Sources: world rebuild e1f84182, late override 97c6b216, encounter expansion 51250b9f, cinematic 07d6bb1d, asset library ee0391a1, continuity 01357f60. A3 successor: 2026-11-29-a3-mt-chimney-scene-contract-v1.md. No runtime changes.
## Source bindings
Route111/map.json 1cdeee38 and scripts.inc 87a2415e: existing sandstorm gate Route111_EventScript_ViciousSandstormTrigger incorrectly accepts FLAG_NEO_RELICREST_CLEARANCE; A1 owns correction. Relicrest warp (22,110) remains independent. Existing Route111_EventScript_CheckSetSandstorm and Mirage Tower layout transitions must remain intact. No Sable or A2 label found in Route111 scripts. Camp location inside actual sandstorm region, exact free tiles and both layouts require collision audit; do not place over fossil/ruins/warps. Prefer a dedicated camp entrance if both layouts cannot support stable objects. No numeric IDs assigned. include/constants/trainers.h 7fef1b2f contains TRAINER_PIC_NEO_SABLE and TRAINER_PIC_NEO_MAGMA_M/F; these are pictures, not trainer IDs. event_objects.h 070d23d4 contains OBJ_EVENT_PAL_TAG_NEO_MAGMA, NESSA, VERN; actual graphics bindings must be verified. Asset library records Sable/grunt candidates, not proof of production walking sprites.
## Event contract
All A2_* names below are proposed symbolic bindings, not allocated flags. Reuse existing equivalents after audit. Entry requires A1 complete and goggles; never reset Cayton victory or fossil state. Camp entry briefing activates objective only once. Engineer blocks access to rescue corridor; guard blocks drill controls. Both use native trainerbattle_single with verified allocated trainer IDs, then reinteraction checks defeated flag before advancing. No flag on loss. Two researchers independently escorted to safe staging via existing movement primitives; set each safe flag only after movement completes, release player on every exit. On map load derive positions from safe flags; no duplicate NPCs. Two labeled controls (feed and pressure) independently latch after guard win and both researchers safe. No timed puzzle. Drill visual changes only after both controls. Sable challenges only after shutdown; defeat persists using trainer flag. Survey terminal gives evidence as flag, not inventory item; no bag-full blocker. Set report complete only when both safe, both controls, three wins and evidence; update objective to Route112/Mt Chimney. No Volcanion name, silhouette or encounter here. Optional fossil gallery independent of main mission; no guaranteed Heatmor capture.
## Script draft (engine-style, unresolved bindings deliberately marked)
```asm
Neo_A2_Engineer::
    lock
    faceplayer
    goto_if_defeated TRAINER_A2_ENGINEER_UNALLOCATED, Neo_A2_EngineerDone
    trainerbattle_single TRAINER_A2_ENGINEER_UNALLOCATED, Neo_A2_EngineerIntro, Neo_A2_EngineerLoss
Neo_A2_EngineerDone:
    setflag FLAG_A2_ENGINEER_WIN_UNALLOCATED
    msgbox Neo_A2_EngineerAfter, MSGBOX_DEFAULT
    release
    end
Neo_A2_EngineerIntro:
    .string "We're collecting vital data!\p"
    .string "If we stop now, we could lose\n"
    .string "everything we've learned!$"
Neo_A2_EngineerLoss:
    .string "All right! You win!$"
Neo_A2_EngineerAfter:
    .string "The passage is clear.\n"
    .string "Get those researchers out!$"
```
Verify native battle macro continuation and lock behavior before inclusion. Guard and Sable use same pattern, with independent trainer flags. Controls and rescue are interaction scripts, not automatic coordinate triggers; map-load state reconstruction must not grant rewards.
## Dialogue (native text wrapping draft)
Researcher briefing:
    .string "RANGER! Over here!\p"
    .string "Two researchers are trapped\n"
    .string "beyond the drilling equipment.$"
Nessa:
    .string "Forget the equipment!\p"
    .string "I'll guide them to safety!$"
Vern:
    .string "The pressure is still rising.\p"
    .string "I'll mark a safe route.$"
Guard:
    .string "You can't shut this down!\n"
    .string "Our readings are incomplete!$"
Control before rescue:
    .string "The workers are still inside.\n"
    .string "Get them to safety first.$"
Feed:
    .string "The drill feed has stopped.$"
Pressure:
    .string "The pressure is dropping.$"
Sable:
    .string "HOENN is changing beneath\n"
    .string "our very feet.\p"
    .string "We cannot afford to stop\n"
    .string "every time something goes wrong!$"
Sable defeated:
    .string "Fine. You've made your point.$"
Sable repeat:
    .string "These readings extend far\n"
    .string "beyond this excavation.\p"
    .string "Check MT. CHIMNEY.$"
Terminal:
    .string "Survey readings recorded.\p"
    .string "The signal extends toward\n"
    .string "MT. CHIMNEY.$"
## Encounters
Existing expansion proposals: engineer Numel27/Klink28/Graveler28; guard Houndoom28/Carkol29/Sandslash29; Sable Camerupt30/Excadrill31/Magmar32. Optional Heatmor32. Singles, ordinary competent AI, no mandatory Mega in A2; no changes to Gym teams. Verify species constants, legal moves and trainer AI flags. No claim Sable is embedded agent.
## Field Log priority
A1 incomplete -> report to Hale; engineer not won -> secure survey camp; either researcher unsafe -> rescue researchers; guard not won -> secure controls; either control active -> shut down drill; Sable not won -> confront Sable; evidence missing -> read survey terminal; complete -> investigate Mt Chimney via Route112. Later active/completed campaign takes precedence on imported saves. No forced return to Hale.
## Acceptance fixture
```json
{
  "scene": "A2",
  "status": "uncompiled",
  "tests": [
    {
      "id": "old_cayton_save",
      "expect": "A1 available; fossil state intact"
    },
    {
      "id": "no_goggles",
      "expect": "Relicrest reachable; sandstorm denied"
    },
    {
      "id": "engineer_loss",
      "expect": "no win or rescue credit"
    },
    {
      "id": "one_rescue_reload",
      "expect": "one safe researcher, other remains"
    },
    {
      "id": "control_before_rescue",
      "expect": "denied without state change"
    },
    {
      "id": "guard_loss",
      "expect": "controls remain locked"
    },
    {
      "id": "one_control_reload",
      "expect": "first control remains off"
    },
    {
      "id": "sable_loss",
      "expect": "rescue and shutdown retained"
    },
    {
      "id": "terminal_early",
      "expect": "no completion"
    },
    {
      "id": "full_bag",
      "expect": "evidence flag still recorded"
    },
    {
      "id": "complete_reload",
      "expect": "safe NPCs, inactive drill, no duplicate battle"
    },
    {
      "id": "later_save",
      "expect": "no regression of later objectives"
    },
    {
      "id": "route112_exit",
      "expect": "reciprocal travel without unowned gear"
    },
    {
      "id": "both_layouts",
      "expect": "no collision or Mirage Tower regression"
    }
  ]
}
```
Development owner: integrate A1 gate first, allocate audited trainer/object/flag IDs, bind native script and verify geometry, loss and reentry. Environment owner: red/charcoal tents, drill active/off, barricades, labeled feed/pressure controls, safe staging, approved Sable/grunt/rival graphics. No new concept generation needed. Next batch: earlier Dewford rescue/Relicrest merchant regression if still missing, then post-Wally Littleroot. No compile or emulator validation.
