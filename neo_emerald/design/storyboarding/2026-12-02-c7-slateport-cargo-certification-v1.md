# C7 Slateport cargo certification — integration draft, 2026-12-02
Previous recorded deliverable fa6b82d8b9c4762f1d746aeea1a2ebb416eb2eac retrieved. Runtime branch neo-emerald/build-26-production-sprint. Authority: encounter-expansion-v1 B1/B2 (blob 51250b9f044824cec06e9a0bb0aefb775d48aab2), asset library 179f6158f63466cbf96cf2c450a54935c5e143be. This is a draft, not compiled.
## Verified bindings and hazards
- data/maps/SlateportCity_SternsShipyard_2F/scripts.inc dfce8c127af47a21672c352151bc2bf341ce144a: NeoSlateport_Stern and NeoSlateport_TidalDoor allow badge3 directly into gym.
- data/maps/SlateportCity_TidalGym/scripts.inc c2d9427acc348bbc217aab49c3ad07bfd31bfec6: TidalGym_SternChallenge checks badge4 first, then badge3, then TRAINER_NEO_STERN; badge4 and Scald reward path already exists. Preserve roster and rewards.
- data/maps/SlateportCity_SternsShipyard_1F/map.json 915f3b2f1540e1f29c318375b6efefe9816e9704: Dock (5,5), scientists (10,7), (18,8); scripts blob 2a771f7fa9614e0d744595fc7679f17bfe42d2c3. These are fallback evidence contacts if warehouse unavailable; prefer actual warehouse records. No new coordinates asserted.
- data/maps/SlateportCity_Harbor/map.json 1c92c77048277f4143cafbbae606fda03fe72818 and scripts 674b05e491f6612e9bf99bac1675830405908e73: legacy Archie/grunt objects have no interaction and are hidden by NeoHarbor_DisableLegacyScene. Do not reuse their flags or reactivate submarine theft. Harbor exits remain usable.
- data/scripts/neo_field_log.inc 5e1aec2eef26c3fe34a2e862725b65526c7a6e05: NeoLog_SummitBadge checks badge4 then displays NeoLog_SummitBadgeText.
- src/data/trainers.h retrieval returned HTTP 404; Rill trainer identity not verified. Do not allocate or reuse trainer ID until actual table audited.
## Native draft
All FLAG_NEO_CARGO_* below are proposed symbolic placeholders; allocate only after save-layout audit. Do not install gate until every required interaction is accessible. Preserve first-visit C4 flags and all original warp indices.
In NeoSlateport_Stern replace badge3 dispatch with badge4 -> existing GymDirections, badge3 -> NeoCargo_Office. In NeoSlateport_TidalDoor after badge3 check, badge4 -> existing question path, otherwise require CERTIFIED. In TidalGym_SternChallenge after badge3 check insert:
```asm
    goto_if_unset FLAG_NEO_CARGO_CERTIFIED, NeoCargo_GymWait
```
Append shared labels (include once):
```asm
NeoCargo_Office:
    goto_if_set FLAG_NEO_CARGO_CERTIFIED, NeoSlateport_SternGymDirections
    goto_if_unset FLAG_NEO_CARGO_MANIFEST, NeoCargo_OfficeWait
    goto_if_unset FLAG_NEO_CARGO_SEAL, NeoCargo_OfficeWait
    goto_if_unset FLAG_NEO_CARGO_BERTH, NeoCargo_OfficeWait
    goto_if_unset FLAG_NEO_CARGO_INTERCEPTED, NeoCargo_OfficeWait
    goto_if_unset FLAG_NEO_CARGO_PUMP_SAFE, NeoCargo_OfficeWait
    setflag FLAG_NEO_CARGO_CERTIFIED
    msgbox NeoCargo_CertifiedText, MSGBOX_DEFAULT
    release
    end
NeoCargo_OfficeWait:
    msgbox NeoCargo_OfficeText, MSGBOX_DEFAULT
    release
    end
NeoCargo_GymWait:
    msgbox NeoCargo_OfficeText, MSGBOX_DEFAULT
    release
    end
NeoCargo_Manifest::
    lock
    goto_if_unset FLAG_BADGE03_GET, NeoCargo_NotYet
    msgbox NeoCargo_ManifestText, MSGBOX_DEFAULT
    setflag FLAG_NEO_CARGO_MANIFEST
    release
    end
NeoCargo_Seal::
    lock
    goto_if_unset FLAG_BADGE03_GET, NeoCargo_NotYet
    msgbox NeoCargo_SealText, MSGBOX_DEFAULT
    setflag FLAG_NEO_CARGO_SEAL
    release
    end
NeoCargo_Berth::
    lock
    goto_if_unset FLAG_BADGE03_GET, NeoCargo_NotYet
    msgbox NeoCargo_BerthText, MSGBOX_DEFAULT
    setflag FLAG_NEO_CARGO_BERTH
    release
    end
NeoCargo_NotYet:
    msgbox NeoCargo_NotYetText, MSGBOX_DEFAULT
    release
    end
NeoCargo_OfficeText:
    .string "STERN: Check the cargo records.\\p"
    .string "Find the manifest, seal and log.\\p"
    .string "Secure the crew and the cargo.\\n"
    .string "Then report back here.$"
NeoCargo_ManifestText:
    .string "Manifest M-17: equipment listed.\\n"
    .string "Arrival not confirmed.$"
NeoCargo_SealText:
    .string "The seal matches the equipment\\n"
    .string "recovered at MT. CHIMNEY.$"
NeoCargo_BerthText:
    .string "Two shipments share one code.\\n"
    .string "Their destinations differ.$"
NeoCargo_NotYetText:
    .string "The records are being checked.$"
NeoCargo_CertifiedText:
    .string "STERN: Good work, RANGER.\\p"
    .string "I'll send the records to WATTSON.\\n"
    .string "The tidal deck is open to you.$"
```
Evidence bindings: three separate sign events on reachable warehouse fixtures; if fallback needed use existing Dock and scientist contacts with badge3/no badge4 dispatch, preserving original scripts otherwise. For Dock use releaseall rather than release if retaining lockall. No mandatory new map until reciprocal exits verified.
## Interception and rescue
Proposed Rill party Lanturn37/Dhelmise38/Sharpedo39, no forced Mega; preserve existing identity and any existing approved roster instead. Optional guard Pelipper35/Lanturn36/Crawdaunt36. Mandatory Rill interaction requires all three evidence flags; use audited distinct trainer identity, trainerbattle_no_intro and set INTERCEPTED only after victory; if trainer already defeated on reentry, reconcile only verified same encounter identity. Loss leaves flags unchanged. Pump control accessible after interception, sets PUMP_SAFE once after crew safety dialogue. Caspian follow-up at pump: "Get the crew out first.\\p" / "We need the ocean we have\\n" / "to live." Do not reveal embedded agents. Reentry shows safe crew and inactive pump based on persistent state; no movement sequence until collision tested. No mandatory capture or extra item. No mission XP duplication. Existing badge4 holders bypass new gate and never lose badge/reward. 
Field Log: badge4 -> existing next objective; otherwise first missing evidence -> "Check the shipyard cargo records."; all evidence but interception pending -> "Intercept NEO AQUA at the cargo site."; pump pending -> "Secure the crew and stop the pump."; all complete but uncertified -> "Report to STERN at his office."; certified -> "Challenge STERN on the tidal deck." Keep repeat read-only.
Asset handoff: warehouse records, seal/crate, berth log, Aqua pump (active/inactive), existing Caspian art, audited Rill art and worker sprites. No new character design. Do not use vanilla Archie scene. 
## Regression fixtures (not executed)
```json
[
  {
    "id": "S01",
    "pre": "badge3 absent",
    "action": "office/door/gym",
    "expect": "no challenge; C4 preserved"
  },
  {
    "id": "S02",
    "pre": "badge3 only",
    "action": "direct warp and talk",
    "expect": "no challenge"
  },
  {
    "id": "S03",
    "pre": "badge3",
    "action": "read records in any order twice",
    "expect": "three flags only"
  },
  {
    "id": "S04",
    "pre": "all records",
    "action": "lose Rill",
    "expect": "no interception credit"
  },
  {
    "id": "S05",
    "pre": "all records",
    "action": "win Rill, reload",
    "expect": "interception persists"
  },
  {
    "id": "S06",
    "pre": "intercepted",
    "action": "pump then reload",
    "expect": "crew safe; no duplicate reward"
  },
  {
    "id": "S07",
    "pre": "all tasks",
    "action": "office twice",
    "expect": "certified once"
  },
  {
    "id": "S08",
    "pre": "certified",
    "action": "lose Stern",
    "expect": "no badge4"
  },
  {
    "id": "S09",
    "pre": "certified",
    "action": "win Stern with full bag",
    "expect": "badge4 once; Scald retry"
  },
  {
    "id": "S10",
    "pre": "imported badge4",
    "action": "office/door/gym/log",
    "expect": "no forced cargo replay; Mauville objective"
  },
  {
    "id": "S11",
    "pre": "any",
    "action": "enter harbor",
    "expect": "no Archie scene; exits work"
  }
]
```
Next: locate warehouse and actual Rill trainer table, bind rescue visuals, then Wattson blackout. Runtime integration, compile and emulator tests not performed.
