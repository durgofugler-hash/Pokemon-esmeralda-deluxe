#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Equipos de modo DIFÍCIL para los combates importantes.

Añade a src/data/trainers.party una version "Difficulty: Hard" de cada líder
de gimnasio, del Alto Mando, del Campeón y de Steven, con equipos completos de
seis Pokémon, movimientos elegidos, objetos, naturalezas y EVs.

La cabecera de cada entrenador (nombre, clase, sprite, música, tipo de combate)
se copia de su entrada normal, así que solo cambian el equipo, los objetos del
entrenador y la IA.

Es idempotente: vuelve a escribir las entradas difíciles cada vez que se ejecuta.

Uso:  python3 tools/mod/add_hard_parties.py            escribe las entradas
      python3 tools/mod/add_hard_parties.py --verify   comprueba los datos ya generados
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PARTY_FILE = os.path.join(ROOT, "src", "data", "trainers.party")
MARKER = "@@ MOD_HARD_PARTIES @@"

# Objetos del entrenador e IA por tramo del juego.
AI_LEADER = "Smart Trainer / Prediction"
AI_ELITE = "Smart Trainer / Prediction / Risky"

# (especie, objeto, habilidad, naturaleza, EVs, nivel, [4 movimientos])
TEAMS = {
"TRAINER_ROXANNE_1": ("Hyper Potion / Hyper Potion", AI_LEADER, [
    ("GEODUDE",   "SITRUS_BERRY", "STURDY",       "ADAMANT", "252 Atk / 252 Spe / 4 HP",  15, ["ROCK_SLIDE","BULLDOZE","STEALTH_ROCK","ROCK_TOMB"]),
    ("LARVITAR",  "EVIOLITE",     "GUTS",         "ADAMANT", "252 Atk / 252 Spe / 4 HP",  15, ["ROCK_SLIDE","BITE","SANDSTORM","BULLDOZE"]),
    ("LILEEP",    "EVIOLITE",     "SUCTION_CUPS", "CALM",    "252 HP / 252 SpD / 4 SpA",  16, ["GIGA_DRAIN","ANCIENT_POWER","INGRAIN","CONFUSE_RAY"]),
    ("ANORITH",   "EVIOLITE",     "BATTLE_ARMOR", "ADAMANT", "252 Atk / 252 Spe / 4 HP",  16, ["X_SCISSOR","ANCIENT_POWER","METAL_CLAW","ROCK_TOMB"]),
    ("SHUCKLE",   "LEFTOVERS",    "STURDY",       "BOLD",    "252 HP / 252 Def / 4 SpD",  16, ["ROCK_TOMB","TOXIC","STEALTH_ROCK","INFESTATION"]),
    ("NOSEPASS",  "SITRUS_BERRY", "STURDY",       "IMPISH",  "252 HP / 252 Def / 4 Atk",  17, ["ROCK_SLIDE","THUNDER_WAVE","BULLDOZE","SANDSTORM"]),
]),
"TRAINER_BRAWLY_1": ("Hyper Potion / Hyper Potion", AI_LEADER, [
    ("MACHOKE",   "EVIOLITE",     "GUTS",         "ADAMANT", "252 Atk / 252 Spe / 4 HP",  18, ["KARATE_CHOP","ROCK_SLIDE","BULK_UP","KNOCK_OFF"]),
    ("MEDICHAM",  "MEDICHAMITE",  "PURE_POWER",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  18, ["FORCE_PALM","CONFUSION","BULK_UP","ROCK_TOMB"]),
    ("CROAGUNK",  "EVIOLITE",     "DRY_SKIN",     "ADAMANT", "252 Atk / 252 Spe / 4 HP",  18, ["POISON_JAB","REVENGE","FAKE_OUT","SWAGGER"]),
    ("MIENFOO",   "EVIOLITE",     "REGENERATOR",  "JOLLY",   "252 Atk / 252 Spe / 4 HP",  19, ["DRAIN_PUNCH","FAKE_OUT","U_TURN","KNOCK_OFF"]),
    ("MAKUHITA",  "SITRUS_BERRY", "THICK_FAT",    "ADAMANT", "252 HP / 252 Atk / 4 Spe",  19, ["ARM_THRUST","FAKE_OUT","WHIRLWIND","BELLY_DRUM"]),
    ("HARIYAMA",  "SITRUS_BERRY", "THICK_FAT",    "ADAMANT", "252 HP / 252 Atk / 4 Spe",  20, ["ARM_THRUST","KNOCK_OFF","ROCK_SLIDE","BULK_UP"]),
]),
"TRAINER_WATTSON_1": ("Hyper Potion / Hyper Potion", AI_LEADER, [
    ("VOLTORB",   "EVIOLITE",     "STATIC",       "TIMID",   "252 SpA / 252 Spe / 4 HP",  23, ["SPARK","SCREECH","THUNDER_WAVE","ROLLOUT"]),
    ("JOLTIK",    "EVIOLITE",     "COMPOUND_EYES","TIMID",   "252 SpA / 252 Spe / 4 HP",  23, ["THUNDERBOLT","BUG_BUZZ","THUNDER_WAVE","ELECTROWEB"]),
    ("LUXIO",     "EVIOLITE",     "INTIMIDATE",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  23, ["SPARK","BITE","ROAR","THUNDER_WAVE"]),
    ("LANTURN",   "LEFTOVERS",    "VOLT_ABSORB",  "MODEST",  "252 HP / 252 SpA / 4 SpD",  24, ["DISCHARGE","SURF","THUNDER_WAVE","CONFUSE_RAY"]),
    ("MAGNETON",  "SITRUS_BERRY", "STURDY",       "MODEST",  "252 SpA / 252 Spe / 4 HP",  24, ["DISCHARGE","FLASH_CANNON","THUNDER_WAVE","SUPERSONIC"]),
    ("MANECTRIC", "MANECTITE", "LIGHTNING_ROD","TIMID",   "252 SpA / 252 Spe / 4 HP",  25, ["DISCHARGE","BITE","THUNDER_WAVE","QUICK_ATTACK"]),
]),
"TRAINER_FLANNERY_1": ("Hyper Potion / Hyper Potion", AI_LEADER, [
    ("NUMEL",     "EVIOLITE",     "OWN_TEMPO",    "ADAMANT", "252 HP / 252 Atk / 4 Spe",  27, ["FLAME_BURST","BULLDOZE","ROCK_SLIDE","AMNESIA"]),
    ("MAGCARGO",  "LEFTOVERS",    "FLAME_BODY",   "BOLD",    "252 HP / 252 Def / 4 SpA",  27, ["LAVA_PLUME","ROCK_SLIDE","HARDEN","CURSE"]),
    ("MAGMAR",    "EVIOLITE",     "FLAME_BODY",   "MODEST",  "252 SpA / 252 Spe / 4 HP",  28, ["FLAMETHROWER","CONFUSE_RAY","SMOKESCREEN","FIRE_PUNCH"]),
    ("RAPIDASH",  "SITRUS_BERRY", "FLASH_FIRE",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  28, ["FLAME_WHEEL","STOMP","AGILITY","BOUNCE"]),
    ("HOUNDOOM",  "HOUNDOOMINITE",     "FLASH_FIRE",   "TIMID",   "252 SpA / 252 Spe / 4 HP",  29, ["FLAMETHROWER","BITE","SMOG","ROAR"]),
    ("TORKOAL",   "SITRUS_BERRY", "WHITE_SMOKE",  "BOLD",    "252 HP / 252 Def / 4 SpA",  30, ["OVERHEAT","BODY_SLAM","CURSE","SUNNY_DAY"]),
]),
"TRAINER_NORMAN_1": ("Full Restore / Full Restore", AI_LEADER, [
    ("KANGASKHAN", "KANGASKHANITE","SCRAPPY",      "ADAMANT", "252 HP / 252 Atk / 4 Spe",  30, ["BODY_SLAM","DIZZY_PUNCH","MEGA_PUNCH","BITE"]),
    ("LINOONE",   "SILK_SCARF",   "PICKUP",       "JOLLY",   "252 Atk / 252 Spe / 4 HP",  30, ["HEADBUTT","SLASH","BELLY_DRUM","MUD_SPORT"]),
    ("VIGOROTH",  "EVIOLITE",     "VITAL_SPIRIT", "ADAMANT", "252 Atk / 252 Spe / 4 HP",  31, ["SLASH","FACADE","BULK_UP","ENCORE"]),
    ("SNORLAX",   "LEFTOVERS",    "THICK_FAT",    "ADAMANT", "252 HP / 252 Atk / 4 SpD",  31, ["BODY_SLAM","REST","SLEEP_TALK","HEADBUTT"]),
    ("STARAVIA",  "EVIOLITE",     "INTIMIDATE",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  31, ["AERIAL_ACE","DOUBLE_EDGE","QUICK_ATTACK","WHIRLWIND"]),
    ("SLAKING",   "SILK_SCARF",   "TRUANT",       "ADAMANT", "252 HP / 252 Atk / 4 Spe",  33, ["BODY_SLAM","SLASH","YAWN","ENCORE"]),
]),
"TRAINER_WINONA_1": ("Full Restore / Full Restore", AI_LEADER, [
    ("SWELLOW",   "SILK_SCARF",   "GUTS",         "JOLLY",   "252 Atk / 252 Spe / 4 HP",  33, ["AERIAL_ACE","FACADE","QUICK_ATTACK","DOUBLE_TEAM"]),
    ("PELIPPER",  "LEFTOVERS",    "KEEN_EYE",     "BOLD",    "252 HP / 252 Def / 4 SpA",  33, ["SURF","AIR_CUTTER","PROTECT","SUPERSONIC"]),
    ("TROPIUS",   "SITRUS_BERRY", "CHLOROPHYLL",  "IMPISH",  "252 HP / 252 Def / 4 Atk",  34, ["AERIAL_ACE","MAGICAL_LEAF","SYNTHESIS","STOMP"]),
    ("NOCTOWL",   "SITRUS_BERRY", "INSOMNIA",     "MODEST",  "252 HP / 252 SpA / 4 SpD",  34, ["AIR_SLASH","CONFUSION","HYPNOSIS","REFLECT"]),
    ("SKARMORY",  "LEFTOVERS",    "STURDY",       "IMPISH",  "252 HP / 252 Def / 4 Atk",  35, ["AERIAL_ACE","STEEL_WING","SPIKES","ROOST"]),
    ("ALTARIA",   "ALTARIANITE", "NATURAL_CURE", "MODEST",  "252 HP / 252 SpA / 4 Spe",  36, ["DRAGON_BREATH","AERIAL_ACE","DRAGON_DANCE","REFRESH"]),
]),
"TRAINER_TATE_AND_LIZA_1": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_LEADER, [
    ("CLAYDOL",   "LEFTOVERS",    "LEVITATE",     "BOLD",    "252 HP / 252 Def / 4 SpA",  42, ["PSYCHIC","EARTH_POWER","LIGHT_SCREEN","REFLECT"]),
    ("XATU",      "SITRUS_BERRY", "SYNCHRONIZE",  "TIMID",   "252 SpA / 252 Spe / 4 HP",  42, ["PSYCHIC","AIR_SLASH","CONFUSE_RAY","LIGHT_SCREEN"]),
    ("GARDEVOIR", "GARDEVOIRITE",     "TRACE",        "MODEST",  "252 SpA / 252 Spe / 4 HP",  43, ["PSYCHIC","DAZZLING_GLEAM","CALM_MIND","SHADOW_BALL"]),
    ("GALLADE",   "EXPERT_BELT",  "STEADFAST",    "ADAMANT", "252 Atk / 252 Spe / 4 HP",  43, ["PSYCHO_CUT","CLOSE_COMBAT","SWORDS_DANCE","LEAF_BLADE"]),
    ("SOLROCK",   "SITRUS_BERRY", "LEVITATE",     "ADAMANT", "252 HP / 252 Atk / 4 Spe",  44, ["ROCK_SLIDE","PSYCHIC","FLAMETHROWER","EXPLOSION"]),
    ("LUNATONE",  "SITRUS_BERRY", "LEVITATE",     "MODEST",  "252 HP / 252 SpA / 4 Spe",  44, ["PSYCHIC","ICE_BEAM","CALM_MIND","HYPNOSIS"]),
]),
"TRAINER_JUAN_1": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_LEADER, [
    ("WHISCASH",  "LEFTOVERS",    "OBLIVIOUS",    "ADAMANT", "252 HP / 252 Atk / 4 Spe",  46, ["WATERFALL","EARTHQUAKE","AMNESIA","REST"]),
    ("SEALEO",    "EVIOLITE",     "THICK_FAT",    "MODEST",  "252 HP / 252 SpA / 4 SpD",  46, ["SURF","ICE_BEAM","BODY_SLAM","HAIL"]),
    ("CRAWDAUNT", "LIFE_ORB",     "HYPER_CUTTER", "ADAMANT", "252 Atk / 252 Spe / 4 HP",  47, ["CRABHAMMER","KNOCK_OFF","SWORDS_DANCE","AERIAL_ACE"]),
    ("STARMIE",   "SITRUS_BERRY", "NATURAL_CURE", "TIMID",   "252 SpA / 252 Spe / 4 HP",  47, ["SURF","PSYCHIC","ICE_BEAM","RECOVER"]),
    ("GYARADOS",  "GYARADOSITE", "INTIMIDATE",   "ADAMANT", "252 Atk / 252 Spe / 4 HP",  48, ["WATERFALL","CRUNCH","DRAGON_DANCE","ICE_FANG"]),
    ("KINGDRA",   "LEFTOVERS",    "SWIFT_SWIM",   "MODEST",  "252 HP / 252 SpA / 4 Spe",  49, ["SURF","DRAGON_PULSE","ICE_BEAM","RAIN_DANCE"]),
]),
"TRAINER_SIDNEY": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("MIGHTYENA", "SITRUS_BERRY", "INTIMIDATE",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  51, ["CRUNCH","PLAY_ROUGH","SUCKER_PUNCH","HOWL"]),
    ("SHIFTRY",   "LIFE_ORB",     "CHLOROPHYLL",  "ADAMANT", "252 Atk / 252 Spe / 4 HP",  51, ["LEAF_BLADE","KNOCK_OFF","SWORDS_DANCE","ROCK_SLIDE"]),
    ("CACTURNE",  "FOCUS_SASH",   "SAND_VEIL",    "ADAMANT", "252 Atk / 252 Spe / 4 HP",  52, ["SEED_BOMB","SUCKER_PUNCH","SPIKY_SHIELD","SWORDS_DANCE"]),
    ("SHARPEDO",  "CHOICE_BAND",  "ROUGH_SKIN",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  52, ["CRUNCH","WATERFALL","ICE_FANG","AQUA_JET"]),
    ("HONCHKROW", "LIFE_ORB",     "MOXIE",        "ADAMANT", "252 Atk / 252 Spe / 4 HP",  53, ["SUCKER_PUNCH","BRAVE_BIRD","NIGHT_SLASH","ROOST"]),
    ("ABSOL",     "ABSOLITE",  "SUPER_LUCK",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  54, ["NIGHT_SLASH","PLAY_ROUGH","SWORDS_DANCE","PURSUIT"]),
]),
"TRAINER_PHOEBE": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("SABLEYE",   "LEFTOVERS",    "PRANKSTER",    "IMPISH",  "252 HP / 252 Def / 4 SpD",  52, ["SHADOW_SNEAK","WILL_O_WISP","RECOVER","TOXIC"]),
    ("BANETTE",   "LIFE_ORB",     "INSOMNIA",     "ADAMANT", "252 Atk / 252 Spe / 4 HP",  52, ["SHADOW_CLAW","WILL_O_WISP","SHADOW_SNEAK","THUNDER_WAVE"]),
    ("DRIFBLIM",  "SITRUS_BERRY", "UNBURDEN",     "MODEST",  "252 HP / 252 SpA / 4 Spe",  53, ["SHADOW_BALL","HEX","WILL_O_WISP","MINIMIZE"]),
    ("MISMAGIUS", "LIFE_ORB",     "LEVITATE",     "TIMID",   "252 SpA / 252 Spe / 4 HP",  53, ["SHADOW_BALL","DAZZLING_GLEAM","NASTY_PLOT","CONFUSE_RAY"]),
    ("GENGAR",    "GENGARITE",   "CURSED_BODY",  "TIMID",   "252 SpA / 252 Spe / 4 HP",  54, ["SHADOW_BALL","SLUDGE_BOMB","HYPNOSIS","DESTINY_BOND"]),
    ("DUSKNOIR",  "LEFTOVERS",    "PRESSURE",     "ADAMANT", "252 HP / 252 Atk / 4 SpD",  55, ["SHADOW_PUNCH","EARTHQUAKE","WILL_O_WISP","REST"]),
]),
"TRAINER_GLACIA": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("GLALIE",    "GLALITITE",   "ICE_BODY",     "ADAMANT", "252 Atk / 252 Spe / 4 HP",  53, ["ICE_FANG","CRUNCH","EXPLOSION","SPIKES"]),
    ("FROSLASS",  "LIFE_ORB",     "SNOW_CLOAK",   "TIMID",   "252 SpA / 252 Spe / 4 HP",  53, ["ICE_BEAM","SHADOW_BALL","DESTINY_BOND","CONFUSE_RAY"]),
    ("LAPRAS",    "LEFTOVERS",    "WATER_ABSORB", "MODEST",  "252 HP / 252 SpA / 4 SpD",  54, ["ICE_BEAM","SURF","THUNDERBOLT","REST"]),
    ("MAMOSWINE", "LIFE_ORB",     "THICK_FAT",    "ADAMANT", "252 Atk / 252 Spe / 4 HP",  54, ["ICICLE_CRASH","EARTHQUAKE","ICE_SHARD","STONE_EDGE"]),
    ("WEAVILE",   "CHOICE_BAND",  "PRESSURE",     "JOLLY",   "252 Atk / 252 Spe / 4 HP",  55, ["ICICLE_CRASH","KNOCK_OFF","ICE_SHARD","LOW_KICK"]),
    ("WALREIN",   "LEFTOVERS",    "THICK_FAT",    "BOLD",    "252 HP / 252 Def / 4 SpA",  56, ["SURF","ICE_BEAM","PROTECT","TOXIC"]),
]),
"TRAINER_DRAKE": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("ALTARIA",   "ALTARIANITE", "NATURAL_CURE", "ADAMANT", "252 HP / 252 Atk / 4 Spe",  54, ["DRAGON_CLAW","PLAY_ROUGH","DRAGON_DANCE","EARTHQUAKE"]),
    ("FLYGON",    "LIFE_ORB",     "LEVITATE",     "JOLLY",   "252 Atk / 252 Spe / 4 HP",  55, ["DRAGON_CLAW","EARTHQUAKE","U_TURN","ROCK_SLIDE"]),
    ("KINGDRA",   "LEFTOVERS",    "SWIFT_SWIM",   "MODEST",  "252 HP / 252 SpA / 4 Spe",  55, ["DRAGON_PULSE","SURF","ICE_BEAM","DRAGON_DANCE"]),
    ("HAXORUS",   "CHOICE_BAND",  "MOLD_BREAKER", "JOLLY",   "252 Atk / 252 Spe / 4 HP",  56, ["OUTRAGE","EARTHQUAKE","POISON_JAB","DRAGON_CLAW"]),
    ("DRAGONITE", "SITRUS_BERRY", "MULTISCALE",   "ADAMANT", "252 Atk / 252 Spe / 4 HP",  56, ["DRAGON_CLAW","EARTHQUAKE","DRAGON_DANCE","FIRE_PUNCH"]),
    ("SALAMENCE", "SALAMENCITE",     "INTIMIDATE",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  57, ["DRAGON_CLAW","EARTHQUAKE","DRAGON_DANCE","AERIAL_ACE"]),
]),
"TRAINER_WALLACE": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("LUDICOLO",  "LEFTOVERS",    "RAIN_DISH",    "MODEST",  "252 HP / 252 SpA / 4 SpD",  57, ["SURF","GIGA_DRAIN","RAIN_DANCE","ICE_BEAM"]),
    ("WALREIN",   "LEFTOVERS",    "THICK_FAT",    "BOLD",    "252 HP / 252 Def / 4 SpA",  57, ["SURF","ICE_BEAM","PROTECT","TOXIC"]),
    ("SHARPEDO",  "LIFE_ORB",     "ROUGH_SKIN",   "JOLLY",   "252 Atk / 252 Spe / 4 HP",  58, ["WATERFALL","CRUNCH","ICE_FANG","PROTECT"]),
    ("GYARADOS",  "GYARADOSITE", "INTIMIDATE",   "ADAMANT", "252 Atk / 252 Spe / 4 HP",  58, ["WATERFALL","CRUNCH","DRAGON_DANCE","ICE_FANG"]),
    ("SWAMPERT",  "LEFTOVERS",    "TORRENT",      "ADAMANT", "252 HP / 252 Atk / 4 Spe",  59, ["WATERFALL","EARTHQUAKE","ICE_PUNCH","STEALTH_ROCK"]),
    ("MILOTIC",   "LEFTOVERS",    "MARVEL_SCALE", "BOLD",    "252 HP / 252 Def / 4 SpA",  60, ["SURF","ICE_BEAM","RECOVER","TOXIC"]),
]),
"TRAINER_STEVEN": ("Full Restore / Full Restore / Full Restore / Full Restore", AI_ELITE, [
    ("SKARMORY",  "LEFTOVERS",    "STURDY",       "IMPISH",  "252 HP / 252 Def / 4 Atk",  60, ["BRAVE_BIRD","IRON_HEAD","SPIKES","ROOST"]),
    ("CLAYDOL",   "LEFTOVERS",    "LEVITATE",     "BOLD",    "252 HP / 252 Def / 4 SpA",  60, ["EARTH_POWER","PSYCHIC","STEALTH_ROCK","REFLECT"]),
    ("CRADILY",   "LEFTOVERS",    "SUCTION_CUPS", "CALM",    "252 HP / 252 SpD / 4 SpA",  61, ["GIGA_DRAIN","ROCK_SLIDE","TOXIC","RECOVER"]),
    ("ARMALDO",   "EXPERT_BELT",  "BATTLE_ARMOR", "ADAMANT", "252 Atk / 252 Spe / 4 HP",  61, ["X_SCISSOR","STONE_EDGE","AERIAL_ACE","SWORDS_DANCE"]),
    ("AGGRON",    "SITRUS_BERRY", "ROCK_HEAD",    "ADAMANT", "252 HP / 252 Atk / 4 Spe",  62, ["HEAVY_SLAM","EARTHQUAKE","STONE_EDGE","AUTOTOMIZE"]),
    ("METAGROSS", "METAGROSSITE",     "CLEAR_BODY",   "ADAMANT", "252 Atk / 252 Spe / 4 HP",  63, ["METEOR_MASH","EARTHQUAKE","ZEN_HEADBUTT","AGILITY"]),
]),
}


