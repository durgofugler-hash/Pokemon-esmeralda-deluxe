#include "global.h"
#include "mod.h"
#include "battle.h"
#include "caps.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "field_move.h"
#include "item.h"
#include "party_menu.h"
#include "pokemon.h"
#include "wild_encounter.h"
#include "script.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/form_change_types.h"
#include "constants/items.h"
#include "constants/moves.h"

// ============================================================================
//  POKéMON ESMERALDA PLUS
//  Funciones de apoyo de todas las añadidas del mod.
//  Ver include/config/mod.h para activar o desactivar cada una.
// ============================================================================

// ----------------------------------------------------------------------------
//  Dificultad
// ----------------------------------------------------------------------------
// En la partida se guarda la dificultad + 1, de modo que un 0 (partida sin
// inicializar, menú del título sin partida cargada) signifique NORMAL y no FÁCIL.
#define MOD_DIFFICULTY_UNSET 0

enum DifficultyLevel ModGetDifficulty(void)
{
#if MOD_DIFFICULTY_MENU
    u32 stored = gSaveBlock2Ptr->modDifficulty;

    if (stored == MOD_DIFFICULTY_UNSET || stored - 1 > DIFFICULTY_HARD)
        return DIFFICULTY_NORMAL;

    return stored - 1;
#else
    return DIFFICULTY_NORMAL;
#endif
}

void ModSetDifficulty(enum DifficultyLevel difficulty)
{
#if MOD_DIFFICULTY_MENU
    if (difficulty > DIFFICULTY_HARD)
        difficulty = DIFFICULTY_HARD;
    gSaveBlock2Ptr->modDifficulty = difficulty + 1;
#endif
}

bool32 ModIsHard(void)
{
    return ModGetDifficulty() == DIFFICULTY_HARD;
}

bool32 ModIsEasy(void)
{
    return ModGetDifficulty() == DIFFICULTY_EASY;
}

static const u8 sText_DifficultyEasy[]   = _("FÁCIL");
static const u8 sText_DifficultyNormal[] = _("NORMAL");
static const u8 sText_DifficultyHard[]   = _("DIFÍCIL");

const u8 *ModGetDifficultyName(enum DifficultyLevel difficulty)
{
    switch (difficulty)
    {
    case DIFFICULTY_EASY:
        return sText_DifficultyEasy;
    case DIFFICULTY_HARD:
        return sText_DifficultyHard;
    default:
        return sText_DifficultyNormal;
    }
}

// ----------------------------------------------------------------------------
//  Movimientos de campo sin MO
// ----------------------------------------------------------------------------
bool32 ModHmLessEnabled(void)
{
#if MOD_HMLESS_FIELD_MOVES
    return gSaveBlock2Ptr->modHmLessFieldMoves;
#else
    return FALSE;
#endif
}

void ModSetHmLess(bool32 enabled)
{
#if MOD_HMLESS_FIELD_MOVES
    gSaveBlock2Ptr->modHmLessFieldMoves = (enabled != FALSE);
#endif
}

