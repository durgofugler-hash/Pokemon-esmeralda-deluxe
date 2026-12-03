#include "global.h"
#include "battle.h"
#include "caps.h"
#include "data.h"
#include "dexnav.h"
#include "difficulty.h"
#include "event_data.h"
#include "field_move.h"
#include "item.h"
#include "malloc.h"
#include "mod.h"
#include "party_menu.h"
#include "pokemon.h"
#include "battle_util.h"
#include "wild_encounter.h"
#include "test/battle.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "constants/battle_ai.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/pokedex.h"

// ============================================================================
//  POKéMON ESMERALDA PLUS - Pruebas de las funciones del mod
//  Se ejecutan con:  make check TESTS="MOD"
// ============================================================================

// Los scripts de prueba se montan en ensamblador, donde no existen los enum de
// C: hay que dar el valor a mano (y comprobar que sigue siendo el mismo).
asm(".set FIELD_MOVE_CUT_ASM, 0\n");
STATIC_ASSERT(FIELD_MOVE_CUT == 0, ModFieldMoveCutIsZero);

#define LAND_SLOTS  12
#define WATER_SLOTS 5
#define ROCK_SLOTS  5
#define FISH_SLOTS  10

TEST("MOD: una partida sin elegir dificultad juega en NORMAL")
{
    u32 saved = gSaveBlock2Ptr->modDifficulty;

    gSaveBlock2Ptr->modDifficulty = 0;
    EXPECT_EQ(ModGetDifficulty(), DIFFICULTY_NORMAL);
    EXPECT(!ModIsHard());
    EXPECT(!ModIsEasy());

    gSaveBlock2Ptr->modDifficulty = saved;
}

TEST("MOD: se puede guardar y leer cada nivel de dificultad")
{
    ModSetDifficulty(DIFFICULTY_EASY);
    EXPECT_EQ(ModGetDifficulty(), DIFFICULTY_EASY);
    EXPECT(ModIsEasy());

    ModSetDifficulty(DIFFICULTY_HARD);
    EXPECT_EQ(ModGetDifficulty(), DIFFICULTY_HARD);
    EXPECT(ModIsHard());

    ModSetDifficulty(DIFFICULTY_NORMAL);
    EXPECT_EQ(ModGetDifficulty(), DIFFICULTY_NORMAL);
}

TEST("MOD: el tope de nivel solo existe en el modo difícil")
{
    u32 capNormal, capHard;
    bool32 hadBadge = FlagGet(FLAG_BADGE01_GET);

    FlagClear(FLAG_BADGE01_GET);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    capNormal = GetCurrentLevelCap();

    ModSetDifficulty(DIFFICULTY_HARD);
    capHard = GetCurrentLevelCap();

    ModSetDifficulty(DIFFICULTY_NORMAL);
    if (hadBadge)
        FlagSet(FLAG_BADGE01_GET);

    EXPECT_EQ(capNormal, MAX_LEVEL);
    EXPECT_EQ(capHard, 15);
}

TEST("MOD: en difícil los Pokémon por encima del tope desobedecen")
{
    bool32 overCapHard, underCapHard, overCapNormal;
    bool32 hadBadge = FlagGet(FLAG_BADGE01_GET);

    FlagClear(FLAG_BADGE01_GET);

    ModSetDifficulty(DIFFICULTY_HARD);
    overCapHard = ModIsLevelOverCap(20);
    underCapHard = ModIsLevelOverCap(10);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    overCapNormal = ModIsLevelOverCap(20);

    if (hadBadge)
        FlagSet(FLAG_BADGE01_GET);

    EXPECT(overCapHard);
    EXPECT(!underCapHard);
    EXPECT(!overCapNormal);
}

