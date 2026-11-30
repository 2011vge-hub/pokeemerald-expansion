# Dialogue acceptance and Fortree optional encounter — user directive, 2026-11-30

## Campaign-wide dialogue release requirement
Audit every reachable speaking interaction in the full Neo Emerald campaign, not just named story characters. Every NPC, ordinary route trainer, double battle partner, rematch, trainer call, sign, shopkeeper, optional interaction, cutscene, battle intro/defeat/victory and repeat state must have deliberate Neo-era text. Cover alternate gender branches, pre/post badge states, decline/accept paths, quest failure/retry, bag full, reload, and postgame. Preserve correct generic mechanics text; mark deliberately retained lines as reviewed rather than blindly replacing them. Remove obsolete parent/Norman, old Gym order, HMs-as-field-gates, original faction leaders, contradictory time references and vanilla plot assumptions. Maintain a per-map inventory of bound scripts and all reachable text labels, state branches and disposition (rewritten/approved retained/unreachable/blocked). Follow cross-map scripts, trainer rematches, battle strings and Match Call. Never treat the presence of a rewritten intro as approval of an entire NPC. Do not delete shared scripts or renumber IDs to clean up unused text. Preserve approved storyboards and concurrent work. Require compile and fresh/migrated save emulator checks.

## Menace Stan — optional Fortree prison encounter
Place a Poké Maniac overworld sprite in a cell adjacent to Professor Birch, within the planned Team Null underground prison guarded by Nox. No change to Birch rescue, Nox, badges, or major narrative. Player may decline to open Stan's cell without penalty. On acceptance, allow Stan to exit his cell and initiate a single battle. He returns to his cell after defeat; no repeat battle, no extra progression or reward except ordinary battle payout if desired. On losing or leaving, restore a retryable state; save/reload preserves defeated state. No explicit explanation of his offense; comedy centers on his Pokémon's refusal of his commands.

User-authored pre-battle dialogue:
> look man I don’t even get why I’m down here their MY Pokemon and last I checked there aren’t technically any rules against them or laws about this sort of thing

User-authored defeat dialogue:
> I’m just…. Gonna go back to jail.

Use Poké Maniac battle portrait. Display name MENACE STAN (verify name capacity); male trainer. Five Pokémon, levels pending balance against the prison encounter. Preserve exact move sets; unused move slots must be MOVE_NONE rather than auto-populated moves. Kirlia male; Gardevoir, Lopunny, Vaporeon and Muk female. Keep the name Menace Stan.

| Species | Command obedience | Moves |
| --- | --- | --- |
| Gardevoir (female) | 10% | Protect |
| Lopunny (female) | 50% | Bounce, Baby-Doll Eyes, Work Up, Attract |
| Vaporeon (female) | 100% | Acid Armor, Baby-Doll Eyes, Captivate, Nuzzle |
| Muk (female) | 100% | Minimize, Growth, Spit Up, Gunk Shot |
| Kirlia (male) | 50% | Calm Mind |

User-required refusal message: `{attacker name} refused to obey out of disgust for their trainer` (wrap for GBA textbox, preserve wording). Roll independently on attempted commands, not per animation, not repeatedly while a battle script resumes. No PP consumption or executed move on disgust refusal. Kirlia is confused throughout battle including entry and after switching; if an obey roll succeeds, standard confusion handling applies, no silent immunity. Scope entirely to opponent-side battlers owned by the dedicated appended TRAINER_NEO_MENACE_STAN ID in this encounter. Do not use global traded Pokémon obedience logic or alter wild/player/other trainers. Use normal turn termination and move-end cleanup. Ensure no infinite turn loops, protect/Bounce continuation or PP/Struggle regression. Test RNG outcomes deterministically and both loss and victory paths. For the deliberately unconventional moves use explicit trainer moves rather than modifying learnsets.

## Integration dependencies
As of inspected Build 26 branches the Fortree prison map is not registered. Do not put Stan in a random house or override existing map IDs to fake implementation. Build the dedicated prison with Birch and Nox first, append new map/trainer IDs, reconcile with current production branch, and integrate the event and battle-specific hook in one verified batch. This document is a design/QA directive, not proof of runtime implementation.

## Optional cell inspection (revised user directive)
After opening the cell, permit independent inspections before and after the battle. The cause of the stickiness is never explained; the joke is the Ranger's baffled reaction. No explicit content, no items, no quest flags, no progression gates.
- Trash can: "…Gross. Why is it so sticky?!$"
- Bed: "…Even the blanket is sticky.$"
- Poké Doll: "It's sticky, too.\p…Never mind.$"
- Food tray: "Why is the underside sticky?$"
- Wall: "…How is the WALL sticky?$"
Keep props clear of the return-to-cell movement path. Test reachability, collision, repeat interactions, door state and save/reload.