def load_constants(path, prefix):
    out = set()
    text = open(os.path.join(ROOT, path), encoding="utf-8").read()
    for m in re.finditer(r"\b(" + prefix + r"[A-Z0-9_]+)\b", text):
        out.add(m.group(1))
    return out


def validate():
    species = load_constants("include/constants/species.h", "SPECIES_")
    moves = load_constants("include/constants/moves.h", "MOVE_")
    items = load_constants("include/constants/items.h", "ITEM_")
    abilities = load_constants("include/constants/abilities.h", "ABILITY_")
    natures = load_constants("include/constants/pokemon.h", "NATURE_")

    errors = []
    for trainer, (_items, _ai, party) in TEAMS.items():
        for mon in party:
            sp, item, ability, nature, _evs, _lvl, mvs = mon
            if "SPECIES_" + sp not in species:
                errors.append(f"{trainer}: especie desconocida SPECIES_{sp}")
            if "ITEM_" + item not in items:
                errors.append(f"{trainer}: objeto desconocido ITEM_{item}")
            if "ABILITY_" + ability not in abilities:
                errors.append(f"{trainer}: habilidad desconocida ABILITY_{ability}")
            if "NATURE_" + nature not in natures:
                errors.append(f"{trainer}: naturaleza desconocida NATURE_{nature}")
            for mv in mvs:
                if "MOVE_" + mv not in moves:
                    errors.append(f"{trainer}: movimiento desconocido MOVE_{mv} ({sp})")
    return errors


