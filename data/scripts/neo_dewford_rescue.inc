DewfordUnderground_Worker::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
	goto_if_set FLAG_NEO_C4_WORKER_SAFE, DewfordUnderground_WorkerDone
	msgbox DewfordUnderground_WorkerActionText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, DewfordUnderground_Decline
	msgbox DewfordUnderground_WorkerSuccessText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_WORKER_SAFE
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end
DewfordUnderground_WorkerText:
	.string "The supports gave way, RANGER.\pI'm safe now. I'll head back\nwhen it's clear.$"

DewfordUnderground_Courier::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
	goto_if_set FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_CourierDone
	msgbox DewfordUnderground_CourierActionText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, DewfordUnderground_Decline
	msgbox DewfordUnderground_CourierSuccessText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_COURIER_SAFE
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end
DewfordUnderground_CourierText:
	.string "The lower passage flooded!\pI'm all right. Tell the warden\nthat you've found me.$"

DewfordUnderground_Assistant::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
	goto_if_defeated TRAINER_GRUNT_UNUSED, DewfordUnderground_AssistantSafe
	goto DewfordUnderground_AssistantWait
DewfordUnderground_AssistantSafe:
	msgbox DewfordUnderground_AssistantText, MSGBOX_DEFAULT
	setflag FLAG_NEO_C4_ASSISTANT_SAFE
	setflag FLAG_NEO_C4_READING_CHECKED
	release
	end
DewfordUnderground_AssistantText:
	.string "I recorded a pressure spike\nbefore the tremor.\pI'm safe. Take these readings\nto the warden.$"

DewfordUnderground_Aqua::
	lock
	faceplayer
	goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_NoBrief
	goto_if_defeated TRAINER_GRUNT_UNUSED, DewfordUnderground_AquaDefeated
	goto_if_unset FLAG_NEO_C4_WORKER_SAFE, DewfordUnderground_AquaCheckCourier
	goto_if_unset FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_AquaWaitCourier
	msgbox DewfordUnderground_AquaText, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_UNUSED, DewfordUnderground_AquaLoseText
DewfordUnderground_AquaDefeated:
	msgbox DewfordUnderground_AquaAfterText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_AquaText:
	.string "RILL: These pressure logs are\n"
	.string "exactly what NEO AQUA needs.\p"
	.string "I won't let you take them!$"
DewfordUnderground_AquaLoseText:
	.string "The readings are already sent.$"
DewfordUnderground_AquaAfterText:
	.string "RILL: The readings are sent.\p"
	.string "Go northwest to the assistant.\n"
	.string "Ask STERN about the readings.$"
DewfordUnderground_AssistantWait:
	msgbox DewfordUnderground_AssistantWaitText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_AssistantWaitText:
	.string "NEO AQUA has the pressure logs!\p"
	.string "Follow the paved route southeast.\n"
	.string "RILL is in the lower chamber.$"
DewfordUnderground_NoBrief:
	msgbox DewfordUnderground_NoBriefText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_NoBriefText:
	.string "Speak to BRAWLY about the\nmissing residents first.$"

DewfordUnderground_AnnexRepairIdle::
	goto_if_set FLAG_NEO_C4_WORKER_SAFE, DewfordUnderground_AnnexRepairIdleSafe
	msgbox GraniteCave_AnnexRepairText, MSGBOX_NPC
	end
DewfordUnderground_AnnexRepairIdleSafe:
	msgbox GraniteCave_AnnexWorkerSafeText, MSGBOX_NPC
	end
DewfordUnderground_AnnexResidentIdle::
	goto_if_set FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_AnnexResidentIdleSafe
	msgbox GraniteCave_AnnexResidentText, MSGBOX_NPC
	end
DewfordUnderground_AnnexResidentIdleSafe:
	msgbox GraniteCave_AnnexCourierSafeText, MSGBOX_NPC
	end
DewfordUnderground_SurveyIdle::
	goto_if_unset FLAG_NEO_C4_BRIEF, DewfordUnderground_SurveyNotReady
	goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, DewfordUnderground_SurveyNotReady
	goto GraniteCave_NeoRefugeSurveyor
DewfordUnderground_SurveyNotReady:
	msgbox DewfordUnderground_SurveyPendingText, MSGBOX_NPC
	end
DewfordUnderground_SurveyPendingText:
	.string "Check with BRAWLY and locate the\n"
	.string "assistant in the lower chambers.$"

DewfordUnderground_WorkerActionText:
	.string "The support brace is loose.\nSecure it with me, RANGER?$"
DewfordUnderground_WorkerSuccessText:
	.string "The brace is secure.\nI can return to the refuge.\p"
	.string "Follow the path southeast to B4F.$"
DewfordUnderground_WorkerDone:
	msgbox DewfordUnderground_WorkerSuccessText, MSGBOX_DEFAULT
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

DewfordUnderground_CourierActionText:
	.string "Debris blocks my escape route.\nHelp me clear the passage?$"
DewfordUnderground_CourierSuccessText:
	.string "The passage is clear.\nI'll return to the refuge.\p"
	.string "Follow the path southeast to B5F.$"
DewfordUnderground_CourierDone:
	msgbox DewfordUnderground_CourierSuccessText, MSGBOX_DEFAULT
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

DewfordUnderground_Decline:
	release
	end
DewfordUnderground_AquaCheckCourier:
	goto_if_set FLAG_NEO_C4_COURIER_SAFE, DewfordUnderground_AquaWaitWorker
	msgbox DewfordUnderground_AquaWaitBothText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_AquaWaitWorker:
	msgbox DewfordUnderground_AquaWaitWorkerText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_AquaWaitCourier:
	msgbox DewfordUnderground_AquaWaitCourierText, MSGBOX_DEFAULT
	release
	end
