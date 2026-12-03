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
| **Más dificultad** | Tres niveles (FÁCIL / NORMAL / DIFÍCIL). En difícil: rivales con más nivel, IVs perfectos, EVs repartidos y objeto equipado; IA competitiva; equipos hechos a mano para los 8 líderes, el Alto Mando, el Campeón y Steven; **nivel marcado por medallas** que ni tú ni los entrenadores podéis pasar; prohibido curarse en combate; los entrenadores no se pueden esquivar. |
| **Todos los Pokémon hasta la 9.ª generación** | Las 1070 especies (gen 1-9, incluidas las formas regionales) están repartidas por las tablas de encuentros de Hoenn, ordenadas por fuerza según el nivel de cada zona. Cada especie sale en 1 a 6 ranuras; legendarios, míticos, Ultraentes y paradoja solo en las zonas de nivel más alto y en las ranuras más raras. Para localizar una especie concreta, la pantalla ÁREA de la Pokédex sigue funcionando y dice en qué zonas vive. |
| **Opción que sustituye el usar las MO** | Modo "MOV. SIN MO": con solo tener la medalla, cualquier Pokémon del equipo puede Cortar, Surf, Fuerza, Destello, Golpe Roca, Vuelo, Buceo y Cascada sin aprender el movimiento. Se activa o desactiva en el menú del mod. |
| **Quitar las MO de mis Pokémon** | Las MO se pueden olvidar como cualquier otro movimiento (`P_CAN_FORGET_HIDDEN_MOVE`). |
| **Nivel de dificultad elegible** | Se pregunta al empezar la partida (dentro del camión) y se puede cambiar cuando quieras en **OPTION → SELECT → DIFICULTAD**. |
| **Solo megas (megaevolución libre)** | Cualquier Pokémon con Megaevolución puede megaevolucionar **sin Piedra Activadora y sin la Megapiedra equipada**, y **sin el límite de una vez por combate**. Si lleva una Megapiedra concreta se respeta (así se elige entre Mega X y Mega Y). Los rivales también megaevolucionan libremente. |
| **Las 2 bicis** | Rydel te da la Bici Carrera **y** la Bici Acro juntas. Las dos caben en la mochila y, si usas una mientras montas la otra, cambias de bici sin bajarte. |
| **El primer Pokémon del equipo me sigue** | Seguidor estilo HGSS (`OW_FOLLOWERS_ENABLED`), con su propia Poké Ball. Se puede apagar en el menú del mod. |
| **Botón que explique el ataque en combate** | **L** sobre un movimiento abre su descripción (`B_MOVE_DESCRIPTION_BUTTON`). |
| **Botón que seleccione directamente las Poké Ball** | **R** lanza la última Poké Ball usada; **R + cruceta** cambia de bola sin abrir la mochila (`B_LAST_USED_BALL`). |
| **DexNav: rachas y caza de variocolor** | El buscador de Rubí Omega/Zafiro Alfa, en el menú de inicio. Busca una especie de la zona, acércate a hurtadillas y encadena capturas: con 50 de racha hay 5 tiradas extra de variocolor y con 100, diez. Se desbloquea con las Poké Ball del segundo pueblo. |
| **Combates con megaevolución** | Los combates señalados tienen un as con su Megapiedra y megaevoluciona él solo: 31 equipos entre líderes, Alto Mando, Campeón, Steven, Wally y los jefes de los Equipos Aqua y Magma. |
| **Repartir experiencia** | Todo el equipo gana experiencia, luche o no. Llevas el objeto clave REPARTIR EXP. desde el principio y se usa para encenderlo y apagarlo. |
| **Capturar desde el segundo pueblo** | El dependiente de la tienda de Pueblo Escaso te da 10 Poké Ball junto con la poción, así que puedes capturar sin esperar al viaje de vuelta al laboratorio. |
| **Encuentros naturales** | Cada zona tiene sus tipos: bichos y plantas en el bosque, Roca y Tierra en las cuevas, Fuego en el Camino Ardiente, Fantasma en el Monte Pírico, Agua al surfear y pescar... Dentro de cada zona, las especies se reparten por fuerza según el nivel de la zona. |
| **Rivales ya evolucionados** | Si el Pokémon de un entrenador tiene nivel de sobra para su evolución, sale ya evolucionado, y con los movimientos de su forma evolucionada. |
| **Evolucionar en pleno combate** | Tus Pokémon evolucionan en mitad del combate, nada más subir al nivel que toca, sin esperar a que termine. |
| **Nada fuera de su nivel** | Ninguna especie sale por debajo del nivel al que evoluciona ni por encima del tope de estadísticas base de ese nivel. Las evoluciones finales que no caben en ninguna ruta se consiguen evolucionando. |
| **Legendarios tras la Liga** | Los legendarios, míticos, Ultraentes y Pokémon paradoja están en las ranuras más raras de las zonas de nivel alto, pero **no aparecen hasta que se gana la Liga**. Antes de eso, esa ranura saca el Pokémon común de la zona. |
| **El juego en español** | Diálogos, menús, mensajes de combate, nombres y descripciones de movimientos, objetos, habilidades y tipos, entradas de Pokédex, nombres de zonas y clases de entrenador. Ver el apartado 6. |