## Fortree's decline — approved clarification
Winona stepped down from Gym leadership to pursue Ranger work; residents began leaving. Fortree was once respected for its treetop homes, and now the encroaching forest is reclaiming its abandoned structures. Distinguish the Ranger post and former gym from an active badge gym. Wally alone awards badge six; no old Winona badges, gym rewards, Match Call rematches or active gym challenges. Keep compatible IDs and retired scripts safely disconnected. Revamp actual exterior layout, abandoned treehouses, overgrown paths, broken/unused bridges, sparse residents, an accessible Ranger post and dedicated underground Null prison with Birch, Nox and Stan. Preserve Route 119/120 traversal and existing patrol report gates. Do not treat dialogue changes as map reconstruction.
Nearby non-Null NPCs and route trainers should mention Fortree's former reputation and exodus after Winona resigned. Add an optional double battle with a pair of twins just outside Fortree. Both twins' post-battle text must say: "there used to be a really creepy guy that hung around here with his pokemon but I think he left" (textbox wraps and capitalization may be adjusted). This is a subtle Stan foreshadowing beat, not a required clue.

## Source audit follow-up
- Route119 Hideo and Yasu and Route120 Clarissa, Robert and Callie now have Neo-era dialogue on this branch. The old gym NPCs have been converted to non-battling Ranger staff and statues into former-gym memorial plaques. Winona's active NPC script no longer starts her legacy badge battle. Retired labels remain for compatibility; audit external references and Match Call before release.
- Trainer IDs are fully allocated: include/constants/opponents.h declares TRAINERS_COUNT_EMERALD and MAX_TRAINERS_COUNT_EMERALD both 864, matching 864 party records. Do not increase the limit blindly because system flags follow the trainer flag range. For Stan and the twins, audit genuinely unused/retired slots and save-state migration, or design a compatible allocation strategy; do not reuse an active trainer's defeat flag. Preserve the requested five-member party and exact post-battle twins line.
- Candidate twins placement: Route120 near the western Fortree connection; decoded route map shows open elevation-3 tiles near (7,5) and (8,5). Confirm in editor and emulator before appending objects. No existing NPC should be displaced.
- FortreeCity layout metadata declares 40 x 20 (1600 bytes for u16 block data), while the fetched base64 payload decoded to 1910 bytes in this audit. Verify raw Git blob and actual layout dimensions before writing physical map data; this is an observed mismatch, not a proven runtime defect. Dedicated prison remains unregistered on inspected branches.

## Revised entrance and three-floor base — approved 2026-11-30
This supersedes the earlier plan to repurpose the former Gym as a Ranger operations post. The Gym is abandoned and secretly used by Team Null as the access point to its Fortree underground base. Winona is not inside; later place her redesigned Ranger sprite elsewhere in Fortree with her Ranger role and dialogue. Remove the entire old Gym roster (including guide and Winona), disable badge/reward/rematch entry points, and ensure Wally alone awards badge 6.
- Former Gym: retain existing map ID and street exit. Two Team Null grunts stand where Winona once stood and guard a conspicuously colored teleporter. After their encounter, the tile opens access to B1F; enforce the guard requirement even if the player approaches from a side. Use persistent battle/mission state and preserve return travel.
- B1F: entry/security floor, introduction to Null's hidden facility. Proposed environment: terminal stations, security desk and patrols.
- B2F: operations floor, with evidence of the missing Rangers and route to detention. Proposed environment: records, communications and additional encounters.
- B3F: detention floor, Nox guards adjacent cells containing Professor Birch and Menace Stan. Birch rescue is primary story objective. Stan is optional and uses the already specified mechanics and exact gender roster. Preserve the Arceus/Water Bell reveal pacing; no early May identity reveal.
- Append new maps/layouts and establish reciprocal entry, floor-to-floor, and exit warps. Use native compatible tile graphics and verify metatile behavior, collision, doors and guard positions. Do not activate a warp to a missing map; stage the entrance in isolation until the destination and encounters are implemented.
Current branch staging: former Gym map has exactly two Null grunt objects, no Winona/old Gym trainers; legacy Winona battle and badge/TM entry scripts are neutralized. City signage reflects closure. Colored warp, floor maps, guards' battles, Winona Ranger art and prison runtime are still outstanding; no release certification. Existing Gym puzzle geometry is still present pending physical reconstruction.
