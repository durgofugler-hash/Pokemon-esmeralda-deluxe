# Cómo jugar el mod en un emulador

El mod se juega con un único archivo: **`PokemonEsmeraldaDeluxe-ES.gba`** (26 MB).
No hace falta parchear nada ni tener la ROM original: ese archivo ya es el juego completo.

## Datos de la ROM

| Dato | Valor |
|---|---|
| Nombre interno | `POKEMON EMER` |
| Código de juego | `BPEE` (Esmeralda europeo) |
| Tamaño | 26 MB (recortado del máximo de 32 MB del GBA) |
| Tipo de guardado | `FLASH1M_V103` (128 KB) |
| Reloj | Sí, reloj real del cartucho (`SIIRTC_V001`): hora del día y crecimiento de bayas |
| MD5 (español) | `27b96ba13f4683291e50b7e7b55f7313` |
| MD5 (inglés) | `0897eafc4466c6e3a400495a95a09769` |

La ROM se identifica a sí misma como un hack de Pokémon Esmeralda, así que los emuladores le
activan solos la memoria flash de 128 KB y el reloj. No tienes que configurar nada a mano.

## Emulador recomendado por plataforma

- **Windows / macOS / Linux: [mGBA](https://mgba.io)**. Es el más fiel y el que he usado para
  comprobar que la ROM arranca. `Archivo → Cargar ROM…` y listo.
- **Android: mGBA** (en Google Play) o **Pizza Boy GBA**. Ambos cargan el `.gba` directamente.
- **iOS / iPadOS: Delta** (está en la App Store). Importa el `.gba` desde Archivos.
- **Navegador**, si no quieres instalar nada: cualquier emulador GBA web que permita cargar un
  archivo local. Va bien, pero el guardado vive en el navegador, así que exporta la partida
  de vez en cuando.

Evita VisualBoy Advance clásico: con ROMs grandes y con las funciones nuevas da problemas.
Si usas VBA, que sea **VBA-M**.

## Emuladores retro: RetroArch y consolas de mano

Funciona en RetroArch y en las consolitas tipo Anbernic, Miyoo, TrimUI, Retroid, Steam Deck o
Raspberry Pi. Hay cuatro cosas que conviene saber antes de copiarla a la tarjeta.

### 1. El núcleo (core)

| Núcleo | Qué tal va |
|---|---|
| **mGBA** | **El recomendado.** Detecta solo el guardado y el reloj, y es el que he usado para verificar la ROM |
| VBA-M (*beetle vba* / *vba next*) | Funciona, pero si la partida no se guarda, pon a mano `Save Type → Flash 128K` en las opciones del núcleo |
| gpSP | Es el más rápido y suele ser el que traen de serie los aparatos flojos. Si el reloj no avanza, en las opciones del núcleo pon `RTC → enabled` |
| Beetle GBA / otros | Evítalos: son los más viejos y los que peor llevan los hacks |

En RetroArch: `Cargar contenido` → elige el `.gba` → si pregunta el núcleo, elige **mGBA**.
Para fijarlo: dentro del juego, `Menú rápido → Opciones → Asociaciones de núcleo → Guardar`.

### 2. Las partidas se llaman distinto

RetroArch guarda la partida como **`.srm`** y mGBA de escritorio como **`.sav`**, pero el
contenido es exactamente el mismo. Para llevarte la partida de uno a otro basta con renombrar
el archivo:

```
PokemonEsmeraldaDeluxe-ES.sav   ->   PokemonEsmeraldaDeluxe-ES.srm
```

En RetroArch los guardados no están junto a la ROM, sino en su carpeta `saves/`.
El nombre del archivo sale del nombre de la ROM, así que **no cambies el nombre del `.gba`**
o la partida dejará de aparecer.

### 3. El botón SELECT

El menú del mod se abre con **SELECT** dentro de la pantalla de OPCIONES, y en muchas consolitas
SELECT forma parte del atajo para salir al menú del emulador. Si al pulsarlo no pasa nada:

- **RetroArch**: `Ajustes → Entrada → Atajos` y cambia *Hotkey* (`Habilitar atajos`) a otro
  botón, por ejemplo L3 o el botón de menú del aparato.
- **muOS / ArkOS / OnionOS / Knulli**: el atajo suele ser SELECT **+** otro botón, así que
  SELECT solo llega al juego sin problema.

### 4. Si va lento

La ROM es más pesada que la Esmeralda original, y los aparatos flojos (Miyoo Mini, RG35XX con
el sistema de fábrica) se notan sobre todo en los combates:

- Usa **gpSP** en lugar de mGBA si tu consola no da para más.
- En las opciones del núcleo de mGBA, pon `Frameskip` en *Auto*.
- Baja la latencia de audio en RetroArch (`Ajustes → Audio → Latencia`) a 64 ms.

### ZIP

Casi todos los sistemas basados en RetroArch cargan la ROM comprimida, y ocupa 17 MB en vez
de 26. El archivo es **`PokemonEsmeraldaDeluxe-ES.zip`**. Dejo el mismo nombre a propósito:
así la partida vale para los dos. Si tu consola usa gpSP a pelo (sin RetroArch), descomprime
y copia el `.gba`.

### Flashcart y consola real

La cabecera es válida (logotipo de Nintendo y checksum correctos), así que la BIOS la acepta.
En EverDrive GBA X5 y EZ-Flash Omega entra sin problema: los 26 MB caben de sobra en el
límite de 32 MB. En la EZ-Flash hay que activar el reloj (`RTC`) en su menú, o las bayas no
crecerán.

### Si el reloj no avanza

Síntoma: siempre es de día (o siempre de noche) y las bayas no crecen nunca. Significa que el
núcleo no emula el reloj del cartucho. Soluciones, por orden:

1. Cambia a **mGBA**, que sí lo emula.
2. En gpSP, pon `RTC → enabled` en las opciones del núcleo.
3. Si tu aparato no tiene ningún núcleo con reloj, se puede recompilar el mod con
   `OW_USE_FAKE_RTC TRUE` en `include/config/overworld.h`: entonces el tiempo avanza contando
   fotogramas mientras juegas, sin depender del reloj. Dímelo y te paso esa versión.

## Primeros pasos

1. Carga la ROM.
2. En el menú elige **PARTIDA NUEVA**. Una partida guardada de la Esmeralda original **no sirve**:
   la estructura de guardado del mod es distinta y se borraría o daría errores.
3. El emulador crea un `.sav` (o `.srm`) junto al `.gba`. Ese archivo es tu partida: cópialo si
   quieres llevártela a otro emulador o a otro dispositivo.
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

## Comprobar que la copia es buena

Si la ROM se corrompe al copiarla a la tarjeta, el juego arranca y se cuelga más tarde, lo cual
despista mucho. Para descartarlo:

```
md5sum PokemonEsmeraldaDeluxe-ES.gba      # Linux
md5 PokemonEsmeraldaDeluxe-ES.gba         # macOS
certutil -hashfile PokemonEsmeraldaDeluxe-ES.gba MD5   # Windows
```

Tiene que dar `27b96ba13f4683291e50b7e7b55f7313`.

## Nota

La ROM incluye material con derechos de autor de Nintendo/Game Freak, así que es para tu uso
personal. En GitHub solo está el código fuente del mod, nunca el `.gba`.
