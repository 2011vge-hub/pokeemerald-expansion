# C6 Flannery — bounded reward and transition handoff
Prior deliverable 8a3baddd76a6df0cab3b01a0c14e3f45e2e21d68 retrieved. Runtime branch neo-emerald/build-26-production-sprint. Gym scripts blob a46d5035e647e32718c336efb29e03d836fdc7ba; Field Log blob 5e1aec2eef26c3fe34a2e862725b65526c7a6e05; trainer party blob 40c7666f750ee4113f02ec9074db7d94654d64be. Authority: approved world rebuild Lavaridge/Slateport sections and current directive. No new IDs or art.

## Safe independent patch draft
In data/maps/LavaridgeTown_Gym_1F/scripts.inc replace only existing text label:
```asm
LavaridgeTown_Gym_1F_Text_FlanneryPostBattle:
    .string "You handled the summit and my GYM.\p"
    .string "Head back to SLATEPORT.\p"
    .string "Ask STERN about the equipment\n"
    .string "shipped to MT. CHIMNEY.$"
```
Also insert immediately after call Neo_PortablePC_Issue in existing FlanneryDefeated callback, before release/end, only after confirming helper returns with usable message state:
```asm
    msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostBattle, MSGBOX_DEFAULT
```
Independent Field Log patch in data/scripts/neo_field_log.inc: replace NeoLog_SummitReportText with:
```asm
NeoLog_SummitReportText:
    .string "HALE: Summit report received.\n"
    .string "I'll look into VOLCANION.\p"
    .string "Check your FIELD LOG for\n"
    .string "your next assignment.$"
```
This avoids sending a post-Flannery imported save back to Flannery when first filing summit report. Existing NeoLog_SummitStatus dispatch already sends badge3 holders to NeoLog_SummitBadge and Slateport shipyard, then badge4 to grid investigation. Preserve mission credit guard FLAG_NEO_HALE_SUMMIT_REPORTED. No new log flags. Repeat log is read-only except existing explicit report call.

## Reward recovery dependency (not safe to install yet)
Existing entry checks FLAG_BADGE01_GET, FLAG_BADGE02_GET, then FLAG_BADGE03_GET, then FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY. Existing trainerbattle_single TRAINER_FLANNERY_1 callback sets badge3 and calls Overheat, Match Call, then Neo_PortablePC_Issue. Existing repeat path checks rematch before pending TM; no explicit PC recovery. Locate helper definition with git grep -n 'Neo_PortablePC_Issue' on production checkout; guessed data/scripts/neo_portable_pc.inc returned HTTP 404. data/event_scripts.s includes no matching portable filename. Do not assume helper idempotence or item symbol. Once verified, add badge3-only recovery dispatch before rematch check, call helper only when existing issuance state permits, preserve pending TM and rematch behavior. If badge3 set but trainer defeat bit absent, do not replay first victory or increment VAR_PETALBURG_GYM_STATE; audit imported-save provenance before reconciling existing defeat bit. Never clear existing badge or trainer flags. No new rewards on loss.

## Party and assets
Verified TRAINER_FLANNERY_1 single, Basic Trainer / Risky: Camerupt28, Torkoal29 Drought, Salazzle30, Talonflame31, Arcanine32, Houndoom34 @ Houndoominite. Preserve moves and AI; verify actual Mega activation. Existing rematch double remains unchanged. No new asset dependency for text; existing Flannery graphics preserved. Evacuation visuals remain separate map work.

## Regression fixtures (specification, not executed)
```json
[
  {
    "id": "F01",
    "pre": "badge2 absent",
    "action": "talk",
    "expect": "no battle"
  },
  {
    "id": "F02",
    "pre": "badge2 set, summit unresolved",
    "action": "talk",
    "expect": "summit wait"
  },
  {
    "id": "F03",
    "pre": "eligible",
    "action": "lose",
    "expect": "no badge or PC"
  },
  {
    "id": "F04",
    "pre": "eligible",
    "action": "win",
    "expect": "badge3, TM, PC once; Slateport objective"
  },
  {
    "id": "F05",
    "pre": "badge3 set, TM pending",
    "action": "talk with space",
    "expect": "TM once"
  },
  {
    "id": "F06",
    "pre": "badge3 set, PC missing",
    "action": "talk",
    "expect": "recover only after helper audit"
  },
  {
    "id": "F07",
    "pre": "badge3 set, summit report absent",
    "action": "call Hale twice",
    "expect": "credit once; no stale Flannery instruction"
  },
  {
    "id": "F08",
    "pre": "badge3 set, trainer bit absent",
    "action": "talk",
    "expect": "no duplicate victory or gym state increment"
  },
  {
    "id": "F09",
    "pre": "badge4 set",
    "action": "read log",
    "expect": "Mauville grid objective"
  },
  {
    "id": "F10",
    "pre": "eligible",
    "action": "battle",
    "expect": "verify Houndoom Mega activation"
  }
]
```
Next: Stern shipyard manifest and Tidal Gym eligibility. Storyboard draft only; no runtime edit, compile or emulator test.
