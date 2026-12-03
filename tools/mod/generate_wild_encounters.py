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
  - TOPE POR RANURA: ninguna especie puede salir por debajo del nivel al que
    evoluciona (Beedrill no antes del 10, Aegislash no antes del 48) ni por
    encima del tope de estadísticas base que admite ese nivel. Así no aparece
    un Aegislash de nivel 4 en la ruta 104.

Lo que no cabe en ninguna ranura sin romper la curva no se coloca: se obtiene
evolucionando a su preevolución, que sí sale. El script comprueba al final que
todas las especies siguen siendo conseguibles de una forma u otra.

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
EVO_ENTRY_RE = re.compile(r"\{\s*(EVO_[A-Z0-9_]+)\s*,\s*([^,]+?)\s*,\s*(SPECIES_[A-Z0-9_]+)")

# Cuánto se le suma al nivel de la preevolución cuando la evolución no es por
# nivel (piedra, intercambio, amistad...). En los juegos oficiales esas formas
# tampoco salen de salida en la hierba.
NON_LEVEL_EVO_OFFSET = 12

# Tope de estadísticas base por nivel de ranura. Los puntos salen de lo que la
# Esmeralda original pone en cada sitio: Zigzagoon (240) en el nivel 2,
# Plusle (405) en el 12, Golbat (455) en el 26, Pinsir (500) en el 27...
BST_CAP_POINTS = [(1, 300), (5, 330), (10, 400), (15, 440), (20, 470),
                  (25, 500), (30, 530), (35, 560), (40, 600), (45, 1000)]


def bst_cap(level):
    """Estadísticas base máximas que admite una ranura de ese nivel."""
    pts = BST_CAP_POINTS
    if level <= pts[0][0]:
        return pts[0][1]
    for (l0, c0), (l1, c1) in zip(pts, pts[1:]):
        if level <= l1:
            return c0 + (c1 - c0) * (level - l0) / (l1 - l0)
    return pts[-1][1]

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


def stat_value(raw, defines):
    r"""Valor de una estadística tal y como la compila el juego.

    Hay tres formas en los datos: un número, un ternario
    ``P_UPDATED_STATS >= GEN_x ? nuevo : viejo`` y una macro que a su vez es
    uno de esos ternarios. Como P_UPDATED_STATS vale GEN_LATEST siempre gana
    la rama nueva. Ojo con quedarse con el primer número del texto: en
    ``GEN_6 ? 40 : 30`` ese número es el 6. Leer solo ``= (\d+)`` era lo que
    dejaba a Beedrill en 225 y a Aegislash en 220, y por eso acababan en las
    primeras rutas.
    """
    raw = raw.strip().rstrip(",").strip()
    for _ in range(4):
        if re.fullmatch(r"\(?\s*\d+\s*\)?", raw):
            return int(re.search(r"\d+", raw).group(0))
        tern = re.search(r"\?\s*(\d+)\s*:\s*(\d+)", raw)
        if tern:
            return int(tern.group(1))
        ident = re.fullmatch(r"\(?\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)?", raw)
        if ident and ident.group(1) in defines:
            raw = defines[ident.group(1)].strip()
            continue
        return None
    return None


def parse_species():
    out = {}
    for fname in sorted(os.listdir(SPECIES_DIR)):
        if not re.match(r"gen_\d+_families\.h$", fname):
            continue
        text = open(os.path.join(SPECIES_DIR, fname), encoding="utf-8").read()
        defines = {dm.group(1): dm.group(2).strip()
                   for dm in re.finditer(r"^\s*#define\s+([A-Z_][A-Z0-9_]*)\s+(.+)$",
                                         text, re.MULTILINE)}
        matches = list(SPECIES_BLOCK_RE.finditer(text))
        for i, m in enumerate(matches):
            name = m.group(1)
            start, end = m.end(), matches[i + 1].start() if i + 1 < len(matches) else len(text)
            block = text[start:end]

            stats, incompleto = {}, False
            for field in STAT_FIELDS:
                sm = re.search(r"\." + field + r"\s*=\s*([^,\n]+)", block)
                val = stat_value(sm.group(1), defines) if sm else None
                if sm and val is None:
                    incompleto = True
                stats[field] = val or 0
            if not any(stats.values()):
                continue
            if incompleto:
                print(f"   aviso: no se pudo leer alguna estadística de {name}")

            tm = re.search(r"\.types\s*=\s*MON_TYPES\(([^)]*)\)", block)
            types = {t.strip() for t in tm.group(1).split(",")} if tm else set()

            dm = re.search(r"\.natDexNum\s*=\s*(NATIONAL_DEX_[A-Z0-9_]+)", block)
            flags = {f for f in BATTLE_ONLY_FLAGS + STRONG_FLAGS + REGIONAL_FLAGS
                     if re.search(r"\." + f + r"\s*=\s*TRUE", block)}

            evos = []
            em = re.search(r"\.evolutions\s*=\s*EVOLUTION\(", block)
            if em:
                depth, i = 0, em.end() - 1
                while i < len(block):
                    if block[i] == "(":
                        depth += 1
                    elif block[i] == ")":
                        depth -= 1
                        if depth == 0:
                            break
                    i += 1
                for me in EVO_ENTRY_RE.finditer(block[em.end():i]):
                    evos.append((me.group(1), me.group(2).strip(), me.group(3)))

            out[name] = {"bst": sum(stats.values()), "types": types,
                         "natdex": dm.group(1) if dm else name, "flags": flags,
                         "evos": evos}
    return out