// Solo los movimientos que en el juego original necesitan una MO.
bool32 ModIsHmFieldMove(enum FieldMove fieldMove)
{
    switch (fieldMove)
    {
    case FIELD_MOVE_CUT:
    case FIELD_MOVE_FLASH:
    case FIELD_MOVE_ROCK_SMASH:
    case FIELD_MOVE_STRENGTH:
    case FIELD_MOVE_SURF:
    case FIELD_MOVE_FLY:
    case FIELD_MOVE_DIVE:
    case FIELD_MOVE_WATERFALL:
    case FIELD_MOVE_ROCK_CLIMB:
    case FIELD_MOVE_DEFOG:
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 ModHmLessBypassBadge(enum FieldMove fieldMove)
{
    return !MOD_HMLESS_NEEDS_BADGE && ModHmLessEnabled() && ModIsHmFieldMove(fieldMove);
}

// Devuelve la ranura del equipo que usará el movimiento de campo, o PARTY_SIZE.
// Prioriza a quien conoce el movimiento; si el modo sin MO está activo, vale
// cualquier Pokémon del equipo que no sea un Huevo.
u32 ModFindFieldMoveUser(enum FieldMove fieldMove, enum Species *speciesOut)
{
    enum Move move = FieldMove_GetMoveId(fieldMove);
    u32 fallbackSlot = PARTY_SIZE;
    enum Species fallbackSpecies = SPECIES_NONE;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);

        if (species == SPECIES_NONE)
            break;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;

        if (MonKnowsMove(mon, move) == TRUE)
        {
            if (speciesOut != NULL)
                *speciesOut = species;
            return i;
        }

        if (fallbackSlot == PARTY_SIZE)
        {
            fallbackSlot = i;
            fallbackSpecies = species;
        }
    }

    // Sin la medalla correspondiente no se usa nada: algunos scripts no la
    // comprueban por su cuenta (Surf, Cascada, Buceo) y el juego se podría
    // romper saltándose zonas.
    if (ModHmLessEnabled()
     && ModIsHmFieldMove(fieldMove)
     && (!MOD_HMLESS_NEEDS_BADGE || IsFieldMoveUnlocked(fieldMove)))
    {
        if (speciesOut != NULL)
            *speciesOut = fallbackSpecies;
        return fallbackSlot;
    }

    return PARTY_SIZE;
}

// ----------------------------------------------------------------------------
//  Equipos de los entrenadores
// ----------------------------------------------------------------------------
u32 ModGetPlayerMaxLevel(void)
{
    u32 maxLevel = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;

        u32 level = GetMonData(mon, MON_DATA_LEVEL);
        if (level > maxLevel)
            maxLevel = level;
    }

    return maxLevel;
}

static void ModSetMonLevel(struct Pokemon *mon, u32 newLevel)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][newLevel];
    u8 level;
    u32 maxHp;

    SetMonData(mon, MON_DATA_EXP, &exp);
    level = GetLevelFromMonExp(mon);
    SetMonData(mon, MON_DATA_LEVEL, &level);
    CalculateMonStats(mon);
    maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &maxHp);
}

// ----------------------------------------------------------------------------
//  Evoluciones
// ----------------------------------------------------------------------------
// Siguiente evolución POR NIVEL de una especie, si el nivel ya da para ella.
//
// Solo valen las entradas EVO_LEVEL con nivel propio y sin condiciones. Las
// que llevan CONDITIONS() se dejan fuera a propósito: son las de género, hora,
// objeto equipado o estadísticas (Combee, Tyrogue, Nincada con su Shedinja...)
// y aplicarlas a ciegas daría evoluciones que el juego no permitiría.
enum Species ModNextLevelEvolution(enum Species species, u32 level)
{
    const struct Evolution *evolutions;
    enum Species best = SPECIES_NONE;
    u32 bestLevel = 0;

    if (species == SPECIES_NONE || species >= NUM_SPECIES || !IsSpeciesEnabled(species))
        return SPECIES_NONE;

    evolutions = GetSpeciesEvolutions(species);
    if (evolutions == NULL)
        return SPECIES_NONE;

    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        enum Species target = evolutions[i].targetSpecies;

        if (evolutions[i].method != EVO_LEVEL || evolutions[i].param == 0)
            continue;
        if (evolutions[i].params != NULL)   // lleva condiciones: no nos metemos
            continue;
        if (target == SPECIES_NONE || target >= NUM_SPECIES || !IsSpeciesEnabled(target))
            continue;
        if (level < evolutions[i].param)
            continue;
        // Si hubiera varias, se queda con la de nivel más alto.
        if (best == SPECIES_NONE || evolutions[i].param > bestLevel)
        {
            best = target;
            bestLevel = evolutions[i].param;
        }
    }

    return best;
}

// La forma final a la que llega una especie con ese nivel, encadenando
// evoluciones por nivel (Larvitar de nivel 60 -> Tyranitar).
enum Species ModFullyEvolvedForLevel(enum Species species, u32 level)
{
    for (u32 pasos = 0; pasos < 5; pasos++)
    {
        enum Species next = ModNextLevelEvolution(species, level);

        if (next == SPECIES_NONE)
            break;
        species = next;
    }

    return species;
}

