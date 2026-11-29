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

## Linker correction
Brendan 853 is referenced by an existing script and has been restored, including his full champion party. Use retired vanilla Route 110 rival slot 521 instead, keeping its original constant as a compatibility alias. The vanilla Route 110 rival is hidden by the Neo transition script. Original legacy party follows. This avoids changing any save flag offsets; saves that had previously defeated that specific vanilla rival may skip this optional encounter.

```text
=== TRAINER_BRENDAN_ROUTE_110_MUDKIP ===
Name: BRENDAN
Class: Rival
Pic: Brendan
Gender: Male
Music: Male
Double Battle: No
AI: Basic Trainer

Slugma
Level: 18
IVs: 6 HP / 6 Atk / 6 Def / 6 SpA / 6 SpD / 6 Spe

Wingull
Level: 18
IVs: 6 HP / 6 Atk / 6 Def / 6 SpA / 6 SpD / 6 Spe

Grovyle
Level: 20
IVs: 12 HP / 12 Atk / 12 Def / 12 SpA / 12 SpD / 12 Spe

```
