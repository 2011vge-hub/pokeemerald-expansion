# Dewford Build 25 playtest hotfix

Base: 36b81b7772a15f117acf629fd8d6d749cc629c7e. Player on Delta reported merchant dialogue and Mart menu appear, unexpected texture, ROM resets before selecting anything. Merchant shop temporarily closed; root cause not confirmed. Existing inventory retained for restoration. B2F Gym ladder temporarily rendered as paving before six badges, preserving Brawly's physical gate and the original ladder after six. Main routes marked using existing cave paving tiles, not replacement graphics.

- 1F: 4 changed paving tiles; 4 connected routes.
- B1F: 32 changed paving tiles; 3 routes.
- B2F: 51 changed paving tiles; 6 routes.
- B3F: 29 changed paving tiles; 2 routes.
- B4F: 29 changed paving tiles; 2 routes.
- B5F: 26 changed paving tiles; 2 routes.

Static checks: all 19 marked paths reachable on collision/elevation model, underlying warp tile words unchanged, no NPC squares painted, map dimensions unchanged. Not compiled or emulator-tested. Re-enable commerce only after reproducing and diagnosing reset; validate six-badge Gym gate and each return warp in emulator; full visual architecture and sprite pass still open.