// Nivel al que va a salir de verdad un Pokémon rival, ya contando el ajuste
// del modo fácil o difícil. Hace falta antes de crearlo para saber qué forma
// le toca.
u32 ModAdjustedTrainerLevel(u32 level)
{
    if (ModIsHard())
    {
        u32 newLevel = level + ((level * MOD_HARD_LEVEL_BONUS_PERCENT) / 100) + MOD_HARD_LEVEL_BONUS_FLAT;

        if (MOD_HARD_MATCH_PLAYER_LEVEL)
        {
            u32 playerLevel = ModGetPlayerMaxLevel();

            if (playerLevel > newLevel)
                newLevel = playerLevel;
        }

        return newLevel > MAX_LEVEL ? MAX_LEVEL : newLevel;
    }

    if (ModIsEasy())
    {
        u32 newLevel = level - ((level * MOD_EASY_LEVEL_MALUS_PERCENT) / 100);

        return newLevel < 2 ? 2 : newLevel;
    }

    return level;
}

// Deja la entrada del entrenador con la forma evolucionada que le toca por
// nivel. Se trabaja sobre una copia, no sobre los datos de la ROM.
void ModEvolveTrainerMon(struct TrainerMon *entry)
{
#if MOD_TRAINER_AUTO_EVOLVE
    u32 level;

    if (entry->species == SPECIES_NONE)
        return;
    // La Piedra eterna existe para que un Pokémon se quede sin evolucionar: si
    // alguien lo lleva puesto, es a propósito.
    if (GetItemHoldEffect(entry->heldItem) == HOLD_EFFECT_PREVENT_EVOLVE)
        return;

    level = ModAdjustedTrainerLevel(entry->lvl);
    entry->species = ModFullyEvolvedForLevel(entry->species, level);
#endif
}

// ¿Puede este Pokémon evolucionar aquí y ahora, en mitad del combate?
//
// Se pide que la evolución sea de las limpias (una sola, por nivel y sin
// condiciones). Si la especie tiene alguna evolución con condiciones de por
// medio se deja para el final del combate, que es donde el juego sabe
// resolverlas (el Shedinja de Nincada, por ejemplo).
bool32 ModCanEvolveInBattle(struct Pokemon *mon, enum Species *targetOut)
{
#if MOD_BATTLE_EVOLUTION
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    const struct Evolution *evolutions;
    enum Species target;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    if (GetItemHoldEffect(GetMonData(mon, MON_DATA_HELD_ITEM)) == HOLD_EFFECT_PREVENT_EVOLVE)
        return FALSE;

    target = ModNextLevelEvolution(species, level);
    if (target == SPECIES_NONE)
        return FALSE;

    evolutions = GetSpeciesEvolutions(species);
    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (evolutions[i].params != NULL)
            return FALSE;
    }

    if (targetOut != NULL)
        *targetOut = target;

    return TRUE;
#else
    return FALSE;
#endif
}