TEST("MOD: en difícil el jugador no puede curarse en combate")
{
    ModSetDifficulty(DIFFICULTY_HARD);

    EXPECT(!ModIsBattleItemAllowed(ITEM_POTION));
    EXPECT(!ModIsBattleItemAllowed(ITEM_FULL_RESTORE));
    EXPECT(!ModIsBattleItemAllowed(ITEM_REVIVE));
    EXPECT(!ModIsBattleItemAllowed(ITEM_FULL_HEAL));
    // Las Poké Ball y los objetos de subida de estadísticas siguen permitidos.
    EXPECT(ModIsBattleItemAllowed(ITEM_POKE_BALL));
    EXPECT(ModIsBattleItemAllowed(ITEM_X_ATTACK));

    ModSetDifficulty(DIFFICULTY_NORMAL);
    EXPECT(ModIsBattleItemAllowed(ITEM_POTION));
    EXPECT(ModIsBattleItemAllowed(ITEM_REVIVE));
}

TEST("MOD: la experiencia cambia con la dificultad")
{
    u32 easy, normal;

    ModSetDifficulty(DIFFICULTY_EASY);
    easy = ModScaleExpGain(100);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    normal = ModScaleExpGain(100);

    EXPECT_EQ(normal, 100);
    EXPECT_GT(easy, normal);
}

TEST("MOD: el modo sin MO acepta a cualquier Pokémon, pero exige la medalla")
{
    u32 withoutBadge, withBadge, withoutMode;
    bool32 hadBadge = FlagGet(FLAG_BADGE01_GET);
    bool32 hadMode = ModHmLessEnabled();

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PRESET(0));
    ASSUME(!MonKnowsMove(&gParties[B_TRAINER_PLAYER][0], MOVE_CUT));

    ModSetHmLess(TRUE);
    FlagClear(FLAG_BADGE01_GET);
    withoutBadge = ModFindFieldMoveUser(FIELD_MOVE_CUT, NULL);

    FlagSet(FLAG_BADGE01_GET);
    withBadge = ModFindFieldMoveUser(FIELD_MOVE_CUT, NULL);

    ModSetHmLess(FALSE);
    withoutMode = ModFindFieldMoveUser(FIELD_MOVE_CUT, NULL);

    ModSetHmLess(hadMode);
    if (!hadBadge)
        FlagClear(FLAG_BADGE01_GET);

    EXPECT_EQ(withoutBadge, PARTY_SIZE); // sin medalla, nada
    EXPECT_EQ(withBadge, 0);             // con medalla, vale el primero
    EXPECT_EQ(withoutMode, PARTY_SIZE);  // sin el modo, hace falta saber Corte
}

TEST("MOD: checkfieldmove usa el modo sin MO")
{
    u32 result;
    bool32 hadBadge = FlagGet(FLAG_BADGE01_GET);
    bool32 hadMode = ModHmLessEnabled();

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_PRESET(0));

    ModSetHmLess(TRUE);
    FlagSet(FLAG_BADGE01_GET);

    RUN_OVERWORLD_SCRIPT(
        checkfieldmove FIELD_MOVE_CUT_ASM, TRUE;
    );
    result = gSpecialVar_Result;

    ModSetHmLess(hadMode);
    if (!hadBadge)
        FlagClear(FLAG_BADGE01_GET);

    EXPECT_EQ(result, 0); // la ranura 0 del equipo corta el árbol
}

// El nivel marcado sale de la primera medalla que falte, así que para quitar
// el techo hay que tenerlas todas, no solo la de Campeón.
static const u16 sModTestCapFlags[] =
{
    FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET,
    FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET,
    FLAG_IS_CHAMPION,
};

static void ModTestSaveCapFlags(bool32 *saved)
{
    for (u32 i = 0; i < ARRAY_COUNT(sModTestCapFlags); i++)
        saved[i] = FlagGet(sModTestCapFlags[i]);
}

static void ModTestRestoreCapFlags(const bool32 *saved)
{
    for (u32 i = 0; i < ARRAY_COUNT(sModTestCapFlags); i++)
    {
        if (saved[i])
            FlagSet(sModTestCapFlags[i]);
        else
            FlagClear(sModTestCapFlags[i]);
    }
}

