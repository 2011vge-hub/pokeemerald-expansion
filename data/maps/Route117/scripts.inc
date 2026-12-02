.set LOCALID_DAYCARE_MON_0, 25
.set LOCALID_DAYCARE_MON_1, 26

Route117_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route117_OnTransition
	.byte 0

Route117_OnTransition:
	call Route117_Neo_SetTrainingPhase
	call Route117_EventScript_TryMoveDayCareMan
	@ set flags for OW daycare mons
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	getdaycaregfx VAR_OBJ_GFX_ID_0, VAR_OBJ_GFX_ID_1, VAR_TEMP_0, VAR_TEMP_1
	switch VAR_RESULT
	case 2, Route117_EventScript_ShowDaycareMon1
	case 1, Route117_EventScript_ShowDaycareMon0
	end

Route117_EventScript_ShowDaycareMon1:
	@ set pokemon movement type based on compatibility
	special SetDaycareCompatibilityString
	call_if_eq VAR_RESULT, PARENTS_INCOMPATIBLE, Route117_EventScript_DaycareMonIncompatible
	@ Don't do anything if PARENTS_LOW_COMPATIBILITY
	call_if_eq VAR_RESULT, PARENTS_MED_COMPATIBILITY, Route117_EventScript_DaycareMonMedCompatibility
	call_if_eq VAR_RESULT, PARENTS_MAX_COMPATIBILITY, Route117_EventScript_DaycareMonMaxCompatibility
	clearflag FLAG_TEMP_2
Route117_EventScript_ShowDaycareMon0:
	clearflag FLAG_TEMP_1
	end

Route117_EventScript_DaycareMonIncompatible: @ mons never face each other
	setobjectmovementtype LOCALID_DAYCARE_MON_0, MOVEMENT_TYPE_FACE_DOWN_UP_AND_LEFT
	setobjectmovementtype LOCALID_DAYCARE_MON_1, MOVEMENT_TYPE_FACE_DOWN_UP_AND_RIGHT
	return

Route117_EventScript_DaycareMonMedCompatibility: @ down and towards each other
	setobjectmovementtype LOCALID_DAYCARE_MON_0, MOVEMENT_TYPE_FACE_DOWN_AND_RIGHT
	setobjectmovementtype LOCALID_DAYCARE_MON_1, MOVEMENT_TYPE_FACE_DOWN_AND_LEFT
	return

Route117_EventScript_DaycareMonMaxCompatibility: @ facing; walk in place
	setobjectmovementtype LOCALID_DAYCARE_MON_0, MOVEMENT_TYPE_WALK_IN_PLACE_RIGHT
	setobjectmovementtype LOCALID_DAYCARE_MON_1, MOVEMENT_TYPE_WALK_IN_PLACE_LEFT
	return

Route117_EventScript_TryMoveDayCareMan::
	goto_if_unset FLAG_PENDING_DAYCARE_EGG, Route117_EventScript_StopMoveDayCareMan
	setobjectxyperm LOCALID_DAYCARE_MAN, 47, 6
Route117_EventScript_StopMoveDayCareMan::
	return

Route117_EventScript_Woman::
	msgbox Route117_Text_ArentTheseFlowersPretty, MSGBOX_NPC
	end

Route117_EventScript_LittleBoy::
	msgbox Route117_Text_AirIsTastyHere, MSGBOX_NPC
	end

Route117_EventScript_Girl::
	msgbox Route117_Text_DayCarePokemonHadNewMove, MSGBOX_NPC
	end

Route117_EventScript_RouteSignVerdanturf::
	msgbox Route117_Text_RouteSignVerdanturf, MSGBOX_SIGN
	end

Route117_EventScript_RouteSignMauville::
	msgbox Route117_Text_RouteSignMauville, MSGBOX_SIGN
	end

Route117_EventScript_DayCareSign::
	msgbox Route117_Text_DayCareSign, MSGBOX_SIGN
	end

Route117_EventScript_Isaac::
	trainerbattle_single TRAINER_ISAAC_1, Route117_Text_IsaacIntro, Route117_Text_IsaacDefeat, Route117_EventScript_RegisterIsaac
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchIsaac
	msgbox Route117_Text_IsaacPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterIsaac::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route117_Text_IsaacRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ISAAC_1
	release
	end

Route117_EventScript_RematchIsaac::
	trainerbattle_rematch TRAINER_ISAAC_1, Route117_Text_IsaacRematchIntro, Route117_Text_IsaacRematchDefeat
	msgbox Route117_Text_IsaacPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Lydia::
	trainerbattle_single TRAINER_LYDIA_1, Route117_Text_LydiaIntro, Route117_Text_LydiaDefeat, Route117_EventScript_RegisterLydia
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchLydia
	msgbox Route117_Text_LydiaPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterLydia::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route117_Text_LydiaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_LYDIA_1
	release
	end

