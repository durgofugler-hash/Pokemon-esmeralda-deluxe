@ ============================================================================
@  POKéMON ESMERALDA PLUS - Scripts del mod
@ ============================================================================

@ --- Pregunta de dificultad al empezar la partida (dentro del camión) -------
ModScript_AskDifficulty::
	msgbox ModText_Welcome, MSGBOX_DEFAULT
ModScript_AskDifficultyChoice:
	message ModText_ChooseDifficulty
	waitmessage
	multichoice 0, 0, MULTI_MOD_DIFFICULTY, TRUE
	switch VAR_RESULT
	case 0, ModScript_SetEasy
	case 1, ModScript_SetNormal
	case 2, ModScript_SetHard
	goto ModScript_AskDifficultyChoice
	end

ModScript_SetEasy:
	setdifficulty DIFFICULTY_EASY
	msgbox ModText_ChoseEasy, MSGBOX_DEFAULT
	goto ModScript_DifficultyChosen
	end

ModScript_SetNormal:
	setdifficulty DIFFICULTY_NORMAL
	msgbox ModText_ChoseNormal, MSGBOX_DEFAULT
	goto ModScript_DifficultyChosen
	end

ModScript_SetHard:
	setdifficulty DIFFICULTY_HARD
	msgbox ModText_ChoseHard, MSGBOX_DEFAULT
	goto ModScript_DifficultyChosen
	end

ModScript_DifficultyChosen:
	msgbox ModText_ModTips, MSGBOX_DEFAULT
	closemessage
	return

@ --- Las dos bicis -------------------------------------------------------
ModScript_GiveBothBikes::
	msgbox ModText_BothBikes, MSGBOX_DEFAULT
	callnative Script_ModGiveBothBikes, requests_effects=1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox ModText_BothBikesGot, MSGBOX_DEFAULT
	release
	end

ModScript_AlreadyHaveBothBikes::
	callnative Script_ModGiveBothBikes, requests_effects=1
	msgbox ModText_BothBikesGot, MSGBOX_DEFAULT
	release
	end

@ --- Textos --------------------------------------------------------------
ModText_Welcome:
	.string "¡POKéMON ESMERALDA PLUS!\p"
	.string "Están todos los POKéMON hasta la\n"
	.string "novena generación, megaevolución libre\l"
	.string "y mucho más.$"

ModText_ChooseDifficulty:
	.string "¿Con qué dificultad quieres jugar?$"

ModText_ChoseEasy:
	.string "¡Modo FÁCIL!\p"
	.string "Los rivales son más flojos y ganas\n"
	.string "más experiencia.$"

ModText_ChoseNormal:
	.string "¡Modo NORMAL!\p"
	.string "La aventura de siempre, sin cambios\n"
	.string "en los rivales.$"

ModText_ChoseHard:
	.string "¡Modo DIFÍCIL!\p"
	.string "Rivales con mejores equipos e IA\n"
	.string "competitiva, tope de nivel por medallas,\l"
	.string "nadie te deja pasar sin luchar y no\l"
	.string "puedes usar curas en combate.$"

ModText_ModTips:
	.string "Puedes cambiar la dificultad cuando\n"
	.string "quieras: en OPTION, pulsa SELECT.\p"
	.string "Ahí también se activa el uso de los\n"
	.string "movimientos de MO sin aprenderlos y\l"
	.string "el POKéMON que te sigue.\p"
	.string "En combate: L explica el ataque\n"
	.string "y R lanza la última POKé BALL\l"
	.string "(R + cruceta para cambiarla).$"

ModText_BothBikes:
	.string "¡Ja, ja! ¡Tú me caes bien!\p"
	.string "¡Hoy no vas a elegir: te doy las dos\n"
	.string "bicis, la ACRO BIKE y la MACH BIKE!$"

ModText_BothBikesGot:
	.string "Puedes llevar las dos en la mochila.\p"
	.string "Si usas una mientras montas la otra,\n"
	.string "cambias de bici sin bajarte.$"
