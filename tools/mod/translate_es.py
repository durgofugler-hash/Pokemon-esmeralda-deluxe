#!/usr/bin/env python3
"""
POKéMON ESMERALDA PLUS - Trasplante del texto al español.

Toma los textos de un proyecto hermano ya traducido (por defecto la Pokeemerald
Base Hispana, basada en pokeemerald-expansion) y los coloca en este árbol
emparejando por NOMBRE DE SÍMBOLO y por ETIQUETA de script, nunca por posición:

  - data/**/*.inc : cada bloque "Etiqueta: .string ..." se sustituye por el de
    la fuente si existe una etiqueta con el mismo nombre.
  - src/**/*.c|h  : cada "const u8 SIMBOLO[] = _(\"...\")" se sustituye por el
    de la fuente si existe un símbolo con el mismo nombre.

Lo que la fuente no tenga (contenido añadido en versiones posteriores) se queda
en inglés, así que el trasplante nunca deja huecos vacíos.

No copia NADA de código: solo cadenas de texto.

Uso:
  python3 tools/mod/translate_es.py --source /ruta/a/base-hispana [--dry-run]
"""

import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

# Archivos propios del mod: ya están en español, no se tocan.
SKIP = (
    "data/scripts/mod.inc",
    "src/mod.c",
    "src/mod_option_menu.c",
    # Los mensajes de combate se traducen con el interruptor de idioma
    # (src/data/text/es_battle_strings.h), no sustituyéndolos aquí, para que la
    # batería de pruebas de la expansion siga comprobándolos en inglés.
    "src/battle_message.c",
)

# Bloque de texto de un script: la etiqueta y sus líneas .string seguidas.
# Se capturan también los dos puntos: "etiqueta::" exporta el símbolo y
# "etiqueta:" no, así que hay que devolverlos tal cual estaban.
INC_LABEL_RE = re.compile(r'(?m)^([A-Za-z_][A-Za-z_0-9]*)(:+)[ \t]*\n((?:[ \t]*\.string[ \t]+"(?:[^"\\]|\\.)*"[ \t]*\n)+)')

# const u8 SIMBOLO[] = _("..." "...");  (admite literales concatenados)
C_STRING_RE = re.compile(
    r'(?m)^([ \t]*(?:static[ \t]+)?(?:ALIGNED\(\d+\)[ \t]*)?const[ \t]+u8[ \t]+)'
    r'([A-Za-z_][A-Za-z_0-9]*)'
    r'(\[[^\]\n]*\][ \t]*=[ \t]*_\([ \t\n]*)'
    r'((?:"(?:[^"\\]|\\.)*"[ \t\n]*)+)'
    r'(\))'
)

BAD = "�"


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def iter_files(root, patterns):
    for pat in patterns:
        for path in sorted(glob.glob(os.path.join(root, pat), recursive=True)):
            rel = os.path.relpath(path, root)
            if rel.startswith("test" + os.sep) or rel.replace(os.sep, "/") in SKIP:
                continue
            yield path, rel


def extract_source(source):
    """Devuelve (etiquetas_de_script, símbolos_de_C) de la fuente traducida."""
    labels, symbols = {}, {}

    for path, _rel in iter_files(source, ["data/**/*.inc"]):
        for m in INC_LABEL_RE.finditer(read(path)):
            if BAD in m.group(3):
                continue
            labels.setdefault(m.group(1), m.group(3))

    for path, _rel in iter_files(source, ["src/**/*.c", "src/**/*.h", "include/**/*.h"]):
        for m in C_STRING_RE.finditer(read(path)):
            if BAD in m.group(4):
                continue
            symbols.setdefault(m.group(2), m.group(4))

    return labels, symbols


def normalize_strings(block):
    """Texto comparable de un bloque, para saber si cambia algo."""
    return re.sub(r'[ \t\n]+', ' ', block).strip()


def apply_translation(labels, symbols, dry_run):
    stats = dict(inc_files=0, inc_blocks=0, c_files=0, c_strings=0, skipped_same=0)

    # --- scripts ---
    for path, rel in iter_files(ROOT, ["data/**/*.inc"]):
        text = read(path)
        changed = 0

        def repl_inc(m):
            nonlocal changed
            new = labels.get(m.group(1))
            if new is None:
                return m.group(0)
            if normalize_strings(new) == normalize_strings(m.group(3)):
                stats["skipped_same"] += 1
                return m.group(0)
            changed += 1
            return f"{m.group(1)}{m.group(2)}\n{new}"

        out = INC_LABEL_RE.sub(repl_inc, text)
        if changed:
            stats["inc_files"] += 1
            stats["inc_blocks"] += changed
            if not dry_run:
                with open(path, "w", encoding="utf-8") as f:
                    f.write(out)

    # --- cadenas de C ---
    for path, rel in iter_files(ROOT, ["src/**/*.c", "src/**/*.h", "include/**/*.h"]):
        text = read(path)
        changed = 0

        def repl_c(m):
            nonlocal changed
            new = symbols.get(m.group(2))
            if new is None:
                return m.group(0)
            if normalize_strings(new) == normalize_strings(m.group(4)):
                stats["skipped_same"] += 1
                return m.group(0)
            changed += 1
            return f"{m.group(1)}{m.group(2)}{m.group(3)}{new}{m.group(5)}"

        out = C_STRING_RE.sub(repl_c, text)
        if changed:
            stats["c_files"] += 1
            stats["c_strings"] += changed
            if not dry_run:
                with open(path, "w", encoding="utf-8") as f:
                    f.write(out)

    return stats


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True, help="árbol del proyecto ya traducido")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    if not os.path.isdir(args.source):
        print(f"no existe el árbol fuente: {args.source}")
        return 1

    labels, symbols = extract_source(args.source)
    print(f"fuente: {args.source}")
    print(f"  etiquetas de script con texto: {len(labels)}")
    print(f"  símbolos de C con texto:       {len(symbols)}")

    stats = apply_translation(labels, symbols, args.dry_run)
    print()
    print(f"{'(simulación) ' if args.dry_run else ''}traducido:")
    print(f"  bloques de diálogo: {stats['inc_blocks']} en {stats['inc_files']} archivos")
    print(f"  cadenas de C:       {stats['c_strings']} en {stats['c_files']} archivos")
    print(f"  ya iguales:         {stats['skipped_same']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