### El DexNav

Se abre desde el menú de inicio en cuanto recoges las Poké Ball de Pueblo
Escaso. Funciona como en Rubí Omega/Zafiro Alfa:

- Lista las especies de la zona en la que estás, así que también sirve para
  saber qué sale en cada sitio.
- Al elegir una, aparece su rastro y hay que acercarse **a hurtadillas**:
  camina **sin soltar A**, que es lo que hace que el personaje ande despacio
  mientras la búsqueda está activa (en la Esmeralda la B ya es correr, así que
  el paso sigiloso de Rubí Omega/Zafiro Alfa va en A).
  - A **4 casillas o menos** no se puede correr ni ir en bici: el Pokémon huye.
  - A **2 casillas o menos** hay que ir despacio **obligatoriamente**; si das un
    paso normal, se escapa.
  - Surfeando es igual: mantén A para avanzar despacio.
  - Se pueden dar vueltas: lo único que cuenta es la distancia y los 15 segundos
    de margen (`DEXNAV_TIMEOUT`).
- Cada captura seguida de la misma especie **encadena**. La racha sube las
  probabilidades de variocolor: **+5 tiradas con 50 de racha y +10 con 100**.
  Cambiar de mapa reinicia la racha.
- Con el **nivel de búsqueda** de cada especie (que sube cada vez que la
  buscas) aparecen además movimientos huevo, habilidades ocultas y objetos
  equipados, como en el juego original.
- El **modo detector** también está activo: cada cierto número de pasos puede
  aparecer un Pokémon oculto en la hierba.

Aparte, **pescar lo mismo de forma seguida** sube la probabilidad de
variocolor (`I_FISHING_CHAIN`, estilo X/Y).

Ajustes en `include/config/dexnav.h`: duración de la búsqueda, distancia a la
que se escapan, racha máxima y las probabilidades por nivel de búsqueda.

### Evoluciones

**Los rivales salen evolucionados.** Antes de crear el equipo de un entrenador
se mira, Pokémon por Pokémon, si el nivel da para su evolución, y si da, sale
ya evolucionado: un Poochyena de nivel 32 es un Mightyena. Como el cambio se
hace antes de generarlo, los movimientos salen del aprendizaje de la forma
evolucionada, no de la antigua.

- Solo cuentan las **evoluciones por nivel**. Ni piedras, ni intercambios, ni
  amistad, ni las que llevan condiciones de género, hora o estadísticas
  (Combee, Tyrogue, Eevee...): esas se quedan como están.
- La cadena se recorre entera: un Larvitar de nivel 60 sale de Tyranitar.
- En **difícil cuenta el nivel ya subido**, que es el que va a tener de verdad.
  Un Zigzagoon de nivel 16 juega a nivel 20 y sale como Linoone.
- Quien lleva **Piedra eterna** no evoluciona: ese objeto está precisamente
  para eso, y los equipos del modo difícil lo usan a propósito en 14 Pokémon
  (Larvitar con Piedra eterna, Lileep...).

**Tus Pokémon evolucionan en pleno combate.** En cuanto uno sube al nivel de su
evolución, evoluciona ahí mismo: sale el mensaje, la animación y sigue
luchando con su nueva forma, estadísticas y habilidad. Detalles:

- Solo evoluciona **el que está en el campo**. Los que suben de nivel desde el
  banquillo (que con el reparto de experiencia son todos) evolucionan al
  terminar el combate, como siempre.
- Las evoluciones con condiciones se dejan para el final del combate, que es
  donde el juego sabe resolverlas. El caso claro es **Nincada**: su Shedinja
  necesita hueco en el equipo y una Poké Ball, así que esa evolución sigue
  haciéndose fuera del combate.