static void ModTestSetCapFlags(bool32 set)
{
    for (u32 i = 0; i < ARRAY_COUNT(sModTestCapFlags); i++)
    {
        if (set)
            FlagSet(sModTestCapFlags[i]);
        else
            FlagClear(sModTestCapFlags[i]);
    }
}

TEST("MOD: en difícil los equipos rivales se refuerzan")
{
    struct Pokemon mon;
    u32 level, hpIv, speedEv, item;
    u32 savedFlags = gBattleTypeFlags;
    bool32 savedCap[ARRAY_COUNT(sModTestCapFlags)];

    gBattleTypeFlags = 0;
    ZeroPlayerPartyMons();
    // Con todas las medallas ya no hay nivel marcado, así que aquí se ve el
    // +15% +2 entero. El techo tiene su propia prueba.
    ModTestSaveCapFlags(savedCap);
    ModTestSetCapFlags(TRUE);

    CreateMon(&mon, SPECIES_ZIGZAGOON, 20, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 20);

    ModSetDifficulty(DIFFICULTY_HARD);
    ModUpgradeTrainerParty(&mon, 1, NULL);

    level = GetMonData(&mon, MON_DATA_LEVEL);
    hpIv = GetMonData(&mon, MON_DATA_HP_IV);
    speedEv = GetMonData(&mon, MON_DATA_SPEED_EV);
    item = GetMonData(&mon, MON_DATA_HELD_ITEM);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    gBattleTypeFlags = savedFlags;
    ModTestRestoreCapFlags(savedCap);

    EXPECT_EQ(level, 25);     // 20 + 15% + 2
    EXPECT_EQ(hpIv, MAX_PER_STAT_IVS);
    EXPECT_EQ(speedEv, 252);
    EXPECT_EQ(item, ITEM_SITRUS_BERRY);
}

TEST("MOD: en fácil los equipos rivales bajan de nivel")
{
    struct Pokemon mon;
    u32 level;
    u32 savedFlags = gBattleTypeFlags;

    gBattleTypeFlags = 0;
    ZeroPlayerPartyMons();

    CreateMon(&mon, SPECIES_ZIGZAGOON, 20, 0, OTID_STRUCT_PRESET(0));

    ModSetDifficulty(DIFFICULTY_EASY);
    ModUpgradeTrainerParty(&mon, 1, NULL);
    level = GetMonData(&mon, MON_DATA_LEVEL);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    gBattleTypeFlags = savedFlags;

    EXPECT_EQ(level, 18); // 20 - 10%
}

TEST("MOD: la IA competitiva solo se añade en difícil")
{
    u64 easy, normal, hard;

    ModSetDifficulty(DIFFICULTY_EASY);
    easy = ModAdjustAiFlags(AI_FLAG_BASIC_TRAINER);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    normal = ModAdjustAiFlags(AI_FLAG_BASIC_TRAINER);

    ModSetDifficulty(DIFFICULTY_HARD);
    hard = ModAdjustAiFlags(AI_FLAG_BASIC_TRAINER);

    ModSetDifficulty(DIFFICULTY_NORMAL);

    EXPECT_EQ(normal, AI_FLAG_BASIC_TRAINER);
    EXPECT(hard & AI_FLAG_OMNISCIENT);
    EXPECT(hard & AI_FLAG_SMART_SWITCHING);
    EXPECT(hard & AI_FLAG_PREDICT_SWITCH);
    EXPECT(!(easy & AI_FLAG_TRY_TO_FAINT));
}

TEST("MOD: Rydel entrega las dos bicis")
{
    while (CheckBagHasItem(ITEM_MACH_BIKE, 1))
        RemoveBagItem(ITEM_MACH_BIKE, 1);
    while (CheckBagHasItem(ITEM_ACRO_BIKE, 1))
        RemoveBagItem(ITEM_ACRO_BIKE, 1);

    Script_ModGiveBothBikes();

    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT(CheckBagHasItem(ITEM_MACH_BIKE, 1));
    EXPECT(CheckBagHasItem(ITEM_ACRO_BIKE, 1));
    EXPECT(gSaveBlock1Ptr->registeredItem == ITEM_MACH_BIKE
        || gSaveBlock1Ptr->registeredItem == ITEM_ACRO_BIKE);
}

