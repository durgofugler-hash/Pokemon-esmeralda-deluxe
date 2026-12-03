# Cómo jugar el mod en un emulador

El mod se juega con un único archivo: **`PokemonEsmeraldaDeluxe-ES.gba`** (32 MB).
No hace falta parchear nada ni tener la ROM original: ese archivo ya es el juego completo.

## Datos de la ROM

| Dato | Valor |
|---|---|
| Nombre interno | `POKEMON EMER` |
| Código de juego | `BPEE` (Esmeralda europeo) |
| Tipo de guardado | `FLASH1M_V103` (128 KB) — todos los emuladores lo detectan solos |
| Idioma | Español |

## Emulador recomendado por plataforma

- **Windows / macOS / Linux: [mGBA](https://mgba.io)**. Es el más fiel y el que he usado para
  comprobar que la ROM arranca. `Archivo → Cargar ROM…` y listo.
- **Android: mGBA** (en Google Play) o **Pizza Boy GBA**. Ambos cargan el `.gba` directamente.
- **iOS / iPadOS: Delta** (está en la App Store). Importa el `.gba` desde Archivos.
- **Navegador**, si no quieres instalar nada: cualquier emulador GBA web que permita cargar un
  archivo local. Va bien, pero el guardado vive en el navegador, así que exporta la partida
  de vez en cuando.

Evita VisualBoy Advance clásico: con ROMs de 32 MB y con las funciones nuevas da problemas.
Si usas VBA, que sea **VBA-M**.

## Primeros pasos

1. Carga la ROM.
2. En el menú elige **PARTIDA NUEVA**. Una partida guardada de la Esmeralda original **no sirve**:
   la estructura de guardado del mod es distinta y se borraría o daría errores.
3. El emulador crea un `.sav` junto al `.gba`. Ese archivo es tu partida: cópialo si quieres
   llevártela a otro emulador o a otro dispositivo.
4. Antes de empezar, entra en **OPCIONES** y pulsa **SELECT**: ahí está el menú
   **MOD - ESMERALDA PLUS**, con la dificultad (FÁCIL / NORMAL / DIFÍCIL), los movimientos
   sin MO y el Pokémon que te sigue. La dificultad se puede cambiar cuando quieras.

## Controles del mod

| Dónde | Botón | Qué hace |
|---|---|---|
| Pantalla de OPCIONES | SELECT | Abre el menú del mod |
| Combate | L | Explica el movimiento seleccionado |
| Combate | R | Abre directamente la lista de Poké Balls |
| Menú de inicio | — | DEXNAV: elige la especie de la zona que quieres buscar |
| Mapa | R | Repite la última búsqueda del DexNav |
| Mapa, buscando con el DexNav | **Mantener A al andar** | Caminas despacio, a hurtadillas. Obligatorio a 2 casillas o menos del Pokémon |
| Menú de Pokémon | — | «Olvidar» funciona también con las MO |
| Combate | — | Tus Pokémon evolucionan ahí mismo al subir de nivel; con la Piedra eterna equipada, no |

## Guardado rápido y acelerador

Son cosas del emulador, no del juego: los *save states* y el avance rápido funcionan con
normalidad. Aun así, guarda dentro del juego de vez en cuando: un save state no sobrevive si
cambias de emulador.

## Nota

La ROM incluye material con derechos de autor de Nintendo/Game Freak, así que es para tu uso
personal. En GitHub solo está el código fuente del mod, nunca el `.gba`.
