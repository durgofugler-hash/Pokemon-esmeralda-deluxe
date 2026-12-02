const struct AbilityInfo gAbilitiesInfo[ABILITIES_COUNT] =
{
    [ABILITY_NONE] =
    {
        .name = _("-------"),
        .description = MOD_PICK(COMPOUND_STRING("No Ability."), COMPOUND_STRING("No special ability.")),
        .aiRating = 0,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_STENCH] =
    {
        .name = MOD_PICK(_("Stench"), _("Hedor")),
        .description = MOD_PICK(COMPOUND_STRING("Moves may cause flinching."), COMPOUND_STRING("Aleja a Pokémon salvajes.")),
        .aiRating = 1,
    },

    [ABILITY_DRIZZLE] =
    {
        .name = MOD_PICK(_("Drizzle"), _("Llovizna")),
        .description = MOD_PICK(COMPOUND_STRING("Summons rain in battle."), COMPOUND_STRING("Hace que llueva en combate.")),
        .aiRating = 9,
    },

    [ABILITY_SPEED_BOOST] =
    {
        .name = MOD_PICK(_("Speed Boost"), _("Impulso")),
        .description = MOD_PICK(COMPOUND_STRING("Speed raises every turn."), COMPOUND_STRING("Va subiendo la velocidad.")),
        .aiRating = 9,
    },

    [ABILITY_BATTLE_ARMOR] =
    {
        .name = MOD_PICK(_("Battle Armor"), _("Armadura batalla")),
        .description = MOD_PICK(COMPOUND_STRING("Blocks critical hits."), COMPOUND_STRING("Bloquea golpes críticos.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_STURDY] =
    {
        .name = MOD_PICK(_("Sturdy"), _("Robustez")),
        .description = MOD_PICK(COMPOUND_STRING("Negates 1-hit KO attacks."), COMPOUND_STRING("Anula golpes fulminantes.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_DAMP] =
    {
        .name = MOD_PICK(_("Damp"), _("Humedad")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents self-destruction."), COMPOUND_STRING("Evita la autodestrucción.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_LIMBER] =
    {
        .name = MOD_PICK(_("Limber"), _("Flexibilidad")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents paralysis."), COMPOUND_STRING("Evita la parálisis.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SAND_VEIL] =
    {
        .name = MOD_PICK(_("Sand Veil"), _("Velo arena")),
        .description = MOD_PICK(COMPOUND_STRING("Ups evasion in a sandstorm."), COMPOUND_STRING("Más evasión en Arena.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_STATIC] =
    {
        .name = MOD_PICK(_("Static"), _("Electr. estática")),
        .description = MOD_PICK(COMPOUND_STRING("May paralyze on contact."), COMPOUND_STRING("Paraliza al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_VOLT_ABSORB] =
    {
        .name = MOD_PICK(_("Volt Absorb"), _("Absorbe electr.")),
        .description = MOD_PICK(COMPOUND_STRING("Restores if hit by Electric."), COMPOUND_STRING("Cambia electricidad por PS.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_WATER_ABSORB] =
    {
        .name = MOD_PICK(_("Water Absorb"), _("Absorbe agua")),
        .description = MOD_PICK(COMPOUND_STRING("Restores HP if hit by Water."), COMPOUND_STRING("Convierte agua en PS.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_OBLIVIOUS] =
    {
        .name = MOD_PICK(_("Oblivious"), _("Despiste")),
        .description = COMPOUND_STRING(
        #if B_OBLIVIOUS_TAUNT >= GEN_6
            "Blocks Attract and Taunt."),
        #else
            "Prevents attraction."),
        #endif
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_CLOUD_NINE] =
    {
        .name = MOD_PICK(_("Cloud Nine"), _("Aclimatación")),
        .description = MOD_PICK(COMPOUND_STRING("Negates weather effects."), COMPOUND_STRING("Anula los efectos del clima.")),
        .aiRating = 5,
    },

    [ABILITY_COMPOUND_EYES] =
    {
        .name = MOD_PICK(_("Compound Eyes"), _("Ojo compuesto")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts accuracy."), COMPOUND_STRING("Aumenta la precisión.")),
        .aiRating = 7,
    },

    [ABILITY_INSOMNIA] =
    {
        .name = MOD_PICK(_("Insomnia"), _("Insomnio")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents sleep."), COMPOUND_STRING("Evita el quedarse dormido.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_COLOR_CHANGE] =
    {
        .name = MOD_PICK(_("Color Change"), _("Cambio color")),
        .description = MOD_PICK(COMPOUND_STRING("Changes type to foe's move."), COMPOUND_STRING("Cambia tipo al ataque rival.")),
        .aiRating = 2,
    },

    [ABILITY_IMMUNITY] =
    {
        .name = MOD_PICK(_("Immunity"), _("Inmunidad")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents poisoning."), COMPOUND_STRING("Evita el envenenamiento.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_FLASH_FIRE] =
    {
        .name = MOD_PICK(_("Flash Fire"), _("Absorbe fuego")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up Fire if hit by it."), COMPOUND_STRING("Se carga si recibe Fuego.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SHIELD_DUST] =
    {
        .name = MOD_PICK(_("Shield Dust"), _("Polvo escudo")),
        .description = MOD_PICK(COMPOUND_STRING("Blocks foes' added effects."), COMPOUND_STRING("Evita efectos secundarios.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_OWN_TEMPO] =
    {
        .name = MOD_PICK(_("Own Tempo"), _("Ritmo propio")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents confusion."), COMPOUND_STRING("Evita la confusión.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SUCTION_CUPS] =
    {
        .name = MOD_PICK(_("Suction Cups"), _("Ventosas")),
        .description = MOD_PICK(COMPOUND_STRING("Can't be forced to switch."), COMPOUND_STRING("Fija el cuerpo con firmeza.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_INTIMIDATE] =
    {
        .name = MOD_PICK(_("Intimidate"), _("Intimidación")),
        .description = MOD_PICK(COMPOUND_STRING("Lowers foes' Atk on entry."), COMPOUND_STRING("Baja el ataque del rival.")),
        .aiRating = 7,
    },

    [ABILITY_SHADOW_TAG] =
    {
        .name = MOD_PICK(_("Shadow Tag"), _("Sombra trampa")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents the foes' escape."), COMPOUND_STRING("Evita que el enemigo huya.")),
        .aiRating = 10,
    },

    [ABILITY_ROUGH_SKIN] =
    {
        .name = MOD_PICK(_("Rough Skin"), _("Piel tosca")),
        .description = MOD_PICK(COMPOUND_STRING("Damages foe on contact."), COMPOUND_STRING("Hiere al tacto.")),
        .aiRating = 6,
    },

    [ABILITY_WONDER_GUARD] =
    {
        .name = MOD_PICK(_("Wonder Guard"), _("Superguarda")),
        .description = MOD_PICK(COMPOUND_STRING("Only “supereffective” hits."), COMPOUND_STRING("Solo “super efectivo” le daña.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .breakable = TRUE,
    },

    [ABILITY_LEVITATE] =
    {
        .name = MOD_PICK(_("Levitate"), _("Levitación")),
        .description = MOD_PICK(COMPOUND_STRING("Not hit by Ground attacks."), COMPOUND_STRING("Inmune a Tierra.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_EFFECT_SPORE] =
    {
        .name = MOD_PICK(_("Effect Spore"), _("Efecto espora")),
        .description = MOD_PICK(COMPOUND_STRING("Contact may psn/slp/par."), COMPOUND_STRING("Deja esporas al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_SYNCHRONIZE] =
    {
        .name = MOD_PICK(_("Synchronize"), _("Sincronía")),
        .description = MOD_PICK(COMPOUND_STRING("Passes on brn/par/psn."), COMPOUND_STRING("Transmite cambios de estado.")),
        .aiRating = 4,
    },

    [ABILITY_CLEAR_BODY] =
    {
        .name = MOD_PICK(_("Clear Body"), _("Cuerpo puro")),
        .description = MOD_PICK(COMPOUND_STRING("Stats can't be lowered."), COMPOUND_STRING("Evita bajón de estadísticas.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_NATURAL_CURE] =
    {
        .name = MOD_PICK(_("Natural Cure"), _("Cura natural")),
        .description = MOD_PICK(COMPOUND_STRING("Heals status upon switch."), COMPOUND_STRING("Se cura al salir.")),
        .aiRating = 7,
    },

    [ABILITY_LIGHTNING_ROD] =
    {
        .name = MOD_PICK(_("Lightning Rod"), _("Pararrayos")),
        .description = COMPOUND_STRING(
        #if B_REDIRECT_ABILITY_IMMUNITY >= GEN_4
            "Draws Electr. to up Sp. Atk."),
        #else
            "Draws Electric moves."),
        #endif
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_SERENE_GRACE] =
    {
        .name = MOD_PICK(_("Serene Grace"), _("Dicha")),
        .description = MOD_PICK(COMPOUND_STRING("Promotes added effects."), COMPOUND_STRING("Añade efectos secundarios.")),
        .aiRating = 8,
    },

    [ABILITY_SWIFT_SWIM] =
    {
        .name = MOD_PICK(_("Swift Swim"), _("Nado rápido")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Speed in rain."), COMPOUND_STRING("Con lluvia, sube velocidad.")),
        .aiRating = 6,
    },

    [ABILITY_CHLOROPHYLL] =
    {
        .name = MOD_PICK(_("Chlorophyll"), _("Clorofila")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Speed in sunlight."), COMPOUND_STRING("Con Sol, sube la velocidad.")),
        .aiRating = 6,
    },

    [ABILITY_ILLUMINATE] =
    {
        .name = MOD_PICK(_("Illuminate"), _("Iluminación")),
        .description =
        #if B_ILLUMINATE_EFFECT >= GEN_9
            COMPOUND_STRING("Accuracy can't be lowered."),
        #else
            COMPOUND_STRING("Encounter rate increases."),
        #endif
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_TRACE] =
    {
        .name = MOD_PICK(_("Trace"), _("Rastro")),
        .description = MOD_PICK(COMPOUND_STRING("Copies a foe's Ability."), COMPOUND_STRING("Copia habilidad especial.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE, //B_UPDATED_ABILITY_DATA >= GEN_4
    },

    [ABILITY_HUGE_POWER] =
    {
        .name = MOD_PICK(_("Huge Power"), _("Potencia")),
        .description = MOD_PICK(COMPOUND_STRING("Doubles Attack."), COMPOUND_STRING("Aumenta el ataque.")),
        .aiRating = 10,
    },

    [ABILITY_POISON_POINT] =
    {
        .name = MOD_PICK(_("Poison Point"), _("Punto tóxico")),
        .description = MOD_PICK(COMPOUND_STRING("May poison foe on contact."), COMPOUND_STRING("Envenena al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_INNER_FOCUS] =
    {
        .name = MOD_PICK(_("Inner Focus"), _("Foco interno")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents flinching."), COMPOUND_STRING("Evita el retroceso.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_MAGMA_ARMOR] =
    {
        .name = MOD_PICK(_("Magma Armor"), _("Escudo magma")),
        .description = COMPOUND_STRING(
        #if B_USE_FROSTBITE
            "Prevents frostbite."),
        #else
            "Prevents freezing."),
        #endif
        .aiRating = 1,
        .breakable = TRUE,
    },

    [ABILITY_WATER_VEIL] =
    {
        .name = MOD_PICK(_("Water Veil"), _("Velo agua")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents burns."), COMPOUND_STRING("Evita las quemaduras.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_MAGNET_PULL] =
    {
        .name = MOD_PICK(_("Magnet Pull"), _("Imán")),
        .description = MOD_PICK(COMPOUND_STRING("Traps Steel-type foes."), COMPOUND_STRING("Atrapa Pokémon de Acero.")),
        .aiRating = 9,
    },

    [ABILITY_SOUNDPROOF] =
    {
        .name = MOD_PICK(_("Soundproof"), _("Insonorizar")),
        .description = MOD_PICK(COMPOUND_STRING("Avoids sound-based moves."), COMPOUND_STRING("Evita ataques de sonido.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_RAIN_DISH] =
    {
        .name = MOD_PICK(_("Rain Dish"), _("Cura lluvia")),
        .description = MOD_PICK(COMPOUND_STRING("Slight HP recovery in rain."), COMPOUND_STRING("Sube PS cuando llueve.")),
        .aiRating = 3,
    },

    [ABILITY_SAND_STREAM] =
    {
        .name = MOD_PICK(_("Sand Stream"), _("Chorro arena")),
        .description = MOD_PICK(COMPOUND_STRING("Summons a sandstorm."), COMPOUND_STRING("Crea Tormenta de Arena.")),
        .aiRating = 9,
    },

    [ABILITY_PRESSURE] =
    {
        .name = MOD_PICK(_("Pressure"), _("Presión")),
        .description = MOD_PICK(COMPOUND_STRING("Raises foe's PP usage."), COMPOUND_STRING("Baja los PP del enemigo.")),
        .aiRating = 5,
    },

    [ABILITY_THICK_FAT] =
    {
        .name = MOD_PICK(_("Thick Fat"), _("Sebo")),
        .description = MOD_PICK(COMPOUND_STRING("Halves Fire and Ice damage."), COMPOUND_STRING("Protege del frío y calor.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_EARLY_BIRD] =
    {
        .name = MOD_PICK(_("Early Bird"), _("Madrugar")),
        .description = MOD_PICK(COMPOUND_STRING("Awakens twice as fast."), COMPOUND_STRING("Despierta rápido.")),
        .aiRating = 4,
    },

    [ABILITY_FLAME_BODY] =
    {
        .name = MOD_PICK(_("Flame Body"), _("Cuerpo llama")),
        .description = MOD_PICK(COMPOUND_STRING("May burn foe on contact."), COMPOUND_STRING("Quema al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_RUN_AWAY] =
    {
        .name = MOD_PICK(_("Run Away"), _("Fuga")),
        .description = MOD_PICK(COMPOUND_STRING("Enables a sure getaway."), COMPOUND_STRING("Facilita la huida.")),
        .aiRating = 0,
    },

    [ABILITY_KEEN_EYE] =
    {
        .name = MOD_PICK(_("Keen Eye"), _("Vista lince")),
        .description = MOD_PICK(COMPOUND_STRING("Accuracy can't be lowered."), COMPOUND_STRING("Evita que baje precisión.")),
        .aiRating = 1,
        .breakable = TRUE,
    },

    [ABILITY_HYPER_CUTTER] =
    {
        .name = MOD_PICK(_("Hyper Cutter"), _("Corte fuerte")),
        .description = MOD_PICK(COMPOUND_STRING("Attack can't be lowered."), COMPOUND_STRING("Evita que baje el ataque.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_PICKUP] =
    {
        .name = MOD_PICK(_("Pickup"), _("Recogida")),
        .description = MOD_PICK(COMPOUND_STRING("May pick up items."), COMPOUND_STRING("Puede tomar objetos.")),
        .aiRating = 1,
    },

    [ABILITY_TRUANT] =
    {
        .name = MOD_PICK(_("Truant"), _("Ausente")),
        .description = MOD_PICK(COMPOUND_STRING("Moves only every two turns."), COMPOUND_STRING("Interviene cada 2 turnos.")),
        .aiRating = -2,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_HUSTLE] =
    {
        .name = MOD_PICK(_("Hustle"), _("Entusiasmo")),
        .description = MOD_PICK(COMPOUND_STRING("Trades accuracy for power."), COMPOUND_STRING("Cambia precisión por ataque.")),
        .aiRating = 7,
    },

    [ABILITY_CUTE_CHARM] =
    {
        .name = MOD_PICK(_("Cute Charm"), _("Gran encanto")),
        .description = MOD_PICK(COMPOUND_STRING("May infatuate on contact."), COMPOUND_STRING("Emboba al mínimo contacto.")),
        .aiRating = 2,
    },

    [ABILITY_PLUS] =
    {
        .name = MOD_PICK(_("Plus"), _("Más")),
        .description =
        #if B_PLUS_MINUS_INTERACTION >= GEN_5
            COMPOUND_STRING("Ups Sp. Atk with Minus."),
        #else
            COMPOUND_STRING("Plus or Minus ups Sp. Atk."),
        #endif
        .aiRating = 0,
    },

    [ABILITY_MINUS] =
    {
        .name = MOD_PICK(_("Minus"), _("Menos")),
        .description =
        #if B_PLUS_MINUS_INTERACTION >= GEN_5
            COMPOUND_STRING("Ups Sp. Atk with Plus."),
        #else
            COMPOUND_STRING("Plus or Minus ups Sp. Atk."),
        #endif
        .aiRating = 0,
    },

    [ABILITY_FORECAST] =
    {
        .name = MOD_PICK(_("Forecast"), _("Predicción")),
        .description = MOD_PICK(COMPOUND_STRING("Changes with the weather."), COMPOUND_STRING("Cambia con el clima.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeTraced = B_UPDATED_ABILITY_DATA >= GEN_4,
        .failsOnImposter = B_UPDATED_ABILITY_DATA >= GEN_5,
    },

    [ABILITY_STICKY_HOLD] =
    {
        .name = MOD_PICK(_("Sticky Hold"), _("Viscosidad")),
        .description = MOD_PICK(COMPOUND_STRING("Held item can't be removed."), COMPOUND_STRING("Evita el robo de objetos.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SHED_SKIN] =
    {
        .name = MOD_PICK(_("Shed Skin"), _("Mudar")),
        .description = MOD_PICK(COMPOUND_STRING("May heal status problems."), COMPOUND_STRING("Se cura mudando la piel.")),
        .aiRating = 7,
    },

    [ABILITY_GUTS] =
    {
        .name = MOD_PICK(_("Guts"), _("Agallas")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Attack if statused."), COMPOUND_STRING("Sube el ataque si sufre.")),
        .aiRating = 6,
    },

    [ABILITY_MARVEL_SCALE] =
    {
        .name = MOD_PICK(_("Marvel Scale"), _("Escama especial")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Defense if statused."), COMPOUND_STRING("Sube la defensa si sufre.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_LIQUID_OOZE] =
    {
        .name = MOD_PICK(_("Liquid Ooze"), _("Lodo líquido")),
        .description = MOD_PICK(COMPOUND_STRING("Damages HP-draining foes."), COMPOUND_STRING("En vez de ser drenado, daña.")),
        .aiRating = 3,
    },

    [ABILITY_OVERGROW] =
    {
        .name = MOD_PICK(_("Overgrow"), _("Espesura")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Grass moves at low HP."), COMPOUND_STRING("Sube ataques tipo Planta.")),
        .aiRating = 5,
    },

    [ABILITY_BLAZE] =
    {
        .name = MOD_PICK(_("Blaze"), _("Mar llamas")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Fire moves at low HP."), COMPOUND_STRING("Sube ataques tipo Fuego.")),
        .aiRating = 5,
    },

    [ABILITY_TORRENT] =
    {
        .name = MOD_PICK(_("Torrent"), _("Torrente")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Water moves at low HP."), COMPOUND_STRING("Sube ataques tipo Agua.")),
        .aiRating = 5,
    },

    [ABILITY_SWARM] =
    {
        .name = MOD_PICK(_("Swarm"), _("Enjambre")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Bug moves at low HP."), COMPOUND_STRING("Sube ataques tipo Bicho.")),
        .aiRating = 5,
    },

    [ABILITY_ROCK_HEAD] =
    {
        .name = MOD_PICK(_("Rock Head"), _("Cabeza roca")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents recoil damage."), COMPOUND_STRING("Evita volver a ser golpeado.")),
        .aiRating = 5,
    },

    [ABILITY_DROUGHT] =
    {
        .name = MOD_PICK(_("Drought"), _("Sequía")),
        .description = MOD_PICK(COMPOUND_STRING("Summons sunlight in battle."), COMPOUND_STRING("Toma luz solar en batalla.")),
        .aiRating = 9,
    },

    [ABILITY_ARENA_TRAP] =
    {
        .name = MOD_PICK(_("Arena Trap"), _("Trampa arena")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents foes from fleeing."), COMPOUND_STRING("Evita la huida.")),
        .aiRating = 9,
    },

    [ABILITY_VITAL_SPIRIT] =
    {
        .name = MOD_PICK(_("Vital Spirit"), _("Espíritu vital")),
        .description = MOD_PICK(COMPOUND_STRING("Prevents sleep."), COMPOUND_STRING("Evita quedarse dormido.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_WHITE_SMOKE] =
    {
        .name = MOD_PICK(_("White Smoke"), _("Humo blanco")),
        .description = MOD_PICK(COMPOUND_STRING("Stats can't be lowered."), COMPOUND_STRING("Evita que baje la habilidad.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_PURE_POWER] =
    {
        .name = MOD_PICK(_("Pure Power"), _("Energía pura")),
        .description = MOD_PICK(COMPOUND_STRING("Doubles Attack."), COMPOUND_STRING("Aumenta el ataque.")),
        .aiRating = 10,
    },

    [ABILITY_SHELL_ARMOR] =
    {
        .name = MOD_PICK(_("Shell Armor"), _("Caparazón")),
        .description = MOD_PICK(COMPOUND_STRING("Blocks critical hits."), COMPOUND_STRING("Bloquea golpes críticos.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_AIR_LOCK] =
    {
        .name = MOD_PICK(_("Air Lock"), _("Bucle aire")),
        .description = MOD_PICK(COMPOUND_STRING("Negates weather effects."), COMPOUND_STRING("Anula los efectos del clima.")),
        .aiRating = 5,
    },

    [ABILITY_TANGLED_FEET] =
    {
        .name = MOD_PICK(_("Tangled Feet"), _("Tumbos")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts evasion if confused."), COMPOUND_STRING("Sube evasión si está confundido.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_MOTOR_DRIVE] =
    {
        .name = MOD_PICK(_("Motor Drive"), _("Electromotor")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Speed if hit by Electr."), COMPOUND_STRING("Sube velocidad si recibe Electricidad.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_RIVALRY] =
    {
        .name = MOD_PICK(_("Rivalry"), _("Rivalidad")),
        .description = MOD_PICK(COMPOUND_STRING("Strong vs. opposite gender."), COMPOUND_STRING("Sube ataque de mismo sexo.")),
        .aiRating = 1,
    },

    [ABILITY_STEADFAST] =
    {
        .name = MOD_PICK(_("Steadfast"), _("Impasible")),
        .description = MOD_PICK(COMPOUND_STRING("Flinching raises Speed."), COMPOUND_STRING("Retroceder sube velocidad.")),
        .aiRating = 2,
    },

    [ABILITY_SNOW_CLOAK] =
    {
        .name = MOD_PICK(_("Snow Cloak"), _("Manto níveo")),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Boosts evasion in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Boosts evasion in snow."),
        #else
            "Ups evasion in hail or snow."),
        #endif
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_GLUTTONY] =
    {
        .name = MOD_PICK(_("Gluttony"), _("Gula")),
        .description = MOD_PICK(COMPOUND_STRING("Eats Berries at half HP."), COMPOUND_STRING("Come bayas antes.")),
        .aiRating = 3,
    },

    [ABILITY_ANGER_POINT] =
    {
        .name = MOD_PICK(_("Anger Point"), _("Irascible")),
        .description = MOD_PICK(COMPOUND_STRING("Maxes Attack when crit."), COMPOUND_STRING("Golpe crítico sube ataque.")),
        .aiRating = 4,
    },

    [ABILITY_UNBURDEN] =
    {
        .name = MOD_PICK(_("Unburden"), _("Liviano")),
        .description = MOD_PICK(COMPOUND_STRING("Item loss boosts Speed."), COMPOUND_STRING("Sube velocidad si usa objeto.")),
        .aiRating = 7,
    },

    [ABILITY_HEATPROOF] =
    {
        .name = MOD_PICK(_("Heatproof"), _("Ignífugo")),
        .description = MOD_PICK(COMPOUND_STRING("Halves Fire-type damage."), COMPOUND_STRING("Resiste calor y quemaduras.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SIMPLE] =
    {
        .name = _("Simple"),
        .description = MOD_PICK(COMPOUND_STRING("Doubles stat changes."), COMPOUND_STRING("Duplica cambios de estadísticas.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_DRY_SKIN] =
    {
        .name = MOD_PICK(_("Dry Skin"), _("Piel seca")),
        .description = MOD_PICK(COMPOUND_STRING("Heat hurts, Water restores."), COMPOUND_STRING("Pierde PS si hace calor.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_DOWNLOAD] =
    {
        .name = MOD_PICK(_("Download"), _("Descarga")),
        .description = MOD_PICK(COMPOUND_STRING("Ups offense based on foe."), COMPOUND_STRING("Ajusta ataque favorablemente.")),
        .aiRating = 7,
    },

    [ABILITY_IRON_FIST] =
    {
        .name = MOD_PICK(_("Iron Fist"), _("Puño férreo")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up punching moves."), COMPOUND_STRING("Potencia puñetazos.")),
        .aiRating = 6,
    },

    [ABILITY_POISON_HEAL] =
    {
        .name = MOD_PICK(_("Poison Heal"), _("Antídoto")),
        .description = MOD_PICK(COMPOUND_STRING("Restores HP if poisoned."), COMPOUND_STRING("Recupera PS con veneno.")),
        .aiRating = 8,
    },

    [ABILITY_ADAPTABILITY] =
    {
        .name = MOD_PICK(_("Adaptability"), _("Adaptable")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up same-type moves."), COMPOUND_STRING("Potencia ataques de mismo tipo.")),
        .aiRating = 8,
    },

    [ABILITY_SKILL_LINK] =
    {
        .name = MOD_PICK(_("Skill Link"), _("Encadenado")),
        .description = MOD_PICK(COMPOUND_STRING("Maxes multistrike hits."), COMPOUND_STRING("Múltiples golpes aciertan todos.")),
        .aiRating = 7,
    },

    [ABILITY_HYDRATION] =
    {
        .name = MOD_PICK(_("Hydration"), _("Hidratación")),
        .description = MOD_PICK(COMPOUND_STRING("Cures status in rain."), COMPOUND_STRING("Cura estado si llueve.")),
        .aiRating = 4,
    },

    [ABILITY_SOLAR_POWER] =
    {
        .name = MOD_PICK(_("Solar Power"), _("Poder solar")),
        .description = MOD_PICK(COMPOUND_STRING("Sunlight boosts, but hurts."), COMPOUND_STRING("Sube el ataque con Sol.")),
        .aiRating = 3,
    },

    [ABILITY_QUICK_FEET] =
    {
        .name = MOD_PICK(_("Quick Feet"), _("Pies rápidos")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Speed if statused."), COMPOUND_STRING("Sube velocidad con estado.")),
        .aiRating = 5,
    },

    [ABILITY_NORMALIZE] =
    {
        .name = MOD_PICK(_("Normalize"), _("Normalidad")),
        .description = MOD_PICK(COMPOUND_STRING("Moves become Normal-type."), COMPOUND_STRING("Ataques son tipo Normal.")),
        .aiRating = -1,
    },

    [ABILITY_SNIPER] =
    {
        .name = MOD_PICK(_("Sniper"), _("Francotirador")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up critical hits."), COMPOUND_STRING("Potencia críticos.")),
        .aiRating = 3,
    },

    [ABILITY_MAGIC_GUARD] =
    {
        .name = MOD_PICK(_("Magic Guard"), _("Muro mágico")),
        .description = MOD_PICK(COMPOUND_STRING("Only damaged by attacks."), COMPOUND_STRING("Solo se daña por ataques.")),
        .aiRating = 9,
    },

    [ABILITY_NO_GUARD] =
    {
        .name = MOD_PICK(_("No Guard"), _("Indefenso")),
        .description = MOD_PICK(COMPOUND_STRING("Ensures all attacks land."), COMPOUND_STRING("Todos los ataques aciertan.")),
        .aiRating = 8,
    },

    [ABILITY_STALL] =
    {
        .name = MOD_PICK(_("Stall"), _("Rezagado")),
        .description = MOD_PICK(COMPOUND_STRING("Always last to use moves."), COMPOUND_STRING("Ejecuta ataques el último.")),
        .aiRating = -1,
    },

    [ABILITY_TECHNICIAN] =
    {
        .name = MOD_PICK(_("Technician"), _("Experto")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up weak moves."), COMPOUND_STRING("Potencia ataques débiles.")),
        .aiRating = 8,
    },

    [ABILITY_LEAF_GUARD] =
    {
        .name = MOD_PICK(_("Leaf Guard"), _("Defensa hoja")),
        .description = MOD_PICK(COMPOUND_STRING("Blocks status in sunlight."), COMPOUND_STRING("Evita estados con Sol.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_KLUTZ] =
    {
        .name = MOD_PICK(_("Klutz"), _("Zoquete")),
        .description = MOD_PICK(COMPOUND_STRING("Can't use held items."), COMPOUND_STRING("No puede usar objetos.")),
        .aiRating = -1,
    },

    [ABILITY_MOLD_BREAKER] =
    {
        .name = MOD_PICK(_("Mold Breaker"), _("Rompemoldes")),
        .description = MOD_PICK(COMPOUND_STRING("Moves ignore Abilities."), COMPOUND_STRING("Suprime habilidad rival.")),
        .aiRating = 7,
    },

    [ABILITY_SUPER_LUCK] =
    {
        .name = MOD_PICK(_("Super Luck"), _("Afortunado")),
        .description = MOD_PICK(COMPOUND_STRING("Raises critical-hit ratio."), COMPOUND_STRING("Los críticos aciertan más.")),
        .aiRating = 3,
    },

    [ABILITY_AFTERMATH] =
    {
        .name = MOD_PICK(_("Aftermath"), _("Detonación")),
        .description = MOD_PICK(COMPOUND_STRING("Fainting damages the foe."), COMPOUND_STRING("Ser vencido daña al rival.")),
        .aiRating = 5,
    },

    [ABILITY_ANTICIPATION] =
    {
        .name = MOD_PICK(_("Anticipation"), _("Anticipación")),
        .description = MOD_PICK(COMPOUND_STRING("Senses dangerous moves."), COMPOUND_STRING("Prevé ataques peligrosos.")),
        .aiRating = 2,
    },

    [ABILITY_FOREWARN] =
    {
        .name = MOD_PICK(_("Forewarn"), _("Alerta")),
        .description = MOD_PICK(COMPOUND_STRING("Determines a foe's move."), COMPOUND_STRING("Dice ataque rival fuerte.")),
        .aiRating = 2,
    },

    [ABILITY_UNAWARE] =
    {
        .name = MOD_PICK(_("Unaware"), _("Ignorante")),
        .description = MOD_PICK(COMPOUND_STRING("Ignores foes' stat changes."), COMPOUND_STRING("Ignora cambios de estado.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_TINTED_LENS] =
    {
        .name = MOD_PICK(_("Tinted Lens"), _("Cromolente")),
        .description = MOD_PICK(COMPOUND_STRING("Ups “not very effective”."), COMPOUND_STRING("Potencia ataques no eficaces.")),
        .aiRating = 7,
    },

    [ABILITY_FILTER] =
    {
        .name = MOD_PICK(_("Filter"), _("Filtro")),
        .description = MOD_PICK(COMPOUND_STRING("Weakens “supereffective”."), COMPOUND_STRING("Reduce supereficaces.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SLOW_START] =
    {
        .name = MOD_PICK(_("Slow Start"), _("Inicio lento")),
        .description = MOD_PICK(COMPOUND_STRING("Takes 5 turns to get going."), COMPOUND_STRING("Tarda poco en prepararse.")),
        .aiRating = -2,
    },

    [ABILITY_SCRAPPY] =
    {
        .name = MOD_PICK(_("Scrappy"), _("Intrépido")),
        .description = MOD_PICK(COMPOUND_STRING("Normal & Fight. hit Ghosts."), COMPOUND_STRING("Golpea a Fantasmas.")),
        .aiRating = 6,
    },

    [ABILITY_STORM_DRAIN] =
    {
        .name = MOD_PICK(_("Storm Drain"), _("Colector")),
        .description = COMPOUND_STRING(
        #if B_REDIRECT_ABILITY_IMMUNITY >= GEN_4
            "Draws Water to up Sp. Atk."),
        #else
            "Draws Water-type moves."),
        #endif
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_ICE_BODY] =
    {
        .name = MOD_PICK(_("Ice Body"), _("Gélido")),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Slight HP recovery in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Slight HP recovery in snow."),
        #else
            "HP recovery in hail or snow."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_SOLID_ROCK] =
    {
        .name = MOD_PICK(_("Solid Rock"), _("Roca sólida")),
        .description = MOD_PICK(COMPOUND_STRING("Weakens “supereffective”."), COMPOUND_STRING("Debilita supereficaces.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SNOW_WARNING] =
    {
        .name = MOD_PICK(_("Snow Warning"), _("Nevada")),
    #if B_SNOW_WARNING >= GEN_9
        .description = MOD_PICK(COMPOUND_STRING("Summons snow in battle."), COMPOUND_STRING("Trae Nieve al combate")),
    #else
        .description = COMPOUND_STRING("Summons hail in battle."),
    #endif
        .aiRating = 8,
    },

    [ABILITY_HONEY_GATHER] =
    {
        .name = MOD_PICK(_("Honey Gather"), _("Recogemiel")),
        .description = MOD_PICK(COMPOUND_STRING("May gather Honey."), COMPOUND_STRING("Puede encontrar miel.")),
        .aiRating = 0,
    },

    [ABILITY_FRISK] =
    {
        .name = MOD_PICK(_("Frisk"), _("Cacheo")),
        .description = MOD_PICK(COMPOUND_STRING("Checks a foe's held item."), COMPOUND_STRING("Puede ver el objeto rival.")),
        .aiRating = 3,
    },

    [ABILITY_RECKLESS] =
    {
        .name = MOD_PICK(_("Reckless"), _("Audaz")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up recoil moves."), COMPOUND_STRING("Potencia ataques de retroceso.")),
        .aiRating = 6,
    },

    [ABILITY_MULTITYPE] =
    {
        .name = MOD_PICK(_("Multitype"), _("Multitipo")),
        .description = MOD_PICK(COMPOUND_STRING("Matches Plate or Z-Crystal."), COMPOUND_STRING("Cambio tipo según tabla.")),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = B_UPDATED_ABILITY_DATA >= GEN_5,
    },

    [ABILITY_FLOWER_GIFT] =
    {
        .name = MOD_PICK(_("Flower Gift"), _("Don floral")),
        .description = MOD_PICK(COMPOUND_STRING("Sun ups allies' Atk & Sp.Def."), COMPOUND_STRING("Se transforma con Sol.")),
        .aiRating = 4,
        .cantBeCopied = TRUE,
        .cantBeTraced = B_UPDATED_ABILITY_DATA >= GEN_5,
        .breakable = TRUE,
    },

    [ABILITY_BAD_DREAMS] =
    {
        .name = MOD_PICK(_("Bad Dreams"), _("Mal sueño")),
        .description = MOD_PICK(COMPOUND_STRING("Damages sleeping foes."), COMPOUND_STRING("Daña al rival dormido.")),
        .aiRating = 4,
    },

    [ABILITY_PICKPOCKET] =
    {
        .name = MOD_PICK(_("Pickpocket"), _("Hurto")),
        .description = MOD_PICK(COMPOUND_STRING("Steals foe's item if hit."), COMPOUND_STRING("Roba el objeto al rival.")),
        .aiRating = 3,
    },

    [ABILITY_SHEER_FORCE] =
    {
        .name = MOD_PICK(_("Sheer Force"), _("Potencia bruta")),
        .description = MOD_PICK(COMPOUND_STRING("Trades effects for power."), COMPOUND_STRING("Cambia efecto por potencia.")),
        .aiRating = 8,
    },

    [ABILITY_CONTRARY] =
    {
        .name = MOD_PICK(_("Contrary"), _("Respondón")),
        .description = MOD_PICK(COMPOUND_STRING("Reverses stat changes."), COMPOUND_STRING("Invierte cambios en estadísticas.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_UNNERVE] =
    {
        .name = MOD_PICK(_("Unnerve"), _("Nerviosismo")),
        .description = MOD_PICK(COMPOUND_STRING("Foes can't eat Berries."), COMPOUND_STRING("Rival no puede comer baya.")),
        .aiRating = 3,
    },

    [ABILITY_DEFIANT] =
    {
        .name = MOD_PICK(_("Defiant"), _("Competitivo")),
        .description = MOD_PICK(COMPOUND_STRING("Stat-lowering ups Attack."), COMPOUND_STRING("Bajón de estadísticas sube ataque.")),
        .aiRating = 5,
    },

    [ABILITY_DEFEATIST] =
    {
        .name = MOD_PICK(_("Defeatist"), _("Flaqueza")),
        .description = MOD_PICK(COMPOUND_STRING("Halves offenses at half HP."), COMPOUND_STRING("Se rinde con mitad de PS.")),
        .aiRating = -1,
    },

    [ABILITY_CURSED_BODY] =
    {
        .name = MOD_PICK(_("Cursed Body"), _("Cuerpo maldito")),
        .description = MOD_PICK(COMPOUND_STRING("Contact may disable move."), COMPOUND_STRING("Anula ataques al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_HEALER] =
    {
        .name = MOD_PICK(_("Healer"), _("Alma cura")),
        .description = MOD_PICK(COMPOUND_STRING("May cure ally's status."), COMPOUND_STRING("Cura estado del aliado.")),
        .aiRating = 0,
    },

    [ABILITY_FRIEND_GUARD] =
    {
        .name = MOD_PICK(_("Friend Guard"), _("Compiescolta")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces damage to allies."), COMPOUND_STRING("Reduce el daño a aliados.")),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_WEAK_ARMOR] =
    {
        .name = MOD_PICK(_("Weak Armor"), _("Armadura frágil")),
        .description = MOD_PICK(COMPOUND_STRING("Hits change Def and Speed."), COMPOUND_STRING("Sube velocidad si sufre daño físico.")),
        .aiRating = 2,
    },

    [ABILITY_HEAVY_METAL] =
    {
        .name = MOD_PICK(_("Heavy Metal"), _("Metal pesado")),
        .description = MOD_PICK(COMPOUND_STRING("Doubles weight."), COMPOUND_STRING("Duplica su peso.")),
        .aiRating = -1,
        .breakable = TRUE,
    },

    [ABILITY_LIGHT_METAL] =
    {
        .name = MOD_PICK(_("Light Metal"), _("Metal liviano")),
        .description = MOD_PICK(COMPOUND_STRING("Halves weight."), COMPOUND_STRING("Reduce a la mitad su peso.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_MULTISCALE] =
    {
        .name = MOD_PICK(_("Multiscale"), _("Multiescamas")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces damage at full HP."), COMPOUND_STRING("Reduce daño si PS 100%.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_TOXIC_BOOST] =
    {
        .name = MOD_PICK(_("Toxic Boost"), _("Ímpetu tóxico")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Attack if poisoned."), COMPOUND_STRING("Sube ataque si es envenenado.")),
        .aiRating = 6,
    },

    [ABILITY_FLARE_BOOST] =
    {
        .name = MOD_PICK(_("Flare Boost"), _("Ímpetu ardiente")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Sp. Atk if burned."), COMPOUND_STRING("Sube ataque si está quemado.")),
        .aiRating = 5,
    },

    [ABILITY_HARVEST] =
    {
        .name = MOD_PICK(_("Harvest"), _("Cosecha")),
        .description = MOD_PICK(COMPOUND_STRING("May create another Berry."), COMPOUND_STRING("Puede reutilizar bayas.")),
        .aiRating = 5,
    },

    [ABILITY_TELEPATHY] =
    {
        .name = MOD_PICK(_("Telepathy"), _("Telepatía")),
        .description = MOD_PICK(COMPOUND_STRING("Dodges ally's attacks."), COMPOUND_STRING("Elude los ataques aliados.")),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_MOODY] =
    {
        .name = MOD_PICK(_("Moody"), _("Veleta")),
        .description = MOD_PICK(COMPOUND_STRING("Stats change every turn."), COMPOUND_STRING("Sube estadística al azar.")),
        .aiRating = 10,
    },

    [ABILITY_OVERCOAT] =
    {
        .name = MOD_PICK(_("Overcoat"), _("Funda")),
        .description = COMPOUND_STRING(
        #if B_POWDER_OVERCOAT >= GEN_6
            "Blocks weather and powder."),
        #else
            "Prevents weather damage."),
        #endif
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_POISON_TOUCH] =
    {
        .name = MOD_PICK(_("Poison Touch"), _("Toque tóxico")),
        .description = MOD_PICK(COMPOUND_STRING("Contact moves may poison."), COMPOUND_STRING("Envenena al contacto.")),
        .aiRating = 4,
    },

    [ABILITY_REGENERATOR] =
    {
        .name = MOD_PICK(_("Regenerator"), _("Regeneración")),
        .description = MOD_PICK(COMPOUND_STRING("Restores HP upon switch."), COMPOUND_STRING("Cura al cambio.")),
        .aiRating = 8,
    },

    [ABILITY_BIG_PECKS] =
    {
        .name = MOD_PICK(_("Big Pecks"), _("Sacapecho")),
        .description = MOD_PICK(COMPOUND_STRING("Defense can't be lowered."), COMPOUND_STRING("Impide bajón de defensa.")),
        .aiRating = 1,
        .breakable = TRUE,
    },

    [ABILITY_SAND_RUSH] =
    {
        .name = MOD_PICK(_("Sand Rush"), _("Ímpetu arena")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Speed in a sandstorm."), COMPOUND_STRING("Sube velocidad con Arena.")),
        .aiRating = 6,
    },

    [ABILITY_WONDER_SKIN] =
    {
        .name = MOD_PICK(_("Wonder Skin"), _("Piel milagro")),
        .description = MOD_PICK(COMPOUND_STRING("May avoid status moves."), COMPOUND_STRING("Reduce problemas de estado.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_ANALYTIC] =
    {
        .name = MOD_PICK(_("Analytic"), _("Cálculo final")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts power if last to act."), COMPOUND_STRING("Ser último sube potencia.")),
        .aiRating = 5,
    },

    [ABILITY_ILLUSION] =
    {
        .name = MOD_PICK(_("Illusion"), _("Ilusión")),
        .description = MOD_PICK(COMPOUND_STRING("Disguises as a partner."), COMPOUND_STRING("Adopta aspecto compañero.")),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_IMPOSTER] =
    {
        .name = MOD_PICK(_("Imposter"), _("Impostor")),
        .description = MOD_PICK(COMPOUND_STRING("Transforms into the foe."), COMPOUND_STRING("Se transforma en el rival.")),
        .aiRating = 9,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_INFILTRATOR] =
    {
        .name = MOD_PICK(_("Infiltrator"), _("Allanamiento")),
        .description = MOD_PICK(COMPOUND_STRING("Passes through barriers."), COMPOUND_STRING("Atraviesa barrera rival.")),
        .aiRating = 6,
    },

    [ABILITY_MUMMY] =
    {
        .name = MOD_PICK(_("Mummy"), _("Momia")),
        .description = MOD_PICK(COMPOUND_STRING("Ability spreads on contact."), COMPOUND_STRING("Se propaga con contacto.")),
        .aiRating = 5,
    },

    [ABILITY_MOXIE] =
    {
        .name = MOD_PICK(_("Moxie"), _("Autoestima")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Attack after KOs."), COMPOUND_STRING("Debilitar sube el ataque.")),
        .aiRating = 7,
    },

    [ABILITY_JUSTIFIED] =
    {
        .name = MOD_PICK(_("Justified"), _("Justiciero")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Attack if hit by Dark."), COMPOUND_STRING("Siniestro sube ataque.")),
        .aiRating = 4,
    },

    [ABILITY_RATTLED] =
    {
        .name = MOD_PICK(_("Rattled"), _("Cobardía")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Speed when scared."), COMPOUND_STRING("Sube velocidad con susto.")),
        .aiRating = 3,
    },

    [ABILITY_MAGIC_BOUNCE] =
    {
        .name = MOD_PICK(_("Magic Bounce"), _("Espejo mágico")),
        .description = MOD_PICK(COMPOUND_STRING("Reflects status moves."), COMPOUND_STRING("Refleja movientos de estado.")),
        .aiRating = 9,
        .breakable = TRUE,
    },

    [ABILITY_SAP_SIPPER] =
    {
        .name = MOD_PICK(_("Sap Sipper"), _("Herbívoro")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Attack if hit by Grass."), COMPOUND_STRING("Planta sube ataque.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_PRANKSTER] =
    {
        .name = MOD_PICK(_("Prankster"), _("Bromista")),
        .description = MOD_PICK(COMPOUND_STRING("Status moves have priority."), COMPOUND_STRING("Estado tienen prioridad.")),
        .aiRating = 8,
    },

    [ABILITY_SAND_FORCE] =
    {
        .name = MOD_PICK(_("Sand Force"), _("Poder arena")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up in a sandstorm."), COMPOUND_STRING("Sube ataque en Arena.")),
        .aiRating = 4,
    },

    [ABILITY_IRON_BARBS] =
    {
        .name = MOD_PICK(_("Iron Barbs"), _("Punta acero")),
        .description = MOD_PICK(COMPOUND_STRING("Damages foe on contact."), COMPOUND_STRING("Hiere al contacto.")),
        .aiRating = 6,
    },

    [ABILITY_ZEN_MODE] =
    {
        .name = MOD_PICK(_("Zen Mode"), _("Modo Daruma")),
        .description = MOD_PICK(COMPOUND_STRING("Changes shape at half HP."), COMPOUND_STRING("Transforma a mitad de PS.")),
        .aiRating = -1,
        .cantBeCopied = TRUE,
        .cantBeSwapped = B_UPDATED_ABILITY_DATA >= GEN_7,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = B_UPDATED_ABILITY_DATA >= GEN_7,
        .cantBeOverwritten = B_UPDATED_ABILITY_DATA >= GEN_7,
        .failsOnImposter = TRUE,
    },

    [ABILITY_VICTORY_STAR] =
    {
        .name = MOD_PICK(_("Victory Star"), _("Tinovictoria")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts allies' accuracy."), COMPOUND_STRING("Sube precisión del equipo.")),
        .aiRating = 6,
    },

    [ABILITY_TURBOBLAZE] =
    {
        .name = MOD_PICK(_("Turboblaze"), _("Turbollama")),
        .description = MOD_PICK(COMPOUND_STRING("Moves ignore Abilities."), COMPOUND_STRING("Rompe habilidades.")),
        .aiRating = 7,
    },

    [ABILITY_TERAVOLT] =
    {
        .name = MOD_PICK(_("Teravolt"), _("Terravoltaje")),
        .description = MOD_PICK(COMPOUND_STRING("Moves ignore Abilities."), COMPOUND_STRING("Rompe habilidades.")),
        .aiRating = 7,
    },

    [ABILITY_AROMA_VEIL] =
    {
        .name = MOD_PICK(_("Aroma Veil"), _("Velo aroma")),
        .description = MOD_PICK(COMPOUND_STRING("Allies can't be move-bound."), COMPOUND_STRING("Previene límite de ataques.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_FLOWER_VEIL] =
    {
        .name = MOD_PICK(_("Flower Veil"), _("Velo flor")),
        .description = MOD_PICK(COMPOUND_STRING("Mist for Grass-type allies."), COMPOUND_STRING("Protege al tipo Planta.")),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_CHEEK_POUCH] =
    {
        .name = MOD_PICK(_("Cheek Pouch"), _("Carrillo")),
        .description = MOD_PICK(COMPOUND_STRING("Eating a Berry restores HP."), COMPOUND_STRING("Restaura PS si come bayas.")),
        .aiRating = 4,
    },

    [ABILITY_PROTEAN] =
    {
        .name = MOD_PICK(_("Protean"), _("Mutatipo")),
        .description = MOD_PICK(COMPOUND_STRING("Changes type to used move."), COMPOUND_STRING("Cambia tipo al ataque usado.")),
        .aiRating = 8,
    },

    [ABILITY_FUR_COAT] =
    {
        .name = MOD_PICK(_("Fur Coat"), _("Pelaje recio")),
        .description = MOD_PICK(COMPOUND_STRING("Halves physical damage."), COMPOUND_STRING("Reduce el daño físico.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_MAGICIAN] =
    {
        .name = MOD_PICK(_("Magician"), _("Mago")),
        .description = MOD_PICK(COMPOUND_STRING("Steals the foe's held item."), COMPOUND_STRING("Roba objeto rival.")),
        .aiRating = 3,
    },

    [ABILITY_BULLETPROOF] =
    {
        .name = MOD_PICK(_("Bulletproof"), _("Antibalas")),
        .description = MOD_PICK(COMPOUND_STRING("Blocks ball and bomb moves."), COMPOUND_STRING("Evita algunos proyectiles.")),
        .breakable = TRUE,
        .aiRating = 7,
    },

    [ABILITY_COMPETITIVE] =
    {
        .name = MOD_PICK(_("Competitive"), _("Tenacidad")),
        .description = MOD_PICK(COMPOUND_STRING("Stat-lowering ups Sp. Atk."), COMPOUND_STRING("Sube ataque especial si baja estadística.")),
        .aiRating = 5,
    },

    [ABILITY_STRONG_JAW] =
    {
        .name = MOD_PICK(_("Strong Jaw"), _("Mandíbula fuerte")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts biting moves."), COMPOUND_STRING("Potencia mordiscos.")),
        .aiRating = 6,
    },

    [ABILITY_REFRIGERATE] =
    {
        .name = MOD_PICK(_("Refrigerate"), _("Piel helada")),
        .description = MOD_PICK(COMPOUND_STRING("Normal moves become Ice."), COMPOUND_STRING("Ataques Normales pasan a Hielo.")),
        .aiRating = 8,
    },

    [ABILITY_SWEET_VEIL] =
    {
        .name = MOD_PICK(_("Sweet Veil"), _("Velo dulce")),
        .description = MOD_PICK(COMPOUND_STRING("Protects allies from sleep."), COMPOUND_STRING("Previene sueño de equipo.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_STANCE_CHANGE] =
    {
        .name = MOD_PICK(_("Stance Change"), _("Cambio táctico")),
        .description = MOD_PICK(COMPOUND_STRING("Swaps Forme as it battles."), COMPOUND_STRING("Transforma según combate.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_GALE_WINGS] =
    {
        .name = MOD_PICK(_("Gale Wings"), _("Alas vendaval")),
        .description = MOD_PICK(COMPOUND_STRING("Flying moves have priority."), COMPOUND_STRING("Volador tiene prioridad.")),
        .aiRating = 6,
    },

    [ABILITY_MEGA_LAUNCHER] =
    {
        .name = MOD_PICK(_("Mega Launcher"), _("Megadisparador")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up pulse moves."), COMPOUND_STRING("Potencia pulsos.")),
        .aiRating = 7,
    },

    [ABILITY_GRASS_PELT] =
    {
        .name = MOD_PICK(_("Grass Pelt"), _("Manto frondoso")),
        .description = MOD_PICK(COMPOUND_STRING("Grassy Terrain ups Defense."), COMPOUND_STRING("Sube defensa en hierba.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_SYMBIOSIS] =
    {
        .name = MOD_PICK(_("Symbiosis"), _("Simbiosis")),
        .description = MOD_PICK(COMPOUND_STRING("Passes held item to ally."), COMPOUND_STRING("Pasa objeto a aliado.")),
        .aiRating = 0,
    },

    [ABILITY_TOUGH_CLAWS] =
    {
        .name = MOD_PICK(_("Tough Claws"), _("Garra dura")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up contact moves."), COMPOUND_STRING("Potencia contacto.")),
        .aiRating = 7,
    },

    [ABILITY_PIXILATE] =
    {
        .name = MOD_PICK(_("Pixilate"), _("Piel feérica")),
        .description = MOD_PICK(COMPOUND_STRING("Normal moves become Fairy."), COMPOUND_STRING("Ataques Normales pasan a Hada.")),
        .aiRating = 8,
    },

    [ABILITY_GOOEY] =
    {
        .name = MOD_PICK(_("Gooey"), _("Baba")),
        .description = MOD_PICK(COMPOUND_STRING("Contact lowers foe's Speed."), COMPOUND_STRING("Baja velocidad al contacto.")),
        .aiRating = 5,
    },

    [ABILITY_AERILATE] =
    {
        .name = MOD_PICK(_("Aerilate"), _("Piel celeste")),
        .description = MOD_PICK(COMPOUND_STRING("Normal moves become Flying."), COMPOUND_STRING("Ataques Normales pasan a Volador.")),
        .aiRating = 8,
    },

    [ABILITY_PARENTAL_BOND] =
    {
        .name = MOD_PICK(_("Parental Bond"), _("Amor filial")),
        .description = MOD_PICK(COMPOUND_STRING("Parent & child each attack."), COMPOUND_STRING("Golpea 2 veces.")),
        .aiRating = 10,
    },

    [ABILITY_DARK_AURA] =
    {
        .name = MOD_PICK(_("Dark Aura"), _("Aura oscura")),
        .description = MOD_PICK(COMPOUND_STRING("Ups all Dark-type moves."), COMPOUND_STRING("Potencia Siniestro.")),
        .aiRating = 6,
        .breakable = B_UPDATED_ABILITY_DATA < GEN_8,
    },

    [ABILITY_FAIRY_AURA] =
    {
        .name = MOD_PICK(_("Fairy Aura"), _("Aura feérica")),
        .description = MOD_PICK(COMPOUND_STRING("Ups all Fairy-type moves."), COMPOUND_STRING("Potencia Hada.")),
        .aiRating = 6,
        .breakable = B_UPDATED_ABILITY_DATA < GEN_8,
    },

    [ABILITY_AURA_BREAK] =
    {
        .name = MOD_PICK(_("Aura Break"), _("Rompeaura")),
        .description = MOD_PICK(COMPOUND_STRING("Reverses Aura Abilities."), COMPOUND_STRING("Invierte habilidades de aura.")),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_PRIMORDIAL_SEA] =
    {
        .name = MOD_PICK(_("Primordial Sea"), _("Mar del Albor")),
        .description = MOD_PICK(COMPOUND_STRING("Summons heavy rain."), COMPOUND_STRING("Invoca Diluvio.")),
        .aiRating = 10,
    },

    [ABILITY_DESOLATE_LAND] =
    {
        .name = MOD_PICK(_("Desolate Land"), _("Tierra del Ocaso")),
        .description = MOD_PICK(COMPOUND_STRING("Summons extreme sunlight."), COMPOUND_STRING("Invoca Sol abrasador.")),
        .aiRating = 10,
    },

    [ABILITY_DELTA_STREAM] =
    {
        .name = MOD_PICK(_("Delta Stream"), _("Ráfaga Delta")),
        .description = MOD_PICK(COMPOUND_STRING("Summons strong winds."), COMPOUND_STRING("Invoca Turbulencias.")),
        .aiRating = 10,
    },

    [ABILITY_STAMINA] =
    {
        .name = MOD_PICK(_("Stamina"), _("Firmeza")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Defense when hit."), COMPOUND_STRING("Sube defensa con cada golpe.")),
        .aiRating = 6,
    },

    [ABILITY_WIMP_OUT] =
    {
        .name = MOD_PICK(_("Wimp Out"), _("Huida")),
        .description = MOD_PICK(COMPOUND_STRING("Switches out at half HP."), COMPOUND_STRING("Huye con mitad de PS.")),
        .aiRating = 3,
    },

    [ABILITY_EMERGENCY_EXIT] =
    {
        .name = MOD_PICK(_("Emergency Exit"), _("Retirada")),
        .description = MOD_PICK(COMPOUND_STRING("Switches out at half HP."), COMPOUND_STRING("Huye a la mitad de PS.")),
        .aiRating = 3,
    },

    [ABILITY_WATER_COMPACTION] =
    {
        .name = MOD_PICK(_("Water Compaction"), _("Hidrorrefuerzo")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Defense if hit by Water."), COMPOUND_STRING("Agua potencia defensa.")),
        .aiRating = 4,
    },

    [ABILITY_MERCILESS] =
    {
        .name = MOD_PICK(_("Merciless"), _("Ensañamiento")),
        .description = MOD_PICK(COMPOUND_STRING("Critical hits poisoned foes."), COMPOUND_STRING("Golpe crítico a envenenado.")),
        .aiRating = 4,
    },

    [ABILITY_SHIELDS_DOWN] =
    {
        .name = MOD_PICK(_("Shields Down"), _("Escudo limitado")),
        .description = MOD_PICK(COMPOUND_STRING("Shell breaks at half HP."), COMPOUND_STRING("Se rompe con mitad de PS.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_STAKEOUT] =
    {
        .name = MOD_PICK(_("Stakeout"), _("Vigilante")),
        .description = MOD_PICK(COMPOUND_STRING("Stronger on foe's switch in."), COMPOUND_STRING("Duplica daño si cambian.")),
        .aiRating = 6,
    },

    [ABILITY_WATER_BUBBLE] =
    {
        .name = MOD_PICK(_("Water Bubble"), _("Pompa")),
        .description = MOD_PICK(COMPOUND_STRING("Guards from Fire and burns."), COMPOUND_STRING("Protege de Fuego y quemaduras.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_STEELWORKER] =
    {
        .name = MOD_PICK(_("Steelworker"), _("Acero templado")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Steel-type moves."), COMPOUND_STRING("Potencia Acero.")),
        .aiRating = 6,
    },

    [ABILITY_BERSERK] =
    {
        .name = MOD_PICK(_("Berserk"), _("Cólera")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts Sp. Atk at half HP."), COMPOUND_STRING("Sube ataque especial si pocos PS.")),
        .aiRating = 5,
    },

    [ABILITY_SLUSH_RUSH] =
    {
        .name = MOD_PICK(_("Slush Rush"), _("Quitanieves")),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Boosts Speed in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Boosts Speed in snow."),
        #else
            "Ups Speed in hail or snow."),
        #endif
        .aiRating = 5,
    },

    [ABILITY_LONG_REACH] =
    {
        .name = MOD_PICK(_("Long Reach"), _("Remoto")),
        .description = MOD_PICK(COMPOUND_STRING("Moves don't make contact."), COMPOUND_STRING("Nunca hace contacto.")),
        .aiRating = 3,
    },

    [ABILITY_LIQUID_VOICE] =
    {
        .name = MOD_PICK(_("Liquid Voice"), _("Voz fluida")),
        .description = MOD_PICK(COMPOUND_STRING("Sound moves become Water."), COMPOUND_STRING("Sonido pasa a Agua.")),
        .aiRating = 5,
    },

    [ABILITY_TRIAGE] =
    {
        .name = MOD_PICK(_("Triage"), _("Primer auxilio")),
        .description = MOD_PICK(COMPOUND_STRING("Healing moves have priority."), COMPOUND_STRING("Curación tiene prioridad.")),
        .aiRating = 7,
    },

    [ABILITY_GALVANIZE] =
    {
        .name = MOD_PICK(_("Galvanize"), _("Piel eléctrica")),
        .description = MOD_PICK(COMPOUND_STRING("Normal moves turn Electric."), COMPOUND_STRING("Normal pasa a Eléctrico.")),
        .aiRating = 8,
    },

    [ABILITY_SURGE_SURFER] =
    {
        .name = MOD_PICK(_("Surge Surfer"), _("Cola surf")),
        .description = MOD_PICK(COMPOUND_STRING("Electric Terrain ups Speed."), COMPOUND_STRING("Rápido en electricidad.")),
        .aiRating = 4,
    },

    [ABILITY_SCHOOLING] =
    {
        .name = MOD_PICK(_("Schooling"), _("Banco")),
        .description = MOD_PICK(COMPOUND_STRING("Forms a school at high HP."), COMPOUND_STRING("Forma banco con muchos PS.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_DISGUISE] =
    {
        .name = MOD_PICK(_("Disguise"), _("Disfraz")),
        .description = MOD_PICK(COMPOUND_STRING("Shroud protects once."), COMPOUND_STRING("Protege de un golpe.")),
        .aiRating = 8,
        .breakable = TRUE,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_BATTLE_BOND] =
    {
        .name = MOD_PICK(_("Battle Bond"), _("Fuerte afecto")),
        .description = MOD_PICK(COMPOUND_STRING("Changes form after a KO."), COMPOUND_STRING("Cambia forma después de KO.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_POWER_CONSTRUCT] =
    {
        .name = MOD_PICK(_("Power Construct"), _("Agrupamiento")),
        .description = MOD_PICK(COMPOUND_STRING("Changes Forme at half HP."), COMPOUND_STRING("Células ayudan si está débil.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_CORROSION] =
    {
        .name = MOD_PICK(_("Corrosion"), _("Corrosión")),
        .description = MOD_PICK(COMPOUND_STRING("Can poison Steel & Poison."), COMPOUND_STRING("Envenena todos los tipos.")),
        .aiRating = 5,
    },

    [ABILITY_COMATOSE] =
    {
        .name = MOD_PICK(_("Comatose"), _("Letargo perenne")),
        .description = MOD_PICK(COMPOUND_STRING("Always drowsing."), COMPOUND_STRING("Actúa como dormido.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_QUEENLY_MAJESTY] =
    {
        .name = MOD_PICK(_("Queenly Majesty"), _("Regia presencia")),
        .description = MOD_PICK(COMPOUND_STRING("Allies block priority moves."), COMPOUND_STRING("Protege de prioridad.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_INNARDS_OUT] =
    {
        .name = MOD_PICK(_("Innards Out"), _("Revés")),
        .description = MOD_PICK(COMPOUND_STRING("Damages the foe if KO'd."), COMPOUND_STRING("Hiere al agresor al KO.")),
        .aiRating = 5,
    },

    [ABILITY_DANCER] =
    {
        .name = MOD_PICK(_("Dancer"), _("Pareja de baile")),
        .description = MOD_PICK(COMPOUND_STRING("Dances along with others."), COMPOUND_STRING("Copia bailes.")),
        .aiRating = 5,
    },

    [ABILITY_BATTERY] =
    {
        .name = MOD_PICK(_("Battery"), _("Batería")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts ally's Sp. Atk."), COMPOUND_STRING("Sube ataque especial aliado.")),
        .aiRating = 0,
    },

    [ABILITY_FLUFFY] =
    {
        .name = MOD_PICK(_("Fluffy"), _("Peluche")),
        .description = MOD_PICK(COMPOUND_STRING("Halves contact, heat hurts."), COMPOUND_STRING("Sube defensa, débil a fuego.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_DAZZLING] =
    {
        .name = MOD_PICK(_("Dazzling"), _("Cuerpo vívido")),
        .description = MOD_PICK(COMPOUND_STRING("Allies block priority moves."), COMPOUND_STRING("Protege de prioridad.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SOUL_HEART] =
    {
        .name = MOD_PICK(_("Soul-Heart"), _("Coránima")),
        .description = MOD_PICK(COMPOUND_STRING("Others fainting ups Sp. Atk."), COMPOUND_STRING("Debilitar sube ataque especial.")),
        .aiRating = 7,
    },

    [ABILITY_TANGLING_HAIR] =
    {
        .name = MOD_PICK(_("Tangling Hair"), _("Rizos rebeldes")),
        .description = MOD_PICK(COMPOUND_STRING("Contact lowers foe's Speed."), COMPOUND_STRING("Baja velococidad al contacto.")),
        .aiRating = 5,
    },

    [ABILITY_RECEIVER] =
    {
        .name = MOD_PICK(_("Receiver"), _("Receptor")),
        .description = MOD_PICK(COMPOUND_STRING("Copies fainted ally Ability."), COMPOUND_STRING("Copia habilidad de aliado.")),
        .aiRating = 0,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_POWER_OF_ALCHEMY] =
    {
        .name = MOD_PICK(_("Power Of Alchemy"), _("Reacción química")),
        .description = MOD_PICK(COMPOUND_STRING("Copies fainted ally Ability."), COMPOUND_STRING("Copia habilidad de aliado.")),
        .aiRating = 0,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_BEAST_BOOST] =
    {
        .name = MOD_PICK(_("Beast Boost"), _("Ultraimpulso")),
        .description = MOD_PICK(COMPOUND_STRING("Raises best stat after KOs."), COMPOUND_STRING("KO sube mejor estadística.")),
        .aiRating = 7,
    },

    [ABILITY_RKS_SYSTEM] =
    {
        .name = MOD_PICK(_("RKS System"), _("Sistema Alfa")),
        .description = MOD_PICK(COMPOUND_STRING("Matches held memory's type."), COMPOUND_STRING("Disco cambia su tipo.")),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_ELECTRIC_SURGE] =
    {
        .name = MOD_PICK(_("Electric Surge"), _("Electrogénesis")),
        .description = MOD_PICK(COMPOUND_STRING("Makes the field electrified."), COMPOUND_STRING("Pone Campo Eléctrico.")),
        .aiRating = 8,
    },

    [ABILITY_PSYCHIC_SURGE] =
    {
        .name = MOD_PICK(_("Psychic Surge"), _("Psicogénesis")),
        .description = MOD_PICK(COMPOUND_STRING("Makes the field weird."), COMPOUND_STRING("Pone Campo Psíquico.")),
        .aiRating = 8,
    },

    [ABILITY_MISTY_SURGE] =
    {
        .name = MOD_PICK(_("Misty Surge"), _("Nebulogénesis")),
        .description = MOD_PICK(COMPOUND_STRING("Makes the field misty."), COMPOUND_STRING("Pone Campo de Niebla.")),
        .aiRating = 8,
    },

    [ABILITY_GRASSY_SURGE] =
    {
        .name = MOD_PICK(_("Grassy Surge"), _("Herbogénesis")),
        .description = MOD_PICK(COMPOUND_STRING("Makes the field grassy."), COMPOUND_STRING("Pone Campo de Hierba.")),
        .aiRating = 8,
    },

    [ABILITY_FULL_METAL_BODY] =
    {
        .name = MOD_PICK(_("Full Metal Body"), _("Guardia metálica")),
        .description = MOD_PICK(COMPOUND_STRING("Stats can't be lowered."), COMPOUND_STRING("Previene reducción de estadísticas.")),
        .aiRating = 4,
    },

    [ABILITY_SHADOW_SHIELD] =
    {
        .name = MOD_PICK(_("Shadow Shield"), _("Guardia espectro")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces damage at full HP."), COMPOUND_STRING("Reduce daño si PS 100%.")),
        .aiRating = 8,
    },

    [ABILITY_PRISM_ARMOR] =
    {
        .name = MOD_PICK(_("Prism Armor"), _("Armadura prisma")),
        .description = MOD_PICK(COMPOUND_STRING("Weakens “supereffective”."), COMPOUND_STRING("Debilita supereficaces.")),
        .aiRating = 6,
    },

    [ABILITY_NEUROFORCE] =
    {
        .name = MOD_PICK(_("Neuroforce"), _("Fuerza cerebral")),
        .description = MOD_PICK(COMPOUND_STRING("Ups “supereffective” hits."), COMPOUND_STRING("Potencia supereficaces.")),
        .aiRating = 6,
    },

    [ABILITY_INTREPID_SWORD] =
    {
        .name = MOD_PICK(_("Intrepid Sword"), _("Espada indómita")),
        .description = COMPOUND_STRING(
        #if B_INTREPID_SWORD >= GEN_9
            "Ups Attack on entry once."),
        #else
            "Raises Attack on entry."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_DAUNTLESS_SHIELD] =
    {
        .name = MOD_PICK(_("Dauntless Shield"), _("Escudo Recio")),
        .description = COMPOUND_STRING(
        #if B_DAUNTLESS_SHIELD >= GEN_9
            "Ups Defense on entry once."),
        #else
            "Raises Defense on entry."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_LIBERO] =
    {
        .name = MOD_PICK(_("Libero"), _("Líbero")),
        .description = MOD_PICK(COMPOUND_STRING("Changes type to used move."), COMPOUND_STRING("Cambia tipo al ataque usado.")),
    },

    [ABILITY_BALL_FETCH] =
    {
        .name = MOD_PICK(_("Ball Fetch"), _("Recogebolas")),
        .description = MOD_PICK(COMPOUND_STRING("Fetches first failed Ball."), COMPOUND_STRING("Recupera Poké Balls.")),
        .aiRating = 0,
    },

    [ABILITY_COTTON_DOWN] =
    {
        .name = MOD_PICK(_("Cotton Down"), _("Pelusa")),
        .description = MOD_PICK(COMPOUND_STRING("Lowers others' Speed if hit."), COMPOUND_STRING("Baja velocidad al contacto.")),
        .aiRating = 3,
    },

    [ABILITY_PROPELLER_TAIL] =
    {
        .name = MOD_PICK(_("Propeller Tail"), _("Hélice caudal")),
        .description = MOD_PICK(COMPOUND_STRING("Ignores foes' move-drawing."), COMPOUND_STRING("Ignora cambios de posición.")),
        .aiRating = 2,
    },

    [ABILITY_MIRROR_ARMOR] =
    {
        .name = MOD_PICK(_("Mirror Armor"), _("Coraza reflejo")),
        .description = MOD_PICK(COMPOUND_STRING("Bounces stat-lowering."), COMPOUND_STRING("Refleja reducción de estadísticas.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_GULP_MISSILE] =
    {
        .name = MOD_PICK(_("Gulp Missile"), _("Tragamisil")),
        .description = MOD_PICK(COMPOUND_STRING("Spits when hit after Dive."), COMPOUND_STRING("Escupe presa si es golpeado.")),
        .aiRating = 3,
        .cantBeSwapped = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeCopied = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeTraced = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_STALWART] =
    {
        .name = MOD_PICK(_("Stalwart"), _("Acérrimo")),
        .description = MOD_PICK(COMPOUND_STRING("Ignores foes' move-drawing."), COMPOUND_STRING("Ignora cambios de posición.")),
        .aiRating = 2,
    },

    [ABILITY_STEAM_ENGINE] =
    {
        .name = MOD_PICK(_("Steam Engine"), _("Combustible")),
        .description = MOD_PICK(COMPOUND_STRING("Fire & Water hits up Speed."), COMPOUND_STRING("Sube velocidad con Fuego y Agua.")),
        .aiRating = 3,
    },

    [ABILITY_PUNK_ROCK] =
    {
        .name = MOD_PICK(_("Punk Rock"), _("Punk rock")),
        .description = MOD_PICK(COMPOUND_STRING("Boosts and resists sound."), COMPOUND_STRING("Sube y resiste sonido.")),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_SAND_SPIT] =
    {
        .name = MOD_PICK(_("Sand Spit"), _("Expulsarena")),
        .description = MOD_PICK(COMPOUND_STRING("Summons a sandstorm if hit."), COMPOUND_STRING("Pone Arena si lo golpean.")),
        .aiRating = 5,
    },

    [ABILITY_ICE_SCALES] =
    {
        .name = MOD_PICK(_("Ice Scales"), _("Escama de hielo")),
        .description = MOD_PICK(COMPOUND_STRING("Halves special damage."), COMPOUND_STRING("Reduce daño especial.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_RIPEN] =
    {
        .name = MOD_PICK(_("Ripen"), _("Maduración")),
        .description = MOD_PICK(COMPOUND_STRING("Doubles Berry effects."), COMPOUND_STRING("Duplica efecto de bayas.")),
        .aiRating = 4,
    },

    [ABILITY_ICE_FACE] =
    {
        .name = MOD_PICK(_("Ice Face"), _("Cara de hielo")),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Hail renews one free hit."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Snow renews one free hit."),
        #else
            "Hail & snow renew free hit."),
        #endif
        .aiRating = 4,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .breakable = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_POWER_SPOT] =
    {
        .name = MOD_PICK(_("Power Spot"), _("Fuente energía")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up ally's moves."), COMPOUND_STRING("Potencia ataques aliados.")),
        .aiRating = 2,
    },

    [ABILITY_MIMICRY] =
    {
        .name = MOD_PICK(_("Mimicry"), _("Mimetismo")),
        .description = MOD_PICK(COMPOUND_STRING("Changes type on terrain."), COMPOUND_STRING("Cambia tipo al campo.")),
        .aiRating = 2,
    },

    [ABILITY_SCREEN_CLEANER] =
    {
        .name = MOD_PICK(_("Screen Cleaner"), _("Antibarrera")),
        .description = MOD_PICK(COMPOUND_STRING("Nullifies barriers on entry."), COMPOUND_STRING("Elimina las barreras.")),
        .aiRating = 3,
    },

    [ABILITY_STEELY_SPIRIT] =
    {
        .name = MOD_PICK(_("Steely Spirit"), _("Alma acerada")),
        .description = MOD_PICK(COMPOUND_STRING("Ups allies' Steel moves."), COMPOUND_STRING("Potencia Acero aliado.")),
        .aiRating = 2,
    },

    [ABILITY_PERISH_BODY] =
    {
        .name = MOD_PICK(_("Perish Body"), _("Cuerpo mortal")),
        .description = MOD_PICK(COMPOUND_STRING("Foe faints in 3 turns if hit."), COMPOUND_STRING("Debilita al rival en 3 turnos.")),
        .aiRating = -1,
    },

    [ABILITY_WANDERING_SPIRIT] =
    {
        .name = MOD_PICK(_("Wandering Spirit"), _("Alma errante")),
        .description = MOD_PICK(COMPOUND_STRING("Swaps Abilities on contact."), COMPOUND_STRING("Cambia habilidad al contacto.")),
        .aiRating = 2,
    },

    [ABILITY_GORILLA_TACTICS] =
    {
        .name = MOD_PICK(_("Gorilla Tactics"), _("Monotema")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Attack and locks move."), COMPOUND_STRING("Sube ataque pero solo 1 movimiento.")),
        .aiRating = 4,
    },

    [ABILITY_NEUTRALIZING_GAS] =
    {
        .name = MOD_PICK(_("Neutralizing Gas"), _("Gas reactivo")),
        .description = MOD_PICK(COMPOUND_STRING("Nullifies others' Abilities."), COMPOUND_STRING("Desactiva todas las habilidades.")),
        .aiRating = 5,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_PASTEL_VEIL] =
    {
        .name = MOD_PICK(_("Pastel Veil"), _("Velo Pastel")),
        .description = MOD_PICK(COMPOUND_STRING("Allies can't be poisoned."), COMPOUND_STRING("Protege equipo del veneno.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_HUNGER_SWITCH] =
    {
        .name = MOD_PICK(_("Hunger Switch"), _("Mutapetito")),
        .description = MOD_PICK(COMPOUND_STRING("Changes form every turn."), COMPOUND_STRING("Cambia forma cada turno.")),
        .aiRating = 2,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_QUICK_DRAW] =
    {
        .name = MOD_PICK(_("Quick Draw"), _("Mano rápida")),
        .description = MOD_PICK(COMPOUND_STRING("Occasionally moves first."), COMPOUND_STRING("A veces se mueve primero.")),
        .aiRating = 4,
    },

    [ABILITY_UNSEEN_FIST] =
    {
        .name = MOD_PICK(_("Unseen Fist"), _("Puño invisible")),
        .description = MOD_PICK(COMPOUND_STRING("Contact evades protection."), COMPOUND_STRING("Evade protección física.")),
        .aiRating = 6,
    },

    [ABILITY_CURIOUS_MEDICINE] =
    {
        .name = MOD_PICK(_("Curious Medicine"), _("Medicina extraña")),
        .description = MOD_PICK(COMPOUND_STRING("Removes ally stat changes."), COMPOUND_STRING("Anula cambios de estadísticas en equipo.")),
        .aiRating = 3,
    },

    [ABILITY_TRANSISTOR] =
    {
        .name = _("Transistor"),
        .description = MOD_PICK(COMPOUND_STRING("Ups Electric-type moves."), COMPOUND_STRING("Potencia Eléctricidad.")),
        .aiRating = 6,
    },

    [ABILITY_DRAGONS_MAW] =
    {
        .name = MOD_PICK(_("Dragon's Maw"), _("Mandíbula dragón")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Dragon-type moves."), COMPOUND_STRING("Sube ataques Dragón.")),
        .aiRating = 6,
    },

    [ABILITY_CHILLING_NEIGH] =
    {
        .name = MOD_PICK(_("Chilling Neigh"), _("Relincho blanco")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Attack after KOs."), COMPOUND_STRING("KOs suben ataque.")),
        .aiRating = 7,
    },

    [ABILITY_GRIM_NEIGH] =
    {
        .name = MOD_PICK(_("Grim Neigh"), _("Relincho negro")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Sp. Atk after KOs."), COMPOUND_STRING("KOs suben ataque especial.")),
        .aiRating = 7,
    },

    [ABILITY_AS_ONE_ICE_RIDER] =
    {
        .name = MOD_PICK(_("As One"), _("Unidad ecuestre")),
        .description = MOD_PICK(COMPOUND_STRING("Unnerve and Chilling Neigh."), COMPOUND_STRING("Nerviosismo + Relincho negro.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_AS_ONE_SHADOW_RIDER] =
    {
        .name = MOD_PICK(_("As One"), _("Unidad ecuestre")),
        .description = MOD_PICK(COMPOUND_STRING("Unnerve and Grim Neigh."), COMPOUND_STRING("Nerviosismo + Relincho blanco.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_LINGERING_AROMA] =
    {
        .name = MOD_PICK(_("Lingering Aroma"), _("Olor persistente")),
        .description = MOD_PICK(COMPOUND_STRING("Ability spreads on contact."), COMPOUND_STRING("Se propaga con contacto.")),
        .aiRating = 5,
    },

    [ABILITY_SEED_SOWER] =
    {
        .name = MOD_PICK(_("Seed Sower"), _("Disemillar")),
        .description = MOD_PICK(COMPOUND_STRING("Makes field grassy if hit."), COMPOUND_STRING("Cambia terreno al ser golpeado.")),
        .aiRating = 5,
    },

    [ABILITY_THERMAL_EXCHANGE] =
    {
        .name = MOD_PICK(_("Thermal Exchange"), _("Termoconversión")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Attack if hit by Fire."), COMPOUND_STRING("El fuego aumenta el ataque.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_ANGER_SHELL] =
    {
        .name = MOD_PICK(_("Anger Shell"), _("Coraza ira")),
        .description = MOD_PICK(COMPOUND_STRING("Changes stats at half HP."), COMPOUND_STRING("Se enfada a mitad de PS.")),
        .aiRating = 3,
    },

    [ABILITY_PURIFYING_SALT] =
    {
        .name = MOD_PICK(_("Purifying Salt"), _("Sal purificadora")),
        .description = MOD_PICK(COMPOUND_STRING("Guards from status & Ghost."), COMPOUND_STRING("Protección de sales puras.")),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_WELL_BAKED_BODY] =
    {
        .name = MOD_PICK(_("Well-Baked Body"), _("Cuerpo horneado")),
        .description = MOD_PICK(COMPOUND_STRING("Ups Defense if hit by Fire."), COMPOUND_STRING("Aumenta defensa si recibe fuego.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_WIND_RIDER] =
    {
        .name = MOD_PICK(_("Wind Rider"), _("Surcavientos")),
        .description = MOD_PICK(COMPOUND_STRING("Wind moves raise Attack."), COMPOUND_STRING("Volador aumenta el ataque.")),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_GUARD_DOG] =
    {
        .name = MOD_PICK(_("Guard Dog"), _("Perro guardián")),
        .description = MOD_PICK(COMPOUND_STRING("Raises Atk if intimidated."), COMPOUND_STRING("Imposible de intimidar.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_ROCKY_PAYLOAD] =
    {
        .name = MOD_PICK(_("Rocky Payload"), _("Transportarrocas")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up Rock-type moves."), COMPOUND_STRING("Potencia Roca.")),
        .aiRating = 6,
    },

    [ABILITY_WIND_POWER] =
    {
        .name = MOD_PICK(_("Wind Power"), _("Energía eólica")),
        .description = MOD_PICK(COMPOUND_STRING("Gets charged if hit by wind."), COMPOUND_STRING("Recupera energía con Volador.")),
        .aiRating = 4,
    },

    [ABILITY_ZERO_TO_HERO] =
    {
        .name = MOD_PICK(_("Zero to Hero"), _("Cambio heroico")),
        .description = MOD_PICK(COMPOUND_STRING("Changes form upon switch."), COMPOUND_STRING("Cambia de forma al salir.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_COMMANDER] =
    {
        .name = MOD_PICK(_("Commander"), _("Comandar")),
        .description = MOD_PICK(COMPOUND_STRING("Commands from ally Dondozo."), COMPOUND_STRING("Da órdenes a Dondozo.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_ELECTROMORPHOSIS] =
    {
        .name = MOD_PICK(_("Electromorphosis"), _("Dinamo")),
        .description = MOD_PICK(COMPOUND_STRING("Becomes charged when hit."), COMPOUND_STRING("Se recarga al contacto.")),
        .aiRating = 5,
    },

    [ABILITY_PROTOSYNTHESIS] =
    {
        .name = MOD_PICK(_("Protosynthesis"), _("Paleosíntesis")),
        .description = MOD_PICK(COMPOUND_STRING("Sunlight boosts best stat."), COMPOUND_STRING("Sol sube mejor estadística.")),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_QUARK_DRIVE] =
    {
        .name = MOD_PICK(_("Quark Drive"), _("Carga cuark")),
        .description = MOD_PICK(COMPOUND_STRING("Electr. field ups best stat."), COMPOUND_STRING("Campo elécrico sube mejor estadística.")),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_GOOD_AS_GOLD] =
    {
        .name = MOD_PICK(_("Good as Gold"), _("Cuerpo áureo")),
        .description = MOD_PICK(COMPOUND_STRING("Immunity to status moves."), COMPOUND_STRING("Evita movimientos de estado.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_VESSEL_OF_RUIN] =
    {
        .name = MOD_PICK(_("Vessel of Ruin"), _("Caldero debacle")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces others' Sp. Atk."), COMPOUND_STRING("Reduce ataque especial rival.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SWORD_OF_RUIN] =
    {
        .name = MOD_PICK(_("Sword of Ruin"), _("Espada debacle")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces others' Defense."), COMPOUND_STRING("Reduce defensa rival.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_TABLETS_OF_RUIN] =
    {
        .name = MOD_PICK(_("Tablets of Ruin"), _("Tablilla debacle")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces others' Attack."), COMPOUND_STRING("Reduce ataque rival.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_BEADS_OF_RUIN] =
    {
        .name = MOD_PICK(_("Beads of Ruin"), _("Abalorio debacle")),
        .description = MOD_PICK(COMPOUND_STRING("Reduces others' Sp. Def."), COMPOUND_STRING("Reduce defensa especial rival.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_ORICHALCUM_PULSE] =
    {
        .name = MOD_PICK(_("Orichalcum Pulse"), _("Latido oricalco")),
        .description = MOD_PICK(COMPOUND_STRING("Summons sun and ups Atk."), COMPOUND_STRING("Invoca el Sol en combate.")),
        .aiRating = 8,
    },

    [ABILITY_HADRON_ENGINE] =
    {
        .name = MOD_PICK(_("Hadron Engine"), _("Motor hadrónico")),
        .description = MOD_PICK(COMPOUND_STRING("Electr. Surge & ups Sp. Atk."), COMPOUND_STRING("Pone campo eléctrico y potencia.")),
        .aiRating = 8,
    },

    [ABILITY_OPPORTUNIST] =
    {
        .name = MOD_PICK(_("Opportunist"), _("Oportunista")),
        .description = MOD_PICK(COMPOUND_STRING("Copies a foe's stat boost."), COMPOUND_STRING("Copia cambios de estadísticas rivales.")),
        .aiRating = 5,
    },

    [ABILITY_CUD_CHEW] =
    {
        .name = MOD_PICK(_("Cud Chew"), _("Rumia")),
        .description = MOD_PICK(COMPOUND_STRING("Eats Berry again next turn."), COMPOUND_STRING("Consume una baya ya usada.")),
        .aiRating = 4,
    },

    [ABILITY_SHARPNESS] =
    {
        .name = MOD_PICK(_("Sharpness"), _("Cortante")),
        .description = MOD_PICK(COMPOUND_STRING("Powers up slicing moves."), COMPOUND_STRING("Potencia cortes.")),
        .aiRating = 7,
    },

    [ABILITY_SUPREME_OVERLORD] =
    {
        .name = MOD_PICK(_("Supreme Overlord"), _("General supremo")),
        .description = MOD_PICK(COMPOUND_STRING("Fainted partners up power."), COMPOUND_STRING("Recupera fuerza de caídos.")),
        .aiRating = 6,
    },

    [ABILITY_COSTAR] =
    {
        .name = MOD_PICK(_("Costar"), _("Unísono")),
        .description = MOD_PICK(COMPOUND_STRING("Copies ally's stat changes."), COMPOUND_STRING("Copia cambios aliados de estadísticas.")),
        .aiRating = 5,
    },

    [ABILITY_TOXIC_DEBRIS] =
    {
        .name = MOD_PICK(_("Toxic Debris"), _("Capa tóxica")),
        .description = MOD_PICK(COMPOUND_STRING("Lays poison spikes if hit."), COMPOUND_STRING("Al golpear, caen puás tóxicas.")),
        .aiRating = 4,
    },

    [ABILITY_ARMOR_TAIL] =
    {
        .name = MOD_PICK(_("Armor Tail"), _("Cola armadura")),
        .description = MOD_PICK(COMPOUND_STRING("Allies block priority moves."), COMPOUND_STRING("Protege de la prioridad.")),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_EARTH_EATER] =
    {
        .name = MOD_PICK(_("Earth Eater"), _("Geofagia")),
        .description = MOD_PICK(COMPOUND_STRING("Restores if hit by Ground."), COMPOUND_STRING("Come Tierra para curarse.")),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_MYCELIUM_MIGHT] =
    {
        .name = MOD_PICK(_("Mycelium Might"), _("Poder fúngico")),
        .description = MOD_PICK(COMPOUND_STRING("Status moves can't fail."), COMPOUND_STRING("Movimientos de estado no fallan.")),
        .aiRating = 2,
    },

    [ABILITY_HOSPITALITY] =
    {
        .name = MOD_PICK(_("Hospitality"), _("Hospitalidad")),
        .description = MOD_PICK(COMPOUND_STRING("Restores ally's HP on entry."), COMPOUND_STRING("Recupera PS de aliados.")),
        .aiRating = 5,
    },

    [ABILITY_MINDS_EYE] =
    {
        .name = MOD_PICK(_("Mind's Eye"), _("Ojo mental")),
        .description = MOD_PICK(COMPOUND_STRING("Grants Foresight."), COMPOUND_STRING("Vista lince + Intrépido.")),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_TEAL_MASK] =
    {
        .name = MOD_PICK(_("Embody Aspect"), _("Evocarrecuerdos")),
        .description = MOD_PICK(COMPOUND_STRING("Terastal raises Speed."), COMPOUND_STRING("Aumenta velocidad")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_HEARTHFLAME_MASK] =
    {
        .name = MOD_PICK(_("Embody Aspect"), _("Evocarrecuerdos")),
        .description = MOD_PICK(COMPOUND_STRING("Terastal raises Attack."), COMPOUND_STRING("Aumenta ataque.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_WELLSPRING_MASK] =
    {
        .name = MOD_PICK(_("Embody Aspect"), _("Evocarrecuerdos")),
        .description = MOD_PICK(COMPOUND_STRING("Terastal raises Sp. Def."), COMPOUND_STRING("Aumenta defensa especial.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_CORNERSTONE_MASK] =
    {
        .name = MOD_PICK(_("Embody Aspect"), _("Evocarrecuerdos")),
        .description = MOD_PICK(COMPOUND_STRING("Terastal raises Defense."), COMPOUND_STRING("Aumenta defensa.")),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_TOXIC_CHAIN] =
    {
        .name = MOD_PICK(_("Toxic Chain"), _("Cadena tóxica")),
        .description = MOD_PICK(COMPOUND_STRING("Attacks may badly poison."), COMPOUND_STRING("Ataques pueden envenenar.")),
        .aiRating = 8,
    },

    [ABILITY_SUPERSWEET_SYRUP] =
    {
        .name = MOD_PICK(_("Supersweet Syrup"), _("Néctar dulce")),
        .description = MOD_PICK(COMPOUND_STRING("Lowers foes' evasion once."), COMPOUND_STRING("Baja la evasion rival.")),
        .aiRating = 5,
    },

    [ABILITY_TERA_SHIFT] =
    {
        .name = MOD_PICK(_("Tera Shift"), _("Teracambio")),
        .description = MOD_PICK(COMPOUND_STRING("Changes form on entry."), COMPOUND_STRING("Teracristaliza al entrar.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_TERA_SHELL] =
    {
        .name = MOD_PICK(_("Tera Shell"), _("Teracaparazón")),
        .description = MOD_PICK(COMPOUND_STRING("Resists all types at full HP."), COMPOUND_STRING("Si PS al 100%, resiste ataques.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .breakable = TRUE,
    },

    [ABILITY_TERAFORM_ZERO] =
    {
        .name = MOD_PICK(_("Teraform Zero"), _("Teraformación 0")),
        .description = MOD_PICK(COMPOUND_STRING("Zeroes weather and terrain."), COMPOUND_STRING("Elimina clima y terreno.")),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_POISON_PUPPETEER] =
    {
        .name = MOD_PICK(_("Poison Puppeteer"), _("Títere tóxico")),
        .description = MOD_PICK(COMPOUND_STRING("Poisoning also confuses."), COMPOUND_STRING("Confunde si envenena.")),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_PIERCING_DRILL] =
    {
        .name = _("Piercing Drill"),
        .description = COMPOUND_STRING("Contact evades protection."),
    },

    [ABILITY_DRAGONIZE] =
    {
        .name = _("Dragonize"),
        .description = COMPOUND_STRING("Normal moves turn Dragon."),
    },

    [ABILITY_EELEVATE] =
    {
        .name = _("Eelevate"),
        .description = COMPOUND_STRING("Levitate and Beast Boost."),
    },

    [ABILITY_314] =
    {
        .name = _("-------"),
        .description = COMPOUND_STRING("No special ability."),
    },

    [ABILITY_MEGA_SOL] =
    {
        .name = _("Mega Sol"),
        .description = COMPOUND_STRING("Acts like under sun."),
    },

    [ABILITY_FIRE_MANE] =
    {
        .name = _("Fire Mane"),
        .description = COMPOUND_STRING("Ups Fire-type moves."),
    },

    [ABILITY_317] =
    {
        .name = _("-------"),
        .description = COMPOUND_STRING("No special ability."),
    },

    [ABILITY_SPICY_SPRAY] =
    {
        .name = _("Spicy Spray"),
        .description = COMPOUND_STRING("Burns the foe when damaged."),
    },

    [ABILITY_AURA_GUARD] =
    {
        .name = _("Aura Guard"),
        .description = COMPOUND_STRING("Halves damage from contact."),
    },
};