def compute_min_levels(species):
    """Nivel más bajo al que cada especie puede existir.

    Una especie sin preevolución vale desde el 1. Una evolución por nivel no
    aparece antes de ese nivel, y una evolución por piedra, intercambio o
    amistad no aparece hasta NON_LEVEL_EVO_OFFSET niveles después de su
    preevolución. Si hay varias formas de llegar a ella, manda la más fácil.
    """
    prevos = {}
    for name, info in species.items():
        for method, param, target in info["evos"]:
            if target in species:
                prevos.setdefault(target, []).append((name, method, param))

    minlvl = {name: 1 for name in species}
    for _ in range(len(species)):
        changed = False
        for name in species:
            opciones = []
            for src, method, param in prevos.get(name, []):
                nivel = None
                if method == "EVO_LEVEL":
                    try:
                        nivel = int(param, 0)
                    except ValueError:
                        nivel = None
                    if nivel == 0:
                        nivel = None
                if nivel is None:
                    opciones.append(minlvl[src] + NON_LEVEL_EVO_OFFSET)
                else:
                    opciones.append(max(nivel, minlvl[src] + 1))
            if opciones:
                nuevo = min(opciones)
                if nuevo != minlvl[name]:
                    minlvl[name] = nuevo
                    changed = True
        if not changed:
            break
    return minlvl, prevos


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
        label_env, label_types = env_of(label)
        for kind in rates:
            table = enc.get(kind)
            if not table or not table["mons"]:
                continue
            mons = table["mons"]
            avg = sum((m["min_level"] + m["max_level"]) / 2 for m in mons) / len(mons)
            env_name, env_types = label_env, label_types
            if kind in WATER_KINDS:
                env_name, env_types = "agua", WATER_TYPES
            elif kind in ROCK_KINDS:
                env_name, env_types = "roca", T("ROCK", "GROUND", "STEEL", "BUG", "FIGHTING")
            for idx, mon in enumerate(mons):
                rate = rates[kind][idx] if idx < len(rates[kind]) else 1
                rare = idx >= len(mons) - RARE_SLOTS.get(kind, 1)
                rare_post = idx >= len(mons) - POSTGAME_RARE_SLOTS.get(kind, 1)
                # El corte se hace con el nivel más bajo al que sale esa ranura:
                # si puede salir a nivel 4, tiene que tener sentido a nivel 4.
                slots.append({"env": env_name, "types": env_types, "kind": kind,
                              "level": avg, "gate": mon["min_level"], "rate": rate,
                              "rare": rare, "rare_post": rare_post,
                              "mon": mon, "label": label})
    return slots


def fits(name, slot, species, minlvl):
    """¿Tiene sentido esta especie en esta ranura?

    Dos condiciones: que ya exista a ese nivel (nadie aparece antes del nivel
    al que evoluciona) y que no pase del tope de estadísticas base del nivel.
    """
    info = species[name]
    if is_strong(info):
        return True  # legendarios y compañía: solo van a ranuras raras de nivel alto
    return minlvl[name] <= slot["gate"] and info["bst"] <= bst_cap(slot["gate"])


def spread(pool, slots, species, minlvl):
    """Reparte un pool por unas ranuras: flojos abajo, fuertes arriba.

    A cada ranura le toca por posición un punto del rango de fuerza, pero solo
    se le puede dar una especie que encaje en su nivel. Si la que le tocaba no
    encaja se busca hacia abajo (más floja) y, si tampoco, hacia arriba.
    """
    if not pool or not slots:
        return
    slots = sorted(slots, key=lambda s: (s["gate"], s["level"], -s["rate"], s["label"]))
    orden = sorted(pool, key=lambda n: (species[n]["bst"], n))
    n, m = len(slots), len(orden)
    usados = set()

    for i, slot in enumerate(slots):
        objetivo = (i * m) // n
        elegido = None
        for j in range(objetivo, -1, -1):
            if orden[j] not in usados and fits(orden[j], slot, species, minlvl):
                elegido = j
                break
        if elegido is None:
            for j in range(objetivo + 1, m):
                if orden[j] not in usados and fits(orden[j], slot, species, minlvl):
                    elegido = j
                    break
        if elegido is None:
            # No queda ninguna sin usar que encaje: se repite la que mejor
            # cuadre de fuerza entre las que sí encajan.
            cands = [j for j in range(m) if fits(orden[j], slot, species, minlvl)]
            if not cands:
                continue
            elegido = min(cands, key=lambda j: abs(j - objetivo))
        slot["mon"]["species"] = orden[elegido]
        usados.add(orden[elegido])


