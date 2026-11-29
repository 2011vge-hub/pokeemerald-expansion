# Relicrest mart regression — source-reconciled QA handoff
2026-11-29. Design only; not compiled. Preview branch blobs: data/maps/Relicrest/map.json 08147904; data/maps/Relicrest/scripts.inc d08f3deb; data/event_scripts.s d4dd42d9; data/scripts/neo_relicrest_progression.inc 0d63c848; asm/macros/event.inc e88ceb72; data/maps/OldaleTown_Mart/scripts.inc 1e1aacbb. World rebuild e1f84182; A2 contract ce60e326.
## Findings
The four merchant labels are defined and included, not missing. Their native lock/faceplayer/message/waitmessage/pokemart sequence matches Oldale's reference; each stock list has .align 2 and pokemartlistend (macro emits ITEM_NONE then release/end). The post-shop goto differs from Oldale's inline farewell but is not established as a crash cause. Do not replace all shops or invent inventories. Preserve Nahla (9,11), Bram (11,12), Sahir (19,11), Mira (22,12), elevation 3. Sahir stocks Dig before FLAG_NEO_RELIC_BADGE, Dig and Earthquake after. Preserve all other current lists, prices and names.
## Minimal diagnostic patch candidate (development branch only)
First reproduce with exact ROM and save; record whether interaction, Buy, item rendering, purchase, or exit fails. Compare a known-good Oldale shop. On disposable diagnostic build only, temporarily point Nahla's pokemart at OldaleTown_Mart_Pokemart_Basic (verify label visibility in assembler); if it works, isolate stock items by bisecting original list, checking item table, price, icon/palette and pocket validity. If it fails, compare indoor/outdoor context and inspect script PC and return callback. Restore stock after diagnosis. If exit alone fails, try inline msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT / release / end directly after pokemart, matching Oldale. No evidence yet that either change fixes crash. Never publish diagnostic inventory as final.
## Fixture
```json
{
  "scene": "RELICREST_MART_REGRESSION",
  "status": "uncompiled",
  "shops": [
    {
      "label": "Relicrest_BazaarRareBerries",
      "stock": "Relicrest_BazaarRareBerriesStock",
      "count": 9
    },
    {
      "label": "Relicrest_BazaarBattleGear",
      "stock": "Relicrest_BazaarBattleGearStock",
      "count": 5
    },
    {
      "label": "Relicrest_BazaarGroundTms",
      "stock": "Relicrest_BazaarGroundTmsStock",
      "count": 1
    },
    {
      "label": "Relicrest_BazaarGroundTms",
      "stock": "Relicrest_BazaarGroundTmsLateStock",
      "count": 2,
      "requires": "FLAG_NEO_RELIC_BADGE"
    },
    {
      "label": "Relicrest_BazaarTypeGear",
      "stock": "Relicrest_BazaarTypeGearStock",
      "count": 18
    }
  ],
  "tests": [
    "approach each merchant on same elevation",
    "open buy list and scroll every item",
    "buy one with sufficient funds",
    "cancel without purchase",
    "insufficient funds",
    "full pocket",
    "exit and reopen",
    "reload post-Cayton battery save",
    "verify fossil philosopher and revival unchanged",
    "verify no duplicate badge or reward"
  ],
  "preserve": [
    "all numeric IDs",
    "all original stock",
    "Cayton victory",
    "fossil revival"
  ]
}
```
Field Log remains existing campaign objective; shopping is optional and must never gate progress. No battle, new flags or rewards. Environment dependency: walkable same-elevation stall adjacency and native merchant sprites; verify collision separately.
## Next batch
Dewford: data/scripts/neo_dewford_rescue.inc blob 210a411e already contains independent worker/courier/assistant flags and directional signs. Audit map object visibility, trainer binding TRAINER_GRUNT_UNUSED, reciprocal warps and warden completion before drafting replacement; do not duplicate existing rescue scripts. No runtime edits or tests performed.
