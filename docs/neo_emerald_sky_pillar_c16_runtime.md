# Sky Pillar C16: native replay evidence and next bounded session

Implementation commit: b0e431b4f6c4ce01c865172f532538c02b28ebbf, parent 3d423ab7feeec62c0046703964e051440bb913ff. Branch neo-emerald/sky-pillar-c16-qa. Production was ad9499aab99ef71062cc30573cf3f3cf9959c488 when checked. Native local ROM SHA-256 f92312f26886039b05a4f7f52aa470f91a3d37e54f2871ebcbdf41999a1a9d36; libretro mGBA core SHA-256 50a9a4c53a5ea8c9a308c6c67d5d945deabac4365b8c4d82f4b7cee325a8c334. Linked ROM and Build 26 compiled-ROM checks passed locally. GitHub Actions run 47906277724 was in progress at the time of this checkpoint (docs-only commit 74cfc9d targets the same executable source).

All runs used normal controller input on explicitly synthetic fixtures; none qualifies earned prior campaign progress. In all entry tests, the existing same opponent's Fortree defeat bit 0x747 was explicitly pre-set to check independent summit behavior. No user battery data was used or published.

| Case | Observed |
| --- | --- |
| Preliminary Phoebe investigation missing | No new summit cast. |
| One healthy Pokémon | Guard refused battle; no warp or new progression. |
| Loss | Real double battle entered and team fainted; whiteout returned to healing. A native save retained old trainer defeat 0x747 but did not set 0x2A0 or the Brawly clearance bit 0x289. |
| Take the summit | Real battle launched despite the prior Fortree defeat. All five of the squad leader's Pokémon fainted through normal inputs with a boosted synthetic fixture team. The May scene played; the cast departed and the Start menu worked. |
| Native save / cold Continue | Battery save counter incremented to 2 at Sky Pillar Summit (12,13). Old Fortree defeat and new summit bit both set, final Brawly clearance still absent. Cold Continue did not respawn the cast. Normal walking used the original staircase to Sky Pillar 5F. |
| Mt. Pyre return state | On a separate fixture with the summit bit set, preliminary agents were gone and Phoebe's return briefing played. Start worked afterward. This was not a continuous natural journey to Mt. Pyre. |

Outstanding: historical save audit for 0x2A0, ordinary loss-to-retry route, C16's full earned continuity from the previous production campaign checkpoint, final C17 battle and incident, genuine clearance, Brawly win and Remy Dive issuance. No release or production merge.

## Next work to resume

1. Recheck current heads and find the latest earned B1F checkpoint (the earlier real QA was progressing toward the technician/keycard). Do not overwrite that lane with C16 fixture state.
2. The existing Vesta party belongs to the Mt. Chimney story battle; Caspian has overworld art but no matching native C17 party. Do not reuse ARCHIE, change the early Vesta roster, or raise MAX_TRAINERS_COUNT. Implement a two-trainer extension as an isolated prototype after historical allocation review. Existing legacy IDs 0–863 and physical defeat bits 0x500–0x85F, system base 0x860, partner sentinel 864 and Steven 865 remain pinned. The two lowest non-partner candidates are 866 and 867; these are candidates only, not reserved by this file. Review the segregated defeat-flag mapper, trainer-table bounds/check ordering, difficulty lookup, trainer slides, recorded/rematch/Vs. Seeker consumers, generator inventory and FRLG compile path. Use distinct battles and prove explicit wins, losses and invalid ID guards before touching Brawly's authorization.
3. With valid battle identities, finish C17 on an isolated branch using the existing Phoebe return setup. Require the C16 Bell departure and the fresh approved Vesta/Caspian encounter outcome before setting 0x289; then test Brawly and Remy with an independently earned campaign save. Do not change the native return gate or grant badge seven as part of the incident.