#if MOD_FREE_MEGA_EVOLUTION && MOD_FREE_MEGA_NO_STONE
TEST("MOD: la megaevolución libre encuentra la Megapiedra de la especie")
{
    // Un Pokémon con Mega puede megaevolucionar llevando cualquier objeto.
    EXPECT_EQ(ModGetFreeMegaStone(SPECIES_GYARADOS, ITEM_LIFE_ORB), ITEM_GYARADOSITE);
    // Si lleva una Megapiedra válida se respeta (Mega X contra Mega Y).
    EXPECT_EQ(ModGetFreeMegaStone(SPECIES_CHARIZARD, ITEM_CHARIZARDITE_Y), ITEM_CHARIZARDITE_Y);
    // Una especie sin Mega se queda con su objeto.
    EXPECT_EQ(ModGetFreeMegaStone(SPECIES_ZIGZAGOON, ITEM_LIFE_ORB), ITEM_LIFE_ORB);
}
#endif

TEST("MOD: los legendarios no salen en salvaje hasta ganar la Liga")
{
    static const struct WildPokemon sTable[] =
    {
        { 5, 5, SPECIES_ZIGZAGOON },
        { 5, 5, SPECIES_POOCHYENA },
        { 5, 5, SPECIES_MEWTWO },
    };
    u32 antes, despues, normal;
    bool32 eraCampeon = FlagGet(FLAG_IS_CHAMPION);

    ASSUME(ModIsPostGameSpecies(SPECIES_MEWTWO));
    ASSUME(!ModIsPostGameSpecies(SPECIES_ZIGZAGOON));

    FlagClear(FLAG_IS_CHAMPION);
    antes = ModGatePostGameWildMon(sTable, 2, ARRAY_COUNT(sTable));
    normal = ModGatePostGameWildMon(sTable, 1, ARRAY_COUNT(sTable));

    FlagSet(FLAG_IS_CHAMPION);
    despues = ModGatePostGameWildMon(sTable, 2, ARRAY_COUNT(sTable));

    if (!eraCampeon)
        FlagClear(FLAG_IS_CHAMPION);

    EXPECT_EQ(antes, 0);    // sin la Liga sale el Pokémon normal
    EXPECT_EQ(normal, 1);   // y lo que no es legendario no se toca
    EXPECT_EQ(despues, 2);  // con la Liga ganada, sale el legendario
}

TEST("MOD: se reparte la experiencia desde el principio")
{
    while (CheckBagHasItem(ITEM_EXP_SHARE, 1))
        RemoveBagItem(ITEM_EXP_SHARE, 1);
    FlagClear(I_EXP_SHARE_FLAG);

    Script_ModGiveExpShare();

    EXPECT(CheckBagHasItem(ITEM_EXP_SHARE, 1));
    EXPECT(FlagGet(I_EXP_SHARE_FLAG));
    EXPECT(IsGen6ExpShareEnabled());
}

TEST("MOD: la racha del DexNav mejora las probabilidades de variocolor")
{
    u32 sinRacha, racha50, racha100;
    u8 anterior = gSaveBlock3Ptr->dexNavChain;

    gSaveBlock3Ptr->dexNavChain = 0;
    sinRacha = CalculateDexNavShinyRolls();
    gSaveBlock3Ptr->dexNavChain = 50;
    racha50 = CalculateDexNavShinyRolls();
    gSaveBlock3Ptr->dexNavChain = 100;
    racha100 = CalculateDexNavShinyRolls();

    gSaveBlock3Ptr->dexNavChain = anterior;

    // La función añade además una tirada al azar de 0 o 4, así que se comprueba
    // la parte que depende de la racha.
    EXPECT_LE(sinRacha, 4);
    EXPECT_GE(racha50, 5);
    EXPECT_GE(racha100, 10);
}

