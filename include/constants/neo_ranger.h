#ifndef GUARD_CONSTANTS_NEO_RANGER_H
#define GUARD_CONSTANTS_NEO_RANGER_H

// Neo Emerald Ranger career framework.
// VAR_NEO_RANGER_RANK stores RANGER_RANK_*; missions and field XP use
// VAR_NEO_RANGER_MISSIONS and VAR_NEO_RANGER_XP.
// Badges are counted from FLAG_BADGE01_GET through FLAG_BADGE08_GET.
// Commander Hale promotes one rank at a time when all requirements are met.
// Ferry rescue credits +1 mission and +100 Ranger career XP exactly once.
// Pokémon training EXP is separate: +250 Rookie, +300 Ranger, +350 Senior,
// +400 Area, +450 Top (plateau); major story events can grant +1000.
// Training EXP is saved until the ORIGINAL registered starter earns battle
// EXP, preserving the standard leveling, move-learning and evolution UI.

#define RANGER_RANK_ROOKIE   0
#define RANGER_RANK_RANGER   1
#define RANGER_RANK_SENIOR   2
#define RANGER_RANK_AREA     3
#define RANGER_RANK_TOP      4
#define RANGER_RANK_MAX      RANGER_RANK_TOP

#define RANGER_REQ_RANGER_MISSIONS   1
#define RANGER_REQ_RANGER_XP         100
#define RANGER_REQ_RANGER_BADGES     1

#define RANGER_REQ_SENIOR_MISSIONS   3
#define RANGER_REQ_SENIOR_XP         400
#define RANGER_REQ_SENIOR_BADGES     3

#define RANGER_REQ_AREA_MISSIONS     6
#define RANGER_REQ_AREA_XP           900
#define RANGER_REQ_AREA_BADGES       5

#define RANGER_REQ_TOP_MISSIONS      10
#define RANGER_REQ_TOP_XP            1600
#define RANGER_REQ_TOP_BADGES        8

// Ranger Merit is the player-facing name for existing career XP (no new save field).
// Contract 001 pays once when the ferry boarding scene is completed.
#define NEO_MISSION_FERRY_RESCUE_XP  100
#define NEO_RANGER_TRAINING_XP_ROOKIE 250
#define NEO_RANGER_TRAINING_XP_STEP     50
#define NEO_RANGER_TRAINING_XP_MAJOR 1000
// Provisional repeatable Slateport rental-course award; no mission count.
#define NEO_RANGER_SLATEPORT_TRAINING_MERIT 25
#define NEO_RANGER_SLATEPORT_TRAINING_EXP 100

// Keep disabled until earned entrance and full dungeon traversal are qualified.
// Build-time release control, not a persistent player flag or hidden cheat.
// Production is sealed. Private emulator QA must opt in at compile time.
#ifdef NEO_ENABLE_PRIVATE_FORTREE_DESCENT
#define NEO_FORTREE_DESCENT_RELEASED TRUE
#else
#define NEO_FORTREE_DESCENT_RELEASED FALSE
#endif

#endif // GUARD_CONSTANTS_NEO_RANGER_H