- La **Piedra eterna** sigue funcionando: si no quieres que evolucione, pónsela.
- No evoluciona si está transformado, megaevolucionado o dinamaxizado.
- Los movimientos que aprende al subir de nivel son ya los de la forma nueva,
  porque la evolución se resuelve antes de preguntar por el movimiento.

Se puede apagar cada cosa por separado en `include/config/mod.h`
(`MOD_TRAINER_AUTO_EVOLVE` y `MOD_BATTLE_EVOLUTION`).

### Cómo se reparten los Pokémon salvajes

Las tablas las genera `tools/mod/generate_wild_encounters.py` con tres reglas:

1. **Por zona.** Cada clase de sitio admite unos tipos: Bicho y Planta en el
   bosque, Roca, Tierra y Acero en las cuevas, Fuego en el volcán, Fantasma en
   el Monte Pírico, Agua solo al surfear y pescar.
2. **Por fuerza.** Dentro de la zona, las especies se ordenan por suma de
   estadísticas base y se reparten según el nivel de cada ranura.
3. **Tope por ranura.** Y por encima de todo, una especie solo entra en una
   ranura si:
   - ya existe a ese nivel: nadie aparece antes del nivel al que evoluciona
     (Beedrill no antes del 10, Metagross no antes del 45, Aegislash no antes
     del 47), y
   - no pasa del tope de estadísticas base de ese nivel: 300 en el nivel 1,
     400 en el 10, 470 en el 20, 530 en el 30, 600 en el 40 y sin tope a
     partir del 45. Los puntos salen de lo que pone la Esmeralda original en
     cada sitio (Zigzagoon de 240 en el nivel 2, Plusle de 405 en el 12,
     Golbat de 455 en el 26).

Con eso, de las 1070 especies hay unas 1000 que salen en estado salvaje en
algún sitio; las **64 restantes son evoluciones finales** (Dragonite, Tyranitar,
Garchomp, Slaking, Aegislash, Machamp...) que no caben en ninguna ruta sin
romper la curva, así que se consiguen evolucionando a su preevolución, que sí
sale. El script comprueba al final que no queda ninguna especie imposible de
conseguir y se niega a escribir las tablas si alguna se sale de su nivel.

Los legendarios, míticos, Ultraentes y paradoja no pasan por el tope porque ya
están bloqueados hasta ganar la Liga.

La prueba `MOD: ningún Pokémon salvaje se sale del nivel de su zona`
(`make check TESTS="MOD"`) vuelve a comprobar las dos reglas sobre las tablas
ya compiladas.

### Qué combates usan megaevolución

Cada uno de estos entrenadores lleva un as con su Megapiedra equipada, así que
megaevoluciona por su cuenta en mitad del combate:

| Combate | As |
|---|---|
| Marcial (difícil) | Medicham |
| Erico | Manectric |
| Candela | Camerupt (difícil: Houndoom) |
| Normán (difícil) | Kangaskhan |
| Alana | Altaria |
| Vito y Leti (difícil) | Gardevoir |
| Galán (difícil) | Gyarados |
| Sixto | Absol |
| Fátima | Banette (difícil: Gengar) |
| Nívea | Glalie |
| Dracón | Salamence |
| Plubio | Gyarados |
| Máximo | Metagross |
| Wally (Calle Victoria) | Gardevoir |
| Aquiles (Aqua) | Sharpedo |
| Magno (Magma) | Camerupt |

El primer gimnasio se queda sin mega a propósito, para no convertir el primer
combate del juego en una pelea contra un Pokémon de forma final. Y como el mod
permite megaevolucionar sin piedra, cualquier otro entrenador con un Pokémon
que tenga Mega también puede hacerlo; darle la piedra al as solo hace que esos
combates sean seguros y comprobables.

`tools/mod/add_mega_bosses.py` reparte las piedras. **Se ejecuta después** de
`add_hard_parties.py`, porque ese regenera los equipos de modo difícil.

### Cómo están repartidos los Pokémon

`tools/mod/generate_wild_encounters.py` reparte las 1070 especies con dos
criterios a la vez:

- **Natural**: cada clase de zona admite unos tipos (bosque, cueva, volcán,
  monte Fantasma, torre del cielo, central eléctrica, barco, desierto, agua...).
  Los Pokémon de tipo Agua solo salen surfeando y pescando.