TEST("MOD: hay Poké Ball al llegar al segundo pueblo")
{
    u32 antes, despues;

    FlagClear(MOD_FLAG_EARLY_BALLS_GIVEN);
    while (CheckBagHasItem(ITEM_POKE_BALL, 1))
        RemoveBagItem(ITEM_POKE_BALL, 1);

    FlagClear(DN_FLAG_DEXNAV_GET);

    Script_ModGiveEarlyPokeBalls();
    antes = gSpecialVar_Result;
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, MOD_EARLY_POKE_BALLS_COUNT));
    EXPECT(FlagGet(DN_FLAG_DEXNAV_GET)); // y con ellas, el DexNav

    // La segunda vez no regala más.
    Script_ModGiveEarlyPokeBalls();
    despues = gSpecialVar_Result;

    EXPECT_EQ(antes, TRUE);
    EXPECT_EQ(despues, FALSE);
}

AI_SINGLE_BATTLE_TEST("MOD: el as de un combate importante megaevoluciona solo")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GYARADOS) { Item(ITEM_GYARADOSITE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, opponent);
        MESSAGE("The opposing Gyarados has Mega Evolved into Mega Gyarados!");
    }
}

TEST("MOD: una especie solo evoluciona cuando tiene el nivel")
{
    // Poochyena evoluciona en el 18.
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_POOCHYENA, 17), SPECIES_NONE);
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_POOCHYENA, 18), SPECIES_MIGHTYENA);
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_POOCHYENA, 45), SPECIES_MIGHTYENA);
    // Mightyena ya no evoluciona más.
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_MIGHTYENA, 100), SPECIES_NONE);
}

TEST("MOD: la cadena entera se recorre de una vez")
{
    // Larvitar -> Pupitar (30) -> Tyranitar (55).
    EXPECT_EQ(ModFullyEvolvedForLevel(SPECIES_LARVITAR, 29), SPECIES_LARVITAR);
    EXPECT_EQ(ModFullyEvolvedForLevel(SPECIES_LARVITAR, 40), SPECIES_PUPITAR);
    EXPECT_EQ(ModFullyEvolvedForLevel(SPECIES_LARVITAR, 60), SPECIES_TYRANITAR);
}

TEST("MOD: las evoluciones con condiciones se dejan en paz")
{
    // Combee solo evoluciona si es hembra: no se toca.
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_COMBEE, 50), SPECIES_NONE);
    // Machoke evoluciona por intercambio, no por nivel.
    EXPECT_EQ(ModNextLevelEvolution(SPECIES_MACHOKE, 100), SPECIES_NONE);
}

TEST("MOD: los Pokémon rivales salen con la forma que les toca")
{
    struct TrainerMon entry = { .species = SPECIES_POOCHYENA, .lvl = 32 };

    ModSetDifficulty(DIFFICULTY_NORMAL);
    ModEvolveTrainerMon(&entry);
    EXPECT_EQ(entry.species, SPECIES_MIGHTYENA);

    // Con el nivel justo por debajo se queda como está.
    entry.species = SPECIES_POOCHYENA;
    entry.lvl = 17;
    ModEvolveTrainerMon(&entry);
    EXPECT_EQ(entry.species, SPECIES_POOCHYENA);
}

TEST("MOD: la Piedra eterna impide que un rival evolucione")
{
    struct TrainerMon entry =
    {
        .species = SPECIES_LARVITAR,
        .lvl = 60,
        .heldItem = ITEM_EVERSTONE,
    };

    ModSetDifficulty(DIFFICULTY_NORMAL);
    ModEvolveTrainerMon(&entry);
    EXPECT_EQ(entry.species, SPECIES_LARVITAR);
}

