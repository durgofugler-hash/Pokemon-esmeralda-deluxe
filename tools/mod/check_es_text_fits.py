#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - ¿Cabe el texto español en las pantallas?

Mide el ancho en píxeles de los textos en español con las mismas tablas de
fuente que usa el juego y avisa de los que se salen de su ventana. Replica los
límites de test/text.c, así se pueden encontrar todos de una vez en lugar de
ir descubriéndolos de uno en uno con la batería.

Uso:  python3 tools/mod/check_es_text_fits.py
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

FONTS = {
    "NORMAL": "gFontNormalLatinGlyphWidths",
    "NARROWER": "gFontNarrowerLatinGlyphWidths",
    "SMALL_NARROWER": "gFontSmallNarrowerLatinGlyphWidths",
    "SHORT_NARROWER": "gFontShortNarrowerLatinGlyphWidths",
}


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def load_charmap():
    cm = {}
    for line in open(os.path.join(ROOT, "charmap.txt"), encoding="utf-8"):
        line = line.split("@")[0].strip()
        if "=" not in line:
            continue
        k, v = line.split("=", 1)
        k, v = k.strip(), v.strip().replace(" ", "")
        if k.startswith("'") and k.endswith("'") and len(k) == 3 and len(v) == 2:
            cm[k[1]] = int(v, 16)
    return cm


def load_widths():
    text = read(os.path.join(ROOT, "src", "fonts.c"))
    out = {}
    for name, symbol in FONTS.items():
        m = re.search(r"%s\[\]\s*=\s*\{(.*?)\};" % symbol, text, re.S)
        out[name] = [int(x) for x in re.findall(r"\d+", m.group(1))] if m else []
    return out


CHARMAP = load_charmap()
WIDTHS = load_widths()


def line_width(line, font):
    table = WIDTHS[font]
    total = 0
    for ch in line:
        b = CHARMAP.get(ch)
        if b is None or b >= len(table):
            return None
        total += table[b]
    return total


def text_width(text, font):
    """Ancho de la línea más ancha. Las líneas con códigos de control ({COLOR
    RED}, {SUPER_ER}...) no se pueden medir y se saltan, pero las demás del
    mismo texto sí se comprueban: si no, se escapan textos que no caben."""
    best = None
    for line in re.split(r"\\n|\\l|\\p", text):
        w = line_width(line, font)
        if w is None:
            continue
        best = w if best is None else max(best, w)
    return best


def has_control_codes(text):
    return "{" in text


STRING_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')


def spanish_of(expr):
    """Parte española de MOD_PICK(ingles, espanol); None si no está envuelto."""
    if not expr.startswith("MOD_PICK("):
        return None
    depth, split = 0, None
    for i, c in enumerate(expr):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == "," and depth == 1:
            split = i
            break
    if split is None:
        return None
    return expr[split + 1:-1].strip()


def join_literals(expr):
    """Texto plano de una expresión con literales concatenados."""
    parts = STRING_RE.findall(expr)
    return "".join(parts)


def macro_call_end(text, start):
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


def entries(rel, key_re, field):
    """[(clave, texto_español)] de un archivo de datos."""
    path = os.path.join(ROOT, rel)
    if not os.path.exists(path):
        return []
    text = read(path)
    keys = [(m.group(1), m.start()) for m in re.finditer(r"\[(%s)\]\s*=" % key_re, text)]
    out = []
    for i, (key, pos) in enumerate(keys):
        end = keys[i + 1][1] if i + 1 < len(keys) else len(text)
        block = text[pos:end]
        m = re.search(r"\.%s\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(" % field, block)
        if not m:
            continue
        stop = macro_call_end(block, m.start(1))
        if stop < 0:
            continue
        expr = block[m.start(1):stop]
        es = spanish_of(expr)
        if es is None:
            continue
        out.append((key, join_literals(es)))
    return out


# (descripción, archivo, clave, campo, fuente, límite)
CHECKS = [
    ("nombre de movimiento (pantalla de concursos)", "src/data/moves_info.h", r"MOVE_[A-Z0-9_]+", "name", "NARROWER", 59),
    ("descripción de movimiento (ventana de combate)", "src/data/moves_info.h", r"MOVE_[A-Z0-9_]+", "description", "NARROWER", 144),
    ("nombre de objeto (Caja de Pokémon)", "src/data/items.h", r"ITEM_[A-Z0-9_]+", "name", "SMALL_NARROWER", 66),
    ("nombre de objeto (resumen)", "src/data/items.h", r"ITEM_[A-Z0-9_]+", "name", "NARROWER", 72),
    ("descripción de objeto (mochila y tienda)", "src/data/items.h", r"ITEM_[A-Z0-9_]+", "description", "NORMAL", 102),
    ("nombre de habilidad (resumen)", "src/data/abilities.h", r"ABILITY_[A-Z0-9_]+", "name", "NARROWER", 144),
    ("descripción de habilidad (resumen)", "src/data/abilities.h", r"ABILITY_[A-Z0-9_]+", "description", "NARROWER", 146),
    ("nombre de tipo", "src/data/types_info.h", r"TYPE_[A-Z0-9_]+", "name", "NARROWER", 60),
]

for gen in range(1, 10):
    CHECKS.append((f"entrada de Pokédex (gen {gen})",
                   f"src/data/pokemon/species_info/gen_{gen}_families.h",
                   r"SPECIES_[A-Z0-9_]+", "description", "NORMAL", 224))


def main():
    problems = 0
    for label, rel, key_re, field, font, limit in CHECKS:
        bad = []
        for key, es in entries(rel, key_re, field):
            w = text_width(es, font)
            if w is not None and w > limit:
                bad.append((w, key, es.replace("\\n", " / ")[:60]))
        if bad:
            print(f"\n{label}: {len(bad)} se salen (límite {limit} px)")
            for w, key, es in sorted(bad, reverse=True):
                print(f"   {w:4} px  {key:34} {es}")
            problems += len(bad)

    # entradas de Pokédex compartidas, que están traducidas en el sitio
    shared = os.path.join(ROOT, "src/data/pokemon/species_info/shared_dex_text.h")
    if os.path.exists(shared):
        bad = []
        shared_text = read(shared)
        for m in re.finditer(r"const u8 (\w+)\[\]\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(", shared_text):
            stop = macro_call_end(shared_text, m.start(2))
            if stop < 0:
                continue
            expr = shared_text[m.start(2):stop]
            es_part = spanish_of(expr)
            es = join_literals(es_part if es_part is not None else expr)
            w = text_width(es, "NORMAL")
            if w is not None and w > 224:
                bad.append((w, m.group(1), es.replace("\\n", " / ")[:60]))
        if bad:
            print(f"\nentrada de Pokédex compartida: {len(bad)} se salen (límite 224 px)")
            for w, key, es in sorted(bad, reverse=True):
                print(f"   {w:4} px  {key:34} {es}")
            problems += len(bad)

    print(f"\ntotal que no cabe: {problems}")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
