#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Re-reparte en líneas el texto español que no cabe.

La fuente de la traducción maqueta sus textos para ventanas de otro ancho, así
que algunos se salen de las de este proyecto. Esta herramienta parte de nuevo
en líneas los que se pasan, midiendo con las mismas tablas de fuente que el
juego y sin cambiar ni una palabra.

Nunca usa más líneas que el texto inglés original (que es el que la pantalla
está diseñada para mostrar); si no lo consigue, lo deja como está y lo
informa para acortarlo a mano.

Uso:  python3 tools/mod/fix_es_text_wrap.py [--dry-run]
"""

import importlib.util
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

spec = importlib.util.spec_from_file_location("chk", os.path.join(ROOT, "tools/mod/check_es_text_fits.py"))
chk = importlib.util.module_from_spec(spec)
spec.loader.exec_module(chk)

# Solo campos de varias líneas: los nombres no se pueden repartir.
WRAPPABLE = list(chk.CHECKS)

# Cuántas líneas admite cada ventana. Se mide por el máximo que usa el texto
# inglés del propio proyecto, que es el que las pantallas ya muestran bien.
UI_LINES = {
    "src/data/moves_info.h": 3,
    "src/data/items.h": 3,
    "src/data/abilities.h": 1,
}
DEX_LINES = 4


def english_of(expr):
    if not expr.startswith("MOD_PICK("):
        return None
    depth = 0
    for i, c in enumerate(expr):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == "," and depth == 1:
            return expr[len("MOD_PICK("):i].strip()
    return None


def rewrap(text, font, limit, max_lines):
    """Reparte el texto en líneas que quepan. None si no cabe en max_lines."""
    words = text.replace("\\n", " ").replace("\\l", " ").split()
    if not words:
        return None
    lines, current = [], ""
    for word in words:
        candidate = word if not current else current + " " + word
        w = chk.line_width(candidate, font)
        if w is None:
            return None
        if w <= limit or not current:
            current = candidate
        else:
            lines.append(current)
            current = word
    lines.append(current)
    if len(lines) > max_lines:
        return None
    for line in lines:
        w = chk.line_width(line, font)
        if w is None or w > limit:
            return None
    return "\\n".join(lines)


def rebuild_literal(macro, text):
    """MACRO("linea1\\n" "linea2") con una línea por renglón."""
    parts = text.split("\\n")
    body = "\\n".join(parts)  # se reconstruye abajo literal a literal
    chunks = []
    for i, part in enumerate(parts):
        suffix = "\\n" if i < len(parts) - 1 else ""
        chunks.append(f'"{part}{suffix}"')
    return f"{macro}(" + "\n            ".join(chunks) + ")"


def main():
    dry = "--dry-run" in sys.argv
    fixed = manual = 0

    for label, rel, key_re, field, font, limit in WRAPPABLE:
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            continue
        text = read = chk.read(path)
        keys = [(m.group(1), m.start()) for m in re.finditer(r"\[(%s)\]\s*=" % key_re, text)]
        edits = []

        for i, (key, pos) in enumerate(keys):
            end = keys[i + 1][1] if i + 1 < len(keys) else len(text)
            block = text[pos:end]
            m = re.search(r"\.%s\s*=\s*([A-Za-z_][A-Za-z_0-9]*)\s*\(" % field, block)
            if not m:
                continue
            stop = chk.macro_call_end(block, m.start(1))
            if stop < 0:
                continue
            expr = block[m.start(1):stop]
            es_expr = chk.spanish_of(expr)
            en_expr = english_of(expr)
            if es_expr is None or en_expr is None:
                continue

            es_text = chk.join_literals(es_expr)
            if chk.text_width(es_text, font) in (None,) or chk.text_width(es_text, font) <= limit:
                continue

            max_lines = 1 if field == "name" else UI_LINES.get(rel, DEX_LINES)
            new_text = rewrap(es_text, font, limit, max_lines)
            if new_text is None:
                # No cabe ni repartiéndolo: se queda el inglés, que sí cabe.
                # Mejor eso que texto cortado en pantalla.
                edits.append((pos + m.start(1), pos + stop, en_expr))
                manual += 1
                continue

            macro = es_expr.split("(", 1)[0]
            new_expr = f"MOD_PICK({en_expr}, {rebuild_literal(macro, new_text)})"
            edits.append((pos + m.start(1), pos + stop, new_expr))
            fixed += 1

        if edits and not dry:
            for s, e, new in sorted(edits, reverse=True):
                text = text[:s] + new + text[e:]
            with open(path, "w", encoding="utf-8") as f:
                f.write(text)

    print(f"\n{'(simulación) ' if dry else ''}repartidos de nuevo: {fixed}   devueltos al inglés por no caber: {manual}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