def trainer_header(text, trainer_id):
    """Cabecera (líneas Clave: Valor) de la entrada normal del entrenador."""
    m = re.search(r"(?m)^=== " + trainer_id + r" ===$", text)
    if not m:
        return None
    rest = text[m.end():]
    end = re.search(r"(?m)^=== ", rest)
    body = rest[: end.start()] if end else rest
    header = []
    for line in body.strip("\n").split("\n"):
        if not line.strip():
            break
        header.append(line)
    return header


def build_block(text, trainer_id, items, ai, party):
    header = trainer_header(text, trainer_id)
    if header is None:
        raise SystemExit(f"no se encuentra {trainer_id} en trainers.party")

    out = [f"=== {trainer_id} ==="]
    for line in header:
        key = line.split(":", 1)[0].strip()
        if key in ("Items", "AI"):
            continue
        out.append(line)
    out.append("Difficulty: Hard")
    out.append(f"Items: {items}")
    out.append(f"AI: {ai}")

    for sp, item, ability, nature, evs, level, moves in party:
        out.append("")
        out.append(f"SPECIES_{sp} @ ITEM_{item}")
        out.append(f"Level: {level}")
        out.append(f"Ability: ABILITY_{ability}")
        out.append(f"Nature: NATURE_{nature}")
        out.append(f"EVs: {evs}")
        out.append("IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe")
        for mv in moves:
            out.append(f"- MOVE_{mv}")

    return "\n".join(out) + "\n"