def obtainable(placed, species):
    """Lo que se puede conseguir: lo que sale en la hierba y lo que evoluciona."""
    reach = set(placed)
    cambios = True
    while cambios:
        cambios = False
        for name in list(reach):
            for _m, _p, target in species.get(name, {}).get("evos", []):
                if target in species and target not in reach:
                    reach.add(target)
                    cambios = True
    return reach


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-legendaries", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    species = parse_species()
    minlvl, _prevos = compute_min_levels(species)
    pool = eligible(species, allow_strong=not args.no_legendaries)
    strong = [n for n in pool if is_strong(species[n])]
    normal = [n for n in pool if not is_strong(species[n])]
    print(f"especies: {len(pool)}  (normales {len(normal)}, legendarias y compañía {len(strong)})")

    data = json.load(open(ENCOUNTERS, encoding="utf-8"))
    group = data["wild_encounter_groups"][0]
    slots = build_slots(group, group["fields"])

    # 1) Ranuras raras de zonas de nivel alto: legendarios y compañía. No pasan
    #    por el tope de nivel porque el juego no los deja salir hasta la Liga.
    for s in slots:
        s["postgame"] = s["rare_post"] and s["level"] >= POSTGAME_MIN_LEVEL
    post_slots = [s for s in slots if s["postgame"]]
    post_slots.sort(key=lambda s: (s["level"], -s["rate"], s["label"]))
    if strong:
        water_strong = sorted([n for n in strong if WATER_TYPES & species[n]["types"]],
                              key=lambda n: species[n]["bst"])
        land_strong = sorted([n for n in strong if not (WATER_TYPES & species[n]["types"])],
                             key=lambda n: species[n]["bst"])
        spread(water_strong, [s for s in post_slots if s["kind"] in WATER_KINDS], species, minlvl)
        spread(land_strong, [s for s in post_slots if s["kind"] not in WATER_KINDS], species, minlvl)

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
        spread(env_pool, env_slots, species, minlvl)

    # 3) Cobertura: quien no haya salido en ningún sitio ocupa la ranura de un
    #    repetido, siempre que encaje en el nivel de esa ranura. Lo que no
    #    entra en ninguna se consigue evolucionando (se comprueba al final).
    counts = collections.Counter(s["mon"]["species"] for s in rest)
    order = sorted(normal, key=lambda n: (species[n]["bst"], n))
    rank = {n: i for i, n in enumerate(order)}
    niveles = sorted(s["gate"] for s in rest)
    low, high = niveles[0], niveles[-1]

    for name in order:
        if counts[name]:
            continue
        ideal = low + (rank[name] / max(1, len(order) - 1)) * (high - low)
        types = species[name]["types"]
        water_mon = bool(WATER_TYPES & types)
        libres = [s for s in rest
                  if counts[s["mon"]["species"]] > 1
                  and (s["env"] == "agua") == water_mon
                  and fits(name, s, species, minlvl)]
        cands = [s for s in libres if types & s["types"]] or libres
        if not cands:
            continue
        best = min(cands, key=lambda s: (abs(s["gate"] - ideal), s["label"]))
        counts[best["mon"]["species"]] -= 1
        best["mon"]["species"] = name
        counts[name] += 1

    # 4) Sin repetidos dentro de la misma tabla: si una especie sale dos veces
    #    en la misma zona, la segunda se cambia por otra de fuerza parecida que
    #    encaje en esa zona y en su nivel.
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
                if not fits(cand, slot, species, minlvl):
                    continue
                if best is None or abs(info["bst"] - target) < abs(species[best]["bst"] - target):
                    best = cand
            if best:
                slot["mon"]["species"] = best
                swaps += 1
            seen.add(slot["mon"]["species"])
    print(f"repetidos en la misma tabla corregidos: {swaps}")

    # 5) Comprobaciones.
    malas = [s for s in slots
             if s["mon"]["species"] in species
             and not fits(s["mon"]["species"], s, species, minlvl)]
    final = {s["mon"]["species"] for s in slots}
    print(f"ranuras: {len(slots)}  (raras de nivel alto: {len(post_slots)})")
    print(f"especies colocadas: {len(final)} de {len(pool)}")
    if malas:
        print(f"   FUERA DE NIVEL: {len(malas)}")
        for s in malas[:10]:
            n = s["mon"]["species"]
            print(f"      {s['label']} {s['kind']} nivel {s['gate']}: "
                  f"{n} (bst {species[n]['bst']}, desde nivel {minlvl[n]})")

    reach = obtainable(final, species)
    perdidas = [n for n in pool if n not in reach]
    sin_sitio = [n for n in pool if n not in final]
    print(f"sin ranura propia: {len(sin_sitio)} (se obtienen evolucionando)")
    if perdidas:
        print(f"   NO CONSEGUIBLES: {len(perdidas)}  {', '.join(perdidas[:10])}")

    if args.dry_run:
        return 0
    if malas or perdidas:
        print("no se escribe nada: primero hay que arreglar lo de arriba")
        return 1

    with open(ENCOUNTERS, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print(f"escrito: {ENCOUNTERS}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