Route117_EventScript_RematchLydia::
	trainerbattle_rematch TRAINER_LYDIA_1, Route117_Text_LydiaRematchIntro, Route117_Text_LydiaRematchDefeat
	msgbox Route117_Text_LydiaPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Dylan::
	trainerbattle_single TRAINER_DYLAN_1, Route117_Text_DylanIntro, Route117_Text_DylanDefeat, Route117_EventScript_RegisterDylan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchDylan
	msgbox Route117_Text_DylanPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterDylan::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route117_Text_DylanRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DYLAN_1
	release
	end

Route117_EventScript_RematchDylan::
	trainerbattle_rematch TRAINER_DYLAN_1, Route117_Text_DylanRematchIntro, Route117_Text_DylanRematchDefeat
	msgbox Route117_Text_DylanPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Maria::
	trainerbattle_single TRAINER_MARIA_1, Route117_Text_MariaIntro, Route117_Text_MariaDefeat, Route117_EventScript_RegisterMaria
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchMaria
	msgbox Route117_Text_MariaPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterMaria::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route117_Text_MariaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_MARIA_1
	release
	end

Route117_EventScript_RematchMaria::
	trainerbattle_rematch TRAINER_MARIA_1, Route117_Text_MariaRematchIntro, Route117_Text_MariaRematchDefeat
	msgbox Route117_Text_MariaPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Derek::
	trainerbattle_single TRAINER_DEREK, Route117_Text_DerekIntro, Route117_Text_DerekDefeat
	msgbox Route117_Text_DerekPostBattle, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Anna::
	trainerbattle_double TRAINER_ANNA_AND_MEG_1, Route117_Text_AnnaIntro, Route117_Text_AnnaDefeat, Route117_Text_AnnaNotEnoughMons, Route117_EventScript_RegisterAnna
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchAnna
	msgbox Route117_Text_AnnaPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterAnna::
	msgbox Route117_Text_AnnaAndMegRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ANNA_AND_MEG_1
	release
	end

Route117_EventScript_RematchAnna::
	trainerbattle_rematch_double TRAINER_ANNA_AND_MEG_1, Route117_Text_AnnaRematchIntro, Route117_Text_AnnaRematchDefeat, Route117_Text_AnnaRematchNotEnoughMons
	msgbox Route117_Text_AnnaPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Meg::
	trainerbattle_double TRAINER_ANNA_AND_MEG_1, Route117_Text_MegIntro, Route117_Text_MegDefeat, Route117_Text_MegNotEnoughMons, Route117_EventScript_RegisterMeg
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_EventScript_RematchMeg
	msgbox Route117_Text_MegPostBattle, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_RegisterMeg::
	msgbox Route117_Text_AnnaAndMegRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ANNA_AND_MEG_1
	release
	end

Route117_EventScript_RematchMeg::
	trainerbattle_rematch_double TRAINER_ANNA_AND_MEG_1, Route117_Text_MegRematchIntro, Route117_Text_MegRematchDefeat, Route117_Text_MegRematchNotEnoughMons
	msgbox Route117_Text_MegPostRematch, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Melina::
	trainerbattle_single TRAINER_MELINA, Route117_Text_MelinaIntro, Route117_Text_MelinaDefeat
	msgbox Route117_Text_MelinaPostBattle, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Brandi::
	trainerbattle_single TRAINER_BRANDI, Route117_Text_BrandiIntro, Route117_Text_BrandiDefeat
	msgbox Route117_Text_BrandiPostBattle, MSGBOX_AUTOCLOSE
	end

Route117_EventScript_Aisha::
	trainerbattle_single TRAINER_AISHA, Route117_Text_AishaIntro, Route117_Text_AishaDefeat
	msgbox Route117_Text_AishaPostBattle, MSGBOX_AUTOCLOSE
	end

Route117_Text_DayCarePokemonHadNewMove:
	.string "I left my POKéMON at the DAY CARE.\p"
	.string "When I got it back, it had a new move\n"
	.string "that I didn't teach it.\l"
	.string "I was really, really surprised.$"

Route117_Text_ArentTheseFlowersPretty:
	.string "What do you think?\n"
	.string "Aren't these flowers pretty?\p"
	.string "I planted them all!$"

Route117_Text_AirIsTastyHere:
	.string "The air is tasty here!$"

Route117_Text_RouteSignVerdanturf:
	.string "ROUTE 117\n"
	.string "{LEFT_ARROW} VERDANTURF TOWN$"

Route117_Text_RouteSignMauville:
	.string "ROUTE 117\n"
	.string "{RIGHT_ARROW} MAUVILLE CITY$"