static void ModUpgradeTrainerMon(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 newLevel = level;

    if (species == SPECIES_NONE)
        return;

    newLevel = ModAdjustedTrainerLevel(level);

    if (ModIsHard())
    {
        if (MOD_HARD_PERFECT_IVS)
        {
            u8 iv = MAX_PER_STAT_IVS;
            SetMonData(mon, MON_DATA_HP_IV, &iv);
            SetMonData(mon, MON_DATA_ATK_IV, &iv);
            SetMonData(mon, MON_DATA_DEF_IV, &iv);
            SetMonData(mon, MON_DATA_SPEED_IV, &iv);
            SetMonData(mon, MON_DATA_SPATK_IV, &iv);
            SetMonData(mon, MON_DATA_SPDEF_IV, &iv);
        }

        if (MOD_HARD_AUTO_EVS)
        {
            u8 big = 252, small = 4, none = 0;
            bool32 physical = gSpeciesInfo[species].baseAttack >= gSpeciesInfo[species].baseSpAttack;

            SetMonData(mon, MON_DATA_HP_EV, &small);
            SetMonData(mon, MON_DATA_SPEED_EV, &big);
            SetMonData(mon, MON_DATA_ATK_EV, physical ? &big : &none);
            SetMonData(mon, MON_DATA_SPATK_EV, physical ? &none : &big);
            SetMonData(mon, MON_DATA_DEF_EV, &none);
            SetMonData(mon, MON_DATA_SPDEF_EV, &none);
        }

        if (MOD_HARD_GIVE_HELD_ITEM
         && level >= MOD_HARD_HELD_ITEM_MIN_LEVEL
         && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
        {
            u16 item = ITEM_SITRUS_BERRY;
            SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        }
    }

    ModSetMonLevel(mon, newLevel);
}

void ModUpgradeTrainerParty(struct Pokemon *party, u32 count, const struct Trainer *trainer)
{
    if (!ModIsHard() && !ModIsEasy())
        return;

    // Los entrenadores con equipo propio de modo difícil (escrito a mano en
    // src/data/trainers.party) se dejan exactamente como están.
    if (trainer >= &gTrainers[DIFFICULTY_HARD][0] && trainer < &gTrainers[DIFFICULTY_HARD][TRAINERS_COUNT])
        return;

    // El equipo del jugador (tutorial de Wally, combates con compañero) y las
    // instalaciones con reglas propias se quedan como están.
    if (party == gParties[B_TRAINER_PLAYER])
        return;
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER
                          | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_EREADER_TRAINER
                          | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_FACTORY))
        return;

    for (u32 i = 0; i < count && i < PARTY_SIZE; i++)
        ModUpgradeTrainerMon(&party[i]);
}

u64 ModAdjustAiFlags(u64 flags)
{
    if (ModIsHard() && MOD_HARD_SMART_AI)
    {
        flags |= AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION | AI_FLAG_HP_AWARE
               | AI_FLAG_TRY_TO_2HKO | AI_FLAG_KNOW_OPPONENT_PARTY | AI_FLAG_WEIGH_ABILITY_PREDICTION;
    }
    else if (ModIsEasy() && MOD_EASY_DUMB_AI)
    {
        flags &= AI_FLAG_CHECK_BAD_MOVE;
    }

    return flags;
}

// ----------------------------------------------------------------------------
//  Objetos en combate
// ----------------------------------------------------------------------------
bool32 ModIsBattleItemAllowed(enum Item itemId)
{
    if (!MOD_HARD_NO_HEAL_ITEMS || !ModIsHard())
        return TRUE;

    switch (GetItemBattleUsage(itemId))
    {
    case EFFECT_ITEM_RESTORE_HP:
    case EFFECT_ITEM_CURE_STATUS:
    case EFFECT_ITEM_HEAL_AND_CURE_STATUS:
    case EFFECT_ITEM_REVIVE:
    case EFFECT_ITEM_RESTORE_PP:
        return FALSE;
    default:
        return TRUE;
    }
}

// ----------------------------------------------------------------------------
//  Tope de nivel y desobediencia
// ----------------------------------------------------------------------------
u32 ModGetObedienceLevelCap(void)
{
    if (!MOD_HARD_CAP_DISOBEDIENCE || !MOD_HARD_LEVEL_CAP || !ModIsHard())
        return 0;

    return GetCurrentLevelCap();
}

bool32 ModIsLevelOverCap(u32 level)
{
    u32 cap = ModGetObedienceLevelCap();

    return cap != 0 && level > cap;
}

u32 ModScaleExpGain(u32 expValue)
{
    if (ModIsHard() && MOD_HARD_EXP_PERCENT != 100)
        return (expValue * MOD_HARD_EXP_PERCENT) / 100;
    if (ModIsEasy() && MOD_EASY_EXP_PERCENT != 100)
        return (expValue * MOD_EASY_EXP_PERCENT) / 100;

    return expValue;
}

// ----------------------------------------------------------------------------
//  Encuentros salvajes: los legendarios esperan a la Liga
// ----------------------------------------------------------------------------
bool32 ModIsPostGameSpecies(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    return info->isSubLegendary || info->isRestrictedLegendary || info->isMythical
        || info->isUltraBeast || info->isParadox;
}

