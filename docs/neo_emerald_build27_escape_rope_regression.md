# Build 27: reusable Escape Rope destination regression

Owner playtest report, Dec 1 2026: reusable Escape Rope in caves returns to a Pokémon Center instead of the cave entrance. Specific cave and entry route not yet identified. Open; root cause not reproduced.

Expected: preserve reusable key item, normal cave entrance return, no healing/whiteout/Teleport behavior, retain story escape restrictions.

Source audit: src/data/items.h and src/item_use.c route ITEM_ESCAPE_ROPE through ItemUseOutOfBattle_EscapeRope and StartEscapeRopeFieldEffect. src/field_effect.c EscapeRopeWarpOutEffect_Spin calls SetWarpDestinationToEscapeWarp, not last heal. src/overworld.c UpdateEscapeWarp records outdoor-to-non-outdoor transitions; src/field_control_avatar.c SetupWarp calls it for ordinary non-dynamic tile warps. Indoor/scripted entries or stale saved anchors merit investigation. Dewford's underground Pokemon Center directly links to GraniteCave_1F and needs special topology tests. Avoid blindly changing generic warp logic or resetting escapeWarp to lastHealLocation.

QA: enter Rusturf Tunnel from Route 116, Meteor Falls from Route 114/115, Dewford Underground via Route 106 and via internal Pokemon Center, New Mauville via entrance, and multi-floor caves. Record source/destination map and coordinates and escapeWarp before/after entry, floor changes, healing and save/reload. Test existing Build 26 saves and fresh save. Verify item retained, Dig shares correct exit logic, Teleport/whiteout independent, story-locked maps restricted, safe landing without immediate re-entry or collision. Compile and emulator-test before marking resolved.