Route117_Text_DayCareSign:
	.string "POKéMON DAY CARE\n"
	.string "“Let us raise your POKéMON.”$"

@ Route 117 post-Heat Badge training circuit.

Route117_Neo_Dylan::
	trainerbattle_single TRAINER_DYLAN_2, Route117_Neo_DylanIntro, Route117_Neo_DylanDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_DylanRematch
Route117_Neo_DylanPost:
	msgbox Route117_Neo_DylanAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_DylanRematch:
	trainerbattle_rematch TRAINER_DYLAN_2, Route117_Neo_DylanIntro, Route117_Neo_DylanDefeat
	msgbox Route117_Neo_DylanAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_DylanIntro:
	.string "Fast teams train here every day.$"

Route117_Neo_DylanDefeat:
	.string "You kept up with my fastest!$"

Route117_Neo_DylanAfter:
	.string "The road west is worth the trip.$"

Route117_Neo_Lydia::
	trainerbattle_single TRAINER_LYDIA_2, Route117_Neo_LydiaIntro, Route117_Neo_LydiaDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_LydiaRematch
Route117_Neo_LydiaPost:
	msgbox Route117_Neo_LydiaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_LydiaRematch:
	trainerbattle_rematch TRAINER_LYDIA_2, Route117_Neo_LydiaIntro, Route117_Neo_LydiaDefeat
	msgbox Route117_Neo_LydiaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_LydiaIntro:
	.string "We raise strong teams out here.$"

Route117_Neo_LydiaDefeat:
	.string "You have earned their respect.$"

Route117_Neo_LydiaAfter:
	.string "Verdanturf helps them recover.$"

Route117_Neo_Isaac::
	trainerbattle_single TRAINER_ISAAC_2, Route117_Neo_IsaacIntro, Route117_Neo_IsaacDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_IsaacRematch
Route117_Neo_IsaacPost:
	msgbox Route117_Neo_IsaacAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_IsaacRematch:
	trainerbattle_rematch TRAINER_ISAAC_2, Route117_Neo_IsaacIntro, Route117_Neo_IsaacDefeat
	msgbox Route117_Neo_IsaacAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_IsaacIntro:
	.string "My team trains for rescue work.$"

Route117_Neo_IsaacDefeat:
	.string "We still have much to learn.$"

Route117_Neo_IsaacAfter:
	.string "Strong teams can protect others.$"

Route117_Neo_Maria::
	trainerbattle_single TRAINER_MARIA_2, Route117_Neo_MariaIntro, Route117_Neo_MariaDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_MariaRematch
Route117_Neo_MariaPost:
	msgbox Route117_Neo_MariaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MariaRematch:
	trainerbattle_rematch TRAINER_MARIA_2, Route117_Neo_MariaIntro, Route117_Neo_MariaDefeat
	msgbox Route117_Neo_MariaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MariaIntro:
	.string "Endurance is more than speed.$"

Route117_Neo_MariaDefeat:
	.string "You had more stamina than me!$"

Route117_Neo_MariaAfter:
	.string "Keep training on the way west.$"

Route117_Neo_Derek::
	trainerbattle_double TRAINER_DYLAN_3, Route117_Neo_DerekIntro, Route117_Neo_DerekDefeat, Route117_Neo_NeedTwo
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_DerekRematch
	msgbox Route117_Neo_DerekAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_DerekRematch:
	trainerbattle_rematch_double TRAINER_DYLAN_3, Route117_Neo_DerekIntro, Route117_Neo_DerekDefeat, Route117_Neo_NeedTwo
	msgbox Route117_Neo_DerekAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_DerekIntro:
	.string "Watch my team's coordination.$"

Route117_Neo_DerekDefeat:
	.string "Even my insects were outplayed!$"

Route117_Neo_DerekAfter:
	.string "Try that teamwork in Mauville.$"

Route117_Neo_Anna::
	trainerbattle_double TRAINER_ANNA_AND_MEG_2, Route117_Neo_AnnaIntro, Route117_Neo_AnnaDefeat, Route117_Neo_NeedTwo
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_AnnaRematch
Route117_Neo_AnnaPost:
	msgbox Route117_Neo_AnnaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_AnnaRematch:
	trainerbattle_rematch_double TRAINER_ANNA_AND_MEG_2, Route117_Neo_AnnaIntro, Route117_Neo_AnnaDefeat, Route117_Neo_NeedTwo
	msgbox Route117_Neo_AnnaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_AnnaIntro:
	.string "Two against two! Ready?$"

Route117_Neo_AnnaDefeat:
	.string "You beat our teamwork!$"

Route117_Neo_AnnaAfter:
	.string "Verdanturf trainers work together.$"

