# Native Mega registration audit — 2026-12-07

Production inspected: 32b316b1d010dacbb1e92eceda5c4e4a5515002f. Gameplay and production match for the five headers below. This is source evidence only, not runtime qualification.

| Path | Matching blob | Finding |
|---|---|---|
| include/constants/species.h | 591030d83ae67f2304bfe4ddf889ffb247fc7a4a | Grimyena exists; no explicit Mega Grimyena, Mega Breloom or Mega Walrein identifier in inspected header |
| include/constants/items.h | bf4522306bea70779738e27f10c542a6440b5e14 | No Grimyenite identifier |
| src/data/items.h | 5746817d51597fe6cc6de3f2735a2c4abe010c5a | No Grimyenite definition |
| src/data/pokemon/species_info.h | e22381ed068fc8289fd850ce0a49f18b0175ff30 | Grimyena uses Mightyena cry, no national dex number, Dual Fang and Dark/Fire |
| include/constants/abilities.h | c4208ca96371dca81e3364ef54da57e9f9cdb450 | Triple Fang identifier exists; behavior not established |

## Qualification gates
- Search all form tables, generated registrations, reward scripts and historical allocations before adding IDs. Missing explicit registration is a likely explanation for missing stone, not proof of a particular save's history.
- Verify existing approved art provenance and indexed assets before replacing placeholders.
- Establish native stone-to-form mapping and player/trainer activation, one Mega per side, reversion and battery-save compatibility.
- Test Triple Fang against approved behavior, native multi-hit exclusions, immunity, fainting and ability suppression; do not infer balance from name alone.
- Proposal only: if no existing approved reward exists, an optional Ranger research contract with recoverable claim and full-bag retry. No new flags or duplicate reward routes without historical save qualification.
- Preserve W001–W010 and all 252 tracker objectives; no GREEN on this audit.

Branch reconciliation remains pending (22 production-only commits, 9 gameplay-only at inspection). No gameplay or persistent changes in this audit.

## 2026-12-12 source requalification
Production eed5715f819561e60a77e38b995a2bd9c7cb5d4c; gameplay comparison before this update: 24 ahead, 53 behind, seven divergent files. All five audited headers still match both branches and the historical blob hashes above.

- `src/data/pokemon/species_info/gen_3_families.h` (5534cd70bfeddeef5dd3a8ca53f737a1709fe8b9): Mightyena evolves at level 38 into Grimyena.
- Grimyena stats HP/Atk/Def/SpA/SpD/Spe: 75/125/75/70/85/100 (BST 530); Dark/Fire; all three ability slots Dual Fang. Front/back, normal/shiny palettes, icon, overworld and cry explicitly reuse Mightyena. Native original art is therefore not qualified, even if approved art exists elsewhere.
- `src/data/pokemon/form_change_tables.h` (3e1d3b710da52ed99758bff7f3654568a5cdab69) and `src/data/pokemon/form_species_tables.h` (44f0f60ee8498ba3dd15433e9f7d9bef4ac66571) on gameplay contain no explicit Grimyena, Breloom or Walrein references. Generated or alternative tables and reward scripts remain to be inspected.
- Acceptance: retain existing IDs and reward behavior; resolve original art bindings, cry and dex registration; establish stone registration and form mapping before testing earned acquisition, full-bag retry, duplicate prevention, player/trainer activation and reversion, and old battery-save persistence. No runtime or compiled evidence in this update. No objective promotion.

## 2026-12-15 recovery handoff

Production `2c0768ab9561c6ef24be0fde67d7b07e7e68741f`; gameplay comparison 39 ahead / 67 behind. Production world tracker W001 identifies candidate `ca954da6` and CI 47756627589; comparison against production confirms candidate has native front/back/icon PNGs, normal and two shiny palette candidates, asset checker and engine loader regression. Candidate README explicitly records provisional shiny canon, inherited cry/footprint/follower/Dex and a lifted second animation frame. Recover these exact assets rather than redraw or allocate IDs. Candidate is 54 production commits behind; do not wholesale replace species_info.h or workflow. W003 identifies the approved Littleroot vault reward; supersedes the speculative alternate research-contract route above unless director changes it. Preserve existing claim semantics; inspect vault script and historical allocations before implementation. Current production tracker contains W001–W056 (56 world objectives); preserve all, including nine additions beyond the original 47. No new qualification or objective promotion from this handoff.
