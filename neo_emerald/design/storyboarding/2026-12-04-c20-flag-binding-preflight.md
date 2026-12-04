# C20 — Persistent binding preflight
Status: source comparison verified; runtime integration blocked pending reference audit. Predecessor: 3dd7c0da77a319ff75088e5be043cd4aff506da9 (C19 JSON blob 4f69afda26dfa444ad5c8041a67b034bb8b83727).
## Historical evidence
- include/constants/flags.h, neo-emerald/build-25-preview, blob 47bceb9bb9dcd68a48def077d4002cacc38c8973: 0x284–0x28F marked unused.
- Same path, neo-emerald/build-26-production-sprint, blob ccdebd4fdbbc9b3996263ea70d6c51f72f5e1606: 0x284 and 0x285 allocated to Birch rescue and debrief; 0x286–0x28F still unused. Both headers define FLAG_0x28E and FLAG_0x28F as zero.
- Candidate bindings for NEO_C16_PYRE_COMPLETE and NEO_C18_PILLAR_COMPLETE are the existing unused slots 0x286 and 0x287 respectively, conditional on full reference/history audit. Not allocated. Never use zero aliases.
## Integration preflight (run in production checkout, read-only)
```sh
git grep -inE 'FLAG_UNUSED_0x28[67]|FLAG_0x28[67]|0x28[67]|NEO_C16_PYRE_COMPLETE|NEO_C18_PILLAR_COMPLETE' -- include src data
git log --all -G '0x28[67]' -- include/constants/flags.h
git grep -inE 'field.?log|ranger.?nav|FLAG_NEO_NULL_DEBRIEF_DONE' -- src data
```
Inspect every hit; numeric search is conservative and not proof of absence of computed references. Check historical save migration and actual battery saves before allocation; do not clear flags globally. Pin production revision and rerun before integration.
## Runtime insertion contract
C15 Phoebe interaction -> C17 NeoC17_CommitPyreSuccess only on approved success; C16 door load and Wallace dialogue share same predicate; C17 interior clean layout only during investigation; C18 NeoC18_CommitPillarSuccess only on approved success and safe departure; C18 NeoC18_LogDispatch after later-objective checks and before older objectives. Actual dispatcher location unresolved. C19 fixtures are acceptance oracle, not executed. No new rewards, parties, trainer IDs, or ritual state. Loss/retreat must not set either flag. History flag remains independent.
## Canon and asset gate
Encounter expansion blob 51250b9f044824cec06e9a0bb0aefb775d48aab2: Phoebe protects memorials; embedded identities not assumed; final ritual distinct. Adult Phoebe and administrator asset bindings, consolidated continuity, exact dispatcher and production head unresolved. Do not include drafts in build until resolved. No runtime files modified.