Route117_Neo_Melina::
	trainerbattle_single TRAINER_MARIA_3, Route117_Neo_MelinaIntro, Route117_Neo_MelinaDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_MelinaRematch
	msgbox Route117_Neo_MelinaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MelinaRematch:
	trainerbattle_rematch TRAINER_MARIA_3, Route117_Neo_MelinaIntro, Route117_Neo_MelinaDefeat
	msgbox Route117_Neo_MelinaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MelinaIntro:
	.string "The closer to town, the tougher.$"

Route117_Neo_MelinaDefeat:
	.string "You're faster than I expected.$"

Route117_Neo_MelinaAfter:
	.string "I train for the challenges ahead.$"

Route117_Neo_Brandi::
	trainerbattle_single TRAINER_LYDIA_3, Route117_Neo_BrandiIntro, Route117_Neo_BrandiDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_BrandiRematch
	msgbox Route117_Neo_BrandiAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_BrandiRematch:
	trainerbattle_rematch TRAINER_LYDIA_3, Route117_Neo_BrandiIntro, Route117_Neo_BrandiDefeat
	msgbox Route117_Neo_BrandiAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_BrandiIntro:
	.string "Can you read my next move?$"

Route117_Neo_BrandiDefeat:
	.string "Your strategy was sharper.$"

Route117_Neo_BrandiAfter:
	.string "There is more to this quiet town.$"

Route117_Neo_Aisha::
	trainerbattle_double TRAINER_ISAAC_3, Route117_Neo_AishaIntro, Route117_Neo_AishaDefeat, Route117_Neo_NeedTwo
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_AishaRematch
	msgbox Route117_Neo_AishaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_AishaRematch:
	trainerbattle_rematch_double TRAINER_ISAAC_3, Route117_Neo_AishaIntro, Route117_Neo_AishaDefeat, Route117_Neo_NeedTwo
	msgbox Route117_Neo_AishaAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_AishaIntro:
	.string "Show me your fighting spirit!$"

Route117_Neo_AishaDefeat:
	.string "Your team fought as one!$"

Route117_Neo_AishaAfter:
	.string "Wattson will test that resolve.$"

Route117_Neo_Mira::
	trainerbattle_single TRAINER_ANNA_AND_MEG_3, Route117_Neo_MiraIntro, Route117_Neo_MiraDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_MiraRematch
	msgbox Route117_Neo_MiraAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MiraRematch:
	trainerbattle_rematch TRAINER_ANNA_AND_MEG_3, Route117_Neo_MiraIntro, Route117_Neo_MiraDefeat
	msgbox Route117_Neo_MiraAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_MiraIntro:
	.string "These flowers are my training spot.$"

Route117_Neo_MiraDefeat:
	.string "You handled every change well.$"

Route117_Neo_MiraAfter:
	.string "Go see the gardens in Verdanturf.$"

Route117_Neo_Finn::
	trainerbattle_single TRAINER_DYLAN_4, Route117_Neo_FinnIntro, Route117_Neo_FinnDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_FinnRematch
	msgbox Route117_Neo_FinnAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_FinnRematch:
	trainerbattle_rematch TRAINER_DYLAN_4, Route117_Neo_FinnIntro, Route117_Neo_FinnDefeat
	msgbox Route117_Neo_FinnAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_FinnIntro:
	.string "I study battles at the daycare.$"

Route117_Neo_FinnDefeat:
	.string "I learned a lot from that!$"

Route117_Neo_FinnAfter:
	.string "The west road has great trainers.$"

Route117_Neo_Tess::
	trainerbattle_double TRAINER_MARIA_4, Route117_Neo_TessIntro, Route117_Neo_TessDefeat, Route117_Neo_NeedTwo
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route117_Neo_TessRematch
	msgbox Route117_Neo_TessAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_TessRematch:
	trainerbattle_rematch_double TRAINER_MARIA_4, Route117_Neo_TessIntro, Route117_Neo_TessDefeat, Route117_Neo_NeedTwo
	msgbox Route117_Neo_TessAfter, MSGBOX_AUTOCLOSE
	end

Route117_Neo_TessIntro:
	.string "We practice doubles by the daycare.$"

Route117_Neo_TessDefeat:
	.string "Your teamwork is impressive!$"

Route117_Neo_TessAfter:
	.string "Verdanturf is worth exploring.$"

Route117_Neo_NeedTwo:
	.string "Bring two healthy POKéMON.$"

Route117_Neo_SetTrainingPhase:
	clearflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	goto_if_unset FLAG_BADGE03_GET, Route117_Neo_PhaseDone
	setflag FLAG_TEMP_3
	clearflag FLAG_TEMP_4
Route117_Neo_PhaseDone:
	return
