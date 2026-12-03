#ifndef GUARD_MOD_H
#define GUARD_MOD_H

#include "global.h"
#include "constants/difficulty.h"
#include "constants/field_move.h"
#include "constants/items.h"

// ============================================================================
//  POKéMON ESMERALDA PLUS - API del mod
//  Implementación en src/mod.c. Configuración en include/config/mod.h.
// ============================================================================

// --- Dificultad ---
enum DifficultyLevel ModGetDifficulty(void);
void ModSetDifficulty(enum DifficultyLevel difficulty);
bool32 ModIsHard(void);
bool32 ModIsEasy(void);
const u8 *ModGetDifficultyName(enum DifficultyLevel difficulty);

// --- Movimientos de campo sin MO ---
bool32 ModHmLessEnabled(void);
void ModSetHmLess(bool32 enabled);
bool32 ModIsHmFieldMove(enum FieldMove fieldMove);
bool32 ModHmLessBypassBadge(enum FieldMove fieldMove);
u32 ModFindFieldMoveUser(enum FieldMove fieldMove, enum Species *speciesOut);

// --- Entrenadores / dificultad en combate ---
struct Trainer;

u32 ModGetPlayerMaxLevel(void);
void ModUpgradeTrainerParty(struct Pokemon *party, u32 count, const struct Trainer *trainer);
u64 ModAdjustAiFlags(u64 flags);
bool32 ModIsBattleItemAllowed(enum Item itemId);
u32 ModGetObedienceLevelCap(void);
bool32 ModIsLevelOverCap(u32 level);
u32 ModScaleExpGain(u32 expValue);

// --- Evoluciones ---
struct TrainerMon;

enum Species ModNextLevelEvolution(enum Species species, u32 level);
enum Species ModFullyEvolvedForLevel(enum Species species, u32 level);
u32 ModAdjustedTrainerLevel(u32 level);
void ModEvolveTrainerMon(struct TrainerMon *entry);
bool32 ModCanEvolveInBattle(struct Pokemon *mon, enum Species *targetOut);

// --- Encuentros salvajes ---
struct WildPokemon;
bool32 ModIsPostGameSpecies(enum Species species);
u32 ModGatePostGameWildMon(const struct WildPokemon *table, u32 index, u32 slots);

// --- Megaevolución libre ---
enum Item ModGetFreeMegaStone(enum Species species, enum Item heldItem);

// --- Scripts ---
void Script_ModGiveBothBikes(void);
void Script_ModGiveExpShare(void);
void Script_ModGiveEarlyPokeBalls(void);

#endif // GUARD_MOD_H
