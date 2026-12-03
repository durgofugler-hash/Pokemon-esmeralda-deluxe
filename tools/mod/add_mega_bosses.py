#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Megaevolución en los combates importantes.

Da la Megapiedra que le corresponde al as de cada combate señalado (líderes,
Alto Mando, Campeón, Steven, Wally y los jefes del Equipo Aqua y Magma), para
que esos combates se decidan con una megaevolución en lugar de dejarlo al azar
de lo que lleve equipado.

Funciona sobre src/data/trainers.party y toca las dos dificultades: en cada
entrada del entrenador se le pone la piedra al primer Pokémon de su lista de
candidatos que tenga en el equipo.

El mod ya permite megaevolucionar sin piedra (ver MOD_FREE_MEGA_EVOLUTION),
pero dársela explícitamente hace el combate predecible y comprobable, y se
nota en el objeto del rival.

Uso:  python3 tools/mod/add_mega_bosses.py [--dry-run]
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PARTY_FILE = os.path.join(ROOT, "src", "data", "trainers.party")

# entrenador -> candidatos (especie, piedra) por orden de preferencia
MEGA_BOSSES = {
    "TRAINER_BRAWLY_1":        [("Medicham", "Medichamite")],
    "TRAINER_WATTSON_1":       [("Manectric", "Manectite")],
    "TRAINER_FLANNERY_1":      [("Camerupt", "Cameruptite"), ("Houndoom", "Houndoominite")],
    "TRAINER_NORMAN_1":        [("Kangaskhan", "Kangaskhanite")],
    "TRAINER_WINONA_1":        [("Altaria", "Altarianite"), ("Skarmory", "Skarmorite")],
    "TRAINER_TATE_AND_LIZA_1": [("Gardevoir", "Gardevoirite"), ("Gallade", "Galladite")],
    "TRAINER_JUAN_1":          [("Gyarados", "Gyaradosite"), ("Starmie", "Gyaradosite")],
    "TRAINER_SIDNEY":          [("Absol", "Absolite"), ("Sharpedo", "Sharpedonite")],
    "TRAINER_PHOEBE":          [("Gengar", "Gengarite"), ("Banette", "Banettite"), ("Sableye", "Sablenite")],
    "TRAINER_GLACIA":          [("Glalie", "Glalitite"), ("Mamoswine", "Glalitite")],
    "TRAINER_DRAKE":           [("Salamence", "Salamencite"), ("Altaria", "Altarianite")],
    "TRAINER_WALLACE":         [("Gyarados", "Gyaradosite"), ("Swampert", "Swampertite")],
    "TRAINER_STEVEN":          [("Metagross", "Metagrossite"), ("Aggron", "Aggronite")],
    "TRAINER_WALLY_VR_1":      [("Gardevoir", "Gardevoirite")],
    "TRAINER_WALLY_VR_2":      [("Gardevoir", "Gardevoirite")],
    "TRAINER_WALLY_VR_3":      [("Gardevoir", "Gardevoirite")],
    "TRAINER_WALLY_VR_4":      [("Gardevoir", "Gardevoirite")],
    "TRAINER_WALLY_VR_5":      [("Gardevoir", "Gardevoirite")],
    "TRAINER_ARCHIE":          [("Sharpedo", "Sharpedonite")],
    "TRAINER_MAXIE_MT_CHIMNEY":   [("Camerupt", "Cameruptite")],
    "TRAINER_MAXIE_MAGMA_HIDEOUT":[("Camerupt", "Cameruptite")],
    "TRAINER_MAXIE_MOSSDEEP":     [("Camerupt", "Cameruptite")],
}

HEADER_RE = re.compile(r"^=== ([A-Z0-9_]+) ===$")


def norm(name):
    """Compara especies escritas como "Manectric" o SPECIES_MANECTRIC."""
    name = name.upper()
    if name.startswith("SPECIES_"):
        name = name[len("SPECIES_"):]
    return re.sub(r"[^A-Z0-9]", "", name)


def species_of(line):
    """Nombre de especie de una línea de Pokémon, sin mote, género ni objeto."""
    name = line.split("@")[0].strip()
    name = re.sub(r"\s*\([MF]\)\s*$", "", name).strip()
    m = re.match(r"^[^(]*\((.+)\)$", name)  # mote (Especie)
    if m:
        name = m.group(1).strip()
    return name


def main():
    dry = "--dry-run" in sys.argv
    lines = open(PARTY_FILE, encoding="utf-8").read().split("\n")

    # localizar los bloques de cada entrenador
    blocks, current, start = [], None, 0
    for i, line in enumerate(lines):
        m = HEADER_RE.match(line)
        if m:
            if current:
                blocks.append((current, start, i))
            current, start = m.group(1), i
    if current:
        blocks.append((current, start, len(lines)))

    given, missing = [], []
    for trainer, candidates in MEGA_BOSSES.items():
        trainer_blocks = [b for b in blocks if b[0] == trainer]
        if not trainer_blocks:
            missing.append(f"{trainer}: no está en trainers.party")
            continue

        for _name, start, end in trainer_blocks:
            done = False
            for species, stone in candidates:
                for i in range(start, end):
                    line = lines[i]
                    if not line.strip() or i + 1 >= len(lines) or not lines[i + 1].startswith("Level:"):
                        continue
                    if norm(species_of(line)) != norm(species):
                        continue
                    base = line.split("@")[0].rstrip()
                    lines[i] = f"{base} @ {stone}"
                    given.append(f"{trainer}: {species} @ {stone}")
                    done = True
                    break
                if done:
                    break
            if not done:
                nombres = "/".join(s for s, _ in candidates)
                missing.append(f"{trainer}: ninguna entrada tiene {nombres}")

    if not dry:
        open(PARTY_FILE, "w", encoding="utf-8").write("\n".join(lines))

    for g in given:
        print("  " + g)
    print()
    for m in missing:
        print("  SIN MEGA  " + m)
    print(f"\n{'(simulación) ' if dry else ''}megaevoluciones repartidas: {len(given)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