- **Por nivel**: dentro de cada zona, las especies se ordenan por suma de
  estadísticas base y se reparten según el nivel medio de la zona, de modo que
  las rutas iniciales tienen Pokémon débiles y las zonas finales los fuertes.
  Las ranuras más raras de cada tabla se quedan con lo más fuerte.

Las ranuras raras de las zonas de nivel alto guardan los 124 legendarios,
míticos, Ultraentes y paradoja, que el juego no deja aparecer hasta ganar la
Liga. Ninguna especie se repite dentro de la misma tabla y las 1070 salen en
algún sitio.

### Qué hace exactamente cada nivel de dificultad

**FÁCIL**
- Los Pokémon rivales bajan un 10 % de nivel.
- IA básica.
- 150 % de experiencia.

**NORMAL** — la aventura original, sin cambios en los rivales.

**DIFÍCIL**
- Todos los entrenadores: +15 % de nivel +2, **sin pasar nunca del nivel marcado** de esa medalla. Su nivel está fijado de antemano: no depende de cómo lleves tú el equipo.
- IVs a 31, EVs repartidos (252 en su mejor ataque, 252 en Velocidad, 4 en PS) y Baya Zidra a quien no lleve objeto (desde nivel 20).
- IA competitiva: predicción de cambios y de movimientos, cambios inteligentes, omnisciencia, control de PP.
- Líderes, Alto Mando, Campeón y Steven: equipos de **seis** Pokémon hechos a mano, con movimientos, objetos, naturalezas y EVs elegidos (y megaevolución disponible).
- **Nivel marcado por medallas** (15/19/24/29/31/33/42/46/58): al llegar a ese nivel, tu equipo **deja de ganar experiencia** hasta que consigas la siguiente medalla. El mismo número es el techo de los entrenadores, así que cada líder se pelea al tope y tú llegas a él.
- Un Pokémon capturado por encima del nivel marcado (o traído de otra partida) **desobedece**.
- El jugador **no puede usar pociones, revivires ni curas de estado** dentro del combate (los objetos de subida de estadísticas sí).
- Los entrenadores vigilan en las cuatro direcciones con un alcance mínimo de 4 casillas, y los que en el juego original había que ir a hablarles ahora también te retan al verte.

El nivel se puede cambiar en cualquier momento: los efectos se aplican en el
siguiente combate.

---

## 1 bis. El juego en español

