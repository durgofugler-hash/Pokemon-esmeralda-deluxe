#ifndef GUARD_CONFIG_MOD_H
#define GUARD_CONFIG_MOD_H

// ============================================================================
//  POKéMON ESMERALDA PLUS - Configuración central del mod
//  Todas las funciones añadidas por el mod se activan/desactivan aquí.
//  Cambiar un valor a FALSE desactiva la función y deja el comportamiento
//  original de pokeemerald-expansion.
// ============================================================================

// ----------------------------------------------------------------------------
//  1. NIVEL DE DIFICULTAD (Fácil / Normal / Difícil)
//     Se elige al empezar la partida y se puede cambiar en
//     OPTIONS -> MOD -> DIFICULTAD.
// ----------------------------------------------------------------------------
#define MOD_DIFFICULTY_MENU             TRUE  // Guarda la dificultad en la partida y permite elegirla por menú
#define MOD_ASK_DIFFICULTY_ON_NEW_GAME  TRUE  // Pregunta la dificultad al empezar (dentro del camión)

// Efectos del modo DIFÍCIL
#define MOD_HARD_LEVEL_BONUS_PERCENT    15    // % de nivel extra para los Pokémon de los entrenadores
#define MOD_HARD_LEVEL_BONUS_FLAT       2     // Niveles extra fijos que se suman después del %
#define MOD_HARD_CAP_TRAINER_LEVEL      TRUE  // Los entrenadores tampoco pasan del nivel marcado de esa medalla
#define MOD_HARD_PERFECT_IVS            TRUE  // IVs 31 para los Pokémon de los entrenadores
#define MOD_HARD_AUTO_EVS               TRUE  // EVs repartidos (252 en su mejor ataque, 252 velocidad, 4 PS)
#define MOD_HARD_GIVE_HELD_ITEM         TRUE  // Objeto equipado a los Pokémon rivales que no llevan nada
#define MOD_HARD_HELD_ITEM_MIN_LEVEL    20    // Nivel mínimo para recibir ese objeto
#define MOD_HARD_SMART_AI               TRUE  // IA competitiva (predicción, cambios inteligentes, omnisciencia)
#define MOD_HARD_NO_HEAL_ITEMS          TRUE  // Prohíbe pociones/revivir/curas de estado DEL JUGADOR en combate
#define MOD_HARD_LEVEL_CAP              TRUE  // Nivel marcado por medallas: tu equipo no lo pasa hasta la siguiente
#define MOD_HARD_CAP_DISOBEDIENCE       TRUE  // Los Pokémon por encima del tope desobedecen
#define MOD_HARD_FORCED_TRAINERS        TRUE  // Los entrenadores te ven en todas las direcciones y no se esquivan
#define MOD_HARD_FORCED_TRAINER_RANGE   4     // Alcance mínimo de visión (en casillas) en modo difícil
#define MOD_HARD_EXP_PERCENT            100   // % de experiencia recibida en difícil (100 = normal)

// Efectos del modo FÁCIL
#define MOD_EASY_LEVEL_MALUS_PERCENT    10    // % de nivel que se resta a los Pokémon rivales
#define MOD_EASY_DUMB_AI                TRUE  // IA básica
#define MOD_EASY_EXP_PERCENT            150   // % de experiencia recibida en fácil

// ----------------------------------------------------------------------------
//  2. MOVIMIENTOS DE CAMPO SIN MO (sustituye el uso de las MO)
//     Con la opción activada basta con tener la medalla correspondiente:
//     cualquier Pokémon del equipo puede Cortar, Surcar, Fuerza, Destello,
//     Golpe Roca, Vuelo, Buceo y Cascada sin aprender el movimiento.
//     Además las MO se pueden olvidar como cualquier otro movimiento.
// ----------------------------------------------------------------------------
#define MOD_HMLESS_FIELD_MOVES          TRUE  // Activa el sistema
#define MOD_HMLESS_DEFAULT_ON           TRUE  // Viene activado de serie en las partidas nuevas
#define MOD_HMLESS_NEEDS_BADGE          TRUE  // Sigue exigiendo la medalla (FALSE = sin ningún requisito)

