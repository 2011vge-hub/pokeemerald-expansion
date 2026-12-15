MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "STEVEN: Looking for the person\n"
	.string "spotted by the pool?\p"
	.string "So am I. Someone in FALLARBOR\n"
	.string "saw them near the water.\p"
	.string "I've checked this chamber.\n"
	.string "No sign of anyone else here.\p"
	.string "Since you've found me, though...\n"
	.string "How about a rematch, CHAMPION?$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "I see how you beat BRENDAN.$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "STEVEN: The pool's back in the\n"
	.string "main cavern. I'd start there.\p"
	.string "I'll keep looking down here.\n"
	.string "If I find anyone, HALE will know.$"
