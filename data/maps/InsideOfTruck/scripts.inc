@ Retired map ID: the Neo Emerald opening is at Ranger HQ.
InsideOfTruck_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, InsideOfTruck_RetiredTransition
    map_script MAP_SCRIPT_ON_FRAME_TABLE, InsideOfTruck_RetiredFrame
    .byte 0
InsideOfTruck_RetiredTransition:
    setvar VAR_TEMP_1, 1
    end
InsideOfTruck_RetiredFrame:
    map_script_2 VAR_TEMP_1, 1, InsideOfTruck_RetiredExit
    .2byte 0
InsideOfTruck_RetiredExit::
    lockall
    setvar VAR_TEMP_1, 0
    goto_if_ne VAR_NEO_FERRY_DISPATCH, 0, InsideOfTruck_RetiredWarp
    setvar VAR_NEO_FERRY_DISPATCH, 1
    setrespawn HEAL_LOCATION_MOSSDEEP_CITY
InsideOfTruck_RetiredWarp:
    warp MAP_MOSSDEEP_CITY_RANGER_BRIEFING_ROOM, 7, 6
    waitstate
    end