// Si la ranura que ha salido tiene un legendario y aún no se ha ganado la Liga,
// aparece el Pokémon de la ranura más común que no lo sea.
u32 ModGatePostGameWildMon(const struct WildPokemon *table, u32 index, u32 slots)
{
#if MOD_POSTGAME_LEGENDARY_ENCOUNTERS
    if (FlagGet(FLAG_IS_CHAMPION))
        return index;
    if (!ModIsPostGameSpecies(table[index].species))
        return index;

    for (u32 i = 0; i < slots; i++)
    {
        if (!ModIsPostGameSpecies(table[i].species))
            return i;
    }
#endif

    return index;
}

// ----------------------------------------------------------------------------
//  Megaevolución libre
// ----------------------------------------------------------------------------
// Devuelve la Megapiedra que le corresponde a la especie, de modo que el
// Pokémon pueda megaevolucionar sin llevarla equipada. Si ya lleva una
// Megapiedra válida se respeta (así se puede elegir entre Mega X y Mega Y).
enum Item ModGetFreeMegaStone(enum Species species, enum Item heldItem)
{
#if MOD_FREE_MEGA_EVOLUTION && MOD_FREE_MEGA_NO_STONE
    const struct FormChange *formChanges = GetSpeciesFormChanges(species);
    enum Item firstStone = ITEM_NONE;

    if (formChanges == NULL)
        return heldItem;

    for (u32 i = 0; formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChanges[i].method != FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM)
            continue;
        if (formChanges[i].param1 == heldItem)
            return heldItem;
        if (firstStone == ITEM_NONE)
            firstStone = formChanges[i].param1;
    }

    if (firstStone != ITEM_NONE)
        return firstStone;
#endif

    return heldItem;
}

// ----------------------------------------------------------------------------
//  Comandos de script
// ----------------------------------------------------------------------------
// Entrega el objeto que reparte la experiencia y lo deja encendido. El jugador
// puede apagarlo y volver a encenderlo usándolo desde la mochila.
void Script_ModGiveExpShare(void)
{
    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

#if MOD_EXP_SHARE_ALL_PARTY
    if (!CheckBagHasItem(ITEM_EXP_SHARE, 1))
        AddBagItem(ITEM_EXP_SHARE, 1);

    FlagSet(I_EXP_SHARE_FLAG);
    gSpecialVar_Result = TRUE;
#else
    gSpecialVar_Result = FALSE;
#endif
}

// Poké Ball al llegar al segundo pueblo, para poder capturar sin esperar al
// viaje de vuelta al laboratorio. Solo la primera vez.
void Script_ModGiveEarlyPokeBalls(void)
{
    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    gSpecialVar_Result = FALSE;

#if MOD_EARLY_POKE_BALLS
    if (FlagGet(MOD_FLAG_EARLY_BALLS_GIVEN))
        return;

    if (AddBagItem(ITEM_POKE_BALL, MOD_EARLY_POKE_BALLS_COUNT))
    {
        FlagSet(MOD_FLAG_EARLY_BALLS_GIVEN);
        gSpecialVar_Result = TRUE;

#if DEXNAV_ENABLED
        // Con las Poké Ball se desbloquea el DexNav: buscar una especie de la
        // zona, acercarse a hurtadillas y encadenar capturas.
        FlagSet(DN_FLAG_DEXNAV_GET);
        FlagSet(DN_FLAG_DETECTOR_MODE);
#endif
    }
#endif
}

// Entrega las dos bicicletas de golpe (Rydel, en Pueblo Malvalona).
// gSpecialVar_Result queda en FALSE si no caben en la mochila.
void Script_ModGiveBothBikes(void)
{
    bool32 success = TRUE;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (!CheckBagHasItem(ITEM_MACH_BIKE, 1) && !AddBagItem(ITEM_MACH_BIKE, 1))
        success = FALSE;
    if (!CheckBagHasItem(ITEM_ACRO_BIKE, 1) && !AddBagItem(ITEM_ACRO_BIKE, 1))
        success = FALSE;

    if (gSaveBlock1Ptr->registeredItem != ITEM_MACH_BIKE
     && gSaveBlock1Ptr->registeredItem != ITEM_ACRO_BIKE)
        gSaveBlock1Ptr->registeredItem = ITEM_MACH_BIKE;

    gSpecialVar_Result = success;
}
