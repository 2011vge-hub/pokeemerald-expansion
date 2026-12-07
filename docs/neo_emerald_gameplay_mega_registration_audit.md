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