El texto sale de la [Pokeemerald Base Hispana](https://github.com/ivaantxo/Pokeemerald-Base-Hispana)
de ivaantxo, un proyecto hermano basado en pokeemerald-expansion que usa la
traducción oficial española del juego. De ahí se copia **solo texto**: ni una
línea de su código. Gracias a ese proyecto por el trabajo de traducción.

Qué está en español:

- Los diálogos y la historia completa (7334 bloques de texto).
- Los menús y mensajes del juego (1876 cadenas).
- Los mensajes de combate (657).
- Nombres y descripciones de 935 movimientos, 874 objetos, 311 habilidades y
  21 tipos.
- Nombre, categoría y entrada de Pokédex de las especies.
- Nombres de las zonas del mapa y clases de entrenador (LÍDER, JOVEN...).

Qué se queda en inglés:

- Lo añadido entre la versión de la fuente (expansion 1.15) y la de este mod
  (1.18.1): sobre todo movimientos, objetos y habilidades de las últimas
  generaciones.
- **490 textos que no caben en su ventana**, casi todos descripciones de
  objetos que la fuente escribió más largas de lo que admite la caja de la
  mochila (3 líneas de 102 px). Antes que mostrarlos cortados en pantalla, se
  dejan en inglés. Se pueden recuperar acortándolos: hay patrones muy
  repetidos (62 son megapiedras con la misma frase).
- 95 textos que llevan directivas del preprocesador dentro (`#if`) y 3 que
  usan códigos de control que esta versión no tiene.
- Los nombres propios de los entrenadores (ROXANNE, STEVEN...), que la fuente
  también deja en inglés.

**Que el texto quepa** es tan importante como traducirlo: la traducción de la
fuente está maquetada para ventanas de otro ancho, y 610 de sus textos se
salían de las de este proyecto. `tools/mod/check_es_text_fits.py` los mide con
las mismas tablas de fuente que usa el juego y replica los límites de
`test/text.c`; `tools/mod/fix_es_text_wrap.py` reparte en líneas los que caben
(122, sin cambiar ni una palabra) y devuelve al inglés los que no. Hoy el
medidor no encuentra ni uno que se salga:

```bash
python3 tools/mod/check_es_text_fits.py     # debe decir "total que no cabe: 0"
```

**Cómo funciona.** Los textos que se leen desde muchos sitios del código
(nombres, mensajes de combate) guardan los dos idiomas y se elige al compilar:

```c
.name = MOD_PICK(COMPOUND_STRING("Pound"), COMPOUND_STRING("Destructor")),
```

Así que el mismo código compila en los dos idiomas:

```bash
make -j$(nproc)              # español (por defecto)
make -j$(nproc) MODLANG=EN   # inglés
```

Cada idioma compila en su propio directorio (`build/emerald` y
`build/emerald-EN`), porque las banderas de idioma no se reflejan en las
fechas de los archivos y, si no, se mezclarían objetos de los dos idiomas en
la misma ROM.

La batería de pruebas de la expansion se compila **siempre en inglés**
(`include/config/test.h`), porque comprueba los mensajes de combate palabra
por palabra; así sigue sirviendo de red de seguridad aunque el juego esté en
español.

Para repetir o ampliar el trasplante:

```bash
git clone --depth 1 https://github.com/ivaantxo/Pokeemerald-Base-Hispana.git /tmp/pbh
python3 tools/mod/translate_es.py      --source /tmp/pbh   # diálogos y menús
python3 tools/mod/translate_es_data.py --source /tmp/pbh   # nombres y combate
make -j$(nproc)
```

Los dos aceptan `--dry-run`. Emparejan por nombre de símbolo, etiqueta de
script o constante, nunca por posición, así que funcionan aunque las versiones
no coincidan: lo que no encuentran lo dejan como está.

---

## 2. Cómo jugar

El repositorio contiene **código fuente**, no una ROM. Para jugar hay que
compilarlo (apartado 3) y abrir el `pokeemerald.gba` resultante en un emulador
de Game Boy Advance (mGBA, por ejemplo). La ROM generada no se sube al
repositorio a propósito: contiene material con copyright de Nintendo.

El juego está en español (ver el apartado 1 bis). Los textos propios del mod
están en `data/scripts/mod.inc`, `src/mod.c` y `src/mod_option_menu.c`.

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

La compilación rellena la ROM hasta los 32 MB que admite el GBA, pero el juego
solo usa unos 26. Ese relleno no molesta en PC y sí en los emuladores retro
(los núcleos tipo gpSP cargan la ROM entera en memoria), así que conviene
recortarlo antes de copiarla a una consolita:

```bash
python3 tools/mod/trim_rom.py pokeemerald.gba PokemonEsmeraldaDeluxe-ES.gba
```

El script comprueba el checksum de la cabecera y que sigan dentro las cadenas
`FLASH1M_V103` y `SIIRTC_V001`, que son las que los emuladores rastrean para
activar el guardado de 128 KB y el reloj. Los detalles de cada emulador están
en [EMULADOR.md](EMULADOR.md).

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
make check TESTS="MOD"              # las 14 pruebas propias del mod
make check                          # la batería completa (en inglés): 0 fallos
make check MODLANG=ES TESTS="Move"  # comprueba si el texto español cabe
python3 tools/mod/check_es_text_fits.py
python3 tools/mod/add_hard_parties.py --verify
```

En el modo español fallan a propósito las pruebas que comparan los mensajes de
combate palabra por palabra (están escritas en inglés) y dos que esperan que
ciertos nombres **no** quepan, porque en español son más cortos y sí caben.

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
| `tools/mod/add_mega_bosses.py` | Reparte las Megapiedras a los ases de los combates importantes |
| `tools/mod/translate_es.py` | Trasplante de diálogos y textos de interfaz al español |
| `tools/mod/translate_es_data.py` | Trasplante de nombres, Pokédex y mensajes de combate (con los dos idiomas) |
| `tools/mod/check_es_text_fits.py` | Mide si el texto español cabe en cada ventana |
| `tools/mod/fix_es_text_wrap.py` | Reparte en líneas el texto que no cabe (o lo devuelve al inglés) |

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
- En difícil, al llegar al nivel marcado **no se gana ni un punto de
  experiencia**: ni combatiendo, ni con el reparto, ni con caramelos. Si todo
  el equipo está en el tope, los combates dejan de dar nivel hasta la
  siguiente medalla. Es a propósito; los números están en
  `GetCurrentLevelCap()`, en `src/caps.c`.
- La guardería tampoco sube por encima del nivel marcado.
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