def verify_generated():
    """Comprueba que los equipos difíciles han llegado a los datos generados."""
    generated = os.path.join(ROOT, "src", "data", "trainers.h")
    if not os.path.exists(generated):
        print(f"no existe {generated}: compila el proyecto primero (make)")
        return 1

    text = open(generated, encoding="utf-8").read()
    problems = []

    for trainer in TEAMS:
        m = re.search(r"\[DIFFICULTY_HARD\]\[" + trainer + r"\] =\s*\{(.*?)\n    \},", text, re.S)
        if not m:
            problems.append(f"{trainer}: sin entrada [DIFFICULTY_HARD]")
            continue
        body = m.group(1)
        if ".party =" not in body:
            problems.append(f"{trainer}: la entrada difícil no tiene equipo")
        size = re.search(r"\.partySize = (\d+)", body)
        if not size or int(size.group(1)) != 6:
            problems.append(f"{trainer}: el equipo difícil no tiene 6 Pokémon")

    if problems:
        print("FALLA la comprobación de los equipos difíciles:")
        for p in problems:
            print("  -", p)
        return 1

    print(f"OK: los {len(TEAMS)} equipos de modo difícil están en src/data/trainers.h con 6 Pokémon")
    return 0


def main():
    if "--verify" in sys.argv:
        return verify_generated()

    errors = validate()
    if errors:
        print("ERRORES en los datos de los equipos:")
        for e in errors:
            print("  -", e)
        return 1

    text = open(PARTY_FILE, encoding="utf-8").read()

    # Quita las entradas difíciles añadidas en ejecuciones anteriores.
    marker_pos = text.find("/* " + MARKER)
    if marker_pos != -1:
        text = text[:marker_pos].rstrip("\n") + "\n"

    blocks = [build_block(text, tid, items, ai, party) for tid, (items, ai, party) in TEAMS.items()]

    with open(PARTY_FILE, "w", encoding="utf-8") as f:
        f.write(text.rstrip("\n"))
        f.write("\n\n/* " + MARKER + "\n")
        f.write("Equipos de modo DIFÍCIL generados por tools/mod/add_hard_parties.py\n")
        f.write("No editar a mano: edita el script y vuelve a ejecutarlo. */\n\n")
        f.write("\n".join(blocks))

    print(f"{len(blocks)} equipos difíciles escritos en {PARTY_FILE}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