TEST("MOD: en difícil el nivel subido también cuenta para evolucionar")
{
    // Un rival de nivel 16 juega en difícil a 16 + 15% + 2 = 20, así que un
    // Zigzagoon (evoluciona en el 20) sale ya como Linoone. Hace falta tener
    // sitio por debajo del nivel marcado: con la Liga ganada no hay techo.
    struct TrainerMon entry = { .species = SPECIES_ZIGZAGOON, .lvl = 16 };
    bool32 savedCap[ARRAY_COUNT(sModTestCapFlags)];

    ModTestSaveCapFlags(savedCap);
    ModTestSetCapFlags(TRUE);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    EXPECT_EQ(ModAdjustedTrainerLevel(16), 16);

    ModSetDifficulty(DIFFICULTY_HARD);
    EXPECT_EQ(ModAdjustedTrainerLevel(16), 20);
    ModEvolveTrainerMon(&entry);
    EXPECT_EQ(entry.species, SPECIES_LINOONE);

    ModSetDifficulty(DIFFICULTY_NORMAL);
    ModTestRestoreCapFlags(savedCap);
}

TEST("MOD: en difícil los entrenadores no pasan del nivel marcado")
{
    bool32 savedCap[ARRAY_COUNT(sModTestCapFlags)];

    ModTestSaveCapFlags(savedCap);
    ModTestSetCapFlags(FALSE);
    ModSetDifficulty(DIFFICULTY_HARD);

    // Sin medallas el nivel marcado es 15.
    EXPECT_EQ(GetCurrentLevelCap(), 15);
    EXPECT_EQ(ModAdjustedTrainerLevel(8), 11);   // 8 + 15% + 2, por debajo del techo
    EXPECT_EQ(ModAdjustedTrainerLevel(13), 15);  // 13 -> 16, recortado al techo
    EXPECT_EQ(ModAdjustedTrainerLevel(30), 15);  // por alto que vaya, no lo pasa

    // Con la primera medalla sube a 19.
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(GetCurrentLevelCap(), 19);
    EXPECT_EQ(ModAdjustedTrainerLevel(30), 19);

    // En normal no hay techo ninguno.
    ModSetDifficulty(DIFFICULTY_NORMAL);
    EXPECT_EQ(ModAdjustedTrainerLevel(30), 30);

    ModTestRestoreCapFlags(savedCap);
}

TEST("MOD: en difícil no se gana experiencia al llegar al nivel marcado")
{
    bool32 savedCap[ARRAY_COUNT(sModTestCapFlags)];

    ModTestSaveCapFlags(savedCap);
    ModTestSetCapFlags(FALSE);
    ModSetDifficulty(DIFFICULTY_HARD);

    EXPECT_EQ(GetCurrentLevelCap(), 15);
    EXPECT_EQ(GetSoftLevelCapExpValue(14, 1000), 1000); // por debajo, normal
    EXPECT_EQ(GetSoftLevelCapExpValue(15, 1000), 0);    // en el tope, ni un punto
    EXPECT_EQ(GetSoftLevelCapExpValue(20, 1000), 0);

    // Con la medalla, el tope sube y se vuelve a ganar experiencia.
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(GetSoftLevelCapExpValue(15, 1000), 1000);

    // En normal nunca se corta.
    ModSetDifficulty(DIFFICULTY_NORMAL);
    FlagClear(FLAG_BADGE01_GET);
    EXPECT_EQ(GetSoftLevelCapExpValue(15, 1000), 1000);

    ModTestRestoreCapFlags(savedCap);
}

TEST("MOD: el Shedinja de Nincada se deja para el final del combate")
{
    struct Pokemon *mon = AllocZeroed(sizeof(struct Pokemon));
    enum Species target = SPECIES_NONE;

    // Nincada tiene dos evoluciones a nivel 20, una de ellas con condiciones
    // (el Shedinja), así que en combate no se toca.
    CreateMon(mon, SPECIES_NINCADA, 25, 0, OTID_STRUCT_PRESET(0));
    EXPECT(!ModCanEvolveInBattle(mon, &target));

    // Poochyena sí: una sola evolución, por nivel y sin condiciones.
    CreateMon(mon, SPECIES_POOCHYENA, 25, 0, OTID_STRUCT_PRESET(0));
    EXPECT(ModCanEvolveInBattle(mon, &target));
    EXPECT_EQ(target, SPECIES_MIGHTYENA);

    // Con Piedra Eterna, tampoco.
    u16 everstone = ITEM_EVERSTONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &everstone);
    EXPECT(!ModCanEvolveInBattle(mon, &target));

    Free(mon);
}

