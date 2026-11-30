@ Retired map ID: original gym artwork and puzzle removed.
MossdeepCity_Gym_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_Gym_RetiredTransition
    map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_Gym_RetiredFrame
    .byte 0
MossdeepCity_Gym_RetiredTransition:
    setvar VAR_TEMP_1, 1
    end
MossdeepCity_Gym_RetiredFrame:
    map_script_2 VAR_TEMP_1, 1, MossdeepCity_Gym_RetiredExit
    .2byte 0
MossdeepCity_Gym_RetiredExit::
    lockall
    setvar VAR_TEMP_1, 0
    warp MAP_MOSSDEEP_CITY_RANGER_BASE_1F, 7, 8
    waitstate
    end
