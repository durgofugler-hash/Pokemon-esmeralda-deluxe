#!/usr/bin/env python3
"""Recorta el relleno final de una ROM de GBA y comprueba la cabecera.

La expansion deja la ROM rellenada hasta 32 MiB (el maximo del GBA), pero el
juego solo usa unos 27 MiB. Ese relleno no molesta a mGBA, pero si a los
emuladores retro: los nucleos tipo gpSP cargan la ROM entera en RAM, y las
consolitas de mano con 128 MB de memoria se quedan justas. Recortarlo tambien
ahorra espacio en la tarjeta SD.

Uso:
    python3 tools/mod/trim_rom.py entrada.gba salida.gba [--align MiB]

Comprueba el checksum de la cabecera antes y despues, y que las cadenas que
los emuladores buscan para detectar el hardware sigan dentro del recorte:
  FLASH1M_V103 -> tipo de guardado (flash de 128 KB)
  SIIRTC_V001  -> reloj en tiempo real (bayas, mareas, hora del dia)
"""

import argparse
import hashlib
import os
import sys

HEADER_START = 0xA0
HEADER_CHECKSUM = 0xBD
PAD_BYTE = 0xFF
# Cadenas que los emuladores rastrean para saber que hardware lleva el cartucho.
PROBE_STRINGS = (b"FLASH1M_V103", b"SIIRTC_V001")


def header_checksum(data):
    total = 0
    for byte in data[HEADER_START:HEADER_CHECKSUM]:
        total -= byte
    return (total - 0x19) & 0xFF


def describe(path, data):
    print("  %-28s %10d bytes  %5.2f MiB  md5 %s"
          % (os.path.basename(path), len(data), len(data) / 1048576.0,
             hashlib.md5(data).hexdigest()))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("entrada")
    parser.add_argument("salida")
    parser.add_argument("--align", type=float, default=1.0,
                        help="redondear el tamano final a multiplos de N MiB (por defecto 1)")
    args = parser.parse_args()

    with open(args.entrada, "rb") as handle:
        data = handle.read()

    if len(data) < 0xC0:
        sys.exit("La ROM es demasiado corta para tener cabecera de GBA.")
    if data[0xB2] != 0x96:
        sys.exit("Falta el byte fijo 0x96 de la cabecera: esto no parece una ROM de GBA.")
    if header_checksum(data) != data[HEADER_CHECKSUM]:
        sys.exit("El checksum de la cabecera ya venia mal; no recorto nada.")

    used = len(data)
    while used > 0 and data[used - 1] == PAD_BYTE:
        used -= 1

    align = max(256, int(args.align * 1048576))
    size = ((used + align - 1) // align) * align
    size = min(size, len(data))
    trimmed = data[:size] + bytes([PAD_BYTE]) * max(0, size - len(data))

    for probe in PROBE_STRINGS:
        if probe not in trimmed:
            sys.exit("La cadena %s se queda fuera del recorte." % probe.decode())
    if header_checksum(trimmed) != trimmed[HEADER_CHECKSUM]:
        sys.exit("El recorte ha estropeado el checksum de la cabecera.")

    with open(args.salida, "wb") as handle:
        handle.write(trimmed)

    print("ultimo byte util %d (%.2f MiB)" % (used, used / 1048576.0))
    describe(args.entrada, data)
    describe(args.salida, trimmed)
    print("  ahorro %.2f MiB" % ((len(data) - len(trimmed)) / 1048576.0))


if __name__ == "__main__":
    main()