DewfordUnderground_AquaWaitBothText:
	.string "Find the repair worker on B3F\n"
	.string "and the courier on B4F first.$"
DewfordUnderground_AquaWaitWorkerText:
	.string "The courier is safe, RANGER.\p"
	.string "The repair worker is on B3F.\n"
	.string "Find him before we battle.$"
DewfordUnderground_AquaWaitCourierText:
	.string "The worker is safe, RANGER.\p"
	.string "The courier is on B4F.\n"
	.string "Find him before we battle.$"

@ Native sign objects: persistent rescue flags determine the displayed directions.
DewfordTrail_B3::
	goto_if_set FLAG_NEO_C4_WORKER_SAFE, DewfordTrail_B3Done
	msgbox DewfordTrail_B3Text, MSGBOX_SIGN
	end
DewfordTrail_B3Done:
	msgbox DewfordTrail_B3DoneText, MSGBOX_SIGN
	end
DewfordTrail_B4::
	goto_if_set FLAG_NEO_C4_COURIER_SAFE, DewfordTrail_B4Done
	msgbox DewfordTrail_B4Text, MSGBOX_SIGN
	end
DewfordTrail_B4Done:
	msgbox DewfordTrail_B4DoneText, MSGBOX_SIGN
	end
DewfordTrail_B5::
	goto_if_unset FLAG_NEO_C4_WORKER_SAFE, DewfordTrail_B5CheckCourier
	goto_if_unset FLAG_NEO_C4_COURIER_SAFE, DewfordTrail_B5Courier
	goto_if_set FLAG_NEO_C4_ASSISTANT_SAFE, DewfordTrail_B5Done
	msgbox DewfordTrail_B5Text, MSGBOX_SIGN
	end
DewfordTrail_B5CheckCourier:
	goto_if_set FLAG_NEO_C4_COURIER_SAFE, DewfordTrail_B5Worker
	msgbox DewfordTrail_B5BothText, MSGBOX_SIGN
	end
DewfordTrail_B5Worker:
	msgbox DewfordTrail_B5WorkerText, MSGBOX_SIGN
	end
DewfordTrail_B5Courier:
	msgbox DewfordTrail_B5CourierText, MSGBOX_SIGN
	end
DewfordTrail_B5Done:
	msgbox DewfordTrail_B5DoneText, MSGBOX_SIGN
	end
DewfordTrail_B3Text:
	.string "B3F - SUPPORT WORKS\p"
	.string "Repair worker: central passage.\n"
	.string "B4F: southeast ladder.\l"
	.string "B2F: northwest ladder.$"
DewfordTrail_B3DoneText:
	.string "B3F - WORKER ACCOUNTED FOR\p"
	.string "B4F: southeast ladder.\n"
	.string "Return to B2F: northwest.$"
DewfordTrail_B4Text:
	.string "B4F - SUPPLY PASSAGE\p"
	.string "Courier: central passage.\n"
	.string "B5F: southeast ladder.\l"
	.string "B3F: northwest ladder.$"
DewfordTrail_B4DoneText:
	.string "B4F - COURIER ACCOUNTED FOR\p"
	.string "B5F: southeast ladder.\n"
	.string "Return to B3F: northwest.$"
DewfordTrail_B5Text:
	.string "B5F - SURVEY CHAMBER\p"
	.string "Assistant: central passage.\n"
	.string "Pressure logs: southeast.\l"
	.string "B4F: northwest ladder.$"
DewfordTrail_B5BothText:
	.string "RESCUE CHECKLIST\p"
	.string "Worker: B3F. Courier: B4F.\n"
	.string "Return by the northwest ladder.$"
DewfordTrail_B5WorkerText:
	.string "RESCUE CHECKLIST\p"
	.string "Courier safe. Worker on B3F.\n"
	.string "Return by the northwest ladder.$"
DewfordTrail_B5CourierText:
	.string "RESCUE CHECKLIST\p"
	.string "Worker safe. Courier on B4F.\n"
	.string "Return by the northwest ladder.$"
DewfordTrail_B5DoneText:
	.string "B5F - SURVEY COMPLETE\p"
	.string "Return by the northwest ladder.\n"
	.string "Report to the refuge warden.$"

DewfordTrail_SurfaceExit::
	lock
	faceplayer
	msgbox DewfordTrail_SurfaceExitText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, DewfordTrail_SurfaceExitCancel
	closemessage
	warp MAP_DEWFORD_TOWN, 10, 11
	waitstate
DewfordTrail_SurfaceExitCancel:
	release
	end
DewfordTrail_SurfaceExitText:
	.string "DEWFORD - SURFACE EXIT\p"
	.string "Take the access lift to the dock?$"

DewfordTrail_B5Return::
	goto_if_unset FLAG_NEO_C4_WORKER_SAFE, DewfordTrail_B5
	goto_if_unset FLAG_NEO_C4_COURIER_SAFE, DewfordTrail_B5
	goto_if_unset FLAG_NEO_C4_ASSISTANT_SAFE, DewfordTrail_B5
	goto_if_unset FLAG_NEO_C4_READING_CHECKED, DewfordTrail_B5
	lock
	faceplayer
	msgbox DewfordTrail_B5ReturnText, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, DewfordTrail_B5ReturnCancel
	closemessage
	warp MAP_GRANITE_CAVE_1F, 36, 10
	waitstate
DewfordTrail_B5ReturnCancel:
	release
	end
DewfordTrail_B5ReturnText:
	.string "All three residents are safe.\p"
	.string "Take the emergency return lift\n"
	.string "to the upper refuge?$"
