SkyPillar_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Outside_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, SkyPillar_Outside_OnLoad
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Outside_OnLoad
	.byte 0

SkyPillar_Outside_OnTransition:
	end

SkyPillar_Outside_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

SkyPillar_Outside_EventScript_CheckSetAbnormalWeather::
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	return

SkyPillar_Outside_OnLoad:
	goto_if_set FLAG_SYS_GAME_CLEAR, SkyPillar_Outside_NeoOpen
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, SkyPillar_Outside_NeoKeepClosed
	goto_if_unset FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, SkyPillar_Outside_NeoKeepClosed
SkyPillar_Outside_NeoOpen:
	call SkyPillar_Outside_EventScript_OpenDoor
SkyPillar_Outside_NeoKeepClosed:
	end

SkyPillar_Outside_EventScript_OpenDoor::
	setmetatile 14, 4, METATILE_Pacifidlog_SkyPillar_DoorOpen_Top, FALSE
	setmetatile 14, 5, METATILE_Pacifidlog_SkyPillar_DoorOpen_Bottom, FALSE
	return

SkyPillar_Outside_OnFrame:
	map_script_2 VAR_SOOTOPOLIS_CITY_STATE, 3, SkyPillar_Outside_EventScript_WallaceScene
	.2byte 0

SkyPillar_Outside_EventScript_WallaceScene::
	releaseall
	end

SkyPillar_Outside_Movement_WallaceApproachPlayer:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

SkyPillar_Outside_Movement_WallaceClimbSkyPillar:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SkyPillar_Outside_Movement_PlayerClimbSkyPillar:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

SkyPillar_Outside_EventScript_Wallace::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, SkyPillar_NeoGuideReady
	goto_if_unset FLAG_NEO_NULL_DEBRIEF_DONE, SkyPillar_NeoGuideWait
	goto_if_set FLAG_NEO_PYRE_INVESTIGATION_COMPLETE, SkyPillar_NeoGuideReady
SkyPillar_NeoGuideWait:
	msgbox SkyPillar_NeoGuideWaitText, MSGBOX_DEFAULT
	release
	end

SkyPillar_Outside_EventScript_ClosedDoor::
	msgbox SkyPillar_Outside_Text_DoorIsClosed, MSGBOX_SIGN
	end

SkyPillar_Outside_Text_DoorIsClosed:
	.string "The door is closed.$"

SkyPillar_Outside_Text_OpenedDoorToSkyPillar:
	.string "WALLACE: Oh, my, I'm terribly sorry!\p"
	.string "In my haste, I didn't notice that\n"
	.string "I'd left you behind!\p"
	.string "I've opened the locked door of\n"
	.string "the SKY PILLAR.\p"
	.string "{PLAYER}{KUN}, let's be on our way!$"

SkyPillar_Outside_Text_EarthquakeNotMomentToWaste:
	.string "WALLACE: It's an earthquake!\p"
	.string "There's not a moment to waste!\n"
	.string "We've got to hurry!$"

SkyPillar_Outside_Text_SituationGettingWorse:
	.string "WALLACE: Hmm…\n"
	.string "The situation is getting worse…$"

SkyPillar_Outside_Text_GotToGoBackForSootopolis:
	.string "WALLACE: This isn't good…\p"
	.string "The weather distortion is spreading\n"
	.string "even here…\p"
	.string "{PLAYER}{KUN}.\p"
	.string "RAYQUAZA should be farther up\n"
	.string "from here.\p"
	.string "I'm worried about SOOTOPOLIS.\n"
	.string "I've got to go back.\p"
	.string "Everything is in your hands now.\n"
	.string "Don't fail us!$"

SkyPillar_NeoGuideReady:
	msgbox SkyPillar_NeoGuideReadyText, MSGBOX_DEFAULT
	release
	end
SkyPillar_NeoGuideWaitText:
	.string "See the white marks on the steps?\p"
	.string "That's how high the sea came.\n"
	.string "The upper galleries are closed\l"
	.string "while we check the stonework.$"
SkyPillar_NeoGuideReadyText:
	.string "The survey crew has cleared\n"
	.string "the upper galleries.\p"
	.string "Look for the tide marks as you\n"
	.string "climb. The oldest ones are cut\l"
	.string "into the stone itself.\p"
	.string "The sea left the marks, but people\n"
	.string "put them into the record.$"
