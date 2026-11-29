# Route 110 covert scout — hotfix

After Relicrest clearance, hide the four legacy Aqua objects and replace the former fifth with an optional, non-blocking Team Null scout at (8,82). Temporary Psychic M overworld and battle graphics are a civilian disguise pending native Null art. No leader reveal or faction exposition. Trainer 853 is reclaimed from the Brendan placeholder; maximum trainer count and flag offsets remain unchanged. Restore the original Brendan party using a separate audited trainer ID if needed in later development. Original party preserved below.

```text
=== TRAINER_BRENDAN_PLACEHOLDER ===
Name: BRENDAN
Class: Champion
Pic: RS Brendan
Gender: Male
Music: Male
Double Battle: No
AI: Basic Trainer

Sceptile
Level: 84
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe

Blaziken
Level: 85
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe

Swampert
Level: 85
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe

Flygon
Level: 86
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe

Absol
Level: 87
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe

Rayquaza
Level: 90
IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe
- Dragon Ascent
- Dragon Claw
- Extreme Speed
- Earthquake

```

## Native preview art binding
Exact existing male Null 144x32 nine-frame candidate and 64x64 battle draft copied by original blob SHA; indexed palette registered independently. No redesign. Candidate artwork remains provisional pending animation, silhouette and emulator checks. New static graphic IDs appended; existing static IDs unchanged, dynamic graphics base moves by one, so reload from a different map and regression-test save compatibility. Trainer slot and flag layout unchanged.
