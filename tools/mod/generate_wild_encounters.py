#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Generador de encuentros salvajes.

Reparte TODAS las especies de la 1.ª a la 9.ª generación por las tablas de
encuentros de Hoenn, respetando los niveles originales de cada zona:

  - Las especies se ordenan por suma de estadísticas base y se reparten por
    las zonas ordenadas por nivel medio, así las rutas iniciales tienen
    Pokémon débiles y las zonas finales los más fuertes.
  - Dentro de cada zona, las ranuras más raras se quedan con los Pokémon más
    fuertes del tramo.
  - Las especies de tipo Agua van a las tablas de surf, buceo y pesca; el
    resto a hierba y Golpe Roca.
  - Legendarios, míticos, Ultraentes y paradoja se tratan como lo más fuerte,
    así que solo aparecen (y de forma rara) en las zonas de nivel más alto.
  - Las tablas de FireRed/LeafGreen no se tocan.

Uso:  python3 tools/mod/generate_wild_encounters.py [--no-legendaries] [--seed N]
"""

import argparse
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SPECIES_DIR = os.path.join(ROOT, "src", "data", "pokemon", "species_info")
ENCOUNTERS = os.path.join(ROOT, "src", "data", "wild_encounters.json")

# Formas que no deben salir en estado salvaje (solo existen en combate).
BATTLE_ONLY_FLAGS = (
    "isMegaEvolution",
    "isPrimalReversion",
    "isUltraBurst",
    "isTeraForm",
    "isGigantamax",
    "isTotem",
)
STRONG_FLAGS = ("isSubLegendary", "isRestrictedLegendary", "isMythical", "isParadox", "isUltraBeast")
REGIONAL_FLAGS = ("isAlolanForm", "isGalarianForm", "isHisuianForm", "isPaldeanForm")

STAT_FIELDS = ("baseHP", "baseAttack", "baseDefense", "baseSpeed", "baseSpAttack", "baseSpDefense")
ROCK_TYPES = {"TYPE_ROCK", "TYPE_GROUND", "TYPE_STEEL", "TYPE_BUG", "TYPE_FIGHTING"}

SPECIES_BLOCK_RE = re.compile(r"^\s{4}\[(SPECIES_[A-Z0-9_]+)\]\s*=\s*$", re.MULTILINE)


def parse_species():
    """Devuelve {SPECIES_X: {bst, types, natdex, flags, name}} leyendo species_info."""
    out = {}
    for fname in sorted(os.listdir(SPECIES_DIR)):
        if not re.match(r"gen_\d+_families\.h$", fname):
            continue
        text = open(os.path.join(SPECIES_DIR, fname), encoding="utf-8").read()
        matches = list(SPECIES_BLOCK_RE.finditer(text))
        for i, m in enumerate(matches):
            name = m.group(1)
            start = m.end()
            end = matches[i + 1].start() if i + 1 < len(matches) else len(text)
            block = text[start:end]

            stats = {}
            for field in STAT_FIELDS:
                sm = re.search(r"\." + field + r"\s*=\s*(\d+)", block)
                stats[field] = int(sm.group(1)) if sm else 0
            if not any(stats.values()):
                continue

            tm = re.search(r"\.types\s*=\s*MON_TYPES\(([^)]*)\)", block)
            types = [t.strip() for t in tm.group(1).split(",")] if tm else []

            dm = re.search(r"\.natDexNum\s*=\s*(NATIONAL_DEX_[A-Z0-9_]+)", block)
            natdex = dm.group(1) if dm else name

            flags = set()
            for flag in BATTLE_ONLY_FLAGS + STRONG_FLAGS + REGIONAL_FLAGS:
                if re.search(r"\." + flag + r"\s*=\s*TRUE", block):
                    flags.add(flag)

            out[name] = {
                "bst": sum(stats.values()),
                "types": types,
                "natdex": natdex,
                "flags": flags,
            }
    return out


def eligible_species(species, allow_legendaries=True):
    """Una especie por número de Pokédex + las formas regionales."""
    by_dex = {}
    regional = []

    for name, info in species.items():
        if info["flags"] & set(BATTLE_ONLY_FLAGS):
            continue
        if not allow_legendaries and (info["flags"] & set(STRONG_FLAGS)):
            continue
        if info["flags"] & set(REGIONAL_FLAGS):
            regional.append(name)
            continue
        # La primera entrada de cada número de Pokédex es la forma normal.
        by_dex.setdefault(info["natdex"], name)

    chosen = sorted(by_dex.values()) + sorted(regional)
    return chosen


def is_water(info):
    return "TYPE_WATER" in info["types"]


def is_rocky(info):
    return bool(ROCK_TYPES & set(info["types"]))


def sort_key(name, species):
    info = species[name]
    strong = bool(info["flags"] & set(STRONG_FLAGS))
    # Los legendarios y compañía se consideran lo más fuerte del juego.
    return (1 if strong else 0, info["bst"], name)


def build_slots(group, fields, kinds):
    """Lista de ranuras (nivel medio de la zona, -rareza, referencia)."""
    slots = []
    rates = {f["type"]: f.get("encounter_rates", []) for f in fields}

    for enc in group["encounters"]:
        label = enc.get("base_label", "")
        if label.endswith("_FireRed") or label.endswith("_LeafGreen"):
            continue  # tablas de FRLG: se quedan como están
        for kind in kinds:
            table = enc.get(kind)
            if not table:
                continue
            mons = table["mons"]
            if not mons:
                continue
            avg_level = sum((m["min_level"] + m["max_level"]) / 2 for m in mons) / len(mons)
            for idx, mon in enumerate(mons):
                rate = rates.get(kind, [])[idx] if idx < len(rates.get(kind, [])) else 1
                slots.append((avg_level, -rate, label, kind, idx, mon))

    slots.sort(key=lambda s: (s[0], s[1], s[2], s[3], s[4]))
    return slots


def assign(slots, pool, species):
    """Reparte el pool (ordenado por fuerza) por las ranuras (ordenadas por nivel)."""
    if not pool or not slots:
        return 0

    copies = max(1, len(slots) // len(pool))
    expanded = []
    for name in pool:
        expanded.extend([name] * copies)
    # Si sobran ranuras, se reparten de forma regular por todo el pool para que
    # las repeticiones no se concentren en los Pokémon más débiles.
    extra = len(slots) - len(expanded)
    for i in range(extra):
        expanded.append(pool[(i * len(pool)) // max(1, extra)])
    expanded.sort(key=lambda n: sort_key(n, species))
    expanded = expanded[: len(slots)]

    for slot, name in zip(slots, expanded):
        slot[5]["species"] = name

    return len(set(expanded))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-legendaries", action="store_true",
                    help="deja fuera legendarios, míticos, Ultraentes y paradoja")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    species = parse_species()
    print(f"especies leídas: {len(species)}")

    pool = eligible_species(species, allow_legendaries=not args.no_legendaries)
    print(f"especies aptas para salir en salvaje: {len(pool)}")

    water_pool = sorted([n for n in pool if is_water(species[n])], key=lambda n: sort_key(n, species))
    land_pool = sorted([n for n in pool if not is_water(species[n])], key=lambda n: sort_key(n, species))
    rock_pool = sorted([n for n in land_pool if is_rocky(species[n])], key=lambda n: sort_key(n, species))
    if len(rock_pool) < 40:
        rock_pool = land_pool
    print(f"  agua: {len(water_pool)}   tierra: {len(land_pool)}   golpe roca: {len(rock_pool)}")

    data = json.load(open(ENCOUNTERS, encoding="utf-8"))
    group = data["wild_encounter_groups"][0]
    fields = group["fields"]

    land_slots = build_slots(group, fields, ["land_mons"])
    water_slots = build_slots(group, fields, ["water_mons", "fishing_mons"])
    rock_slots = build_slots(group, fields, ["rock_smash_mons"])
    print(f"ranuras: hierba {len(land_slots)}, agua/pesca {len(water_slots)}, golpe roca {len(rock_slots)}")

    used = set()
    for slots, sub_pool in ((land_slots, land_pool), (water_slots, water_pool), (rock_slots, rock_pool)):
        assign(slots, sub_pool, species)
        used.update(s[5]["species"] for s in slots)

    missing = [n for n in pool if n not in used]
    print(f"especies colocadas: {len(used)}   sin sitio: {len(missing)}")
    if missing[:10]:
        print("  ejemplos sin sitio:", ", ".join(missing[:10]))

    if args.dry_run:
        return 0

    with open(ENCOUNTERS, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print(f"escrito: {ENCOUNTERS}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
