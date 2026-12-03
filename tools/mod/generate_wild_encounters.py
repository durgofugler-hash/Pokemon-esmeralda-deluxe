#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Generador de encuentros salvajes.

Reparte TODAS las especies de la 1.ª a la 9.ª generación por las tablas de
Hoenn con dos criterios:

  - NATURAL: cada zona tiene sus tipos. En las cuevas salen Pokémon de Roca,
    Tierra o Acero; en el bosque, de Bicho y Planta; en el volcán, de Fuego;
    en el Monte Pírico, de Fantasma; en el agua, de Agua... Las rutas normales
    admiten casi todo, que es lo que las hace rutas.
  - POR NIVEL: dentro de cada zona, las especies se ordenan por suma de
    estadísticas base y se reparten según el nivel medio de la zona, así las
    rutas iniciales tienen Pokémon débiles y las zonas finales los fuertes.
    Las ranuras más raras de cada tabla se quedan con lo más fuerte.

Los legendarios, míticos, Ultraentes y paradoja van solo a las ranuras raras
de las zonas de nivel alto, y además el juego no los deja aparecer hasta que
se gana la Liga (ver MOD_POSTGAME_LEGENDARY_ENCOUNTERS).

Las tablas de FireRed/LeafGreen no se tocan.

Uso:  python3 tools/mod/generate_wild_encounters.py [--no-legendaries] [--dry-run]
"""

import argparse
import collections
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SPECIES_DIR = os.path.join(ROOT, "src", "data", "pokemon", "species_info")
ENCOUNTERS = os.path.join(ROOT, "src", "data", "wild_encounters.json")

BATTLE_ONLY_FLAGS = ("isMegaEvolution", "isPrimalReversion", "isUltraBurst",
                     "isTeraForm", "isGigantamax", "isTotem")
STRONG_FLAGS = ("isSubLegendary", "isRestrictedLegendary", "isMythical", "isParadox", "isUltraBeast")
REGIONAL_FLAGS = ("isAlolanForm", "isGalarianForm", "isHisuianForm", "isPaldeanForm")
STAT_FIELDS = ("baseHP", "baseAttack", "baseDefense", "baseSpeed", "baseSpAttack", "baseSpDefense")

SPECIES_BLOCK_RE = re.compile(r"^\s{4}\[(SPECIES_[A-Z0-9_]+)\]\s*=\s*$", re.MULTILINE)

T = lambda *names: {"TYPE_" + n for n in names}

# Tipos propios de cada clase de zona. El orden importa: gana la primera regla
# cuyo patrón encaje con la etiqueta de la tabla.
ENVIRONMENTS = [
    ("submarino",   r"^gUnderwater",                 T("WATER", "ICE", "POISON", "STEEL", "DRAGON")),
    ("cueva_hielo", r"^gShoalCave",                  T("ICE", "WATER", "ROCK", "GROUND", "STEEL")),
    ("volcan",      r"^(gMtChimney|gJaggedPass|gFieryPath|gMagmaHideout)",
                    T("FIRE", "ROCK", "GROUND", "STEEL", "POISON")),
    ("monte_ghost", r"^gMtPyre",                     T("GHOST", "DARK", "PSYCHIC", "POISON", "FAIRY")),
    ("torre_cielo", r"^gSkyPillar",                  T("DRAGON", "FLYING", "PSYCHIC", "GHOST", "ROCK")),
    ("central",     r"^gNewMauville",                T("ELECTRIC", "STEEL", "POISON", "FIRE")),
    ("barco",       r"^(gAbandonedShip|gSeaMauville)", T("STEEL", "POISON", "WATER", "GHOST", "DARK")),
    ("cueva",       r"^(gGraniteCave|gVictoryRoad|gMeteorFalls|gSeafloorCavern|gCaveOfOrigin|"
                    r"gArtisanCave|gDesertUnderpass|gRusturfTunnel|gScorchedSlab|gTerraCave|"
                    r"gMarineCave|gSealedChamber|gAquaHideout|gTunnelers)",
                    T("ROCK", "GROUND", "STEEL", "DARK", "FIGHTING", "DRAGON", "POISON", "BUG")),
    ("bosque",      r"^(gPetalburgWoods|gSafariZone)", T("BUG", "GRASS", "POISON", "FAIRY", "NORMAL", "FLYING", "GROUND")),
    ("desierto",    r"^gRoute111",                   T("GROUND", "ROCK", "FIRE", "STEEL", "BUG", "NORMAL")),
]
# Las rutas y el resto admiten casi todo menos lo que es claramente de agua.
DEFAULT_ENV = ("ruta", T("NORMAL", "BUG", "GRASS", "FLYING", "POISON", "FAIRY", "ELECTRIC",
                         "GROUND", "FIGHTING", "PSYCHIC", "DARK", "ROCK", "FIRE", "STEEL",
                         "ICE", "GHOST", "DRAGON"))
WATER_TYPES = T("WATER")

WATER_KINDS = ("water_mons", "fishing_mons")
ROCK_KINDS = ("rock_smash_mons",)

# Ranuras raras de cada tipo de tabla (ahí van los más fuertes y, en zonas de
# nivel alto, los legendarios).
RARE_SLOTS = {"land_mons": 2, "water_mons": 1, "rock_smash_mons": 1, "fishing_mons": 1}
# En las zonas de nivel alto se reservan algunas ranuras más, porque los
# legendarios, míticos, Ultraentes y paradoja son 124 y no caben en menos.
POSTGAME_RARE_SLOTS = {"land_mons": 4, "water_mons": 2, "rock_smash_mons": 2, "fishing_mons": 2}
POSTGAME_MIN_LEVEL = 28


def parse_species():
    out = {}
    for fname in sorted(os.listdir(SPECIES_DIR)):
        if not re.match(r"gen_\d+_families\.h$", fname):
            continue
        text = open(os.path.join(SPECIES_DIR, fname), encoding="utf-8").read()
        matches = list(SPECIES_BLOCK_RE.finditer(text))
        for i, m in enumerate(matches):
            name = m.group(1)
            start, end = m.end(), matches[i + 1].start() if i + 1 < len(matches) else len(text)
            block = text[start:end]

            stats = {}
            for field in STAT_FIELDS:
                sm = re.search(r"\." + field + r"\s*=\s*(\d+)", block)
                stats[field] = int(sm.group(1)) if sm else 0
            if not any(stats.values()):
                continue

            tm = re.search(r"\.types\s*=\s*MON_TYPES\(([^)]*)\)", block)
            types = {t.strip() for t in tm.group(1).split(",")} if tm else set()

            dm = re.search(r"\.natDexNum\s*=\s*(NATIONAL_DEX_[A-Z0-9_]+)", block)
            flags = {f for f in BATTLE_ONLY_FLAGS + STRONG_FLAGS + REGIONAL_FLAGS
                     if re.search(r"\." + f + r"\s*=\s*TRUE", block)}

            out[name] = {"bst": sum(stats.values()), "types": types,
                         "natdex": dm.group(1) if dm else name, "flags": flags}
    return out


def eligible(species, allow_strong=True):
    by_dex, regional = {}, []
    for name, info in species.items():
        if info["flags"] & set(BATTLE_ONLY_FLAGS):
            continue
        if not allow_strong and (info["flags"] & set(STRONG_FLAGS)):
            continue
        if info["flags"] & set(REGIONAL_FLAGS):
            regional.append(name)
            continue
        by_dex.setdefault(info["natdex"], name)
    return sorted(by_dex.values()) + sorted(regional)


def env_of(label):
    for name, pattern, types in ENVIRONMENTS:
        if re.search(pattern, label):
            return name, types
    return DEFAULT_ENV


def is_strong(info):
    return bool(info["flags"] & set(STRONG_FLAGS))


def build_slots(group, fields):
    """Ranuras agrupadas por (clase de zona, tipo de tabla)."""
    rates = {f["type"]: f.get("encounter_rates", []) for f in fields}
    slots = []
    for enc in group["encounters"]:
        label = enc.get("base_label", "")
        if label.endswith("_FireRed") or label.endswith("_LeafGreen"):
            continue
        env_name, env_types = env_of(label)
        for kind in rates:
            table = enc.get(kind)
            if not table or not table["mons"]:
                continue
            mons = table["mons"]
            avg = sum((m["min_level"] + m["max_level"]) / 2 for m in mons) / len(mons)
            if kind in WATER_KINDS:
                env_name, env_types = "agua", WATER_TYPES
            elif kind in ROCK_KINDS:
                env_name, env_types = "roca", T("ROCK", "GROUND", "STEEL", "BUG", "FIGHTING")
            for idx, mon in enumerate(mons):
                rate = rates[kind][idx] if idx < len(rates[kind]) else 1
                rare = idx >= len(mons) - RARE_SLOTS.get(kind, 1)
                rare_post = idx >= len(mons) - POSTGAME_RARE_SLOTS.get(kind, 1)
                slots.append({"env": env_name, "types": env_types, "kind": kind,
                              "level": avg, "rate": rate, "rare": rare,
                              "rare_post": rare_post, "mon": mon, "label": label})
    return slots


def spread(pool, slots, species):
    """Reparte un pool (ordenado por fuerza) por unas ranuras (por nivel)."""
    if not pool or not slots:
        return
    slots = sorted(slots, key=lambda s: (s["level"], -s["rate"], s["label"]))
    n = len(slots)

    if len(pool) >= n:
        # Más especies que ranuras: se toma una muestra repartida por todo el
        # rango de fuerza, no las primeras (que serían todas las más débiles).
        expanded = [pool[(i * len(pool)) // n] for i in range(n)]
    else:
        copies = max(1, n // len(pool))
        expanded = []
        for name in pool:
            expanded.extend([name] * copies)
        extra = n - len(expanded)
        for i in range(max(0, extra)):
            expanded.append(pool[(i * len(pool)) // max(1, extra)])

    expanded.sort(key=lambda name: (species[name]["bst"], name))
    for slot, name in zip(slots, expanded[:n]):
        slot["mon"]["species"] = name


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-legendaries", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    species = parse_species()
    pool = eligible(species, allow_strong=not args.no_legendaries)
    strong = [n for n in pool if is_strong(species[n])]
    normal = [n for n in pool if not is_strong(species[n])]
    print(f"especies: {len(pool)}  (normales {len(normal)}, legendarias y compañía {len(strong)})")

    data = json.load(open(ENCOUNTERS, encoding="utf-8"))
    group = data["wild_encounter_groups"][0]
    slots = build_slots(group, group["fields"])

    # 1) Ranuras raras de zonas de nivel alto: legendarios y compañía.
    for s in slots:
        s["postgame"] = s["rare_post"] and s["level"] >= POSTGAME_MIN_LEVEL
    post_slots = [s for s in slots if s["postgame"]]
    post_slots.sort(key=lambda s: (s["level"], -s["rate"], s["label"]))
    if strong:
        water_strong = sorted([n for n in strong if WATER_TYPES & species[n]["types"]],
                              key=lambda n: species[n]["bst"])
        land_strong = sorted([n for n in strong if not (WATER_TYPES & species[n]["types"])],
                             key=lambda n: species[n]["bst"])
        spread(water_strong, [s for s in post_slots if s["kind"] in WATER_KINDS], species)
        spread(land_strong, [s for s in post_slots if s["kind"] not in WATER_KINDS], species)

    # 2) El resto de ranuras: reparto natural por clase de zona.
    rest = [s for s in slots if not s["postgame"]]
    by_env = {}
    for s in rest:
        by_env.setdefault(s["env"], []).append(s)

    for env_name, env_slots in sorted(by_env.items()):
        types = env_slots[0]["types"]
        if env_name == "agua":
            # Solo Pokémon de Agua, aunque el pool sea pequeño.
            env_pool = [n for n in normal if species[n]["types"] & types]
        else:
            # Fuera del agua no salen Pokémon de tipo Agua: su sitio es surfear
            # y pescar, y si no, aparecen Corsola en la hierba.
            env_pool = [n for n in normal
                        if (species[n]["types"] & types) and not (WATER_TYPES & species[n]["types"])]
            if len(env_pool) < 30:
                env_pool = [n for n in normal if not (WATER_TYPES & species[n]["types"])]
        env_pool.sort(key=lambda n: (species[n]["bst"], n))
        spread(env_pool, env_slots, species)

    # 3) Cobertura: quien no haya salido en ningún sitio ocupa la ranura de un
    #    repetido, eligiendo una de su clase de zona y del nivel que le toca por
    #    fuerza, para no romper el reparto natural.
    counts = collections.Counter(s["mon"]["species"] for s in rest)
    levels = [s["level"] for s in rest]
    low, high = min(levels), max(levels)
    order = sorted(normal, key=lambda n: (species[n]["bst"], n))
    rank = {n: i for i, n in enumerate(order)}

    for name in order:
        if counts[name]:
            continue
        ideal = low + (rank[name] / max(1, len(order) - 1)) * (high - low)
        types = species[name]["types"]
        water_mon = bool(WATER_TYPES & types)
        cands = [s for s in rest
                 if (types & s["types"]) and counts[s["mon"]["species"]] > 1
                 and (s["env"] == "agua") == water_mon]
        if not cands:
            cands = [s for s in rest if counts[s["mon"]["species"]] > 1
                     and (s["env"] == "agua") == water_mon]
        if not cands:
            cands = [s for s in rest if counts[s["mon"]["species"]] > 1]
        if not cands:
            break
        best = min(cands, key=lambda s: (abs(s["level"] - ideal), s["label"]))
        counts[best["mon"]["species"]] -= 1
        best["mon"]["species"] = name
        counts[name] += 1

    # 4) Sin repetidos dentro de la misma tabla: si una especie sale dos veces
    #    en la misma zona, la segunda se cambia por otra de fuerza parecida que
    #    encaje en esa zona.
    by_table = {}
    for s in slots:
        by_table.setdefault((s["label"], s["kind"]), []).append(s)

    by_bst = sorted(normal, key=lambda n: (species[n]["bst"], n))
    swaps = 0
    for table_slots in by_table.values():
        seen = set()
        for slot in table_slots:
            name = slot["mon"]["species"]
            if name not in seen:
                seen.add(name)
                continue
            target = species[name]["bst"]
            water_slot = slot["env"] == "agua"
            best = None
            for cand in by_bst:
                if cand in seen:
                    continue
                info = species[cand]
                if bool(WATER_TYPES & info["types"]) != water_slot:
                    continue
                if not (info["types"] & slot["types"]):
                    continue
                if best is None or abs(info["bst"] - target) < abs(species[best]["bst"] - target):
                    best = cand
            if best:
                slot["mon"]["species"] = best
                swaps += 1
            seen.add(slot["mon"]["species"])
    print(f"repetidos en la misma tabla corregidos: {swaps}")

    final = {s["mon"]["species"] for s in slots}
    print(f"ranuras: {len(slots)}  (raras de nivel alto: {len(post_slots)})")
    print(f"especies colocadas: {len(final)} de {len(pool)}")
    faltan = [n for n in pool if n not in final]
    if faltan:
        print(f"   sin sitio: {len(faltan)}  {', '.join(faltan[:6])}")

    if args.dry_run:
        return 0

    with open(ENCOUNTERS, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print(f"escrito: {ENCOUNTERS}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