WILD_BATTLE_TEST("MOD: tu Pokémon evoluciona en pleno combate al subir de nivel")
{
    GIVEN {
        PLAYER(SPECIES_POOCHYENA) { Level(17); }
        OPPONENT(SPECIES_CHANSEY) { Level(40); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        MESSAGE("The wild Chansey fainted!");
        EXPERIENCE_BAR(player);
        MESSAGE("What? Poochyena is evolving!");
        MESSAGE("Congratulations! Your Poochyena evolved into Mightyena!");
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MIGHTYENA);
    }
}

WILD_BATTLE_TEST("MOD: la Piedra eterna impide evolucionar en combate")
{
    GIVEN {
        PLAYER(SPECIES_POOCHYENA) { Level(17); Item(ITEM_EVERSTONE); }
        OPPONENT(SPECIES_CHANSEY) { Level(40); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        EXPERIENCE_BAR(player);
        NOT MESSAGE("What? Poochyena is evolving!");
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_POOCHYENA);
    }
}

WILD_BATTLE_TEST("MOD: el que sube de nivel desde el banquillo espera al final del combate")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(40); }
        PLAYER(SPECIES_POOCHYENA) { Level(17); }
        OPPONENT(SPECIES_CHANSEY) { Level(40); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        EXPERIENCE_BAR(player);
        NOT MESSAGE("What? Poochyena is evolving!");
    } THEN {
        // Sigue siendo Poochyena: el combate no lo evoluciona, lo hace la
        // pantalla de evolución de siempre al terminar.
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_POOCHYENA);
    }
}

TEST("MOD: los encuentros salvajes de Hoenn tienen Pokémon de todas las generaciones")
{
    u32 distinct = 0, gen9 = 0;
    u8 *seen = AllocZeroed((NUM_SPECIES + 7) / 8);

    for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        const struct WildEncounterTypes *types = &gWildMonHeaders[i].encounterTypes[0];
        const struct WildPokemonInfo *tables[4] =
        {
            types->landMonsInfo, types->waterMonsInfo, types->rockSmashMonsInfo, types->fishingMonsInfo,
        };
        static const u32 counts[4] = { LAND_SLOTS, WATER_SLOTS, ROCK_SLOTS, FISH_SLOTS };

        for (u32 t = 0; t < ARRAY_COUNT(tables); t++)
        {
            if (tables[t] == NULL || tables[t]->wildPokemon == NULL)
                continue;

            for (u32 slot = 0; slot < counts[t]; slot++)
            {
                enum Species species = tables[t]->wildPokemon[slot].species;

                if (species == SPECIES_NONE || species >= NUM_SPECIES)
                    continue;
                if (seen[species / 8] & (1 << (species % 8)))
                    continue;

                seen[species / 8] |= 1 << (species % 8);
                distinct++;
                if (gSpeciesInfo[species].natDexNum >= NATIONAL_DEX_SPRIGATITO)
                    gen9++;
            }
        }
    }

    Free(seen);

    // Las que no caben en ninguna ranura sin romper la curva de nivel (unas 60,
    // casi todas evoluciones finales) se consiguen evolucionando.
    EXPECT_GE(distinct, 950);
    EXPECT_GE(gen9, 50);       // y entre ellas hay Pokémon de novena generación
}

