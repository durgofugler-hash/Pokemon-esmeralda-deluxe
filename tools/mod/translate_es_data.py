#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Nombres y mensajes de combate en español.

Los nombres de movimientos, objetos, habilidades y tipos se leen en decenas de
sitios del código (gAbilitiesInfo[x].name y compañía), así que en vez de
sustituirlos se envuelven con una macro que elige idioma al compilar:

    .name = MOD_PICK(COMPOUND_STRING("Pound"), COMPOUND_STRING("Destructor")),

MOD_PICK está en include/config/mod.h y se queda con el español salvo que se
compile en inglés (MOD_LANGUAGE o make MODLANG=EN). Así la batería de pruebas
de la expansion, que comprueba los mensajes de combate en inglés, sigue
sirviendo de red de seguridad.

El español sale de un proyecto hermano ya traducido (Pokeemerald Base
Hispana); lo que no tenga se queda en inglés.

Uso:
  python3 tools/mod/translate_es_data.py --source /ruta/a/base-hispana [--dry-run]
"""

import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

# archivo, patrón de clave, campos a traducir
DATA_FILES = [
    ("src/data/moves_info.h", r"MOVE_[A-Z0-9_]+", ("name", "description")),
    ("src/data/items.h", r"ITEM_[A-Z0-9_]+", ("name", "description")),
    ("src/data/abilities.h", r"ABILITY_[A-Z0-9_]+", ("name", "description")),
    ("src/data/types_info.h", r"TYPE_[A-Z0-9_]+", ("name",)),
    ("src/data/region_map/region_map_entries.h", r"MAPSEC_[A-Z0-9_]+", ("name",)),
] + [
    # entradas de Pokédex: nombre, categoría y descripción de cada especie
    (f"src/data/pokemon/species_info/gen_{gen}_families.h", r"SPECIES_[A-Z0-9_]+",
     ("speciesName", "categoryName", "description"))
    for gen in range(1, 10)
]

TABLE_FILE = "src/battle_message.c"
TABLE_KEY = r"STRINGID_[A-Z0-9_]+"


def charmap_tokens():
    """Identificadores válidos dentro de llaves, según el charmap del proyecto."""
    tokens = set()
    path = os.path.join(ROOT, "charmap.txt")
    for line in open(path, encoding="utf-8"):
        line = line.split("@")[0].strip()
        if "=" not in line:
            continue
        key = line.split("=", 1)[0].strip()
        if key.startswith("'") or key.startswith('"'):
            continue
        tokens.add(key)
    return tokens


VALID_TOKENS = None


def placeholders_ok(expr):
    """FALSO si el texto usa un código de control que este árbol no conoce."""
    global VALID_TOKENS
    if VALID_TOKENS is None:
        VALID_TOKENS = charmap_tokens()
    for inner in re.findall(r"\{([^}]*)\}", expr):
        for word in inner.split():
            if word.isdigit():
                continue
            if word not in VALID_TOKENS:
                return False
    return True


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def macro_call_end(text, start):
    """Final de una llamada MACRO(...) empezando en el índice del nombre."""
    i = text.find("(", start)
    if i < 0:
        return -1
    depth, in_str, esc = 0, False, False
    while i < len(text):
        c = text[i]
        if in_str:
            if esc:
                esc = False
            elif c == "\\":
                esc = True
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def field_matches(text, field):
    """Devuelve (inicio, fin, expresión) de cada '.campo = MACRO(...)'."""
    for m in re.finditer(r"\.%s\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(" % field, text):
        end = macro_call_end(text, m.start(1))
        if end > 0:
            yield m.start(1), end, text[m.start(1):end]


def parse_keyed(path, key_re, fields):
    """{clave: {campo: expresión}} de un archivo de datos con [CLAVE] = { ... }."""
    if not os.path.exists(path):
        return {}
    text = read(path)
    keys = [(m.group(1), m.start()) for m in re.finditer(r"\[(%s)\]\s*=" % key_re, text)]
    out = {}
    for i, (key, pos) in enumerate(keys):
        end = keys[i + 1][1] if i + 1 < len(keys) else len(text)
        block = text[pos:end]
        entry = {}
        for field in fields:
            for _s, _e, expr in field_matches(block, field):
                entry[field] = expr
                break
        if entry:
            out.setdefault(key, entry)
    return out


def parse_table(path, key_re):
    """{clave: expresión} de una tabla '[CLAVE] = MACRO(...)'."""
    if not os.path.exists(path):
        return {}
    text = read(path)
    out = {}
    for m in re.finditer(r"\[(%s)\]\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(" % key_re, text):
        end = macro_call_end(text, m.start(2))
        if end > 0:
            out.setdefault(m.group(1), text[m.start(2):end])
    return out


def has_directive(expr):
    return re.search(r"(?m)^\s*#", expr) is not None


def macro_name(expr):
    return expr.split("(", 1)[0].strip()


def same_text(a, b):
    return re.sub(r"\s+", " ", a).strip() == re.sub(r"\s+", " ", b).strip()


def wrap(english, spanish):
    return f"MOD_PICK({english}, {spanish})"


def apply_file(path, key_re, fields, source_entries, dry_run, stats):
    if not os.path.exists(path):
        return
    text = read(path)
    keys = [(m.group(1), m.start()) for m in re.finditer(r"\[(%s)\]\s*=" % key_re, text)]
    edits = []  # (inicio_abs, fin_abs, texto_nuevo)

    for i, (key, pos) in enumerate(keys):
        end = keys[i + 1][1] if i + 1 < len(keys) else len(text)
        block = text[pos:end]
        src = source_entries.get(key)
        if not src:
            continue
        for field in fields:
            spanish = src.get(field)
            if not spanish:
                continue
            for s, e, expr in field_matches(block, field):
                if macro_name(expr) == "MOD_PICK":
                    stats["already"] += 1
                elif macro_name(expr) != macro_name(spanish):
                    stats["macro_mismatch"] += 1
                elif same_text(expr, spanish):
                    stats["same"] += 1
                elif not placeholders_ok(spanish):
                    stats["bad_placeholder"] += 1
                elif has_directive(expr) or has_directive(spanish):
                    stats["directive"] += 1
                else:
                    edits.append((pos + s, pos + e, wrap(expr, spanish)))
                    stats["wrapped"] += 1
                break

    if not edits:
        return
    stats["files"] += 1
    if dry_run:
        return
    for s, e, new in sorted(edits, reverse=True):
        text = text[:s] + new + text[e:]
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)


# Las clases de entrenador guardan el nombre como primer miembro sin nombrar:
#     [TRAINER_CLASS_LEADER] = { _("LEADER"), 25, ... }
POSITIONAL = [("src/battle_main.c", r"TRAINER_CLASS_[A-Z0-9_]+")]
POSITIONAL_RE = r'\[(%s)\]\s*=\s*\{\s*(_\(\s*"(?:[^"\\]|\\.)*"\s*\))'


def parse_positional(path, key_re):
    if not os.path.exists(path):
        return {}
    out = {}
    for m in re.finditer(POSITIONAL_RE % key_re, read(path)):
        out.setdefault(m.group(1), m.group(2))
    return out


def apply_positional(path, key_re, source, dry_run, stats):
    if not os.path.exists(path) or not source:
        return
    text = read(path)
    edits = []
    for m in re.finditer(POSITIONAL_RE % key_re, text):
        spanish = source.get(m.group(1))
        if not spanish:
            continue
        expr = m.group(2)
        if same_text(expr, spanish):
            stats["same"] += 1
        elif not placeholders_ok(spanish):
            stats["bad_placeholder"] += 1
        else:
            edits.append((m.start(2), m.end(2), wrap(expr, spanish)))
            stats["wrapped"] += 1
    if not edits:
        return
    stats["files"] += 1
    if dry_run:
        return
    for s, e, new in sorted(edits, reverse=True):
        text = text[:s] + new + text[e:]
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    stats = dict(wrapped=0, same=0, already=0, macro_mismatch=0, bad_placeholder=0, directive=0, files=0)

    for rel, key_re, fields in DATA_FILES:
        src = parse_keyed(os.path.join(args.source, rel), key_re, fields)
        print(f"{rel}: {len(src)} entradas en la fuente")
        apply_file(os.path.join(ROOT, rel), key_re, fields, src, args.dry_run, stats)

    for rel, key_re in POSITIONAL:
        src = parse_positional(os.path.join(args.source, rel), key_re)
        print(f"{rel}: {len(src)} clases de entrenador en la fuente")
        apply_positional(os.path.join(ROOT, rel), key_re, src, args.dry_run, stats)

    # mensajes de combate: tabla indexada por STRINGID
    src_table = parse_table(os.path.join(args.source, TABLE_FILE), TABLE_KEY)
    print(f"{TABLE_FILE}: {len(src_table)} mensajes en la fuente")
    apply_file(os.path.join(ROOT, TABLE_FILE), TABLE_KEY, ("",), {}, args.dry_run, stats)

    # la tabla no usa ".campo =", se trata aparte
    path = os.path.join(ROOT, TABLE_FILE)
    text = read(path)
    edits = []
    for m in re.finditer(r"\[(%s)\]\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(" % TABLE_KEY, text):
        end = macro_call_end(text, m.start(2))
        if end < 0:
            continue
        expr = text[m.start(2):end]
        spanish = src_table.get(m.group(1))
        if not spanish:
            continue
        if macro_name(expr) == "MOD_PICK":
            stats["already"] += 1
        elif macro_name(expr) != macro_name(spanish):
            stats["macro_mismatch"] += 1
        elif same_text(expr, spanish):
            stats["same"] += 1
        elif not placeholders_ok(spanish):
            stats["bad_placeholder"] += 1
        elif has_directive(expr) or has_directive(spanish):
            stats["directive"] += 1
        else:
            edits.append((m.start(2), end, wrap(expr, spanish)))
            stats["wrapped"] += 1
    if edits and not args.dry_run:
        for s, e, new in sorted(edits, reverse=True):
            text = text[:s] + new + text[e:]
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
    if edits:
        stats["files"] += 1

    print()
    print(f"{'(simulación) ' if args.dry_run else ''}resultado:")
    print(f"  textos con los dos idiomas: {stats['wrapped']} en {stats['files']} archivos")
    print(f"  ya envueltos:               {stats['already']}")
    print(f"  iguales en los dos idiomas: {stats['same']}")
    print(f"  macro distinta (omitidos):  {stats['macro_mismatch']}")
    print(f"  código de control que este árbol no conoce (omitidos): {stats['bad_placeholder']}")
    print(f"  con #if dentro (omitidos):  {stats['directive']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