// ----------------------------------------------------------------------------
//  3. MEGAEVOLUCIÓN LIBRE ("que solo haya megas")
//     Cualquier Pokémon con Megaevolución puede megaevolucionar sin
//     Piedra Activadora ni Megapiedra, y sin el límite de una por combate.
// ----------------------------------------------------------------------------
#define MOD_FREE_MEGA_EVOLUTION         TRUE  // Activa el sistema
#define MOD_FREE_MEGA_NO_KEYSTONE       TRUE  // No hace falta la Piedra Activadora (Mega Ring)
#define MOD_FREE_MEGA_NO_STONE          TRUE  // No hace falta la Megapiedra equipada
#define MOD_FREE_MEGA_UNLIMITED         TRUE  // Se puede megaevolucionar más de una vez por combate
#define MOD_FREE_MEGA_FOR_TRAINERS      TRUE  // Los entrenadores rivales también megaevolucionan libremente

// ----------------------------------------------------------------------------
//  4. LAS DOS BICIS A LA VEZ
// ----------------------------------------------------------------------------
#define MOD_BOTH_BIKES                  TRUE  // Rydel te da las dos bicis y puedes llevarlas juntas
#define MOD_BIKE_INSTANT_SWAP           TRUE  // Usar la otra bici mientras montas cambia de bici (no te bajas)

// ----------------------------------------------------------------------------
//  5. REPARTO DE EXPERIENCIA, CAPTURA TEMPRANA Y LEGENDARIOS TRAS LA LIGA
// ----------------------------------------------------------------------------
// Todo el equipo gana experiencia, participe o no en el combate. Se controla
// con el objeto clave "Repartir Exp." (se usa para encenderlo y apagarlo) y
// viene encendido desde el principio.
#define MOD_EXP_SHARE_ALL_PARTY         TRUE

// Poké Ball al llegar al segundo pueblo, para poder capturar sin esperar al
// viaje de vuelta al laboratorio.
#define MOD_EARLY_POKE_BALLS            TRUE
#define MOD_EARLY_POKE_BALLS_COUNT      10
#define MOD_FLAG_EARLY_BALLS_GIVEN      FLAG_UNUSED_0x91D // recuerda que ya se entregaron

// Los Pokémon legendarios, míticos, Ultraentes y paradoja que están en las
// tablas de encuentros no aparecen hasta haberse pasado la Liga.
#define MOD_POSTGAME_LEGENDARY_ENCOUNTERS TRUE

// ----------------------------------------------------------------------------
//  6. EVOLUCIONES
// ----------------------------------------------------------------------------
// Los Pokémon de los entrenadores salen con la forma que les corresponde por
// nivel: un Poochyena de nivel 32 es un Mightyena. Solo se aplican las
// evoluciones por nivel (ni piedras, ni intercambios, ni amistad) y se respeta
// a quien lleve la Piedra eterna, que existe precisamente para no evolucionar.
#define MOD_TRAINER_AUTO_EVOLVE         TRUE

// Tus Pokémon evolucionan en pleno combate, en cuanto suben al nivel que toca,
// sin esperar a que termine. Solo evoluciona el que está en el campo; los que
// suben de nivel desde el banquillo evolucionan al acabar el combate, como
// siempre. La Piedra eterna sigue valiendo para impedirlo.
#define MOD_BATTLE_EVOLUTION            TRUE

// ----------------------------------------------------------------------------
//  7. IDIOMA
//     El juego se compila en español. Los textos que vienen con los dos
//     idiomas se escriben así:
//
//         .name = MOD_PICK(COMPOUND_STRING("Pound"), COMPOUND_STRING("Destructor")),
//
//     y MOD_PICK se queda con uno de los dos al compilar. Para compilar en
//     inglés: make MODLANG=EN (o cambiar MOD_LANGUAGE aquí abajo).
//     La batería de pruebas de la expansion se compila siempre en inglés,
//     porque comprueba los mensajes de combate palabra por palabra.
// ----------------------------------------------------------------------------
#define MOD_LANG_EN 0
#define MOD_LANG_ES 1

#ifndef MOD_LANGUAGE
#define MOD_LANGUAGE MOD_LANG_ES
#endif

#if MOD_LANGUAGE == MOD_LANG_ES
#define MOD_PICK(en, es) es
#else
#define MOD_PICK(en, es) en
#endif

#endif // GUARD_CONFIG_MOD_H