// Tope de estadísticas base por nivel. Es la misma tabla que usa
// tools/mod/generate_wild_encounters.py, sacada de lo que la Esmeralda
// original pone en cada sitio: Zigzagoon (240) en el nivel 2, Plusle (405)
// en el 12, Golbat (455) en el 26, Pinsir (500) en el 27...
static u32 ModTestBstCap(u32 level)
{
    static const u16 points[][2] =
    {
        {1, 300}, {5, 330}, {10, 400}, {15, 440}, {20, 470},
        {25, 500}, {30, 530}, {35, 560}, {40, 600}, {45, 1000},
    };

    if (level <= points[0][0])
        return points[0][1];

    for (u32 i = 0; i + 1 < ARRAY_COUNT(points); i++)
    {
        u32 l0 = points[i][0], c0 = points[i][1];
        u32 l1 = points[i + 1][0], c1 = points[i + 1][1];

        if (level <= l1)
            return c0 + ((c1 - c0) * (level - l0)) / (l1 - l0);
    }

    return points[ARRAY_COUNT(points) - 1][1];
}

static u32 ModTestBaseStatTotal(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    return info->baseHP + info->baseAttack + info->baseDefense
         + info->baseSpeed + info->baseSpAttack + info->baseSpDefense;
}

TEST("MOD: ningún Pokémon salvaje se sale del nivel de su zona")
{
    u32 tooStrong = 0, tooEarly = 0;
    // Nivel al que cada especie sale de su preevolución directa, 0 si no
    // evoluciona por nivel. Así un Beedrill no puede salir antes del 10.
    u8 *evoLevel = AllocZeroed(NUM_SPECIES);

    for (u32 species = 1; species < NUM_SPECIES; species++)
    {
        const struct Evolution *evolutions;

        if (!IsSpeciesEnabled(species))
            continue;

        evolutions = GetSpeciesEvolutions(species);
        if (evolutions == NULL)
            continue;

        for (u32 j = 0; evolutions[j].method != EVOLUTIONS_END; j++)
        {
            enum Species target = evolutions[j].targetSpecies;

            if (evolutions[j].method != EVO_LEVEL || evolutions[j].param == 0)
                continue;
            if (target == SPECIES_NONE || target >= NUM_SPECIES || !IsSpeciesEnabled(target))
                continue;
            // Si hay varias formas de llegar a ella, manda la más fácil.
            if (evoLevel[target] == 0 || evolutions[j].param < evoLevel[target])
                evoLevel[target] = evolutions[j].param;
        }
    }

    for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        const struct WildEncounterTypes *types = &gWildMonHeaders[i].encounterTypes[0];
        const struct WildPokemonInfo *tables[4] =
        {
            types->landMonsInfo, types->waterMonsInfo, types->rockSmashMonsInfo, types->fishingMonsInfo,
        };
        static const u32 counts[4] = { LAND_SLOTS, WATER_SLOTS, ROCK_SLOTS, FISH_SLOTS };

        for (u32 t = 0; t < ARRAY_COUNT(tables); t++)
        {
            if (tables[t] == NULL || tables[t]->wildPokemon == NULL)
                continue;

            for (u32 slot = 0; slot < counts[t]; slot++)
            {
                const struct WildPokemon *mon = &tables[t]->wildPokemon[slot];
                enum Species species = mon->species;
                u32 cap, bst;

                if (species == SPECIES_NONE || species >= NUM_SPECIES)
                    continue;
                // Los legendarios y compañía no aparecen hasta ganar la Liga,
                // así que su nivel de ranura da igual.
                if (ModIsPostGameSpecies(species))
                    continue;

                cap = ModTestBstCap(mon->minLevel);
                bst = ModTestBaseStatTotal(species);
                if (bst > cap)
                {
                    if (tooStrong < 5)
                        Test_MgbaPrintf("especie %d a nivel %d: %d de base, tope %d",
                                        species, mon->minLevel, bst, cap);
                    tooStrong++;
                }
                if (evoLevel[species] != 0 && mon->minLevel < evoLevel[species])
                {
                    if (tooEarly < 5)
                        Test_MgbaPrintf("especie %d a nivel %d: evoluciona en el %d",
                                        species, mon->minLevel, evoLevel[species]);
                    tooEarly++;
                }
            }
        }
    }

    Free(evoLevel);

    EXPECT_EQ(tooStrong, 0);
    EXPECT_EQ(tooEarly, 0);
}
