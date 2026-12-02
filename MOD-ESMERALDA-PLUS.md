# Pokémon Esmeralda Plus

Mod de **Pokémon Esmeralda** construido sobre la descompilación
[pokeemerald](https://github.com/pret/pokeemerald) con
[pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) v1.18.1
como base.

Todo lo que añade el mod se enciende y se apaga desde un único archivo:
[`include/config/mod.h`](include/config/mod.h).

---

## 1. Lo que trae el mod

| Lo que pediste | Cómo está hecho |
|---|---|
| **Más dificultad** | Tres niveles (FÁCIL / NORMAL / DIFÍCIL). En difícil: rivales con más nivel, IVs perfectos, EVs repartidos y objeto equipado; IA competitiva; equipos hechos a mano para los 8 líderes, el Alto Mando, el Campeón y Steven; tope de nivel por medallas con desobediencia; prohibido curarse en combate; los entrenadores no se pueden esquivar. |
| **Todos los Pokémon hasta la 9.ª generación** | Las 1070 especies (gen 1-9, incluidas las formas regionales) están repartidas por las tablas de encuentros de Hoenn, ordenadas por fuerza según el nivel de cada zona. Cada especie sale en 1 a 6 ranuras; legendarios, míticos, Ultraentes y paradoja solo en las zonas de nivel más alto y en las ranuras más raras. Para localizar una especie concreta, la pantalla ÁREA de la Pokédex sigue funcionando y dice en qué zonas vive. |
| **Opción que sustituye el usar las MO** | Modo "MOV. SIN MO": con solo tener la medalla, cualquier Pokémon del equipo puede Cortar, Surf, Fuerza, Destello, Golpe Roca, Vuelo, Buceo y Cascada sin aprender el movimiento. Se activa o desactiva en el menú del mod. |
| **Quitar las MO de mis Pokémon** | Las MO se pueden olvidar como cualquier otro movimiento (`P_CAN_FORGET_HIDDEN_MOVE`). |
| **Nivel de dificultad elegible** | Se pregunta al empezar la partida (dentro del camión) y se puede cambiar cuando quieras en **OPTION → SELECT → DIFICULTAD**. |
| **Solo megas (megaevolución libre)** | Cualquier Pokémon con Megaevolución puede megaevolucionar **sin Piedra Activadora y sin la Megapiedra equipada**, y **sin el límite de una vez por combate**. Si lleva una Megapiedra concreta se respeta (así se elige entre Mega X y Mega Y). Los rivales también megaevolucionan libremente. |
| **Las 2 bicis** | Rydel te da la Bici Carrera **y** la Bici Acro juntas. Las dos caben en la mochila y, si usas una mientras montas la otra, cambias de bici sin bajarte. |
| **El primer Pokémon del equipo me sigue** | Seguidor estilo HGSS (`OW_FOLLOWERS_ENABLED`), con su propia Poké Ball. Se puede apagar en el menú del mod. |
| **Botón que explique el ataque en combate** | **L** sobre un movimiento abre su descripción (`B_MOVE_DESCRIPTION_BUTTON`). |
| **Botón que seleccione directamente las Poké Ball** | **R** lanza la última Poké Ball usada; **R + cruceta** cambia de bola sin abrir la mochila (`B_LAST_USED_BALL`). |

### Qué hace exactamente cada nivel de dificultad

**FÁCIL**
- Los Pokémon rivales bajan un 10 % de nivel.
- IA básica.
- 150 % de experiencia.

**NORMAL** — la aventura original, sin cambios en los rivales.

**DIFÍCIL**
- Todos los entrenadores: +15 % de nivel +2, y nunca por debajo de tu Pokémon de mayor nivel (no te puedes sobrenivelar para evitar el reto).
- IVs a 31, EVs repartidos (252 en su mejor ataque, 252 en Velocidad, 4 en PS) y Baya Zidra a quien no lleve objeto (desde nivel 20).
- IA competitiva: predicción de cambios y de movimientos, cambios inteligentes, omnisciencia, control de PP.
- Líderes, Alto Mando, Campeón y Steven: equipos de **seis** Pokémon hechos a mano, con movimientos, objetos, naturalezas y EVs elegidos (y megaevolución disponible).
- Tope de nivel por medallas (15/19/24/29/31/33/42/46/58): por encima del tope se gana mucha menos experiencia y **los Pokémon desobedecen**.
- El jugador **no puede usar pociones, revivires ni curas de estado** dentro del combate (los objetos de subida de estadísticas sí).
- Los entrenadores vigilan en las cuatro direcciones con un alcance mínimo de 4 casillas, y los que en el juego original había que ir a hablarles ahora también te retan al verte.

El nivel se puede cambiar en cualquier momento: los efectos se aplican en el
siguiente combate.

---

## 2. Cómo jugar

El repositorio contiene **código fuente**, no una ROM. Para jugar hay que
compilarlo (apartado 3) y abrir el `pokeemerald.gba` resultante en un emulador
de Game Boy Advance (mGBA, por ejemplo). La ROM generada no se sube al
repositorio a propósito: contiene material con copyright de Nintendo.

Los textos del mod (menús nuevos, preguntas, avisos) están en español; el resto
del juego sigue en inglés, porque la descompilación es la de la versión inglesa.
Están todos juntos en `data/scripts/mod.inc`, `src/mod.c` y
`src/mod_option_menu.c` si los quieres cambiar.

---

## 3. Cómo compilar

Hace falta Linux (o WSL en Windows) con un compilador para ARM. Con el
toolchain de los repositorios de Ubuntu/Debian:

```bash
sudo apt-get install -y build-essential gcc-arm-none-eabi binutils-arm-none-eabi libpng-dev
cd pokeemerald-expansion
make -j$(nproc)
```

Sale `pokeemerald.gba` en la raíz. También funciona con devkitARM
(`export DEVKITARM=/opt/devkitpro/devkitARM`), que es lo que recomienda la
expansion.

Para volver a generar los datos que produce el mod:

```bash
python3 tools/mod/generate_wild_encounters.py   # reparte las 1070 especies por Hoenn
python3 tools/mod/add_hard_parties.py           # equipos de modo difícil
make -j$(nproc)
```

`generate_wild_encounters.py` acepta `--no-legendaries` si prefieres que los
legendarios no salgan en la hierba, y `--dry-run` para ver el reparto sin
escribir nada. `add_hard_parties.py --verify` comprueba que los equipos
difíciles han llegado a los datos ya compilados.

Para comprobar que todo sigue funcionando:

```bash
make check TESTS="MOD"          # las 14 pruebas propias del mod
make check                      # la batería completa de la expansion
```

---

## 4. Ajustes dentro del juego

**OPTION → pulsa SELECT** abre la pantalla *MOD - ESMERALDA PLUS*:

| Ajuste | Valores |
|---|---|
| DIFICULTAD | FÁCIL / NORMAL / DIFÍCIL |
| MOV. SIN MO | SÍ / NO |
| SEGUIDOR | SÍ / NO |

Se guardan con la partida, igual que la velocidad de texto.

---

## 5. Dónde está cada cosa en el código

| Archivo | Qué contiene |
|---|---|
| `include/config/mod.h` | **Todos** los interruptores y números del mod |
| `include/mod.h`, `src/mod.c` | Lógica del mod (dificultad, equipos, MO sin MO, megas libres, bicis) |
| `src/mod_option_menu.c` | Pantalla de ajustes del mod |
| `data/scripts/mod.inc` | Pregunta de dificultad al empezar, textos, scripts de las bicis |
| `tools/mod/generate_wild_encounters.py` | Generador de las tablas de encuentros |
| `tools/mod/add_hard_parties.py` | Generador de los equipos de modo difícil |

Los cambios en archivos de la expansion están marcados con un comentario que
empieza por `MOD:`, así que `grep -rn "MOD:" src include` los lista todos:

- `src/difficulty.c` — la dificultad se guarda en la partida (SaveBlock2)
- `src/caps.c` — el tope de nivel solo existe en difícil
- `src/battle_util.c` — megaevolución libre y desobediencia por tope de nivel
- `src/battle_gimmick.c` — no hace falta Piedra Activadora
- `src/battle_ai_main.c` — IA según dificultad
- `src/battle_setup.c` — escalado de los equipos rivales
- `src/battle_script_commands.c` — experiencia según dificultad
- `src/item_menu.c` — objetos curativos prohibidos en difícil
- `src/scrcmd.c`, `src/party_menu.c` — movimientos de campo sin MO
- `src/trainer_see.c` — entrenadores que no se esquivan
- `src/bike.c` — cambio de bici sin bajarse
- `src/option_menu.c` — SELECT abre el menú del mod
- `src/new_game.c`, `include/global.h` — ajustes nuevos en la partida

---

## 6. Límites conocidos

- **Vuelo y Destello sin MO** se usan desde el menú del equipo. Si un Pokémon
  ya conoce cuatro movimientos de campo distintos, puede que no quepan en ese
  menú (la ventana admite 9 líneas): usa otro Pokémon del equipo, con el modo
  sin MO vale cualquiera.
- Los legendarios que salen en la hierba **no son únicos**: se pueden capturar
  varias veces. Si no te gusta, regenera los encuentros con `--no-legendaries`.
- En difícil, la nivelación de los rivales usa tu Pokémon de mayor nivel, así
  que criar un Pokémon muy alto sube a todos los entrenadores.
- Los equipos hechos a mano del modo difícil **no** reciben el escalado
  automático: su nivel es el que pone `tools/mod/add_hard_parties.py`.
- La batería de pruebas de la expansion (`make check`) se compila con las
  reglas originales de megaevolución (ver `include/config/test.h`). Con la
  megaevolución libre activada, 20 de sus pruebas fallan **por diseño**: los
  rivales megaevolucionan donde esas pruebas esperan la forma base (por
  ejemplo esperan Metagross y se encuentran Mega-Metagross). Las funciones del
  mod, megaevolución libre incluida, tienen sus propias pruebas en
  `test/mod.c`: `make check TESTS="MOD"`.

---

## 7. Créditos

- [pret/pokeemerald](https://github.com/pret/pokeemerald) — descompilación de Pokémon Esmeralda.
- [rh-hideout/pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) — Pokémon, movimientos y mecánicas hasta la 9.ª generación, seguidor, botones de combate, sistema de dificultad.
- Pokémon es propiedad de Nintendo / Creatures / GAME FREAK. Este proyecto es solo código fuente y no incluye ninguna ROM.
