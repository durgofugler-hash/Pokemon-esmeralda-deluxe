#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_ai_record.h"
#include "battle_controllers.h"
#include "battle_message.h"
#include "battle_partner.h"
#include "battle_setup.h"
#include "battle_special.h"
#include "battle_z_move.h"
#include "data.h"
#include "event_data.h"
#include "frontier_util.h"
#include "graphics.h"
#include "international_string_util.h"
#include "item.h"
#include "link.h"
#include "menu.h"
#include "palette.h"
#include "recorded_battle.h"
#include "string_util.h"
#include "strings.h"
#include "test_runner.h"
#include "text.h"
#include "trainer_hill.h"
#include "trainer_slide.h"
#include "trainer_tower.h"
#include "window.h"
#include "line_break.h"
#include "constants/abilities.h"
#include "constants/battle_dome.h"
#include "constants/battle_string_ids.h"
#include "constants/frontier_util.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/trainers.h"
#include "constants/trainer_hill.h"
#include "constants/weather.h"

struct BattleWindowText
{
    u8 fillValue;
    u8 fontId;
    u8 x;
    u8 y;
    union {
        struct {
            DEPRECATED("Use color.background instead") u8 bgColor;
            DEPRECATED("Use color.foreground instead") u8 fgColor;
            DEPRECATED("Use color.shadow instead") u8 shadowColor;
            DEPRECATED("Use color.accent instead") u8 accentColor;
        };
        union TextColor color;
    };
    u8 letterSpacing;
    u8 lineSpacing;
    u8 speed;
};

#if TESTING
EWRAM_DATA u16 sBattlerAbilities[MAX_BATTLERS_COUNT] = {0};
#else
static EWRAM_DATA u16 sBattlerAbilities[MAX_BATTLERS_COUNT] = {0};
#endif
EWRAM_DATA struct BattleMsgData *gBattleMsgDataPtr = NULL;

// todo: make some of those names less vague: attacker/target vs pkmn, etc.

static const u8 sText_EmptyString4[] = _("");

const u8 gText_PkmnsXPreventsSwitching[] = _("{B_BUFF1} is preventing switching out with its {B_LAST_ABILITY} Ability!\p");
const u8 gText_StatSharply[] = _(" sharply");
const u8 gText_StatRose[] = _("rose!");
const u8 gText_StatFell[] = _("fell!");
const u8 gText_DefendersStatRose[] = _("{B_DEF_NAME_WITH_PREFIX}'s {B_BUFF1} rose{B_BUFF2}!");
static const u8 sText_GotAwaySafely[] = _("{PLAY_SE SE_FLEE}You got away safely!\p");
static const u8 sText_PlayerDefeatedLinkTrainer[] = _("You defeated {B_LINK_OPPONENT1_NAME}!");
static const u8 sText_TwoLinkTrainersDefeated[] = _("You defeated {B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME}!");
static const u8 sText_PlayerLostAgainstLinkTrainer[] = _("You lost against {B_LINK_OPPONENT1_NAME}!");
static const u8 sText_PlayerLostToTwo[] = _("You lost to {B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME}!");
static const u8 sText_PlayerBattledToDrawLinkTrainer[] = _("You battled to a draw against {B_LINK_OPPONENT1_NAME}!");
static const u8 sText_PlayerBattledToDrawVsTwo[] = _("You battled to a draw against {B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME}!");
static const u8 sText_WildFled[] = _("{PLAY_SE SE_FLEE}{B_LINK_OPPONENT1_NAME} fled!"); //not in gen 5+, replaced with match was forfeited text
static const u8 sText_TwoWildFled[] = _("{PLAY_SE SE_FLEE}{B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME} fled!"); //not in gen 5+, replaced with match was forfeited text
static const u8 sText_PlayerDefeatedLinkTrainerTrainer1[] = _("You defeated {B_TRAINER1_NAME_WITH_CLASS}!\p");
static const u8 sText_OpponentMon1Appeared[] = _("{B_OPPONENT_MON1_NAME} appeared!\p");
static const u8 sText_WildPkmnAppeared[] = _("You encountered a wild {B_OPPONENT_MON1_NAME}!\p");
static const u8 sText_LegendaryPkmnAppeared[] = _("You encountered a wild {B_OPPONENT_MON1_NAME}!\p");
static const u8 sText_WildPkmnAppearedPause[] = _("You encountered a wild {B_OPPONENT_MON1_NAME}!{PAUSE 127}");
static const u8 sText_TwoWildPkmnAppeared[] = _("Oh! A wild {B_OPPONENT_MON1_NAME} and {B_OPPONENT_MON2_NAME} appeared!\p");
static const u8 sText_GhostAppearedCantId[] = _("The GHOST appeared!\pDarn!\nThe GHOST can't be ID'd!\p");
static const u8 sText_TheGhostAppeared[] = _("The GHOST appeared!\p");
static const u8 sText_Trainer1WantsToBattle[] = _("You are challenged by {B_TRAINER1_NAME_WITH_CLASS}!\p");
static const u8 sText_LinkTrainerWantsToBattle[] = _("You are challenged by {B_LINK_OPPONENT1_NAME}!");
static const u8 sText_TwoLinkTrainersWantToBattle[] = _("You are challenged by {B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME}!");
static const u8 sText_Trainer1SentOutPkmn[] = _("{B_TRAINER1_NAME_WITH_CLASS} sent out {B_OPPONENT_MON1_NAME}!");
static const u8 sText_Trainer1SentOutTwoPkmn[] = _("{B_TRAINER1_NAME_WITH_CLASS} sent out {B_OPPONENT_MON1_NAME} and {B_OPPONENT_MON2_NAME}!");
static const u8 sText_Trainer1SentOutPkmn2[] = _("{B_TRAINER1_NAME_WITH_CLASS} sent out {B_BUFF1}!");
static const u8 sText_LinkTrainerIntroSendOutPkmn[] = _("{B_LINK_OPPONENT1_NAME} sent out {B_LINK_OPPONENT_MON1_NAME}!");
static const u8 sText_LinkTrainerSentOutPkmn[] = _("{B_LINK_OPPONENT1_NAME} sent out {B_BUFF1}!");
static const u8 sText_LinkTrainer2SentOutPkmn2[] = _("{B_LINK_OPPONENT2_NAME} sent out {B_BUFF1}!");
static const u8 sText_LinkTrainerSentOutTwoPkmn[] = _("{B_LINK_OPPONENT1_NAME} sent out {B_OPPONENT_MON1_NAME} and {B_OPPONENT_MON2_NAME}!");
static const u8 sText_TwoLinkTrainersIntroSendOutPkmn[] = _("{B_LINK_OPPONENT1_NAME} sent out {B_LINK_OPPONENT_MON1_NAME}! {B_LINK_OPPONENT2_NAME} sent out {B_LINK_OPPONENT_MON2_NAME}!");
static const u8 sText_LinkTrainerSentOutPkmn2[] = _("{B_LINK_OPPONENT1_NAME} sent out {B_LINK_OPPONENT_MON2_NAME}!");
static const u8 sText_LinkTrainerMultiSentOutPkmn[] = _("{B_LINK_SCR_TRAINER_NAME} sent out {B_BUFF1}!");
static const u8 sText_GoPkmn[] = _("Go! {B_PLAYER_MON1_NAME}!");
static const u8 sText_GoTwoPkmn[] = _("Go! {B_PLAYER_MON1_NAME} and {B_PLAYER_MON2_NAME}!");
static const u8 sText_GoPkmn2[] = _("Go! {B_BUFF1}!");
static const u8 sText_DoItPkmn[] = _("You're in charge, {B_BUFF1}!");
static const u8 sText_GoForItPkmn[] = _("Go for it, {B_BUFF1}!");
static const u8 sText_BeCarefulPkmn[] = _("Be careful, {B_PLAYER_MON1_NAME}!");
static const u8 sText_JustALittleMorePkmn[] = _("Just a little more! Hang in there, {B_BUFF1}!"); //currently unused, will require code changes
static const u8 sText_YourFoesWeakGetEmPkmn[] = _("Your opponent's weak! Get 'em, {B_BUFF1}!");
static const u8 sText_LinkPartnerSentOutPkmn1GoPkmn[] = _("{B_LINK_PARTNER_NAME} sent out {B_LINK_PLAYER_MON1_NAME}! Go, {B_LINK_PLAYER_MON2_NAME}!");
static const u8 sText_LinkPartnerSentOutPkmn2GoPkmn[] = _("{B_LINK_PARTNER_NAME} sent out {B_LINK_PLAYER_MON2_NAME}! Go, {B_LINK_PLAYER_MON1_NAME}!");
static const u8 sText_LinkPartnerSentOutPkmn1[] = _("{B_LINK_PARTNER_NAME} sent out {B_BUFF1}!");
static const u8 sText_LinkPartnerSentOutPkmn2[] = _("{B_LINK_PARTNER_NAME} sent out {B_BUFF1}!");
static const u8 sText_LinkPartnerWithdrewPkmn1[] = _("{B_LINK_PARTNER_NAME} withdrew {B_LINK_PLAYER_MON1_NAME}!");
static const u8 sText_LinkPartnerWithdrewPkmn2[] = _("{B_LINK_PARTNER_NAME} withdrew {B_LINK_PLAYER_MON2_NAME}!");
static const u8 sText_PkmnSwitchOut[] = _("{B_BUFF1}, switch out! Come back!"); //currently unused, I believe its used for when you switch on a Pokémon in shift mode
static const u8 sText_PkmnThatsEnough[] = _("{B_BUFF1}, that's enough! Come back!");
static const u8 sText_PkmnComeBack[] = _("{B_BUFF1}, come back!");
static const u8 sText_PkmnOkComeBack[] = _("OK, {B_BUFF1}! Come back!");
static const u8 sText_PkmnGoodComeBack[] = _("Good job, {B_BUFF1}! Come back!");
static const u8 sText_Trainer1WithdrewPkmn[] = _("{B_TRAINER1_NAME_WITH_CLASS} withdrew {B_BUFF1}!");
static const u8 sText_Trainer2WithdrewPkmn[] = _("{B_TRAINER2_NAME_WITH_CLASS} withdrew {B_BUFF1}!");
static const u8 sText_LinkTrainer1WithdrewPkmn[] = _("{B_LINK_OPPONENT1_NAME} withdrew {B_BUFF1}!");
static const u8 sText_LinkTrainer2WithdrewPkmn[] = _("{B_LINK_OPPONENT2_NAME} withdrew {B_BUFF1}!");
static const u8 sText_WildPkmnPrefix[] = _("The wild ");
static const u8 sText_FoePkmnPrefix[] = _("The opposing ");
static const u8 sText_WildPkmnPrefixLower[] = _("the wild ");
static const u8 sText_FoePkmnPrefixLower[] = _("the opposing ");
static const u8 sText_EmptyString8[] = _("");
static const u8 sText_FoePkmnPrefix2[] = _("Opposing");
static const u8 sText_AllyPkmnPrefix[] = _("Ally");
static const u8 sText_FoePkmnPrefix3[] = _("Opposing");
static const u8 sText_AllyPkmnPrefix2[] = _("Ally");
static const u8 sText_FoePkmnPrefix4[] = _("Opposing");
static const u8 sText_AllyPkmnPrefix3[] = _("Ally");
static const u8 sText_AttackerUsedX[] = _("{B_ATK_NAME_WITH_PREFIX} used {B_BUFF3}!");
static const u8 sText_ExclamationMark[] = _("!");
static const u8 sText_ExclamationMark2[] = _("!");
static const u8 sText_ExclamationMark3[] = _("!");
static const u8 sText_ExclamationMark4[] = _("!");
static const u8 sText_ExclamationMark5[] = _("!");
static const u8 sText_HP[] = _("HP");
static const u8 sText_Attack[] = _("Attack");
static const u8 sText_Defense[] = _("Defense");
static const u8 sText_Speed[] = _("Speed");
static const u8 sText_SpAttack[] = _("Sp. Atk");
static const u8 sText_SpDefense[] = _("Sp. Def");
static const u8 sText_Accuracy[] = _("accuracy");
static const u8 sText_Evasiveness[] = _("evasiveness");

const u8 *const gStatNamesTable[NUM_BATTLE_STATS] =
{
    [STAT_HP]      = sText_HP,
    [STAT_ATK]     = sText_Attack,
    [STAT_DEF]     = sText_Defense,
    [STAT_SPEED]   = sText_Speed,
    [STAT_SPATK]   = sText_SpAttack,
    [STAT_SPDEF]   = sText_SpDefense,
    [STAT_ACC]     = sText_Accuracy,
    [STAT_EVASION] = sText_Evasiveness,
};
const u8 *const gPokeblockWasTooXStringTable[FLAVOR_COUNT] =
{
    [FLAVOR_SPICY]  = COMPOUND_STRING("was too spicy!"),
    [FLAVOR_DRY]    = COMPOUND_STRING("was too dry!"),
    [FLAVOR_SWEET]  = COMPOUND_STRING("was too sweet!"),
    [FLAVOR_BITTER] = COMPOUND_STRING("was too bitter!"),
    [FLAVOR_SOUR]   = COMPOUND_STRING("was too sour!"),
};

static const u8 sText_Someones[] = _("someone's");
static const u8 sText_Lanettes[] = _("LANETTE's"); //no decapitalize until it is everywhere
static const u8 sText_Bills[] = _("BILL's");
static const u8 sText_EnigmaBerry[] = _("ENIGMA BERRY"); //no decapitalize until it is everywhere
static const u8 sText_BerrySuffix[] = _(" BERRY"); //no decapitalize until it is everywhere
const u8 gText_EmptyString3[] = _("");

static const u8 sText_TwoInGameTrainersDefeated[] = _("You defeated {B_TRAINER1_NAME_WITH_CLASS} and {B_TRAINER2_NAME_WITH_CLASS}!\p");

// New battle strings.
const u8 gText_drastically[] = _(" drastically");
const u8 gText_severely[] = _("severely ");
static const u8 sText_TerrainReturnedToNormal[] = _("The terrain returned to normal!"); // Unused

const u8 *const gBattleStringsTable[STRINGID_COUNT] =
{
    [STRINGID_TRAINER1LOSETEXT]                     = COMPOUND_STRING("{B_TRAINER1_LOSE_TEXT}"),
    [STRINGID_PKMNGAINEDEXP]                        = MOD_PICK(COMPOUND_STRING("{B_BUFF1} gained{B_BUFF2} {B_BUFF3} Exp. Points!\p"), COMPOUND_STRING("{B_BUFF1} ha ganado {B_BUFF3} puntos de experiencia{B_BUFF2}.")),
    [STRINGID_PKMNGREWTOLV]                         = MOD_PICK(COMPOUND_STRING("{B_BUFF1} grew to Lv. {B_BUFF2}!{WAIT_SE}\p"), COMPOUND_STRING("¡{B_BUFF1} subió al nivel {B_BUFF2}!{WAIT_SE}")),
    [STRINGID_PKMNLEARNEDMOVE]                      = MOD_PICK(COMPOUND_STRING("{B_BUFF1} learned {B_BUFF2}!{WAIT_SE}\p"), COMPOUND_STRING("¡{B_BUFF1} aprendió {B_BUFF2}!{WAIT_SE}\p")),
    [STRINGID_TRYTOLEARNMOVE1]                      = MOD_PICK(COMPOUND_STRING("{B_BUFF1} wants to learn the move {B_BUFF2}.\p"), COMPOUND_STRING("{B_BUFF1} intenta aprender {B_BUFF2}.\p")),
    [STRINGID_TRYTOLEARNMOVE2]                      = MOD_PICK(COMPOUND_STRING("However, {B_BUFF1} already knows four moves.\p"), COMPOUND_STRING("Pero {B_BUFF1} no puede aprender más de cuatro movimientos.\p")),
    [STRINGID_TRYTOLEARNMOVE3]                      = MOD_PICK(COMPOUND_STRING("Should another move be forgotten and replaced with {B_BUFF2}?"), COMPOUND_STRING("¿Quieres sustituir uno de esos movimientos por {B_BUFF2}?")),
    [STRINGID_PKMNFORGOTMOVE]                       = MOD_PICK(COMPOUND_STRING("{B_BUFF1} forgot {B_BUFF2}…\p"), COMPOUND_STRING("{B_BUFF1} olvidó {B_BUFF2}.\p")),
    [STRINGID_STOPLEARNINGMOVE]                     = MOD_PICK(COMPOUND_STRING("{PAUSE 32}Do you want to give up on having {B_BUFF1} learn {B_BUFF2}?"), COMPOUND_STRING("¿{PAUSE 32}Deja de aprender {B_BUFF2}?")),
    [STRINGID_DIDNOTLEARNMOVE]                      = MOD_PICK(COMPOUND_STRING("{B_BUFF1} did not learn {B_BUFF2}.\p"), COMPOUND_STRING("{B_BUFF1} no aprendió {B_BUFF2}.\p")),
    [STRINGID_PKMNLEARNEDMOVE2]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} learned {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} aprendió {B_BUFF1}!")),
    [STRINGID_PKMNPROTECTEDITSELF]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} protected itself!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se ha protegido!")),
    [STRINGID_ITDOESNTAFFECT]                       = MOD_PICK(COMPOUND_STRING("It doesn't affect {B_DEF_NAME_WITH_PREFIX2}…"), COMPOUND_STRING("No afecta a {B_DEF_NAME_WITH_PREFIX}…")),
    [STRINGID_ITDOESNTAFFECTSCR]                    = COMPOUND_STRING("It doesn't affect {B_SCR_NAME_WITH_PREFIX2}…"),
    [STRINGID_ITDOESNTAFFECTEFF]                    = COMPOUND_STRING("It doesn't affect {B_EFF_NAME_WITH_PREFIX2}…"),
    [STRINGID_BATTLERFAINTED]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} fainted!\p"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se debilitó!\p")),
    [STRINGID_PLAYERGOTMONEY]                       = MOD_PICK(COMPOUND_STRING("You got ¥{B_BUFF1} for winning!\p"), COMPOUND_STRING("¡{B_PLAYER_NAME} ganó ¥{B_BUFF1}!\p")),
    [STRINGID_PLAYERWHITEOUT]                       = MOD_PICK(COMPOUND_STRING("You have no more Pokémon that can fight!\p"), COMPOUND_STRING("¡A {B_PLAYER_NAME} no le quedan Pokémon!\p")),
    [STRINGID_PLAYERWHITEOUT2_WILD]                 = MOD_PICK(COMPOUND_STRING("You panicked and dropped ¥{B_BUFF1}…"), COMPOUND_STRING("Saliste corriendo y perdiste ¥{B_BUFF1}…")),
    [STRINGID_PLAYERWHITEOUT2_TRAINER]              = MOD_PICK(COMPOUND_STRING("You gave ¥{B_BUFF1} to the winner…"), COMPOUND_STRING("Le diste ¥{B_BUFF1} al ganador…")),
    [STRINGID_PLAYERWHITEOUT3]                      = MOD_PICK(COMPOUND_STRING("You were overwhelmed by your defeat!"), COMPOUND_STRING("¡Quedaste abrumado por la derrota!")),
    [STRINGID_PREVENTSESCAPE]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} prevents escape with {B_SCR_ABILITY}!\p"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} impide escapar con {B_SCR_ABILITY}!\p")),
    [STRINGID_HITXTIMES]                            = MOD_PICK(COMPOUND_STRING("The Pokémon was hit {B_BUFF1} time{B_BUFF2}!"), COMPOUND_STRING("Nº de golpes: {B_BUFF1}.")),
    [STRINGID_PKMNFELLASLEEP]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell asleep!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} se durmió!")),
    [STRINGID_PKMNMADESLEEP]                        = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} made {B_EFF_NAME_WITH_PREFIX2} sleep!"), COMPOUND_STRING("¡{B_BUFF1} de {B_SCR_NAME_WITH_PREFIX} durmió a {B_EFF_NAME_WITH_PREFIX2}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNALREADYASLEEP]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is already asleep!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} está dormido!")),
    [STRINGID_PKMNALREADYASLEEP2]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is already asleep!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está dormido!")),
    [STRINGID_PKMNWASPOISONED]                      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was poisoned!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} fue envenenado!")),
    [STRINGID_PKMNPOISONEDBY]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was poisoned by {B_SCR_NAME_WITH_PREFIX2}'s {B_BUFF1}!"), COMPOUND_STRING("¡{B_BUFF1} de {B_SCR_NAME_WITH_PREFIX} envenenó a {B_EFF_NAME_WITH_PREFIX}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNHURTBYPOISON]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by its poisoning!"), COMPOUND_STRING("¡El veneno resta salud a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNALREADYPOISONED]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is already poisoned!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} está envenenado.")),
    [STRINGID_PKMNBADLYPOISONED]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was badly poisoned!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} fue gravemente envenenado!")),
    [STRINGID_PKMNENERGYDRAINED]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} had its energy drained!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha perdido energía!")),
    [STRINGID_PKMNWASBURNED]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was burned!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} se ha quemado!")),
    [STRINGID_PKMNBURNEDBY]                         = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} burned {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} de {B_SCR_NAME_WITH_PREFIX} quemó a {B_EFF_NAME_WITH_PREFIX}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNHURTBYBURN]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by its burn!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se resiente de la quemadura!")),
    [STRINGID_PKMNWASFROZEN]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was frozen solid!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} fue congelado!")),
    [STRINGID_PKMNFROZENBY]                         = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} froze {B_EFF_NAME_WITH_PREFIX2} solid!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} de {B_SCR_NAME_WITH_PREFIX} congeló a {B_EFF_NAME_WITH_PREFIX} solid!")), //not in gen 5+, ability popup
    [STRINGID_PKMNISFROZEN]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is frozen solid!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está congelado!")),
    [STRINGID_PKMNWASDEFROSTED]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} thawed out!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ya no está congelado!")),
    [STRINGID_PKMNWASDEFROSTEDBY]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_CURRENT_MOVE} melted the ice!"), COMPOUND_STRING("¡{B_CURRENT_MOVE} descongeló a{B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNWASPARALYZED]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is paralyzed, so it may be unable to move!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} está paralizado! ¡Quizás no se mueva!")),
    [STRINGID_PKMNWASPARALYZEDBY]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} paralyzed {B_EFF_NAME_WITH_PREFIX2}, so it may be unable to move!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} de {B_SCR_NAME_WITH_PREFIX} paralizó a {B_EFF_NAME_WITH_PREFIX}! ¡Quizás no se mueva!")), //not in gen 5+, ability popup
    [STRINGID_PKMNISPARALYZED]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} couldn't move because it's paralyzed!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está paralizado! ¡No se puede mover!")),
    [STRINGID_PKMNISALREADYPARALYZED]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is already paralyzed!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ya está paralizado!")),
    [STRINGID_PKMNHEALEDPARALYSIS]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was cured of paralysis!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ya no está paralizado!")),
    [STRINGID_STATSWONTINCREASE]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} won't go any higher!"), COMPOUND_STRING("¡{B_BUFF1} de {B_ATK_NAME_WITH_PREFIX} no subirá más!")),
    [STRINGID_STATSWONTDECREASE]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} won't go any lower!"), COMPOUND_STRING("¡{B_BUFF1} de {B_DEF_NAME_WITH_PREFIX} no bajará más!")),
    [STRINGID_PKMNISCONFUSED]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is confused!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está confuso!")),
    [STRINGID_PKMNHEALEDCONFUSION]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} snapped out of its confusion!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ya no está confuso!")),
    [STRINGID_PKMNWASCONFUSED]                      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became confused!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} se encuentra confuso!")),
    [STRINGID_PKMNALREADYCONFUSED]                  = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is already confused!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ya está confuso!")),
    [STRINGID_PKMNFELLINLOVE]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell in love!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se ha enamorado!")),
    [STRINGID_PKMNINLOVE]                           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is in love with {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha enamorado de {B_SCR_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNIMMOBILIZEDBYLOVE]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is immobilized by love!"), COMPOUND_STRING("¡El amor impide que {B_ATK_NAME_WITH_PREFIX} ataque!")),
    [STRINGID_PKMNCHANGEDTYPE]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} transformed into the {B_BUFF1} type!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha cambiado al tipo {B_BUFF1}!")),
    [STRINGID_PKMNFLINCHED]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} flinched and couldn't move!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} retrocedió!")),
    [STRINGID_PKMNREGAINEDHEALTH]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s HP was restored."), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} recuperó salud!")),
    [STRINGID_PKMNHPFULL]                           = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s HP is full!"), COMPOUND_STRING("¡Los PS de {B_DEF_NAME_WITH_PREFIX} están al máximo!")),
    [STRINGID_EFFBATTLERHPFULL]                     = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s HP is full!"),
    [STRINGID_PKMNRAISEDSPDEF]                      = MOD_PICK(COMPOUND_STRING("Light Screen made {B_ATK_TEAM2} side stronger against special moves!"), COMPOUND_STRING("¡{B_CURRENT_MOVE} de {B_ATK_PREFIX2} subió la Def. Esp.!")),
    [STRINGID_PKMNRAISEDDEF]                        = MOD_PICK(COMPOUND_STRING("Reflect made {B_ATK_TEAM2} side stronger against physical moves!"), COMPOUND_STRING("¡{B_CURRENT_MOVE} de {B_ATK_PREFIX2} subió la Defensa!")),
    [STRINGID_PKMNAURORAVEIL]                       = COMPOUND_STRING("Aurora Veil made {B_ATK_TEAM2} side stronger against physical and special moves!"),
    [STRINGID_PKMNCOVEREDBYVEIL]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_TEAM1} side became cloaked in a mystical veil!"), COMPOUND_STRING("¡{B_ATK_PREFIX2} se protegió con un Velo!")),
    [STRINGID_PKMNUSEDSAFEGUARD]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is protected by Safeguard!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} está protegido por Velo Sagrado!")),
    [STRINGID_PKMNSAFEGUARDEXPIRED]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_TEAM1} side is no longer protected by the mystical veil!"), COMPOUND_STRING("¡Velo Sagrado de {B_ATK_PREFIX3} dejó de funcionar!")),
    [STRINGID_PKMNWENTTOSLEEP]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} went to sleep!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se fue a dormir!")), //not in gen 5+
    [STRINGID_PKMNSLEPTHEALTHY]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} slept and restored its HP!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} recuperó salud durmiendo!")),
    [STRINGID_PKMNWHIPPEDWHIRLWIND]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} whipped up a whirlwind!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} provocó un remolino!")),
    [STRINGID_PKMNTOOKSUNLIGHT]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} absorbed light!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} absorbió luz solar!")),
    [STRINGID_PKMNLOWEREDHEAD]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} tucked in its head!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} bajó la cabeza!")),
    [STRINGID_PKMNFLEWHIGH]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} flew up high!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} voló muy alto!")),
    [STRINGID_PKMNDUGHOLE]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} burrowed its way under the ground!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ocultó en un agujero!")),
    [STRINGID_PKMNSQUEEZEDBYBIND]                   = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was squeezed by {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡Atadura de {B_ATK_NAME_WITH_PREFIX} oprime a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNTRAPPEDINVORTEX]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became trapped in the vortex!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue atrapado en el torbellino!")),
    [STRINGID_PKMNWRAPPEDBY]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was wrapped by {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue atrapado por Repetición de {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNCLAMPED]                          = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} clamped down on {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} atenazó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNHURTBY]                           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by {B_BUFF1}!"), COMPOUND_STRING("¡{B_BUFF1} ha herido a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNFREEDFROM]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was freed from {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se liberó de {B_BUFF1}!")),
    [STRINGID_PKMNCRASHED]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} kept going and crashed!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} falló y se cayó!")),
    [STRINGID_PKMNSHROUDEDINMIST]                   = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} surrounds itself with a protective mist!"),
    [STRINGID_PKMNPROTECTEDBYMIST]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is protected by the mist!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se ha protegido con Neblina!")),
    [STRINGID_PKMNGETTINGPUMPED]                    = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is getting pumped!"),
    [STRINGID_PKMNHITWITHRECOIL]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was damaged by the recoil!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} también se ha hecho daño!")),
    [STRINGID_PKMNPROTECTEDITSELF2]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} protected itself!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se está protegiendo!")),
    [STRINGID_PKMNBUFFETEDBYSANDSTORM]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is buffeted by the sandstorm!"), COMPOUND_STRING("¡Tormenta Arena zarandea a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNPELTEDBYHAIL]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is buffeted by the hail!"), COMPOUND_STRING("¡Granizo golpea a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSEEDED]                           = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was seeded!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue infectado!")),
    [STRINGID_PKMNAVOIDEDATTACK]                    = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} avoided the attack!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} evitó el ataque!")),
    [STRINGID_BATTLERAVOIDEDATTACK]                 = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} avoided the attack!"),
    [STRINGID_EFFBATTLERAVOIDEDATTACK]              = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} avoided the attack!"),
    [STRINGID_PKMNSAPPEDBYLEECHSEED]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s health is sapped by Leech Seed!"), COMPOUND_STRING("¡Drenadoras restó salud a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNFASTASLEEP]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is fast asleep."), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} está dormido como un tronco.")),
    [STRINGID_PKMNWOKEUP]                           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} woke up!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se despertó!")),
    [STRINGID_PKMNWOKEUPINUPROAR]                   = MOD_PICK(COMPOUND_STRING("The uproar woke {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡Alboroto despertó a {B_EFF_NAME_WITH_PREFIX2}!")),
    [STRINGID_PKMNCAUSEDUPROAR]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} caused an uproar!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} montó un Alboroto!")),
    [STRINGID_PKMNMAKINGUPROAR]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is making an uproar!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está montando un Alboroto!")),
    [STRINGID_PKMNCALMEDDOWN]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} calmed down."), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se tranquilizó.")),
    [STRINGID_PKMNSTOCKPILED]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} stockpiled {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} reservó {B_BUFF1}!")),
    [STRINGID_PKMNCANTSLEEPINUPROAR2]               = MOD_PICK(COMPOUND_STRING("But {B_DEF_NAME_WITH_PREFIX2} can't sleep in an uproar!"), COMPOUND_STRING("¡Pero {B_DEF_NAME_WITH_PREFIX} no puede dormir con el Alboroto!")),
    [STRINGID_UPROARKEPTPKMNAWAKE]                  = MOD_PICK(COMPOUND_STRING("But the uproar kept {B_DEF_NAME_WITH_PREFIX2} awake!"), COMPOUND_STRING("¡Pero el Alboroto mantuvo despierto a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSTAYEDAWAKEUSING]                 = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} stayed awake!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se mantuvo despierto con {B_DEF_ABILITY}!")),
    [STRINGID_PKMNSTORINGENERGY]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is storing energy!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está acumulando energía!")),
    [STRINGID_PKMNUNLEASHEDENERGY]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} unleashed its energy!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} liberó energía!")),
    [STRINGID_PKMNFATIGUECONFUSION]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} became confused due to fatigue!"), COMPOUND_STRING("¡El cansancio terminó confundiendo a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PLAYERPICKEDUPMONEY]                  = MOD_PICK(COMPOUND_STRING("You picked up ¥{B_BUFF1}!\p"), COMPOUND_STRING("¡{B_PLAYER_NAME} recogió ¥{B_BUFF1}!\p")),
    [STRINGID_PKMNUNAFFECTED]                       = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is unaffected!"), COMPOUND_STRING("¡No afectó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNTRANSFORMEDINTO]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} transformed into {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se transformó en {B_BUFF1}!")),
    [STRINGID_PKMNMADESUBSTITUTE]                   = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} put in a substitute!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} creó un Sustituto!")),
    [STRINGID_PKMNHASSUBSTITUTE]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} already has a substitute!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ya tiene un Sustituto!")),
    [STRINGID_SUBSTITUTEDAMAGED]                    = MOD_PICK(COMPOUND_STRING("The substitute took damage for {B_SCR_NAME_WITH_PREFIX2}!\p"), COMPOUND_STRING("¡El Sustituto recibe el daño en lugar de {B_DEF_NAME_WITH_PREFIX}!\p")),
    [STRINGID_PKMNSUBSTITUTEFADED]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s substitute faded!\p"), COMPOUND_STRING("¡EL Sustituto de {B_DEF_NAME_WITH_PREFIX} se debilitó!\p")),
    [STRINGID_PKMNMUSTRECHARGE]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} must recharge!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} necesita recuperarse de su ataque!")),
    [STRINGID_PKMNRAGEBUILDING]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s rage is building!"), COMPOUND_STRING("¡La Furia de {B_DEF_NAME_WITH_PREFIX} está creciendo!")),
    [STRINGID_PKMNMOVEWASDISABLED]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s {B_BUFF1} was disabled!"), COMPOUND_STRING("¡{B_BUFF1} de {B_DEF_NAME_WITH_PREFIX} fue desactivado por Anulación!")),
    [STRINGID_PKMNMOVEISDISABLED]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_CURRENT_MOVE} is disabled!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar {B_CURRENT_MOVE} por culpa de Anulación!\p")),
    [STRINGID_PKMNMOVEDISABLEDNOMORE]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s move is no longer disabled!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha liberado de Anulación!")),
    [STRINGID_PKMNGOTENCORE]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} must do an encore!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} sufrió los efectos de Otra Vez!")),
    [STRINGID_PKMNGOTENCOREDMOVE]                   = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} can only use {B_CURRENT_MOVE}!\p"),
    [STRINGID_PKMNENCOREENDED]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} ended its encore!"), COMPOUND_STRING("¡Otra vez ya no hace efecto en {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNTOOKAIM]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} took aim at {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} apuntó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSKETCHEDMOVE]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} sketched {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} usó Esquema en {B_BUFF1}!")),
    [STRINGID_PKMNTRYINGTOTAKEFOE]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is hoping to take its attacker down with it!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} intenta llevarse a su rival!")),
    [STRINGID_PKMNTOOKFOE]                          = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} took its attacker down with it!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se llevó a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNREDUCEDPP]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} lost {B_BUFF2} PP from {B_BUFF1}!"), COMPOUND_STRING("¡Redujo {B_BUFF1} de {B_DEF_NAME_WITH_PREFIX} en {B_BUFF2}!")),
    [STRINGID_PKMNSTOLEITEM]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} stole {B_BUFF2}'s {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} robó {B_LAST_ITEM} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_TARGETCANTESCAPENOW]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} can no longer escape!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} no puede escapar!")),
    [STRINGID_PKMNFELLINTONIGHTMARE]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} began having a nightmare!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} cae en una Pesadilla!")),
    [STRINGID_PKMNLOCKEDINNIGHTMARE]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is locked in a nightmare!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está inmerso en una Pesadilla!")),
    [STRINGID_PKMNLAIDCURSE]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cut its own HP and put a curse on {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} reduce sus PS y maldice a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNAFFLICTEDBYCURSE]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is afflicted by the curse!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} es víctima de una Maldición!")),
    [STRINGID_SPIKESSCATTERED]                      = MOD_PICK(COMPOUND_STRING("Spikes were scattered on the ground all around {B_DEF_TEAM2} side!"), COMPOUND_STRING("¡El equipo Pokémon rival ha sido rodeado de Púas!")),
    [STRINGID_PKMNHURTBYSPIKES]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was hurt by the spikes!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha sido herido por Púas!")),
    [STRINGID_PKMNIDENTIFIED]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was identified!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} identificó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNPERISHCOUNTFELL]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s perish count fell to {B_BUFF1}!"), COMPOUND_STRING("¡Contador de salud de {B_ATK_NAME_WITH_PREFIX} bajó a {B_BUFF1}!")),
    [STRINGID_PKMNBRACEDITSELF]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} braced itself!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha fortalecido!")),
    [STRINGID_PKMNENDUREDHIT]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} endured the hit!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} aguantó el golpe!")),
    [STRINGID_MAGNITUDESTRENGTH]                    = MOD_PICK(COMPOUND_STRING("Magnitude {B_BUFF1}!"), COMPOUND_STRING("¡Magnitud {B_BUFF1}!")),
    [STRINGID_PKMNCUTHPMAXEDATTACK]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cut its own HP and maximized its Attack!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} redujo sus PS y mejoró su Ataque!")),
    [STRINGID_PKMNCOPIEDSTATCHANGES]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} copied {B_EFF_NAME_WITH_PREFIX2}'s stat changes!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} copió las nuevas característ. de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNGOTFREE]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was freed from {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se liberó de {B_BUFF1} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSHEDLEECHSEED]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was freed from Leech Seed!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se liberó de Drenadoras!")),
    [STRINGID_PKMNBLEWAWAYSPIKES]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} blew away Spikes!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se liberó de Púas!")), // Not in gen 5+
    [STRINGID_PKMNFLEDFROMBATTLE]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} fled from battle!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} huyó del combate!")),
    [STRINGID_PKMNFORESAWATTACK]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} foresaw an attack!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} previó un ataque!")),
    [STRINGID_PKMNTOOKATTACK]                       = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} took the {B_BUFF1} attack!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} tomó el ataque de {B_BUFF1}!")),
    [STRINGID_PKMNATTACK]                           = MOD_PICK(COMPOUND_STRING("{B_BUFF1}'s attack!"), COMPOUND_STRING("¡Ataque de {B_BUFF1}!")), // Not in gen 5+
    [STRINGID_PKMNCENTERATTENTION]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became the center of attention!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se convirtió en el centro de atención!")),
    [STRINGID_PKMNCHARGINGPOWER]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} began charging power!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} comenzó a cargar energía!")),
    [STRINGID_NATUREPOWERTURNEDINTO]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s Nature Power turned into {B_CURRENT_MOVE}!"), COMPOUND_STRING("¡Adaptación se conviertió en {B_CURRENT_MOVE}!")),
    [STRINGID_PKMNSTATUSNORMAL]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s status returned to normal!"), COMPOUND_STRING("¡El estado de {B_ATK_NAME_WITH_PREFIX} regresó a la normalidad!")),
    [STRINGID_PKMNHASNOMOVESLEFT]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} has no moves left that it can use!\p"), COMPOUND_STRING("¡A {B_ATK_NAME_WITH_PREFIX} no le quedan movimientos para usar!\p")),
    [STRINGID_PKMNSUBJECTEDTOTORMENT]               = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was subjected to torment!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} es víctima de Tormento!")),
    [STRINGID_PKMNCANTUSEMOVETORMENT]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can't use the same move twice in a row due to the torment!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar dos veces seguidas el movimiento por Tormento!\p")),
    [STRINGID_PKMNTIGHTENINGFOCUS]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is tightening its focus!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está reforzando su concentración!")),
    [STRINGID_PKMNFELLFORTAUNT]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell for the taunt!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se dejó engañar por Mofa!")),
    [STRINGID_PKMNCANTUSEMOVETAUNT]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can't use {B_CURRENT_MOVE} after the taunt!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar {B_CURRENT_MOVE} después de Mofa!\p")),
    [STRINGID_PKMNREADYTOHELP]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is ready to help {B_DEF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está listo para ayudar a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSWITCHEDITEMS]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} switched items with its target!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} provocó un cambio de objeto!")),
    [STRINGID_PKMNCOPIEDFOE]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} copied {B_DEF_NAME_WITH_PREFIX2}'s Ability!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} copió {B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNWISHCAMETRUE]                     = MOD_PICK(COMPOUND_STRING("{B_BUFF1}'s wish came true!"), COMPOUND_STRING("¡El Deseo de {B_BUFF1} se hizo realidad!")),
    [STRINGID_PKMNPLANTEDROOTS]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} planted its roots!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} echó raíces!")),
    [STRINGID_PKMNABSORBEDNUTRIENTS]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} absorbed nutrients with its roots!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} absorbió nutrientes con las raíces!")),
    [STRINGID_PKMNANCHOREDITSELF]                   = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is anchored in place with its roots!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se ancló con las raíces!")),
    [STRINGID_PKMNWASMADEDROWSY]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} grew drowsy!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} comenzó a sentirse somnoliento!")),
    [STRINGID_PKMNKNOCKEDOFF]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} knocked off {B_EFF_NAME_WITH_PREFIX2}'s {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} tiró el {B_LAST_ITEM} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSWAPPEDABILITIES]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} swapped Abilities with its target!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} intercambió habilidades con su objetivo!")),
    [STRINGID_PKMNSEALEDOPPONENTMOVE]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} sealed any moves its target shares with it!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} selló cualquier movimiento que comparte con su objetivo!")),
    [STRINGID_PKMNCANTUSEMOVESEALED]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can't use its sealed {B_CURRENT_MOVE}!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar su movimiento sellado {B_CURRENT_MOVE}!\p")),
    [STRINGID_PKMNWANTSGRUDGE]                      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} wants its target to bear a grudge!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} quiere que su objetivo guarde rencor!")),
    [STRINGID_PKMNLOSTPPGRUDGE]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} lost all of {B_BUFF1}'s PP due to the grudge!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} perdió todos los PP de {B_BUFF1} debido al rencor!")),
    [STRINGID_PKMNSHROUDEDITSELF]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} shrouded itself with Magic Coat!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se envolvió con un Manto Espejo!")),
    [STRINGID_PKMNMOVEBOUNCED]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} bounced the {B_CURRENT_MOVE} back!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} devolvió el movimiento {B_CURRENT_MOVE}!")),
    [STRINGID_PKMNWAITSFORTARGET]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is waiting for a target to make a move!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} espera a que su objetivo haga un movimiento!")),
    [STRINGID_PKMNSNATCHEDMOVE]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} snatched {B_SCR_NAME_WITH_PREFIX2}'s move!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} robó el movimiento de {B_SCR_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNMADEITRAIN]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} made it rain!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} provocó la lluvia!")), //not in gen 5+, ability popup
    [STRINGID_PKMNPROTECTEDBY]                      = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} was protected by {B_DEF_ABILITY}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue protegido por {B_DEF_ABILITY}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNPREVENTSUSAGE]                    = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_DEF_ABILITY} prevents {B_ATK_NAME_WITH_PREFIX2} from using {B_CURRENT_MOVE}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX}, con {B_DEF_ABILITY}, impide que {B_ATK_NAME_WITH_PREFIX} use {B_CURRENT_MOVE}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNRESTOREDHPUSING]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} had its HP restored."), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} restauró PS usando su {B_DEF_ABILITY}!")),
    [STRINGID_PKMNCHANGEDTYPEWITH]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s type changed to {B_BUFF1}!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} lo convirtió en el tipo {B_BUFF1}!")),
    [STRINGID_PKMNPREVENTSROMANCEWITH]              = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_DEF_ABILITY} prevents romance!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} impide que se enamore!")), //not in gen 5+, ability popup
    [STRINGID_PKMNPREVENTSCONFUSIONWITH]            = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} cannot be confused!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} impide que quede confuso!")),
    [STRINGID_PKMNRAISEDFIREPOWERWITH]              = MOD_PICK(COMPOUND_STRING("The power of {B_SCR_NAME_WITH_PREFIX}'s Fire-type moves rose!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} reforzó sus ataques de Fuego!")),
    [STRINGID_PKMNANCHORSITSELFWITH]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is anchored in place with its suction cups!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se aferra al suelo con {B_DEF_ABILITY}!")),
    [STRINGID_PKMNPREVENTSSTATLOSSWITH]             = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s stats were not lowered!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} previnó perder estadísticas!")),
    [STRINGID_PKMNHURTSWITH]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by {B_DEF_NAME_WITH_PREFIX2}'s {B_BUFF1}!"), COMPOUND_STRING("¡{B_BUFF1} de {B_DEF_NAME_WITH_PREFIX} hirió a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNTRACED]                           = MOD_PICK(COMPOUND_STRING("It traced {B_BUFF1}'s {B_BUFF2}!"), COMPOUND_STRING("I¡{B_SCR_NAME_WITH_PREFIX} rastreó {B_BUFF2} de {B_BUFF1}!")),
    [STRINGID_STATSHARPLY]                          = gText_StatSharply,
    [STRINGID_STATHARSHLY]                          = MOD_PICK(COMPOUND_STRING("harshly "), COMPOUND_STRING(" mucho")),
    [STRINGID_STATROSE]                             = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} rose{B_BUFF2}!"),
    [STRINGID_STATFELL]                             = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} {B_BUFF2}fell!"),
    [STRINGID_CRITICALHIT]                          = MOD_PICK(COMPOUND_STRING("A critical hit!"), COMPOUND_STRING("¡Un golpe crítico!")),
    [STRINGID_ONEHITKO]                             = MOD_PICK(COMPOUND_STRING("It's a one-hit KO!"), COMPOUND_STRING("¡K.O. en 1 golpe!")),
    [STRINGID_123POOF]                              = MOD_PICK(COMPOUND_STRING("One…{PAUSE 10}two…{PAUSE 10}and…{PAUSE 10}{PAUSE 20}{PLAY_SE SE_BALL_BOUNCE_1}ta-da!\p"), COMPOUND_STRING("1…{PAUSE 10}2…{PAUSE 10}and…{PAUSE 10}{PAUSE 20}{PLAY_SE SE_BALL_BOUNCE_1}¡puf!\p")),
    [STRINGID_ANDELLIPSIS]                          = MOD_PICK(COMPOUND_STRING("And…\p"), COMPOUND_STRING("Y…\p")),
    [STRINGID_NOTVERYEFFECTIVE]                     = MOD_PICK(COMPOUND_STRING("It's not very effective…"), COMPOUND_STRING("No es muy eficaz…")),
    [STRINGID_SUPEREFFECTIVE]                       = MOD_PICK(COMPOUND_STRING("It's super effective!"), COMPOUND_STRING("¡Es muy eficaz!")),
    [STRINGID_GOTAWAYSAFELY]                        = sText_GotAwaySafely,
    [STRINGID_WILDPKMNFLED]                         = MOD_PICK(COMPOUND_STRING("{PLAY_SE SE_FLEE}The wild {B_BUFF1} fled!"), COMPOUND_STRING("{PLAY_SE SE_FLEE}¡{B_BUFF1} salvaje ha huido!")),
    [STRINGID_NORUNNINGFROMTRAINERS]                = MOD_PICK(COMPOUND_STRING("No! There's no running from a Trainer battle!\p"), COMPOUND_STRING("¡No puedes huir de un combate contra un Entrenador!\p")),
    [STRINGID_CANTESCAPE]                           = MOD_PICK(COMPOUND_STRING("You can't escape!\p"), COMPOUND_STRING("¡No puedes huir!\p")),
    [STRINGID_DONTLEAVEBIRCH]                       = MOD_PICK(COMPOUND_STRING("PROF. BIRCH: Don't leave me like this!\p"), COMPOUND_STRING("Prof. Abedul: ¡¡¡No me dejes así!!!\p")), //no decapitalize until it is everywhere
    [STRINGID_BUTNOTHINGHAPPENED]                   = MOD_PICK(COMPOUND_STRING("But nothing happened!"), COMPOUND_STRING("¡Pero no tuvo ningún efecto!")),
    [STRINGID_BUTITFAILED]                          = MOD_PICK(COMPOUND_STRING("But it failed!"), COMPOUND_STRING("¡Pero falló!")),
    [STRINGID_ITHURTCONFUSION]                      = MOD_PICK(COMPOUND_STRING("It hurt itself in its confusion!"), COMPOUND_STRING("¡Está tan confuso que se hirió a sí mismo!")),
    [STRINGID_STARTEDTORAIN]                        = MOD_PICK(COMPOUND_STRING("It started to rain!"), COMPOUND_STRING("¡Ha empezado a llover!")),
    [STRINGID_DOWNPOURSTARTED]                      = MOD_PICK(COMPOUND_STRING("A downpour started!"), COMPOUND_STRING("¡Comenzó a caer un chaparrón!")), // corresponds to DownpourText in pokegold and pokecrystal and is used by Rain Dance in GSC
    [STRINGID_RAINCONTINUES]                        = MOD_PICK(COMPOUND_STRING("Rain continues to fall."), COMPOUND_STRING("Sigue lloviendo…")), //not in gen 5+
    [STRINGID_DOWNPOURCONTINUES]                    = MOD_PICK(COMPOUND_STRING("The downpour continues."), COMPOUND_STRING("El chaparrón continúa…")), // unused
    [STRINGID_RAINSTOPPED]                          = MOD_PICK(COMPOUND_STRING("The rain stopped."), COMPOUND_STRING("Ha dejado de llover.")),
    [STRINGID_SANDSTORMBREWED]                      = MOD_PICK(COMPOUND_STRING("A sandstorm kicked up!"), COMPOUND_STRING("¡Se acerca una tormenta de arena!")),
    [STRINGID_SANDSTORMRAGES]                       = MOD_PICK(COMPOUND_STRING("The sandstorm is raging."), COMPOUND_STRING("La tormenta de arena arrecia…")),
    [STRINGID_SANDSTORMSUBSIDED]                    = MOD_PICK(COMPOUND_STRING("The sandstorm subsided."), COMPOUND_STRING("La tormenta de arena amainó.")),
    [STRINGID_SUNLIGHTGOTBRIGHT]                    = MOD_PICK(COMPOUND_STRING("The sunlight turned harsh!"), COMPOUND_STRING("¡El sol está brillando!")),
    [STRINGID_SUNLIGHTSTRONG]                       = MOD_PICK(COMPOUND_STRING("The sunlight is strong."), COMPOUND_STRING("Hace mucho sol…")), //not in gen 5+
    [STRINGID_SUNLIGHTFADED]                        = MOD_PICK(COMPOUND_STRING("The sunlight faded."), COMPOUND_STRING("Se ha ido el sol.")),
    [STRINGID_STARTEDHAIL]                          = MOD_PICK(COMPOUND_STRING("It started to hail!"), COMPOUND_STRING("¡Ha empezado a granizar!")),
    [STRINGID_HAILCONTINUES]                        = MOD_PICK(COMPOUND_STRING("The hail is crashing down."), COMPOUND_STRING("Sigue granizando…")),
    [STRINGID_HAILSTOPPED]                          = MOD_PICK(COMPOUND_STRING("The hail stopped."), COMPOUND_STRING("Ha dejado de granizar.")),
    [STRINGID_STATCHANGESGONE]                      = MOD_PICK(COMPOUND_STRING("All stat changes were eliminated!"), COMPOUND_STRING("¡Se han eliminado todos los cambios en las características!")),
    [STRINGID_COINSSCATTERED]                       = MOD_PICK(COMPOUND_STRING("Coins were scattered everywhere!"), COMPOUND_STRING("¡Hay monedas por todas partes!")),
    [STRINGID_TOOWEAKFORSUBSTITUTE]                 = MOD_PICK(COMPOUND_STRING("But it does not have enough HP left to make a substitute!"), COMPOUND_STRING("¡Estaba demasiado débil para crear un Sustituto!")),
    [STRINGID_SHAREDPAIN]                           = MOD_PICK(COMPOUND_STRING("The battlers shared their pain!"), COMPOUND_STRING("¡Los combatientes comparten el daño sufrido!")),
    [STRINGID_BELLCHIMED]                           = MOD_PICK(COMPOUND_STRING("A bell chimed!"), COMPOUND_STRING("¡Ha repicado una campana!")),
    [STRINGID_FAINTINTHREE]                         = MOD_PICK(COMPOUND_STRING("All Pokémon that heard the song will faint in three turns!"), COMPOUND_STRING("¡Los Pokémon de ambas partes se debilitarán dentro de 3 turnos!")),
    [STRINGID_NOPPLEFT]                             = MOD_PICK(COMPOUND_STRING("There's no PP left for this move!\p"), COMPOUND_STRING("¡No quedan PP para este movimiento!\p")), //not in gen 5+
    [STRINGID_BUTNOPPLEFT]                          = MOD_PICK(COMPOUND_STRING("But there was no PP left for the move!"), COMPOUND_STRING("¡Pero no quedan PP para este movimiento!")),
    [STRINGID_PLAYERUSEDITEM]                       = MOD_PICK(COMPOUND_STRING("You used {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_PLAYER_NAME} usó {B_LAST_ITEM}!")),
    [STRINGID_TRAINERBLOCKEDBALL]                   = MOD_PICK(COMPOUND_STRING("The Trainer blocked your Poké Ball!"), COMPOUND_STRING("El entrenador bloqueó tú Poké Ball!")),
    [STRINGID_DONTBEATHIEF]                         = MOD_PICK(COMPOUND_STRING("Don't be a thief!"), COMPOUND_STRING("¡Robar está mal!")),
    [STRINGID_ITDODGEDBALL]                         = MOD_PICK(COMPOUND_STRING("It dodged your thrown Poké Ball! This Pokémon can't be caught!"), COMPOUND_STRING("¡Esquivó la Ball! ¡No has podido atrapar a este Pokémon!")),
    [STRINGID_PKMNBROKEFREE]                        = MOD_PICK(COMPOUND_STRING("Oh no! The Pokémon broke free!"), COMPOUND_STRING("¡Oh, no! ¡El Pokémon se ha escapado!")),
    [STRINGID_ITAPPEAREDCAUGHT]                     = MOD_PICK(COMPOUND_STRING("Aww! It appeared to be caught!"), COMPOUND_STRING("¡Vaya! ¡Parecía que lo habías atrapado!")),
    [STRINGID_AARGHALMOSTHADIT]                     = MOD_PICK(COMPOUND_STRING("Aargh! Almost had it!"), COMPOUND_STRING("¡Qué pena! ¡Te faltó poco!")),
    [STRINGID_SHOOTSOCLOSE]                         = MOD_PICK(COMPOUND_STRING("Gah! It was so close, too!"), COMPOUND_STRING("¡Uy! ¡Casi lo consigues!")),
    [STRINGID_GOTCHAPKMNCAUGHTPLAYER]               = MOD_PICK(COMPOUND_STRING("Gotcha! {B_DEF_NAME} was caught!{WAIT_SE}{PLAY_BGM MUS_CAUGHT}\p"), COMPOUND_STRING("¡Ya está! ¡{B_DEF_NAME} atrapado!{WAIT_SE}{PLAY_BGM MUS_CAUGHT}\p")),
    [STRINGID_GOTCHAPKMNCAUGHTWALLY]                = MOD_PICK(COMPOUND_STRING("Gotcha! {B_DEF_NAME} was caught!{WAIT_SE}{PLAY_BGM MUS_CAUGHT}{PAUSE 127}"), COMPOUND_STRING("¡Ya está! ¡{B_DEF_NAME} atrapado!{WAIT_SE}{PLAY_BGM MUS_CAUGHT}{PAUSE 127}")),
    [STRINGID_GIVENICKNAMECAPTURED]                 = MOD_PICK(COMPOUND_STRING("Would you like to give {B_DEF_NAME} a nickname?"), COMPOUND_STRING("¿Quieres ponerle un mote a {B_DEF_NAME}?")),
    [STRINGID_PKMNDATAADDEDTODEX]                   = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME}'s data has been added to the Pokédex!\p"), COMPOUND_STRING("Registrados en la Pokédex los datos de {B_DEF_NAME}.\p")),
    [STRINGID_ITISRAINING]                          = MOD_PICK(COMPOUND_STRING("It's raining!"), COMPOUND_STRING("Está lloviendo…")),
    [STRINGID_SANDSTORMISRAGING]                    = MOD_PICK(COMPOUND_STRING("The sandstorm is raging!"), COMPOUND_STRING("La tormenta de arena cobra fuerza…")),
    [STRINGID_CANTESCAPE2]                          = MOD_PICK(COMPOUND_STRING("You couldn't get away!\p"), COMPOUND_STRING("¡No puedes huir!\p")),
    [STRINGID_PKMNIGNORESASLEEP]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} ignored orders and kept sleeping!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ignoró las órdenes porque está dormido!")),
    [STRINGID_PKMNIGNOREDORDERS]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} ignored orders!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ignoró las órdenes!")),
    [STRINGID_PKMNBEGANTONAP]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} began to nap!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se fue a dormir!")),
    [STRINGID_PKMNLOAFING]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is loafing around!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está holgazaneando!")),
    [STRINGID_PKMNWONTOBEY]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} won't obey!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no quiere obedecer!")),
    [STRINGID_PKMNTURNEDAWAY]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} turned away!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se alejó!")),
    [STRINGID_PKMNPRETENDNOTNOTICE]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} pretended not to notice!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} fingió no darse cuenta!")),
    [STRINGID_ENEMYABOUTTOSWITCHPKMN]               = MOD_PICK(COMPOUND_STRING("{B_TRAINER1_NAME_WITH_CLASS} is about to send out {B_BUFF2}. Will you switch your Pokémon?"), COMPOUND_STRING("{B_BUFF2} será el próximo POKéMON de {B_TRAINER1_CLASS} {B_TRAINER1_NAME}.\p{B_PLAYER_NAME}, ¿quieres  cambiar de POKéMON?")),
    [STRINGID_CREPTCLOSER]                          = MOD_PICK(COMPOUND_STRING("{B_PLAYER_NAME} crept closer to {B_OPPONENT_MON1_NAME}!"), COMPOUND_STRING("¡{B_PLAYER_NAME} se acercó sigilosamente a {B_OPPONENT_MON1_NAME}!")), //safari
    [STRINGID_CANTGETCLOSER]                        = MOD_PICK(COMPOUND_STRING("{B_PLAYER_NAME} can't get any closer!"), COMPOUND_STRING("¡{B_PLAYER_NAME} no se puede acercar más!")), //safari
    [STRINGID_PKMNWATCHINGCAREFULLY]                = MOD_PICK(COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is watching carefully!"), COMPOUND_STRING("¡{B_OPPONENT_MON1_NAME} te observa atentamente!")), //safari
    [STRINGID_PKMNCURIOUSABOUTX]                    = MOD_PICK(COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is curious about the {B_BUFF1}!"), COMPOUND_STRING("¡{B_OPPONENT_MON1_NAME} siente curiosidad por el {B_BUFF1}!")), //safari
    [STRINGID_PKMNENTHRALLEDBYX]                    = MOD_PICK(COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is enthralled by the {B_BUFF1}!"), COMPOUND_STRING("¡{B_OPPONENT_MON1_NAME} está embelesado con el {B_BUFF1}!")), //safari
    [STRINGID_PKMNIGNOREDX]                         = MOD_PICK(COMPOUND_STRING("{B_OPPONENT_MON1_NAME} completely ignored the {B_BUFF1}!"), COMPOUND_STRING("¡{B_OPPONENT_MON1_NAME} ignoró completamente el {B_BUFF1}!")), //safari
    [STRINGID_THREWPOKEBLOCKATPKMN]                 = MOD_PICK(COMPOUND_STRING("{B_PLAYER_NAME} threw a {POKEBLOCK} at the {B_OPPONENT_MON1_NAME}!"), COMPOUND_STRING("¡{B_PLAYER_NAME} lanzó un {POKEBLOCK} a {B_OPPONENT_MON1_NAME}!")), //safari
    [STRINGID_OUTOFSAFARIBALLS]                     = MOD_PICK(COMPOUND_STRING("{PLAY_SE SE_DING_DONG}ANNOUNCER: You're out of Safari Balls! Game over!\p"), COMPOUND_STRING("{PLAY_SE SE_DING_DONG}Encargado: ¡No te quedan más Safari Balls! ¡Se acabó el tiempo!\p")), //safari
    [STRINGID_PKMNSITEMCUREDPARALYSIS]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cured its paralysis!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se curó de la parálisis con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMCUREDPOISON]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cured its poison!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se curó del envenenamiento con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMHEALEDBURN]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cured its burn!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se curó las quemaduras con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMDEFROSTEDIT]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} defrosted it!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se descongeló con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMWOKEIT]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} woke it up!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se despertó con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMSNAPPEDOUT]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} snapped it out of its confusion!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se libró de la confusión con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMCUREDPROBLEM]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cured its {B_BUFF1} problem!"), COMPOUND_STRING("¡{B_LAST_ITEM} de {B_SCR_NAME_WITH_PREFIX} curó su problema de {B_BUFF1}!")), // Not in Gen 5+
    [STRINGID_PKMNSITEMRESTOREDHEALTH]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} restored its health using its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} restauró  salud con {B_LAST_ITEM}!")),
    [STRINGID_PKMNSITEMRESTOREDPP]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} restored PP to its move {B_BUFF1} using its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_LAST_ITEM} de {B_SCR_NAME_WITH_PREFIX} restauró los PP de {B_BUFF1}!")),
    [STRINGID_PKMNSITEMRESTOREDSTATUS]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} returned its stats to normal using its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_LAST_ITEM} de {B_SCR_NAME_WITH_PREFIX} restauró sus características!")),
    [STRINGID_PKMNSITEMRESTOREDHPALITTLE]           = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} restored a little HP using its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} restauró algo sus PS con {B_LAST_ITEM}!")),
    [STRINGID_ITEMALLOWSONLYYMOVE]                  = MOD_PICK(COMPOUND_STRING("{B_LAST_ITEM} only allows the use of {B_CURRENT_MOVE}!\p"), COMPOUND_STRING("¡{B_LAST_ITEM} solo permite el uso de {B_CURRENT_MOVE}!\p")),
    [STRINGID_PKMNHUNGONWITHX]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} hung on using its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} resistió usando su {B_LAST_ITEM}!")),
    [STRINGID_EMPTYSTRING3]                         = gText_EmptyString3,
    [STRINGID_PKMNSXRESTOREDHPALITTLE2]             = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} had its HP restored."), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} restauró algo sus PS con {B_ATK_ABILITY}!")),
    [STRINGID_PKMNSXWHIPPEDUPSANDSTORM]             = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} whipped up a sandstorm!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} levantó la tormenta de arena!")), //not in gen 5+, ability popup
    [STRINGID_PKMNSXPREVENTSYLOSS]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} was not lowered!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} previnó perder {B_BUFF1}!")),
    [STRINGID_PKMNSXINFATUATEDY]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} fell in love!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} enamoró a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNSXMADEYINEFFECTIVE]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s item cannot be removed!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} anuló {B_CURRENT_MOVE}!")),
    [STRINGID_ITSUCKEDLIQUIDOOZE]                   = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} sucked up the liquid ooze!"), COMPOUND_STRING("¡Absorbió el  Lodo Líquido!")),
    [STRINGID_PKMNTRANSFORMED]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} transformed!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se transformó!")),
    [STRINGID_ELECTRICITYWEAKENED]                  = MOD_PICK(COMPOUND_STRING("Electricity's power was weakened!"), COMPOUND_STRING("¡Se han debilitado los ataques Eléctricos!")),
    [STRINGID_FIREWEAKENED]                         = MOD_PICK(COMPOUND_STRING("Fire's power was weakened!"), COMPOUND_STRING("¡Se han debilitado los ataques de Fuego!")),
    [STRINGID_PKMNHIDUNDERWATER]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} hid underwater!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ocultó bajo el agua!")),
    [STRINGID_PKMNSPRANGUP]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} sprang up!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} dió salto tremendo!")),
    [STRINGID_HMMOVESCANTBEFORGOTTEN]               = MOD_PICK(COMPOUND_STRING("HM moves can't be forgotten now.\p"), COMPOUND_STRING("Los movimientos MO no se pueden olvidar así.\p")),
    [STRINGID_XFOUNDONEY]                           = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} found one {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} encontró una unidad de {B_LAST_ITEM}!")),
    [STRINGID_PLAYERDEFEATEDTRAINER1]               = sText_PlayerDefeatedLinkTrainerTrainer1,
    [STRINGID_SOOTHINGAROMA]                        = MOD_PICK(COMPOUND_STRING("A soothing aroma wafted through the area!"), COMPOUND_STRING("¡Un balsámico aroma impregnó la zona!")),
    [STRINGID_ITEMSCANTBEUSEDNOW]                   = MOD_PICK(COMPOUND_STRING("Items can't be used now.{PAUSE 64}"), COMPOUND_STRING("Aquí no se pueden usar objetos.{PAUSE 64}")), // Not present in Gen 5+
    [STRINGID_USINGITEMSTATOFPKMNROSE]              = MOD_PICK(COMPOUND_STRING("The {B_LAST_ITEM}{B_BUFF2} boosted {B_SCR_NAME_WITH_PREFIX2}'s {B_BUFF1}!"), COMPOUND_STRING("Usando {B_LAST_ITEM}, el {B_BUFF1} de {B_SCR_NAME_WITH_PREFIX} {B_BUFF2}.")),
    [STRINGID_USINGITEMSTATOFPKMNFELL]              = COMPOUND_STRING("The {B_LAST_ITEM} {B_BUFF2}lowered {B_SCR_NAME_WITH_PREFIX2}'s {B_BUFF1}!"), // This string does not exist in Gen 5+. Used to print more info that's otherwise obscured such as using Room Service
    [STRINGID_PKMNUSEDXTOGETPUMPED]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} used the {B_LAST_ITEM} to get pumped!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} usa {B_LAST_ITEM} para potenciar los golpes críticos!")),
    [STRINGID_PKMNSXMADEYUSELESS]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} made {B_CURRENT_MOVE} useless!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} inutilizó {B_CURRENT_MOVE}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNTRAPPEDBYSANDTOMB]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became trapped by the quicksand!"), COMPOUND_STRING("¡Bucle Arena atrapó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_EMPTYSTRING4]                         = COMPOUND_STRING(""),
    [STRINGID_ABOOSTED]                             = MOD_PICK(COMPOUND_STRING(" a boosted"), COMPOUND_STRING(" adicionales")),
    [STRINGID_PKMNSXINTENSIFIEDSUN]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} intensified the sun's rays!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} intensificó los rayos solares!")), //not in gen 5+, ability popup
    [STRINGID_YOUTHROWABALLNOWRIGHT]                = MOD_PICK(COMPOUND_STRING("You throw a Ball now, right? I… I'll do my best!"), COMPOUND_STRING("Ahora debo lanzar una Ball, ¿no? ¡Intentaré hacerlo lo mejor posible!")),
    [STRINGID_PKMNSXTOOKATTACK]                     = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} took the attack!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} recibió el ataque!")),
    [STRINGID_PKMNCHOSEXASDESTINY]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} chose Doom Desire as its destiny!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} usará {B_CURRENT_MOVE} más adelante!")),
    [STRINGID_PKMNLOSTFOCUS]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} lost its focus and couldn't move!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se desconcentró y quedó inmovilizado!")),
    [STRINGID_USENEXTPKMN]                          = MOD_PICK(COMPOUND_STRING("Use next Pokémon?"), COMPOUND_STRING("¿Usas el siguiente Pokémon?")),
    [STRINGID_PKMNFLEDUSINGITS]                     = MOD_PICK(COMPOUND_STRING("{PLAY_SE SE_FLEE}{B_ATK_NAME_WITH_PREFIX} fled using its {B_LAST_ITEM}!\p"), COMPOUND_STRING("{PLAY_SE SE_FLEE}¡{B_ATK_NAME_WITH_PREFIX} escapó usando su {B_LAST_ITEM}!\p")),
    [STRINGID_PKMNFLEDUSING]                        = MOD_PICK(COMPOUND_STRING("{PLAY_SE SE_FLEE}{B_ATK_NAME_WITH_PREFIX} fled using {B_ATK_ABILITY}!\p"), COMPOUND_STRING("{PLAY_SE SE_FLEE}¡{B_ATK_NAME_WITH_PREFIX} escapó usando su {B_ATK_ABILITY}!\p")), //not in gen 5+
    [STRINGID_PKMNWASDRAGGEDOUT]                    = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} was dragged out!\p"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue arrastrado al combate!\p\p")),
    [STRINGID_PKMNSITEMNORMALIZEDSTATUS]            = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} normalized its status!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} normalizó su estado con {B_LAST_ITEM}!")), // Not in Gen 5+
    [STRINGID_TRAINER1USEDITEM]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_TRAINER_NAME_WITH_CLASS} used {B_LAST_ITEM}!"), COMPOUND_STRING("¡Uso de {B_LAST_ITEM} {B_TRAINER1_CLASS} {B_TRAINER1_NAME}!")),
    [STRINGID_BOXISFULL]                            = MOD_PICK(COMPOUND_STRING("The Box is full! You can't catch any more!\p"), COMPOUND_STRING("¡Las CAJAS están llenas! ¡No puedes atrapar ninguno más!\p")),
    [STRINGID_PKMNSXMADEITINEFFECTIVE]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} made it ineffective!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} lo hizo ineficaz!")),
    [STRINGID_PKMNSXPREVENTSFLINCHING]              = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s {B_EFF_ABILITY} prevents flinching!"), COMPOUND_STRING("¡{B_EFF_ABILITY} de {B_EFF_NAME_WITH_PREFIX} impide el retroceso!")), //not in gen 5+, ability popup
    [STRINGID_PKMNALREADYHASBURN]                   = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is already burned!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} ya está quemado.")),
    [STRINGID_PKMNSXBLOCKSY]                        = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} blocks {B_CURRENT_MOVE}!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} bloquea {B_CURRENT_MOVE}!")), //not in gen 5+, ability popup
    [STRINGID_PKMNSXWOREOFF]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_TEAM1} side's {B_BUFF1} wore off!"), COMPOUND_STRING("¡{B_BUFF1} de {B_ATK_PREFIX1} se agotó!")),
    [STRINGID_THEWALLSHATTERED]                     = MOD_PICK(COMPOUND_STRING("The wall shattered!"), COMPOUND_STRING("¡Destruyó la protección!")), //not in gen5+, uses "your teams light screen wore off!" etc instead
    [STRINGID_PKMNSXCUREDITSYPROBLEM]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} cured its {B_BUFF1} problem!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} curó su problema de {B_BUFF1}!")), //not in gen 5+, ability popup
    [STRINGID_ATTACKERCANTESCAPE]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can't escape!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede escapar!\p")),
    [STRINGID_PKMNOBTAINEDX]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} obtained {B_BUFF1}."), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} obtuvo {B_BUFF1}.")),
    [STRINGID_PKMNOBTAINEDX2]                       = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} obtained {B_BUFF2}."), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} obtuvo {B_BUFF2}.")),
    [STRINGID_PKMNOBTAINEDXYOBTAINEDZ]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} obtained {B_BUFF1}.\p{B_DEF_NAME_WITH_PREFIX} obtained {B_BUFF2}."), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} obtuvo {B_BUFF1}.\p{B_DEF_NAME_WITH_PREFIX} obtuvo {B_BUFF2}.")),
    [STRINGID_BUTNOEFFECT]                          = MOD_PICK(COMPOUND_STRING("But it had no effect!"), COMPOUND_STRING("¡Pero no surtió efecto!")),
    [STRINGID_TWOENEMIESDEFEATED]                   = sText_TwoInGameTrainersDefeated,
    [STRINGID_TRAINER2LOSETEXT]                     = COMPOUND_STRING("{B_TRAINER2_LOSE_TEXT}"),
    [STRINGID_PKMNINCAPABLEOFPOWER]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} appears incapable of using its power!"), COMPOUND_STRING("¡Parece que {B_ATK_NAME_WITH_PREFIX} no es capaz de usar su poder!")),
    [STRINGID_GLINTAPPEARSINEYE]                    = MOD_PICK(COMPOUND_STRING("A glint appears in {B_SCR_NAME_WITH_PREFIX2}'s eyes!"), COMPOUND_STRING("¡A {B_SCR_NAME_WITH_PREFIX}se le ha encendido la mirada!")),
    [STRINGID_PKMNGETTINGINTOPOSITION]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is getting into position!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} está preparándose!")),
    [STRINGID_PKMNBEGANGROWLINGDEEPLY]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} began growling deeply!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha empezado a gruñir con fuerza!")),
    [STRINGID_PKMNEAGERFORMORE]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is eager for more!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} no se da por satisfecho!")),
    [STRINGID_DEFEATEDOPPONENTBYREFEREE]            = MOD_PICK(COMPOUND_STRING("{B_PLAYER_MON1_NAME} defeated the opponent {B_OPPONENT_MON1_NAME} in a REFEREE's decision!"), COMPOUND_STRING("Por decisión del Juez, ¡{B_PLAYER_MON1_NAME} ha ganado a su rival {B_OPPONENT_MON1_NAME}!")),
    [STRINGID_LOSTTOOPPONENTBYREFEREE]              = MOD_PICK(COMPOUND_STRING("{B_PLAYER_MON1_NAME} lost to the opponent {B_OPPONENT_MON1_NAME} in a REFEREE's decision!"), COMPOUND_STRING("Por decisión del Juez, ¡{B_PLAYER_MON1_NAME} ha perdido ante su rival {B_OPPONENT_MON1_NAME}!")),
    [STRINGID_TIEDOPPONENTBYREFEREE]                = MOD_PICK(COMPOUND_STRING("{B_PLAYER_MON1_NAME} tied the opponent {B_OPPONENT_MON1_NAME} in a REFEREE's decision!"), COMPOUND_STRING("Por decisión del Juez, ¡{B_PLAYER_MON1_NAME} y {B_OPPONENT_MON1_NAME} han empatado!")),
    [STRINGID_QUESTIONFORFEITMATCH]                 = MOD_PICK(COMPOUND_STRING("Would you like to forfeit the match and quit now?"), COMPOUND_STRING("¿Quieres abandonar el encuentro y salir?")),
    [STRINGID_FORFEITEDMATCH]                       = MOD_PICK(COMPOUND_STRING("The match was forfeited."), COMPOUND_STRING("¡{B_PLAYER_NAME} abandona el encuentro!")),
    [STRINGID_PKMNTRANSFERREDSOMEONESPC]            = gText_PkmnTransferredSomeonesPC,
    [STRINGID_PKMNTRANSFERREDLANETTESPC]            = gText_PkmnTransferredLanettesPC,
    [STRINGID_PKMNBOXSOMEONESPCFULL]                = gText_PkmnTransferredSomeonesPCBoxFull,
    [STRINGID_PKMNBOXLANETTESPCFULL]                = gText_PkmnTransferredLanettesPCBoxFull,
    [STRINGID_TRAINER1WINTEXT]                      = COMPOUND_STRING("{B_TRAINER1_WIN_TEXT}"),
    [STRINGID_TRAINER2WINTEXT]                      = COMPOUND_STRING("{B_TRAINER2_WIN_TEXT}"),
    [STRINGID_ENDUREDSTURDY]                        = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} endured the hit using {B_DEF_ABILITY}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} aguantó el golpe con {B_DEF_ABILITY}!")),
    [STRINGID_POWERHERB]                            = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became fully charged due to its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} fue cargado gracias a {B_LAST_ITEM}!")),
    [STRINGID_HURTBYITEM]                           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by the {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha resultado herido por {B_LAST_ITEM}!")),
    [STRINGID_GRAVITYINTENSIFIED]                   = MOD_PICK(COMPOUND_STRING("Gravity intensified!"), COMPOUND_STRING("¡La gravedad se ha incrementado!")),
    [STRINGID_BATTLERWOKEUP]                        = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} woke up!"),
    [STRINGID_TAILWINDBLEW]                         = MOD_PICK(COMPOUND_STRING("A tailwind started blowing on {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡El viento sopla a favor del equipo {B_ATK_TEAM2}!")),
    [STRINGID_PKMNWENTBACK]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} went back to {B_ATK_TRAINER_NAME}!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} volvió con {B_ATK_TRAINER_CLASS} {B_ATK_TRAINER_NAME}")),
    [STRINGID_PKMNCANTUSEITEMSANYMORE]              = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} can't use items anymore!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} no puede usar objetos!")),
    [STRINGID_PKMNFLUNG]                            = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} flung its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} arrojó su {B_LAST_ITEM}!")),
    [STRINGID_PKMNPREVENTEDFROMHEALING]             = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was prevented from healing!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} no puede curarse!")),
    [STRINGID_PKMNSWITCHEDATKANDDEF]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} switched its Attack and Defense!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha intercambiado su ataque y defensa!")),
    [STRINGID_PKMNSABILITYSUPPRESSED]               = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s Ability was suppressed!"), COMPOUND_STRING("¡La habilidad de {B_DEF_NAME_WITH_PREFIX} fue suprimida!")),
    [STRINGID_SHIELDEDFROMCRITICALHITS]             = MOD_PICK(COMPOUND_STRING("Lucky Chant shielded {B_ATK_TEAM2} side from critical hits!"), COMPOUND_STRING("¡{B_CURRENT_MOVE} protege al equipo {B_ATK_TEAM2} de los golpes críticos!")), // Currently not present in Champions
    [STRINGID_PKMNACQUIREDABILITY]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} acquired {B_DEF_ABILITY}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} obtuvo {B_DEF_ABILITY}!")),
    [STRINGID_POISONSPIKESSCATTERED]                = MOD_PICK(COMPOUND_STRING("Toxic spikes were scattered on the ground all around {B_DEF_TEAM2} side!"), COMPOUND_STRING("¡El equipo rival ha sido rodeado de púas tóxicas!")),
    [STRINGID_PKMNSWITCHEDSTATCHANGES]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} switched stat changes with its target!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha intercambiado los cambios de características con el\pobjetivo!")),
    [STRINGID_PKMNSURROUNDEDWITHVEILOFWATER]        = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} surrounded itself with a veil of water!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha rodeado con un velo de agua!")),
    [STRINGID_PKMNLEVITATEDONELECTROMAGNETISM]      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} levitated with electromagnetism!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} levita con electromagnetismo!")),
    [STRINGID_PKMNTWISTEDDIMENSIONS]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} twisted the dimensions!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha alterado las dimensiones!")),
    [STRINGID_POINTEDSTONESFLOAT]                   = MOD_PICK(COMPOUND_STRING("Pointed stones float in the air on {B_DEF_TEAM2} side!"), COMPOUND_STRING("¡Se han esparcido rocas alrededor del equipo {B_DEF_TEAM2}!")),
    [STRINGID_TRAPPEDBYSWIRLINGMAGMA]               = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became trapped by swirling magma!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha quedado atrapado en la lluvia ígnea!")),
    [STRINGID_VANISHEDINSTANTLY]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} vanished instantly!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} desaparece en un abrir y cerrar de ojos!")),
    [STRINGID_PROTECTEDTEAM]                        = MOD_PICK(COMPOUND_STRING("{B_CURRENT_MOVE} now protects {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡{B_CURRENT_MOVE} protegió al equipo {B_ATK_TEAM2}!")),
    [STRINGID_SHAREDITSGUARD]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} shared its guard with the target!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha compartido sus defensas con el objetivo!")),
    [STRINGID_SHAREDITSPOWER]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} shared its power with the target!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha compartido su poder con el objetivo!")),
    [STRINGID_SWAPSDEFANDSPDEFOFALLPOKEMON]         = MOD_PICK(COMPOUND_STRING("It created a bizarre area in which Defense and Sp. Def stats are swapped!"), COMPOUND_STRING("¡Se ha creado un espacio en que defensa y defensa especial se invierten!")),
    [STRINGID_BECAMENIMBLE]                         = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} became nimble!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha vuelto ligero!")),
    [STRINGID_HURLEDINTOTHEAIR]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was hurled into the air!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha sido lanzado por los aires!")),
    [STRINGID_HELDITEMSLOSEEFFECTS]                 = MOD_PICK(COMPOUND_STRING("It created a bizarre area in which Pokémon's held items lose their effects!"), COMPOUND_STRING("¡Se ha creado un espacio en el que el efecto de los objetos desaparece!")),
    [STRINGID_FELLSTRAIGHTDOWN]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell straight down!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha sido lanzado al suelo!")),
    [STRINGID_TARGETCHANGEDTYPE]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} transformed into the {B_BUFF1} type!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se ha transformado en el tipo {B_BUFF1}!")),
    [STRINGID_KINDOFFER]                            = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} took the kind offer!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha aceptado la propuesta!")),
    [STRINGID_RESETSTARGETSSTATLEVELS]              = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s stat changes were removed!"), COMPOUND_STRING("¡Se han anulado todos los cambios en las características de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_ALLYSWITCHPOSITION]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} and {B_SCR_NAME_WITH_PREFIX2} switched places!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} y {B_SCR_NAME_WITH_PREFIX} han intercambiado\psus posiciones!")),
    [STRINGID_REFLECTTARGETSTYPE]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became the same type as {B_DEF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ahora es del mismo tipo que {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_EMBARGOENDS]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can use items again!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ya puede usar objetos de nuevo!")),
    [STRINGID_ELECTROMAGNETISM]                     = MOD_PICK(COMPOUND_STRING("electromagnetism"), COMPOUND_STRING("electromagnetismo")),
    [STRINGID_BUFFERENDS]                           = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} wore off!"), COMPOUND_STRING("¡{B_BUFF1} de {B_ATK_NAME_WITH_PREFIX} se ha disipado!")),
    [STRINGID_TELEKINESISENDS]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was freed from the telekinesis!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se liberó de la telequinesis!")),
    [STRINGID_TAILWINDENDS]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_TEAM1} side's tailwind petered out!"), COMPOUND_STRING("¡Ha dejado de soplar el viento que favorecía al equipo {B_ATK_TEAM1}!")),
    [STRINGID_LUCKYCHANTENDS]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_TEAM1} side's Lucky Chant wore off!"), COMPOUND_STRING("¡El efecto de Conjuro se ha desvanecido en el equipo {B_ATK_TEAM1}!")),
    [STRINGID_TRICKROOMENDS]                        = MOD_PICK(COMPOUND_STRING("The twisted dimensions returned to normal!"), COMPOUND_STRING("¡Se han restaurado las dimensiones alteradas!")),
    [STRINGID_WONDERROOMENDS]                       = MOD_PICK(COMPOUND_STRING("Wonder Room wore off, and Defense and Sp. Def stats returned to normal!"), COMPOUND_STRING("¡Los efectos de Zona extraña sobre la Defensa y la Defensa Especial han\pdesaparecido!")),
    [STRINGID_MAGICROOMENDS]                        = MOD_PICK(COMPOUND_STRING("Magic Room wore off, and held items' effects returned to normal!"), COMPOUND_STRING("¡Los efectos de Zona mágica sobre los objetos han desaparecido!")),
    [STRINGID_MUDSPORTENDS]                         = MOD_PICK(COMPOUND_STRING("The effects of Mud Sport have faded."), COMPOUND_STRING("Chapoteolodo ha dejado de surtir efecto.")),
    [STRINGID_WATERSPORTENDS]                       = MOD_PICK(COMPOUND_STRING("The effects of Water Sport have faded."), COMPOUND_STRING("Hidrochorro ha dejado de surtir efecto.")),
    [STRINGID_GRAVITYENDS]                          = MOD_PICK(COMPOUND_STRING("Gravity returned to normal!"), COMPOUND_STRING("¡La gravedad ha vuelto a su estado normal!")),
    [STRINGID_AQUARINGHEAL]                         = MOD_PICK(COMPOUND_STRING("A veil of water restored {B_ATK_NAME_WITH_PREFIX2}'s HP!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha recuperado algunos PS gracias al manto de agua\pque rodea su cuerpo!")),
    [STRINGID_ELECTRICTERRAINENDS]                  = MOD_PICK(COMPOUND_STRING("The electricity disappeared from the battlefield."), COMPOUND_STRING("El campo de corriente eléctrica ha desaparecido.")),
    [STRINGID_MISTYTERRAINENDS]                     = MOD_PICK(COMPOUND_STRING("The mist disappeared from the battlefield."), COMPOUND_STRING("La niebla se ha disipado.")),
    [STRINGID_PSYCHICTERRAINENDS]                   = MOD_PICK(COMPOUND_STRING("The weirdness disappeared from the battlefield!"), COMPOUND_STRING("Ha desaparecido la extraña sensación que se percibía en el terreno\pde combate.")),
    [STRINGID_GRASSYTERRAINENDS]                    = MOD_PICK(COMPOUND_STRING("The grass disappeared from the battlefield."), COMPOUND_STRING("La hierba ha desaparecido.")),
    [STRINGID_TARGETABILITYSTATRAISE]               = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_DEF_ABILITY} {B_BUFF2}raised its {B_BUFF1}!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} ha aumentado su {B_BUFF1}!")), // Not in Gen 5+
    [STRINGID_STATWASMAXEDOUT]                      = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} maxed its {B_BUFF1}!"),
    [STRINGID_ATTACKERABILITYSTATRAISE]             = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_ATK_ABILITY} {B_BUFF2}raised its {B_BUFF1}!"), COMPOUND_STRING("¡{B_SCR_ABILITY} de {B_ATK_NAME_WITH_PREFIX} ha aumentado su {B_BUFF1}!")), // Not in Gen 5+
    [STRINGID_POISONHEALHPUP]                       = MOD_PICK(COMPOUND_STRING("The poisoning healed {B_ATK_NAME_WITH_PREFIX2} a little bit!"), COMPOUND_STRING("¡El veneno ha restaurado unos pocos PS a {B_ATK_NAME_WITH_PREFIX}!")), // Not in Gen 5+
    [STRINGID_BADDREAMSDMG]                         = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is tormented!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} está atormentado por {B_ATK_ABILITY}!")),
    [STRINGID_MOLDBREAKERENTERS]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} breaks the mold!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha usado Rompemoldes!")),
    [STRINGID_TERAVOLTENTERS]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is radiating a bursting aura!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} desprende un aura chisporroteante!")),
    [STRINGID_TURBOBLAZEENTERS]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is radiating a blazing aura!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} desprende un aura llameante!")),
    [STRINGID_SLOWSTARTENTERS]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is slow to get going!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} no rinde todo lo que podría!")),
    [STRINGID_SLOWSTARTEND]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} finally got its act together!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} vuelve a ir a por todas!")),
    [STRINGID_SOLARPOWERHPDROP]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_ATK_ABILITY} takes its toll!"), COMPOUND_STRING("¡{B_ATK_ABILITY} de {B_ATK_NAME_WITH_PREFIX} hace que pierda unos pocos PS!")), // Not in Gen 5+
    [STRINGID_PKMNWASHURT]                          = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt!"),
    [STRINGID_ANTICIPATIONACTIVATES]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} shuddered!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se ha estremecido!")),
    [STRINGID_FOREWARNACTIVATES]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_ABILITY} alerted {B_SCR_NAME_WITH_PREFIX2} to {B_EFF_NAME_WITH_PREFIX2}'s {B_BUFF1}!"), COMPOUND_STRING("¡{B_SCR_ABILITY} alertó a {B_SCR_NAME_WITH_PREFIX2} sobre {B_DEF_NAME_WITH_PREFIX2} y su {B_BUFF1}!")),
    [STRINGID_ICEBODYHPGAIN]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_ATK_ABILITY} healed it a little bit!"), COMPOUND_STRING("¡{B_ATK_ABILITY} de {B_ATK_NAME_WITH_PREFIX} hizo que recuperara unos pocos PS")), // Not in Gen 5+
    [STRINGID_SNOWWARNINGHAIL]                      = MOD_PICK(COMPOUND_STRING("It started to hail!"), COMPOUND_STRING("¡Ha empezado a granizar!")),
    [STRINGID_FRISKACTIVATES]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was frisked, revealing its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha cacheado a {B_DEF_NAME_WITH_PREFIX} y ha hallado {B_LAST_ITEM}!")),
    [STRINGID_UNNERVEENTERS]                        = MOD_PICK(COMPOUND_STRING("{B_EFF_TEAM1} side is too nervous to eat Berries!"), COMPOUND_STRING("¡El equipo rival está muy nervioso y no puede tomar bayas!")),
    [STRINGID_HARVESTBERRY]                         = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} harvested its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha reciclado {B_LAST_ITEM}!")),
    [STRINGID_PROTEANTYPECHANGE]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_ATK_ABILITY} transformed it into the {B_BUFF1} type!"), COMPOUND_STRING("¡{B_ATK_ABILITY} de {B_ATK_NAME_WITH_PREFIX} lo ha cambiado a tipo {B_BUFF1}!")),
    [STRINGID_SYMBIOSISITEMPASS]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} shared its {B_LAST_ITEM} with {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} le ha dado {B_LAST_ITEM} a {B_SCR_NAME_WITH_PREFIX} con {B_ATK_ABILITY}!")),
    [STRINGID_STEALTHROCKDMG]                       = MOD_PICK(COMPOUND_STRING("Pointed stones dug into {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡Unas piedras puntiagudas han dañado a {B_SCR_NAME_WITH_PREFIX}!")),
    [STRINGID_TOXICSPIKESABSORBED]                  = MOD_PICK(COMPOUND_STRING("The toxic spikes disappeared from the ground around {B_EFF_TEAM2} side!"), COMPOUND_STRING("¡Las púas tóxicas lanzadas al equipo enemigo han desaparecido!")),
    [STRINGID_TOXICSPIKESPOISONED]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was poisoned!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha sido envenenado!")),
    [STRINGID_TOXICSPIKESBADLYPOISONED]             = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was badly poisoned!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} fue gravemente envenenado!")),
    [STRINGID_STICKYWEBSWITCHIN]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was caught in a sticky web!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha caído en una red viscosa!")),
    [STRINGID_HEALINGWISHCAMETRUE]                  = MOD_PICK(COMPOUND_STRING("The healing wish came true for {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡El deseo se ha hecho realidad para {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_HEALINGWISHHEALED]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} regained health!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha recobrado la salud!")),
    [STRINGID_LUNARDANCECAMETRUE]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} became cloaked in mystical moonlight!"), COMPOUND_STRING("¡Un místico halo de luz de luna envuelve a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_CURSEDBODYDISABLED]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_BUFF1} was disabled!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX2} desactivó {B_BUFF1} de {B_ATK_NAME_WITH_PREFIX} con {B_DEF_ABILITY}!")),
    [STRINGID_ATTACKERACQUIREDABILITY]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} acquired {B_ATK_ABILITY}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha adquirido {B_LAST_ABILITY}!")), // Not in Gen 5+
    [STRINGID_TARGETABILITYSTATLOWER]               = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_DEF_ABILITY} {B_BUFF2}lowered its {B_BUFF1}!"), COMPOUND_STRING("¡{B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX} ha disminuido su {B_BUFF1}!")), // Not in Gen 5+
    [STRINGID_TARGETSTATWONTGOHIGHER]               = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_BUFF1} won't go any higher!"), COMPOUND_STRING("¡{B_BUFF1} de {B_DEF_NAME_WITH_PREFIX} no puede aumentar más!")),
    [STRINGID_PKMNMOVEBOUNCEDABILITY]               = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX}'s {B_CURRENT_MOVE} was bounced back!"), COMPOUND_STRING("¡Se ha devuelto el movimiento {B_CURRENT_MOVE} de {B_ATK_NAME_WITH_PREFIX} por {B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_IMPOSTERTRANSFORM]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} transformed into {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha transformado en {B_DEF_NAME_WITH_PREFIX} usando {B_LAST_ABILITY}!")),
    [STRINGID_ASSAULTVESTDOESNTALLOW]               = MOD_PICK(COMPOUND_STRING("The effects of the {B_LAST_ITEM} prevent status moves from being used!\p"), COMPOUND_STRING("¡El efecto de {B_LAST_ITEM} impide la ejecución de movimientos de estado.\p")),
    [STRINGID_GRAVITYPREVENTSUSAGE]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can't use {B_CURRENT_MOVE} because of gravity!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar {B_CURRENT_MOVE} debido a la fuerza de la gravedad!\p")),
    [STRINGID_HEALBLOCKPREVENTSUSAGE]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was prevented from healing!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede curarse debido a Anticura!\p")),
    [STRINGID_NOTDONEYET]                           = MOD_PICK(COMPOUND_STRING("This move effect is not done yet!\p"), COMPOUND_STRING("¡El efecto de este movimiento no está programado aún!")),
    [STRINGID_STICKYWEBUSED]                        = MOD_PICK(COMPOUND_STRING("A sticky web has been laid out on the ground on {B_DEF_TEAM2} side!"), COMPOUND_STRING("¡Una red viscosa se extiende a los pies del equipo {B_DEF_TEAM2}!")),
    [STRINGID_QUASHSUCCESS]                         = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s move was postponed!"), COMPOUND_STRING("¡El movimiento de {B_ATK_NAME_WITH_PREFIX} ha sido aplazado!")),
    [STRINGID_PKMNBLEWAWAYTOXICSPIKES]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} blew away Toxic Spikes!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha retirado las púas tóxicas!")),
    [STRINGID_PKMNBLEWAWAYSTICKYWEB]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} blew away Sticky Web!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha retirado la red viscosa!")),
    [STRINGID_PKMNBLEWAWAYSTEALTHROCK]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} blew away Stealth Rock!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha retirado las piedras puntiagudas!")),
    [STRINGID_IONDELUGEON]                          = MOD_PICK(COMPOUND_STRING("A deluge of ions showers the battlefield!"), COMPOUND_STRING("¡Una lluvia de electrones cae sobre el terreno de combate!")),
    [STRINGID_TOPSYTURVYSWITCHEDSTATS]              = MOD_PICK(COMPOUND_STRING("All stat changes on {B_EFF_NAME_WITH_PREFIX2} were inverted!"), COMPOUND_STRING("¡Se han invertido los cambios en las características de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_TERRAINBECOMESMISTY]                  = MOD_PICK(COMPOUND_STRING("Mist swirled around the battlefield!"), COMPOUND_STRING("¡La niebla ha envuelto el terreno de combate!")),
    [STRINGID_TERRAINBECOMESGRASSY]                 = MOD_PICK(COMPOUND_STRING("Grass grew to cover the battlefield!"), COMPOUND_STRING("¡El terreno de combate se ha cubierto de hierba!")),
    [STRINGID_TERRAINBECOMESELECTRIC]               = MOD_PICK(COMPOUND_STRING("An electric current ran across the battlefield!"), COMPOUND_STRING("¡Se ha formado un campo de corriente eléctrica en el terreno de combate!")),
    [STRINGID_TERRAINBECOMESPSYCHIC]                = MOD_PICK(COMPOUND_STRING("The battlefield got weird!"), COMPOUND_STRING("¡El terreno de combate se ha vuelto muy extraño!")),
    [STRINGID_TARGETELECTRIFIED]                    = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s moves have been electrified!"), COMPOUND_STRING("¡Electrificación hace que el siguiente movimiento de {B_DEF_NAME_WITH_PREFIX} sea de tipo Eléctrico!")),
    [STRINGID_MODISEVOLVING]                        = MOD_PICK(COMPOUND_STRING("What? {B_BUFF1} is evolving!"), COMPOUND_STRING("¡Anda! ¡{B_BUFF1} está evolucionando!")),
    [STRINGID_MODEVOLVEDINTO]                       = MOD_PICK(COMPOUND_STRING("Congratulations! Your {B_BUFF1} evolved into {B_BUFF2}!"), COMPOUND_STRING("¡Enhorabuena! ¡Tu {B_BUFF1} evolucionó a {B_BUFF2}!")),
    [STRINGID_MEGAEVOREACTING]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_LAST_ITEM} is reacting to {B_ATK_TRAINER_NAME}'s Mega Ring!"), COMPOUND_STRING("¡{B_LAST_ITEM} de {B_ATK_NAME_WITH_PREFIX} reacciona ante el Mega Aro de {B_ATK_TRAINER_NAME}!")), //actually displays the type of mega ring in inventory, but we didnt implement them :(
    [STRINGID_MEGAEVOEVOLVED]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} has Mega Evolved into Mega {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha evolucionado a Mega-{B_BUFF1}!")),
    [STRINGID_DRASTICALLY]                          = gText_drastically,
    [STRINGID_SEVERELY]                             = gText_severely,
    [STRINGID_INFESTATION]                          = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} has been afflicted with an infestation by {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} es presa del acoso de {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_NOEFFECTONTARGET]                     = MOD_PICK(COMPOUND_STRING("It won't have any effect on {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡Pero no ha tenido ningún efecto en {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_BURSTINGFLAMESHIT]                    = MOD_PICK(COMPOUND_STRING("The bursting flames hit {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha resultado herido por un mar de llamas!")),
    [STRINGID_BESTOWITEMGIVING]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} received {B_LAST_ITEM} from {B_ATK_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ha recibido {B_LAST_ITEM} de {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_THIRDTYPEADDED]                       = MOD_PICK(COMPOUND_STRING("{B_BUFF1} type was added to {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} ahora también es de tipo {B_BUFF1}!")),
    [STRINGID_FELLFORFEINT]                         = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell for the feint!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se ha dejado engañar por Amago!")),
    [STRINGID_POKEMONCANNOTUSEMOVE]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cannot use {B_CURRENT_MOVE}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar {B_CURRENT_MOVE}!")),
    [STRINGID_COVEREDINPOWDER]                      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is covered in powder!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} está cubierto de polvo!")),
    [STRINGID_POWDEREXPLODES]                       = MOD_PICK(COMPOUND_STRING("When the flame touched the powder on the Pokémon, it exploded!"), COMPOUND_STRING("¡El polvo ha reaccionado con las llamas y ha explotado!")),
    [STRINGID_BELCHCANTSELECT]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} hasn't eaten any held Berries, so it can't possibly belch!\p"), COMPOUND_STRING("El Pokémon no puede ejecutar este movimiento, ya que no ha comido ninguna baya.\p")),
    [STRINGID_SPECTRALTHIEFSTEAL]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} stole the target's boosted stats!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se ha apropiado de las mejoras en las características del rival!")),
    [STRINGID_GRAVITYGROUNDING]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} fell from the sky due to the gravity!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} no ha podido mantenerse en el aire debido al efecto de la gravedad!")),
    [STRINGID_MISTYTERRAINPREVENTS]                 = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} surrounds itself with a protective mist!"), COMPOUND_STRING("¡El campo de niebla ha protegido a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_GRASSYTERRAINHEALS]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is healed by the grassy terrain!"), COMPOUND_STRING("¡El campo de hierba ha curado a {B_ATK_NAME_WITH_PREFIX}")),
    [STRINGID_ELECTRICTERRAINPREVENTS]              = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} surrounds itself with electrified terrain!"), COMPOUND_STRING("¡El campo eléctrico ha protegido a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PSYCHICTERRAINPREVENTS]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is protected by the Psychic Terrain!"), COMPOUND_STRING("¡El campo psíquico ha protegido a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_SAFETYGOGGLESPROTECTED]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is not affected thanks to its {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} no es afectado gracias a {B_LAST_ITEM}!")),
    [STRINGID_FLOWERVEILPROTECTED]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} surrounded itself with a veil of petals!"), COMPOUND_STRING("¡Velo Flor ha protegido a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_AROMAVEILPROTECTED]                   = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is protected by an aromatic veil!"), COMPOUND_STRING("¡Velo Aroma ha protegido a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_CELEBRATEMESSAGE]                     = MOD_PICK(COMPOUND_STRING("Congratulations, {B_PLAYER_NAME}!"), COMPOUND_STRING("¡Felicidades, {B_PLAYER_NAME}!")),
    [STRINGID_USEDINSTRUCTEDMOVE]                   = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} followed {B_ATK_NAME_WITH_PREFIX2}'s instructions!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} siguió las instrucciones de {B_ATK_NAME_WITH_PREFIX2}!")),
    [STRINGID_THROATCHOPENDS]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can use sound-based moves again!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ya puede volver a usar movimientos sonoros!")),
    [STRINGID_PKMNCANTUSEMOVETHROATCHOP]            = MOD_PICK(COMPOUND_STRING("The effects of Throat Chop prevent {B_ATK_NAME_WITH_PREFIX2} from using certain moves!\p"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} no puede usar {B_CURRENT_MOVE} porque está amordazado!\p")),
    [STRINGID_LASERFOCUS]                           = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} concentrated intensely!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} agudiza la mente!")),
    [STRINGID_GEMACTIVATES]                         = MOD_PICK(COMPOUND_STRING("The {B_LAST_ITEM} strengthened {B_ATK_NAME_WITH_PREFIX2}'s power!"), COMPOUND_STRING("¡{B_LAST_ITEM} refuerza el poder de {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_BERRYDMGREDUCES]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} lessened the damage it took!"), COMPOUND_STRING("¡{B_LAST_ITEM} ha debilitado el daño hecho a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_AIRBALLOONFLOAT]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} floats in the air with its Air Balloon!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} está flotando con un globo!")),
    [STRINGID_AIRBALLOONPOP]                        = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s Air Balloon popped!"), COMPOUND_STRING("¡Ha explotado el {B_LAST_ITEM} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_INCINERATEBURN]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s {B_LAST_ITEM} was burnt up!"), COMPOUND_STRING("¡{B_LAST_ITEM} de {B_EFF_NAME_WITH_PREFIX} se ha quemado!")),
    [STRINGID_BUGBITE]                              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} stole and ate its target's {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha robado y se ha comido {B_LAST_ITEM} de {B_EFF_NAME_WITH_PREFIX}!")),
    [STRINGID_ILLUSIONWOREOFF]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s illusion wore off!"), COMPOUND_STRING("¡La ilusión de {B_DEF_NAME_WITH_PREFIX} se ha desvanecido!")),
    [STRINGID_ATTACKERCUREDTARGETSTATUS]            = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cured {B_DEF_NAME_WITH_PREFIX2}'s problem!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha curado el problema de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_ATTACKERLOSTFIRETYPE]                 = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} burned itself out!"), COMPOUND_STRING("¡El fuego interior de {B_ATK_NAME_WITH_PREFIX} se ha extinguido!")),
    [STRINGID_HEALERCURE]                           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was cured of {B_SCR_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_LAST_ABILITY} de {B_ATK_NAME_WITH_PREFIX} ha curado el problema de {B_SCR_NAME_WITH_PREFIX}!")),
    [STRINGID_SCRIPTINGABILITYSTATRAISE]            = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} {B_BUFF2}raised its {B_BUFF1}!"), COMPOUND_STRING("{B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} aumentó su {B_BUFF1}!")),
    [STRINGID_RECEIVERABILITYTAKEOVER]              = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} was taken over!"), COMPOUND_STRING("¡La {B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} fue tomada!")),
    [STRINGID_PKNMABSORBINGPOWER]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is absorbing power!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} está absorbiendo energía!")),
    [STRINGID_NOONEWILLBEABLETORUNAWAY]             = MOD_PICK(COMPOUND_STRING("No one will be able to leave the battlefield during the next turn!"), COMPOUND_STRING("¡Nadie podrá huir durante el próximo turno!")),
    [STRINGID_DESTINYKNOTACTIVATES]                 = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} fell in love because of the {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se ha enamorado debido a {B_LAST_ITEM}!")),
    [STRINGID_CLOAKEDINAFREEZINGLIGHT]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became cloaked in a freezing light!"), COMPOUND_STRING("¡Una luz fría envuelve a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_CLEARAMULETWONTLOWERSTATS]            = MOD_PICK(COMPOUND_STRING("The effects of the {B_LAST_ITEM} held by {B_SCR_NAME_WITH_PREFIX2} prevents its stats from being lowered!"), COMPOUND_STRING("¡El {B_LAST_ITEM} de {B_SCR_NAME_WITH_PREFIX} evita que sus estadísticas sean reducidas!")),
    [STRINGID_FERVENTWISHREACHED]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_TRAINER_NAME}'s fervent wish has reached {B_ATK_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡El ruego vehemente de {B_ATK_TRAINER_NAME} alcanza a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_AIRLOCKACTIVATES]                     = MOD_PICK(COMPOUND_STRING("The effects of the weather disappeared."), COMPOUND_STRING("¡Las misteriosas turbulencias protegen a los Pokémon de tipo Volador!")),
    [STRINGID_PRESSUREENTERS]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is exerting its pressure!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ejerce presión!")),
    [STRINGID_DARKAURAENTERS]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is radiating a dark aura!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} irradia un aura oscura!")),
    [STRINGID_FAIRYAURAENTERS]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is radiating a fairy aura!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} irradia un aura feérica!")),
    [STRINGID_AURABREAKENTERS]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} reversed all other Pokémon's auras!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha invertido todas las auras!")),
    [STRINGID_COMATOSEENTERS]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is drowsing!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} está sumido en un profundo letargo!")),
    [STRINGID_SCREENCLEANERENTERS]                  = MOD_PICK(COMPOUND_STRING("All screens on the field were cleansed!"), COMPOUND_STRING("¡Todas las pantallas se han disipado!")),
    [STRINGID_FETCHEDPOKEBALL]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} found a {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} ha encontrado {B_LAST_ITEM}!")),
    [STRINGID_ASANDSTORMKICKEDUP]                   = MOD_PICK(COMPOUND_STRING("A sandstorm kicked up!"), COMPOUND_STRING("¡Se ha desatado una tormenta de arena!")),
    [STRINGID_PKMNSWILLPERISHIN3TURNS]              = MOD_PICK(COMPOUND_STRING("Both Pokémon will faint in three turns!"), COMPOUND_STRING("¡Ambos Pokémon se debilitarán dentro de tres turnos!")),
    [STRINGID_AURAFLAREDTOLIFE]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s aura flared to life!"), COMPOUND_STRING("¡El aura de {B_DEF_NAME_WITH_PREFIX} cobró vida!")),
    [STRINGID_ASONEENTERS]                          = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} has two Abilities!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} tiene dos habilidades!")),
    [STRINGID_CURIOUSMEDICINEENTERS]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s stat changes were removed!"), COMPOUND_STRING("¡Los cambios de estadísticas de {B_EFF_NAME_WITH_PREFIX} se han restablecido!")),
    [STRINGID_CANACTFASTERTHANKSTO]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can act faster than normal, thanks to its {B_BUFF1}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} puede actuar más rápido gracias a {B_BUFF1}!")),
    [STRINGID_MICLEBERRYACTIVATES]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} boosted the accuracy of its next move using {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} mejoró la precisión de su próximo movimiento usando {B_LAST_ITEM}!")),
    [STRINGID_PKMNSHOOKOFFTHETAUNT]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} shook off the taunt!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} se olvidó de la provocación!")),
    [STRINGID_PKMNGOTOVERITSINFATUATION]            = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} got over its infatuation!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} superó su enamoramiento!")),
    [STRINGID_ITEMCANNOTBEREMOVED]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s item cannot be removed!"), COMPOUND_STRING("¡No se puede quitar el objeto de {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_STICKYBARBTRANSFER]                   = MOD_PICK(COMPOUND_STRING("The {B_LAST_ITEM} attached itself to {B_ATK_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_LAST_ITEM} se adhirió a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNBURNHEALED]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX}'s burn was cured!"), COMPOUND_STRING("La quemadura de {B_DEF_NAME_WITH_PREFIX} fue curada.")),
    [STRINGID_REDCARDACTIVATE]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} held up its Red Card against {B_ATK_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} levantó su Tarjeta Roja contra {B_ATK_NAME_WITH_PREFIX}.")),
    [STRINGID_EJECTBUTTONACTIVATE]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is switched out with the {B_LAST_ITEM}!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} es cambiado con el {B_LAST_ITEM}.")),
    [STRINGID_ATKGOTOVERINFATUATION]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} cured its infatuation status using its {B_LAST_ITEM}!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} superó su enamoramiento.")),
    [STRINGID_TORMENTEDNOMORE]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is no longer tormented!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} ya no está atormentado.")),
    [STRINGID_HEALBLOCKEDNOMORE]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} is no longer prevented from healing!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se desató de su bloqueo de curación.")),
    [STRINGID_ATTACKERBECAMEFULLYCHARGED]           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became fully charged due to its bond with its trainer!\p"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se cargó completamente gracias a su vínculo con su entrenador.\p")),
    [STRINGID_ATTACKERBECAMEASHSPECIES]             = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became Ash-Greninja!\p"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se convirtió en Ash-Greninja.\p")),
    [STRINGID_EXTREMELYHARSHSUNLIGHT]               = MOD_PICK(COMPOUND_STRING("The sunlight turned extremely harsh!"), COMPOUND_STRING("¡La luz del sol se volvió extremadamente intensa!")),
    [STRINGID_EXTREMESUNLIGHTFADED]                 = MOD_PICK(COMPOUND_STRING("The extremely harsh sunlight faded!"), COMPOUND_STRING("La luz solar extrema se desvaneció.")),
    [STRINGID_MOVEEVAPORATEDINTHEHARSHSUNLIGHT]     = MOD_PICK(COMPOUND_STRING("The Water-type attack evaporated in the extremely harsh sunlight!"), COMPOUND_STRING("El ataque de tipo Agua se evaporó bajo la luz solar intensa.")),
    [STRINGID_EXTREMELYHARSHSUNLIGHTWASNOTLESSENED] = MOD_PICK(COMPOUND_STRING("The extremely harsh sunlight was not lessened at all!"), COMPOUND_STRING("La luz solar extremadamente intensa no se debilitó en absoluto.")),
    [STRINGID_HEAVYRAIN]                            = MOD_PICK(COMPOUND_STRING("A heavy rain began to fall!"), COMPOUND_STRING("¡Comenzó a caer una intensa lluvia!")),
    [STRINGID_HEAVYRAINLIFTED]                      = MOD_PICK(COMPOUND_STRING("The heavy rain has lifted!"), COMPOUND_STRING("¡La intensa lluvia ha cesado!")),
    [STRINGID_MOVEFIZZLEDOUTINTHEHEAVYRAIN]         = MOD_PICK(COMPOUND_STRING("The Fire-type attack fizzled out in the heavy rain!"), COMPOUND_STRING("¡El ataque de tipo Fuego se disipó en la fuerte lluvia!")),
    [STRINGID_NORELIEFROMHEAVYRAIN]                 = MOD_PICK(COMPOUND_STRING("There is no relief from this heavy rain!"), COMPOUND_STRING("¡No hay alivio de esta intensa lluvia!")),
    [STRINGID_MYSTERIOUSAIRCURRENT]                 = MOD_PICK(COMPOUND_STRING("Mysterious strong winds are protecting Flying-type Pokémon!"), COMPOUND_STRING("¡Una corriente de aire misteriosa protege a los Pokémon de tipo Volador!")),
    [STRINGID_STRONGWINDSDISSIPATED]                = MOD_PICK(COMPOUND_STRING("The mysterious strong winds have dissipated!"), COMPOUND_STRING("¡Los fuertes vientos misteriosos se han disipado!")),
    [STRINGID_MYSTERIOUSAIRCURRENTBLOWSON]          = MOD_PICK(COMPOUND_STRING("The mysterious strong winds blow on regardless!"), COMPOUND_STRING("¡La corriente de aire misteriosa sopla sin importar qué!")),
    [STRINGID_ATTACKWEAKENEDBSTRONGWINDS]           = MOD_PICK(COMPOUND_STRING("The mysterious strong winds weakened the attack!"), COMPOUND_STRING("¡Los fuertes vientos misteriosos han debilitado el ataque!")),
    [STRINGID_STUFFCHEEKSCANTSELECT]                = MOD_PICK(COMPOUND_STRING("It can't use the move because it doesn't have a Berry!\p"), COMPOUND_STRING("¡Mejillas llenas no se pueden seleccionar sin una Baya!\p")),
    [STRINGID_PKMNREVERTEDTOPRIMAL]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s Primal Reversion! It reverted to its primal state!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s Reversión Primigenia. ¡Ha vuelto a su forma primigenia!")),
    [STRINGID_BUTPOKEMONCANTUSETHEMOVE]             = MOD_PICK(COMPOUND_STRING("But {B_ATK_NAME_WITH_PREFIX2} can't use the move!"), COMPOUND_STRING("Pero {B_ATK_NAME_WITH_PREFIX} no puede usar el movimiento.")),
    [STRINGID_BUTHOOPACANTUSEIT]                    = MOD_PICK(COMPOUND_STRING("But {B_ATK_NAME_WITH_PREFIX2} can't use it the way it is now!"), COMPOUND_STRING("¡Pero Hoopa no puede usarlo de la forma en que está ahora!")),
    [STRINGID_BROKETHROUGHPROTECTION]               = MOD_PICK(COMPOUND_STRING("It broke through {B_EFF_NAME_WITH_PREFIX2}'s protection!"), COMPOUND_STRING("¡Rompió la protección del {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_ABILITYALLOWSONLYMOVE]                = MOD_PICK(COMPOUND_STRING("{B_ATK_ABILITY} only allows the use of {B_CURRENT_MOVE}!\p"), COMPOUND_STRING("{B_ATK_ABILITY} permite el uso solo de {B_CURRENT_MOVE}!\p")),
    [STRINGID_SWAPPEDABILITIES]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} swapped Abilities with its target!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} intercambió habilidades con su objetivo.")),
    [STRINGID_PKMNHEALEDPOISON]                     = COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} was cured of its poisoning!"),
    [STRINGID_BATTLERTYPECHANGEDTO]                 = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s type changed to {B_BUFF1}!"), COMPOUND_STRING("¡El tipo de {B_SCR_NAME_WITH_PREFIX} ha cambiado a {B_BUFF1}!")),
    [STRINGID_BOTHCANNOLONGERESCAPE]                = MOD_PICK(COMPOUND_STRING("Neither Pokémon can run away!"), COMPOUND_STRING("¡Ningún Pokémon puede huir!")),
    [STRINGID_CANTESCAPEDUETOUSEDMOVE]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} can no longer escape because it used No Retreat!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} ya no puede huir porque usó {B_CURRENT_MOVE}.")),
    [STRINGID_PKMNBECAMEWEAKERTOFIRE]               = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} became weaker to fire!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} se volvió más débil contra el fuego.")),
    [STRINGID_ABOUTTOUSEPOLTERGEIST]                = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is about to be attacked by its {B_LAST_ITEM}!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} está a punto de ser atacado por su {B_BUFF1}.")),
    [STRINGID_CANTESCAPEBECAUSEOFCURRENTMOVE]       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} can no longer escape because of Octolock!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} ya no puede huir a causa de {B_CURRENT_MOVE}.")),
    [STRINGID_NEUTRALIZINGGASENTERS]                = MOD_PICK(COMPOUND_STRING("Neutralizing gas filled the area!"), COMPOUND_STRING("Un Gas Neutralizante llenó la zona.")),
    [STRINGID_NEUTRALIZINGGASOVER]                  = MOD_PICK(COMPOUND_STRING("The effects of the neutralizing gas wore off!"), COMPOUND_STRING("Los efectos del Gas Neutralizante se disiparon.")),
    [STRINGID_TARGETTOOHEAVY]                       = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} is too heavy to be lifted!"), COMPOUND_STRING("¡Pero el objetivo era demasiado pesado!")),
    [STRINGID_PKMNTOOKTARGETHIGH]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} took {B_DEF_NAME_WITH_PREFIX2} into the sky!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} levantó a {B_DEF_NAME_WITH_PREFIX} al aire.")),
    [STRINGID_PKMNINSNAPTRAP]                       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} got trapped by a snap trap!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} fue atrapado por un cepo!")),
    [STRINGID_METEORBEAMCHARGING]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is overflowing with space power!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} está rebosante de energía espacial.")),
    [STRINGID_HEATUPBEAK]                           = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} started heating up its beak!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} comenzó a calentar su pico!")),
    [STRINGID_COURTCHANGE]                          = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} swapped the battle effects affecting each side of the field!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha intercambiado los efectos del campo!")),
    [STRINGID_ZPOWERSURROUNDS]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} surrounded itself with its Z-Power!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se rodea de su Poder Z.")),
    [STRINGID_ZMOVEUNLEASHED]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} unleashes its full-force Z-Move!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} desata su movimiento Z a toda potencia.")),
    [STRINGID_ZMOVERESETSSTATS]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} returned its decreased stats to normal using its Z-Power!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} devuelve sus estadísticas a la normalidad con su Poder Z.")),
    [STRINGID_ZMOVEALLSTATSUP]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} boosted its stats using its Z-Power!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} aumentó todas sus estadísticas usando su Poder Z.")),
    [STRINGID_ZMOVEZBOOSTCRIT]                      = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} boosted its critical-hit ratio using its Z-Power!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} aumentó su relación de golpes críticos usando su Poder Z.")),
    [STRINGID_ZMOVERESTOREHP]                       = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} restored its HP using its Z-Power!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} restauró sus PS usando su Poder Z.")),
    [STRINGID_ZMOVESTATUP]                          = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} boosted its stats using its Z-Power!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} aumentó sus estadísticas usando su Poder Z.")),
    [STRINGID_ZMOVEHPTRAP]                          = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s HP was restored by the Z-Power!"), COMPOUND_STRING("¡La salud de {B_SCR_NAME_WITH_PREFIX} fue restaurada por el Poder Z!")),
    [STRINGID_ATTACKEREXPELLEDTHEPOISON]            = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} managed to expel the poison so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} logró desprenderse del veneno.")),
    [STRINGID_ATTACKERSHOOKITSELFAWAKE]             = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} shook itself awake so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se sacudió para despertarse.")),
    [STRINGID_ATTACKERBROKETHROUGHPARALYSIS]        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} gathered all its energy to break through its paralysis so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} reunió toda su energía para superar su parálisis.")),
    [STRINGID_ATTACKERHEALEDITSBURN]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cured its burn through sheer determination so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} curó su quemadura con pura determinación.")),
    [STRINGID_ATTACKERMELTEDTHEICE]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} melted the ice with its fiery determination so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} derritió el hielo con su ardiente determinación.")),
    [STRINGID_BATTLERTOUGHEDITOUT]                  = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} toughed it out so you wouldn't feel sad!"),
    [STRINGID_ATTACKERLOSTELECTRICTYPE]             = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} used up all its electricity!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} agotó toda su electricidad.")),
    [STRINGID_ATTACKERSWITCHEDSTATWITHTARGET]       = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} switched {B_BUFF1} with its target!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} intercambió {B_BUFF1} con su objetivo.")),
    [STRINGID_BEINGHITCHARGEDPKMNWITHPOWER]         = MOD_PICK(COMPOUND_STRING("Being hit by {B_CURRENT_MOVE} charged {B_EFF_NAME_WITH_PREFIX2} with power!"), COMPOUND_STRING("Al ser alcanzado por {B_CURRENT_MOVE}, {B_DEF_NAME_WITH_PREFIX} se cargó de poder.")),
    [STRINGID_SUNLIGHTACTIVATEDABILITY]             = MOD_PICK(COMPOUND_STRING("The harsh sunlight activated {B_SCR_NAME_WITH_PREFIX2}'s Protosynthesis!"), COMPOUND_STRING("La luz del sol activó la habilidad {B_LAST_ABILITY} de {B_SCR_NAME_WITH_PREFIX}.")),
    [STRINGID_ORICHALCUMPULSEACTIVATES]             = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} turned the sunlight harsh, sending its ancient pulse into a frenzy!"),
    [STRINGID_ORICHALCUMPULSEACTIVATESINSUN]        = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} basked in the sunlight, sending its ancient pulse into a frenzy!"),
    [STRINGID_STATWASHEIGHTENED]                    = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_BUFF1} was heightened!"), COMPOUND_STRING("¡{B_BUFF1} de {B_SCR_NAME_WITH_PREFIX} aumentó!")),
    [STRINGID_ELECTRICTERRAINACTIVATEDABILITY]      = MOD_PICK(COMPOUND_STRING("The Electric Terrain activated {B_SCR_NAME_WITH_PREFIX2}'s Quark Drive!"), COMPOUND_STRING("El Terreno Eléctrico activó la habilidad {B_LAST_ABILITY} de {B_SCR_NAME_WITH_PREFIX}.")),
    [STRINGID_HADRONENGINEACTIVATES]                = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} turned the ground into Electric Terrain, energizing its futuristic engine!"),
    [STRINGID_HADRONENGINEACTIVATESINTERRAIN]       = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} used the Electric Terrain to energize its futuristic engine!"),
    [STRINGID_ABILITYWEAKENEDSURROUNDINGMONSSTAT]   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} weakened the {B_BUFF1} of all surrounding Pokémon!\p"), COMPOUND_STRING("La habilidad {B_ATK_ABILITY} de {B_ATK_NAME_WITH_PREFIX} debilitó el {B_BUFF1} de todos los Pokémon cercanos.\p")),
    [STRINGID_ATTACKERGAINEDSTRENGTHFROMTHEFALLEN]  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} gained strength from the fallen!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} ganó fuerza de los caídos.")),
    [STRINGID_PKMNSABILITYPREVENTSABILITY]          = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_SCR_ABILITY} prevents {B_DEF_NAME_WITH_PREFIX2}'s {B_DEF_ABILITY} from working!"), COMPOUND_STRING("¡La {B_SCR_ABILITY} de {B_SCR_NAME_WITH_PREFIX} impide que la {B_DEF_ABILITY} de {B_DEF_NAME_WITH_PREFIX2} funcione!")), //not in gen 5+, ability popup
    [STRINGID_PREPARESHELLTRAP]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} set a shell trap!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} colocó una Trampa Concha!")),
    [STRINGID_SHELLTRAPDIDNTWORK]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s shell trap didn't work!"), COMPOUND_STRING("Trampa de concha de {B_ATK_NAME_WITH_PREFIX} no funcionó.")),
    [STRINGID_SPIKESDISAPPEAREDFROMTEAM]            = MOD_PICK(COMPOUND_STRING("The spikes disappeared from the ground around {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡Las puás desaparecieron del suelo alrededor de {B_ATK_TEAM2} equipo!")),
    [STRINGID_TOXICSPIKESDISAPPEAREDFROMTEAM]       = MOD_PICK(COMPOUND_STRING("The toxic spikes disappeared from the ground around {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡Las puás tóxicas desaparecieron del suelo alrededor de {B_ATK_TEAM2} equipo!")),
    [STRINGID_STICKYWEBDISAPPEAREDFROMTEAM]         = MOD_PICK(COMPOUND_STRING("The sticky web has disappeared from the ground on {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡La telaraña desapareció del suelo alrededor de {B_ATK_TEAM2} equipo!")),
    [STRINGID_STEALTHROCKDISAPPEAREDFROMTEAM]       = MOD_PICK(COMPOUND_STRING("The pointed stones disappeared from {B_ATK_TEAM2} side!"), COMPOUND_STRING("¡Las piedras desaparecieron de alrededor {B_ATK_TEAM2} equipo!")),
    [STRINGID_COULDNTFULLYPROTECT]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} couldn't fully protect itself and got hurt!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} no pudo protegerse totalmente y resultó herido.")),
    [STRINGID_STOCKPILEDEFFECTWOREOFF]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s stockpiled effect wore off!"), COMPOUND_STRING("¡El efecto acumulado de {B_ATK_NAME_WITH_PREFIX} caducó!")),
    [STRINGID_PKMNREVIVEDREADYTOFIGHT]              = MOD_PICK(COMPOUND_STRING("{B_BUFF1} was revived and is ready to fight again!"), COMPOUND_STRING("{B_BUFF1} fue revivido y está listo para luchar de nuevo.")),
    [STRINGID_ITEMRESTOREDSPECIESHEALTH]            = MOD_PICK(COMPOUND_STRING("{B_BUFF1} had its HP restored."), COMPOUND_STRING("{B_BUFF1} recuperó sus puntos de salud.")),
    [STRINGID_ITEMCUREDSPECIESSTATUS]               = MOD_PICK(COMPOUND_STRING("{B_BUFF1} had its status healed!"), COMPOUND_STRING("{B_BUFF1} sanó de su estado alterado.")), // Not in Gen 5+
    [STRINGID_ITEMRESTOREDSPECIESPP]                = MOD_PICK(COMPOUND_STRING("The PP of {B_BUFF1}'s {B_BUFF2} was restored!"), COMPOUND_STRING("{B_BUFF1} recuperó sus puntos de poder.")),
    [STRINGID_THUNDERCAGETRAPPED]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} trapped {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} atrapó a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNHURTBYFROSTBITE]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by its frostbite!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se hirió por la congelación!")),
    [STRINGID_PKMNGOTFROSTBITE]                     = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} got frostbite!"), COMPOUND_STRING("¡{B_EFF_NAME_WITH_PREFIX} se congeló!")),
    [STRINGID_PKMNSITEMHEALEDFROSTBITE]             = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_LAST_ITEM} cured its frostbite!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} se descongeló con {B_LAST_ITEM}!")),
    [STRINGID_ATTACKERHEALEDITSFROSTBITE]           = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} cured its frostbite through sheer determination so you wouldn't worry!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} curó su congelación con pura determinación.")),
    [STRINGID_PKMNFROSTBITEHEALED]                  = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s frostbite was cured!"), COMPOUND_STRING("¡{B_DEF_NAME_WITH_PREFIX} se descongeló!")),
    [STRINGID_PKMNFROSTBITEHEALEDBY]                = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s {B_CURRENT_MOVE} cured its frostbite!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} su {B_CURRENT_MOVE} lo descongeló!")),
    [STRINGID_MIRRORHERBCOPIED]                     = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} used its Mirror Herb to mirror its opponent's stat changes!"), COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} usó su {B_LAST_ITEM} para copiar los cambios de estadísticas de su oponente.")),
    [STRINGID_STARTEDSNOW]                          = MOD_PICK(COMPOUND_STRING("It started to snow!"), COMPOUND_STRING("¡Ha empezado a nevar!")),
    [STRINGID_SNOWCONTINUES]                        = MOD_PICK(COMPOUND_STRING("Snow continues to fall."), COMPOUND_STRING("Sigue nevando…")), //not in gen 5+ (lol)
    [STRINGID_SNOWSTOPPED]                          = MOD_PICK(COMPOUND_STRING("The snow stopped."), COMPOUND_STRING("Ha dejado de nevar.")),
    [STRINGID_SNOWWARNINGSNOW]                      = MOD_PICK(COMPOUND_STRING("It started to snow!"), COMPOUND_STRING("¡Ha empezado a nevar!")),
    [STRINGID_PKMNITEMMELTED]                       = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} corroded {B_EFF_NAME_WITH_PREFIX2}'s {B_LAST_ITEM}!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} ha corroído el objeto {B_LAST_ITEM} de {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_ULTRABURSTREACTING]                   = MOD_PICK(COMPOUND_STRING("Bright light is about to burst out of {B_ATK_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("Una luz brillante está a punto de estallar en {B_ATK_NAME_WITH_PREFIX}.")),
    [STRINGID_ULTRABURSTCOMPLETED]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} regained its true power through Ultra Burst!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} recuperó su verdadero poder a través de Ultraexplosión.")),
    [STRINGID_TEAMGAINEDEXP]                        = MOD_PICK(COMPOUND_STRING("The rest of your team gained Exp. Points thanks to the Exp. Share!\p"), COMPOUND_STRING("¡El resto de tu equipo ganó EXP. ¡Puntos gracias a Repartir Exp.!\p")),
    [STRINGID_CURRENTMOVECANTSELECT]                = MOD_PICK(COMPOUND_STRING("{B_BUFF1} cannot be used!\p"), COMPOUND_STRING("{B_BUFF1} no puede ser usado.\p")),
    [STRINGID_TARGETISBEINGSALTCURED]               = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} is being salt cured!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} está siendo curado con sal.")),
    [STRINGID_TARGETISHURTBYSALTCURE]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by {B_BUFF1}!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} resulta herido por {B_BUFF1}.")),
    [STRINGID_TARGETCOVEREDINSTICKYCANDYSYRUP]      = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} got covered in sticky candy syrup!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} quedó cubierto de sirope.")),
    [STRINGID_SHARPSTEELFLOATS]                     = MOD_PICK(COMPOUND_STRING("Sharp-pointed pieces of steel started floating around {B_DEF_TEAM2} Pokémon!"), COMPOUND_STRING("¡Afilado acero flota alrededor del equipo {B_DEF_TEAM2}!")),
    [STRINGID_SHARPSTEELDMG]                        = MOD_PICK(COMPOUND_STRING("The sharp steel bit into {B_DEF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("¡El acero afilado mordió a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_PKMNBLEWAWAYSHARPSTEEL]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} blew away sharp steel!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} disipó el acero afilado.")),
    [STRINGID_SHARPSTEELDISAPPEAREDFROMTEAM]        = MOD_PICK(COMPOUND_STRING("The pieces of steel surrounding {B_ATK_TEAM2} Pokémon disappeared!"), COMPOUND_STRING("¡El acero afilado desapareció del suelo alrededor del equipo {B_ATK_TEAM2}!")),
    [STRINGID_TEAMTRAPPEDWITHVINES]                 = MOD_PICK(COMPOUND_STRING("{B_EFF_TEAM1} Pokémon got trapped with vines!"), COMPOUND_STRING("¡El equipo {B_DEF_TEAM1} quedó atrapado con enredaderas!")),
    [STRINGID_PKMNHURTBYVINES]                      = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by G-Max Vine Lash's ferocious beating!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} resulta herido por el latigazo enredador de G-Max.")),
    [STRINGID_TEAMCAUGHTINVORTEX]                   = MOD_PICK(COMPOUND_STRING("{B_EFF_TEAM1} Pokémon got caught in a vortex of water!"), COMPOUND_STRING("¡El equipo {B_DEF_TEAM1} quedó atrapado en un remolino de agua!")),
    [STRINGID_PKMNHURTBYVORTEX]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by G-Max Cannonade's vortex!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} resulta herido por el cañonazo de G-Max.")),
    [STRINGID_TEAMSURROUNDEDBYFIRE]                 = MOD_PICK(COMPOUND_STRING("{B_EFF_TEAM1} Pokémon were surrounded by fire!"), COMPOUND_STRING("¡El equipo {B_DEF_TEAM1} quedó atrapado entre llamas!")),
    [STRINGID_PKMNBURNINGUP]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is burning up within G-Max Wildfire's flames!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} arde en las llamas de G-Max.")),
    [STRINGID_TEAMSURROUNDEDBYROCKS]                = MOD_PICK(COMPOUND_STRING("{B_EFF_TEAM1} Pokémon became surrounded by rocks!"), COMPOUND_STRING("¡El equipo {B_DEF_TEAM1} quedó atrapado entre rocas!")),
    [STRINGID_PKMNHURTBYROCKSTHROWN]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is hurt by rocks thrown out by G-Max Volcalith!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} resulta herido por las rocas lanzadas por G-Max.")),
    [STRINGID_MOVEBLOCKEDBYDYNAMAX]                 = MOD_PICK(COMPOUND_STRING("The move was blocked by the power of Dynamax!"), COMPOUND_STRING("El movimiento fue bloqueado por el poder de Dynamax.")),
    [STRINGID_ZEROTOHEROTRANSFORMATION]             = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} underwent a heroic transformation!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} experimentó una transformación heroica!")),
    [STRINGID_THETWOMOVESBECOMEONE]                 = MOD_PICK(COMPOUND_STRING("The two moves have become one! It's a combined move!{PAUSE 16}"), COMPOUND_STRING("¡Los dos movimientos se fusionan! ¡Es un movimiento combinado!{PAUSE 16}")),
    [STRINGID_ARAINBOWAPPEAREDONSIDE]               = MOD_PICK(COMPOUND_STRING("A rainbow appeared in the sky on {B_EFF_TEAM2} side!"), COMPOUND_STRING("Apareció un arco iris en el cielo del equipo {B_ATK_TEAM2}.")),
    [STRINGID_THERAINBOWDISAPPEARED]                = MOD_PICK(COMPOUND_STRING("The rainbow on {B_ATK_TEAM2} side disappeared!"), COMPOUND_STRING("El arco iris en el equipo {B_ATK_TEAM2} desapareció.")),
    [STRINGID_WAITINGFORPARTNERSMOVE]               = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is waiting for {B_ATK_PARTNER_NAME}'s move…{PAUSE 16}"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} está esperando el movimiento de {B_ATK_PARTNER_NAME}...{PAUSE 16}")),
    [STRINGID_SEAOFFIREENVELOPEDSIDE]               = MOD_PICK(COMPOUND_STRING("A sea of fire enveloped {B_EFF_TEAM2} side!"), COMPOUND_STRING("Un mar de fuego envolvió al equipo {B_DEF_TEAM2}.")),
    [STRINGID_HURTBYTHESEAOFFIRE]                   = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} was hurt by the sea of fire!"), COMPOUND_STRING("{B_ATK_TEAM1} {B_ATK_NAME_WITH_PREFIX} resultó herido por el mar de fuego.")),
    [STRINGID_THESEAOFFIREDISAPPEARED]              = MOD_PICK(COMPOUND_STRING("The sea of fire around {B_ATK_TEAM2} side disappeared!"), COMPOUND_STRING("El mar de fuego alrededor del equipo {B_ATK_TEAM2} desapareció.")),
    [STRINGID_SWAMPENVELOPEDSIDE]                   = MOD_PICK(COMPOUND_STRING("A swamp enveloped {B_EFF_TEAM2} side!"), COMPOUND_STRING("Un pantano envolvió al equipo {B_DEF_TEAM2}.")),
    [STRINGID_THESWAMPDISAPPEARED]                  = MOD_PICK(COMPOUND_STRING("The swamp around {B_ATK_TEAM2} side disappeared!"), COMPOUND_STRING("El pantano alrededor del equipo {B_ATK_TEAM2} desapareció.")),
    [STRINGID_PKMNTELLCHILLINGRECEPTIONJOKE]        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is preparing to tell a chillingly bad joke!"), COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} se prepara para contar un chiste escalofriantemente malo.")),
    [STRINGID_HOSPITALITYRESTORATION]               = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} drank down all the matcha that {B_SCR_NAME_WITH_PREFIX2} made!"), COMPOUND_STRING("¡{B_ATK_PARTNER_NAME} se bebió todo el té que {B_SCR_NAME_WITH_PREFIX2} preparó!")),
    [STRINGID_ELECTROSHOTCHARGING]                  = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} absorbed electricity!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} absorbió la electricidad!")),
    [STRINGID_ITEMWASUSEDUP]                        = MOD_PICK(COMPOUND_STRING("The {B_LAST_ITEM} was used up…"), COMPOUND_STRING("{B_LAST_ITEM} ya no quedan...")),
    [STRINGID_ATTACKERLOSTITSTYPE]                  = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} lost its {B_BUFF1} type!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} perdió su tipo {B_BUFF1}!")),
    [STRINGID_SHEDITSTAIL]                          = MOD_PICK(COMPOUND_STRING("{B_EFF_NAME_WITH_PREFIX} shed its tail to create a decoy!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se deshizo de su cola para crear un señuelo!")),
    [STRINGID_CLOAKEDINAHARSHLIGHT]                 = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became cloaked in a harsh light!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se envolvió en una luz cegadora!")),
    [STRINGID_SUPERSWEETAROMAWAFTS]                 = MOD_PICK(COMPOUND_STRING("A supersweet aroma is wafting from the syrup covering {B_EFF_NAME_WITH_PREFIX2}!"), COMPOUND_STRING("Un aroma superdulce se desprende del jarabe que cubre a {B_ATK_NAME_WITH_PREFIX}!")),
    [STRINGID_DIMENSIONSWERETWISTED]                = MOD_PICK(COMPOUND_STRING("The dimensions were twisted!"), COMPOUND_STRING("Se han alterado las dimensiones!")),
    [STRINGID_BIZARREARENACREATED]                  = MOD_PICK(COMPOUND_STRING("A bizarre area was created in which Pokémon's held items lose their effects!"), COMPOUND_STRING("¡Se ha creado una zona extraña! ¡Los objetos equipados perdieron sus efectos!")),
    [STRINGID_BIZARREAREACREATED]                   = MOD_PICK(COMPOUND_STRING("A bizarre area was created in which Defense and Sp. Def stats are swapped!"), COMPOUND_STRING("¡Se ha creado una zona extraña en la que la defensa y defensa especial se intercambian!")),
    [STRINGID_TIDYINGUPCOMPLETE]                    = MOD_PICK(COMPOUND_STRING("Tidying up complete!"), COMPOUND_STRING("¡Limpieza completada!")),
    [STRINGID_PKMNTERASTALLIZEDINTO]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} terastallized into the {B_BUFF1} type!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se teracristalizó  en el tipo {B_BUFF1}!")), // Does not exist, meant to mimic form change strings
    [STRINGID_BOOSTERENERGYACTIVATES]               = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} used its {B_LAST_ITEM} to activate {B_SCR_ABILITY}!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} usó su {B_LAST_ITEM} para activar {B_SCR_ABILITY}!")),
    [STRINGID_FOGCREPTUP]                           = MOD_PICK(COMPOUND_STRING("Fog crept up as thick as soup!"), COMPOUND_STRING("¡Una niebla tan espesa como la sopa apareció!")),
    [STRINGID_FOGISDEEP]                            = MOD_PICK(COMPOUND_STRING("The fog is deep…"), COMPOUND_STRING("La niebla es densa…")),
    [STRINGID_FOGLIFTED]                            = MOD_PICK(COMPOUND_STRING("The fog lifted."), COMPOUND_STRING("La niebla se disipó.")),
    [STRINGID_PKMNMADESHELLGLEAM]                   = MOD_PICK(COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} made its shell gleam! It's distorting type matchups!"), COMPOUND_STRING("{B_DEF_NAME_WITH_PREFIX} hizo brillar su caparazón! ¡Está distorsionando las compatibilidades de tipos!")),
    [STRINGID_FICKLEBEAMDOUBLED]                    = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is going all out for this attack!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} va con todo con este ataque!")),
    [STRINGID_COMMANDERACTIVATES]                   = MOD_PICK(COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was swallowed by {B_BUFF1} and became {B_BUFF1}'s commander!"), COMPOUND_STRING("¡{B_SCR_NAME_WITH_PREFIX} fue tragado por Dondozo y se convirtió en el comandante!")),
    [STRINGID_POKEFLUTECATCHY]                      = MOD_PICK(COMPOUND_STRING("{B_PLAYER_NAME} played the {B_LAST_ITEM}.\pNow, that's a catchy tune!"), COMPOUND_STRING("¡{B_PLAYER_NAME} tocó la {B_LAST_ITEM}.\p¡Esa es una melodía pegadiza!")),
    [STRINGID_POKEFLUTE]                            = MOD_PICK(COMPOUND_STRING("{B_PLAYER_NAME} played the {B_LAST_ITEM}."), COMPOUND_STRING("¡{B_PLAYER_NAME} tocó la {B_LAST_ITEM}.")),
    [STRINGID_MONHEARINGFLUTEAWOKE]                 = MOD_PICK(COMPOUND_STRING("The Pokémon hearing the flute awoke!"), COMPOUND_STRING("¡El Pokémon que escuchó la flauta despertó!")),
    [STRINGID_SUNLIGHTISHARSH]                      = MOD_PICK(COMPOUND_STRING("The sunlight is harsh!"), COMPOUND_STRING("¡La luz del sol es intensa!")),
    [STRINGID_ITISHAILING]                          = MOD_PICK(COMPOUND_STRING("It's hailing!"), COMPOUND_STRING("¡Está granizando!")),
    [STRINGID_ITISSNOWING]                          = MOD_PICK(COMPOUND_STRING("It's snowing!"), COMPOUND_STRING("¡Está nevando!")),
    [STRINGID_ISCOVEREDWITHGRASS]                   = MOD_PICK(COMPOUND_STRING("The battlefield is covered with grass!"), COMPOUND_STRING("¡El campo de batalla está cubierto de hierba!")),
    [STRINGID_MISTSWIRLSAROUND]                     = MOD_PICK(COMPOUND_STRING("Mist swirls around the battlefield!"), COMPOUND_STRING("¡Una niebla gira alrededor del campo de batalla!")),
    [STRINGID_ELECTRICCURRENTISRUNNING]             = MOD_PICK(COMPOUND_STRING("An electric current is running across the battlefield!"), COMPOUND_STRING("¡Una corriente eléctrica recorre el campo de batalla!")),
    [STRINGID_SEEMSWEIRD]                           = MOD_PICK(COMPOUND_STRING("The battlefield seems weird!"), COMPOUND_STRING("¡El campo de batalla parece extraño!")),
    [STRINGID_WAGGLINGAFINGER]                      = MOD_PICK(COMPOUND_STRING("Waggling a finger let it use {B_CURRENT_MOVE}!"), COMPOUND_STRING("¡Moviendo un dedo usó {B_CURRENT_MOVE}!")),
    [STRINGID_BLOCKEDBYSLEEPCLAUSE]                 = MOD_PICK(COMPOUND_STRING("Sleep Clause kept {B_DEF_NAME_WITH_PREFIX2} awake!"), COMPOUND_STRING("¡La cláusula del sueño mantuvo despierto a {B_DEF_NAME_WITH_PREFIX}!")),
    [STRINGID_SUPEREFFECTIVETWOFOES]                = COMPOUND_STRING("It's super effective on {B_SCR_NAME_WITH_PREFIX2} and {B_SCR_PARTNER_NAME}!"),
    [STRINGID_NOTVERYEFFECTIVETWOFOES]              = COMPOUND_STRING("It's not very effective on {B_SCR_NAME_WITH_PREFIX2} and {B_SCR_PARTNER_NAME}."),
    [STRINGID_ITDOESNTAFFECTTWOFOES]                = COMPOUND_STRING("It doesn't affect {B_SCR_NAME_WITH_PREFIX2} and {B_SCR_PARTNER_NAME}…"),
    [STRINGID_SENDCAUGHTMONPARTYORBOX]              = MOD_PICK(COMPOUND_STRING("Add {B_DEF_NAME} to your party?"), COMPOUND_STRING("¿Quieres añadir a {B_DEF_NAME} al equipo?")),
    [STRINGID_PKMNSENTTOPCAFTERCATCH]               = gText_PkmnSentToPCAfterCatch,
    [STRINGID_PKMNDYNAMAXED]                        = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} grew huge into its Dynamax form!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} creció enormemente adoptando su forma Dinamax!")),
    [STRINGID_PKMNGIGANTAMAXED]                     = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} grew huge into its Gigantamax form!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} creció enormemente adoptando su forma Gigamax!")),
    [STRINGID_TIMETODYNAMAX]                        = MOD_PICK(COMPOUND_STRING("Time to Dynamax!"), COMPOUND_STRING("¡Es hora de Dinamaxizar!")),
    [STRINGID_TIMETOGIGANTAMAX]                     = MOD_PICK(COMPOUND_STRING("Time to Gigantamax!"), COMPOUND_STRING("¡Es hora de Gigamaxizar!")),
    [STRINGID_QUESTIONFORFEITBATTLE]                = MOD_PICK(COMPOUND_STRING("Would you like to give up on this battle and quit now? Quitting the battle is the same as losing the battle."), COMPOUND_STRING("¿Quieres rendirte y abandonar el combate ahora? Abandonar el combate cuenta como una derrota.")),
    [STRINGID_POWERCONSTRUCTPRESENCEOFMANY]         = MOD_PICK(COMPOUND_STRING("You sense the presence of many!"), COMPOUND_STRING("¡Sientes la presencia de muchos!")),
    [STRINGID_POWERCONSTRUCTTRANSFORM]              = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} transformed into its Complete Forme!"), COMPOUND_STRING("¡{B_ATK_NAME_WITH_PREFIX} se transformó en su Forma Completa!")),
    [STRINGID_ABILITYSHIELDPROTECTS]                = MOD_PICK(COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s Ability is protected by the effects of its {B_LAST_ITEM}!"), COMPOUND_STRING("¡La habilidad de {B_ATK_NAME_WITH_PREFIX} está protegida por los efectos de su {B_LAST_ITEM}!")),
    [STRINGID_MONTOOSCAREDTOMOVE]                   = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} is too scared to move!"),
    [STRINGID_GHOSTGETOUTGETOUT]                    = COMPOUND_STRING("GHOST: Get out…… Get out……"),
    [STRINGID_SILPHSCOPEUNVEILED]                   = COMPOUND_STRING("SILPH SCOPE unveiled the GHOST's\nidentity!"),
    [STRINGID_GHOSTWASMAROWAK]                      = COMPOUND_STRING("The GHOST was MAROWAK!\p"),
    [STRINGID_TRAINER1MON1COMEBACK]                 = COMPOUND_STRING("{B_TRAINER1_NAME}: {B_OPPONENT_MON1_NAME}, come back!"),
    [STRINGID_THREWROCK]                            = COMPOUND_STRING("{B_PLAYER_NAME} threw a ROCK\nat the {B_OPPONENT_MON1_NAME}!"),
    [STRINGID_THREWBAIT]                            = COMPOUND_STRING("{B_PLAYER_NAME} threw some BAIT\nat the {B_OPPONENT_MON1_NAME}!"),
    [STRINGID_PKMNANGRY]                            = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is angry!"),
    [STRINGID_PKMNEATING]                           = COMPOUND_STRING("{B_OPPONENT_MON1_NAME} is eating!"),
    [STRINGID_PKMNDISGUISEWASBUSTED]                = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s disguise was busted!"),
    [STRINGID_ZENMODETRIGGERED]                     = COMPOUND_STRING("{B_SCR_ABILITY} triggered!"),
    [STRINGID_ZENMODEENDED]                         = COMPOUND_STRING("{B_SCR_ABILITY} ended!"),
    [STRINGID_SCRCUREDPARALYSIS]                    = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was cured of paralysis!"),
    [STRINGID_SCRCUREDPOISON]                       = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} was cured of its poisoning!"),
    [STRINGID_SCRCUREDBURN]                         = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s burn was cured!"),
    [STRINGID_SCRCUREDSLEEP]                        = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} woke up!"),
    [STRINGID_SCRCUREDCONFUSION]                    = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX} snapped out of its confusion!"),
    [STRINGID_PARTYCUREDPARALYSIS]                  = COMPOUND_STRING("{B_BUFF1} was cured of paralysis!"),
    [STRINGID_PARTYCUREDPOISON]                     = COMPOUND_STRING("{B_BUFF1} was cured of its poisoning!"),
    [STRINGID_PARTYCUREDBURN]                       = COMPOUND_STRING("{B_BUFF1}'s burn was cured!"),
    [STRINGID_PARTYCUREDSLEEP]                      = COMPOUND_STRING("{B_BUFF1} woke up!"),
    [STRINGID_PARTYCUREDFREEZE]                     = COMPOUND_STRING("{B_BUFF1} thawed out!"),
    [STRINGID_PARTYCUREDFROSTBITE]                  = COMPOUND_STRING("{B_BUFF1}'s frostbite was cured!"),
    [STRINGID_PKMNATKNOTLOWERED]                    = COMPOUND_STRING("{B_SCR_NAME_WITH_PREFIX}'s Attack was not lowered!"),
    [STRINGID_VICTORYCATCH]                         = COMPOUND_STRING("{B_DEF_NAME} is weak!\nThrow a Poké Ball now!"),
    [STRINGID_CANTUSEMOVE]                          = COMPOUND_STRING("This move can't be used!\p"),
    [STRINGID_REFLECTWOREOFF]                       = COMPOUND_STRING("{B_DEF_TEAM1} side's Reflect wore off!"),
    [STRINGID_LIGHTSCREENWOREOFF]                   = COMPOUND_STRING("{B_DEF_TEAM1} side's Light Screen wore off!"),
    [STRINGID_AURORAVEILWOREOFF]                    = COMPOUND_STRING("{B_DEF_TEAM1} side's Aurora Veil wore off!"),
    [STRINGID_MOSTLYINEFFECTIVE]                    = COMPOUND_STRING("It's mostly ineffective…"),
    [STRINGID_EXTREMELYEFFECTIVE]                   = COMPOUND_STRING("It's extremely effective!"),
    [STRINGID_NOTVERYEFFECTIVEONDEF]                = COMPOUND_STRING("It's not very effective on {B_SCR_NAME_WITH_PREFIX2}."),
    [STRINGID_SUPEREFFECTIVEONDEF]                  = COMPOUND_STRING("It's super effective on {B_SCR_NAME_WITH_PREFIX2}!"),
    [STRINGID_MOSTLYINEFFECTIVEONDEF]               = COMPOUND_STRING("It's mostly ineffective on {B_SCR_NAME_WITH_PREFIX2}."),
    [STRINGID_EXTREMELYEFFECTIVEONDEF]              = COMPOUND_STRING("It's extremely effective on {B_SCR_NAME_WITH_PREFIX2}!"),
    [STRINGID_EXTREMELYEFFECTIVETWOFOES]            = COMPOUND_STRING("It's extremely effective on {B_SCR_NAME_WITH_PREFIX2} and {B_SCR_PARTNER_NAME}!"),
    [STRINGID_MOSTLYINEFFECTIVETWOFOES]             = COMPOUND_STRING("It's mostly ineffective on {B_SCR_NAME_WITH_PREFIX2} and {B_SCR_PARTNER_NAME}."),
    [STRINGID_CRITICALHITONDEF]                     = COMPOUND_STRING("A critical hit on {B_SCR_NAME_WITH_PREFIX2}!"),
    [STRINGID_S]                                    = COMPOUND_STRING("s"),
    [STRINGID_LOSTSOMEOFITSHP]                      = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} lost some of its HP!"),
    [STRINGID_BELCHCANTUSE]                         = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} hasn't eaten any held Berries, so it can't possibly belch!\p"),
};

const u16 gTrainerUsedItemStringIds[] =
{
    STRINGID_PLAYERUSEDITEM, STRINGID_TRAINER1USEDITEM
};

const u16 gNoEffectStringIds[] =
{
    [B_MSG_ONE_TARGET]          = STRINGID_ITDOESNTAFFECTSCR,
    [B_MSG_ONE_OF_TWO_TARGETS]  = STRINGID_ITDOESNTAFFECTSCR,
    [B_MSG_TWO_TARGETS]         = STRINGID_ITDOESNTAFFECTTWOFOES,
};

const u16 gExtremelyEffectiveStringIds[] =
{
    [B_MSG_ONE_TARGET]          = STRINGID_EXTREMELYEFFECTIVE,
    [B_MSG_ONE_OF_TWO_TARGETS]  = STRINGID_EXTREMELYEFFECTIVEONDEF,
    [B_MSG_TWO_TARGETS]         = STRINGID_EXTREMELYEFFECTIVETWOFOES,
};

const u16 gSuperEffectiveStringIds[] =
{
    [B_MSG_ONE_TARGET]          = STRINGID_SUPEREFFECTIVE,
    [B_MSG_ONE_OF_TWO_TARGETS]  = STRINGID_SUPEREFFECTIVEONDEF,
    [B_MSG_TWO_TARGETS]         = STRINGID_SUPEREFFECTIVETWOFOES,
};

const u16 gNotVeryEffectiveStringIds[] =
{
    [B_MSG_ONE_TARGET]          = STRINGID_NOTVERYEFFECTIVE,
    [B_MSG_ONE_OF_TWO_TARGETS]  = STRINGID_NOTVERYEFFECTIVEONDEF,
    [B_MSG_TWO_TARGETS]         = STRINGID_NOTVERYEFFECTIVETWOFOES,
};

const u16 gMostlyIneffectiveStringIds[] =
{
    [B_MSG_ONE_TARGET]          = STRINGID_MOSTLYINEFFECTIVE,
    [B_MSG_ONE_OF_TWO_TARGETS]  = STRINGID_MOSTLYINEFFECTIVEONDEF,
    [B_MSG_TWO_TARGETS]         = STRINGID_MOSTLYINEFFECTIVETWOFOES,
};

const u16 gZEffectStringIds[] =
{
    [B_MSG_Z_RESET_STATS] = STRINGID_ZMOVERESETSSTATS,
    [B_MSG_Z_ALL_STATS_UP]= STRINGID_ZMOVEALLSTATSUP,
    [B_MSG_Z_BOOST_CRITS] = STRINGID_ZMOVEZBOOSTCRIT,
    [B_MSG_Z_FOLLOW_ME]   = STRINGID_PKMNCENTERATTENTION,
    [B_MSG_Z_RECOVER_HP]  = STRINGID_ZMOVERESTOREHP,
    [B_MSG_Z_STAT_UP]     = STRINGID_ZMOVESTATUP,
    [B_MSG_Z_HP_TRAP]     = STRINGID_ZMOVEHPTRAP,
};

const u16 gMentalHerbCureStringIds[] =
{
    [B_MSG_MENTALHERBCURE_INFATUATION] = STRINGID_ATKGOTOVERINFATUATION,
    [B_MSG_MENTALHERBCURE_TORMENT]     = STRINGID_TORMENTEDNOMORE,
    [B_MSG_MENTALHERBCURE_DISABLE]     = STRINGID_PKMNMOVEDISABLEDNOMORE,
    [B_MSG_MENTALHERBCURE_HEALBLOCK]   = STRINGID_HEALBLOCKEDNOMORE,
    [B_MSG_MENTALHERBCURE_ENCORE]      = STRINGID_PKMNENCOREENDED,
    [B_MSG_MENTALHERBCURE_TAUNT]       = STRINGID_PKMNSHOOKOFFTHETAUNT,
};

const u16 gStartingStatusStringIds[B_MSG_STARTING_STATUS_COUNT] =
{
    [B_MSG_TERRAIN_SET_MISTY]    = STRINGID_TERRAINBECOMESMISTY,
    [B_MSG_TERRAIN_SET_ELECTRIC] = STRINGID_TERRAINBECOMESELECTRIC,
    [B_MSG_TERRAIN_SET_PSYCHIC]  = STRINGID_TERRAINBECOMESPSYCHIC,
    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_TERRAINBECOMESGRASSY,
    [B_MSG_SET_TRICK_ROOM]       = STRINGID_DIMENSIONSWERETWISTED,
    [B_MSG_SET_MAGIC_ROOM]       = STRINGID_BIZARREARENACREATED,
    [B_MSG_SET_WONDER_ROOM]      = STRINGID_BIZARREAREACREATED,
    [B_MSG_SET_TAILWIND]         = STRINGID_TAILWINDBLEW,
    [B_MSG_SET_RAINBOW]          = STRINGID_ARAINBOWAPPEAREDONSIDE,
    [B_MSG_SET_SEA_OF_FIRE]      = STRINGID_SEAOFFIREENVELOPEDSIDE,
    [B_MSG_SET_SWAMP]            = STRINGID_SWAMPENVELOPEDSIDE,
    [B_MSG_SET_SPIKES]           = STRINGID_SPIKESSCATTERED,
    [B_MSG_SET_POISON_SPIKES]    = STRINGID_POISONSPIKESSCATTERED,
    [B_MSG_SET_STICKY_WEB]       = STRINGID_STICKYWEBUSED,
    [B_MSG_SET_STEALTH_ROCK]     = STRINGID_POINTEDSTONESFLOAT,
    [B_MSG_SET_SHARP_STEEL]      = STRINGID_SHARPSTEELFLOATS,
};

const u16 gTerrainStringIds[B_MSG_TERRAIN_COUNT] =
{
    [B_MSG_TERRAIN_SET_MISTY] = STRINGID_TERRAINBECOMESMISTY,
    [B_MSG_TERRAIN_SET_ELECTRIC] = STRINGID_TERRAINBECOMESELECTRIC,
    [B_MSG_TERRAIN_SET_PSYCHIC] = STRINGID_TERRAINBECOMESPSYCHIC,
    [B_MSG_TERRAIN_SET_GRASSY] = STRINGID_TERRAINBECOMESGRASSY,
    [B_MSG_TERRAIN_END_MISTY] = STRINGID_MISTYTERRAINENDS,
    [B_MSG_TERRAIN_END_ELECTRIC] = STRINGID_ELECTRICTERRAINENDS,
    [B_MSG_TERRAIN_END_PSYCHIC] = STRINGID_PSYCHICTERRAINENDS,
    [B_MSG_TERRAIN_END_GRASSY] = STRINGID_GRASSYTERRAINENDS,
};

const u16 gTerrainPreventsStringIds[] =
{
    [B_MSG_TERRAINPREVENTS_MISTY]    = STRINGID_MISTYTERRAINPREVENTS,
    [B_MSG_TERRAINPREVENTS_ELECTRIC] = STRINGID_ELECTRICTERRAINPREVENTS,
    [B_MSG_TERRAINPREVENTS_PSYCHIC]  = STRINGID_PSYCHICTERRAINPREVENTS
};

const u16 gHealingWishStringIds[] =
{
    STRINGID_HEALINGWISHCAMETRUE,
    STRINGID_LUNARDANCECAMETRUE
};

const u16 gDmgHazardsStringIds[] =
{
    [B_MSG_PKMNHURTBYSPIKES]   = STRINGID_PKMNHURTBYSPIKES,
    [B_MSG_STEALTHROCKDMG]     = STRINGID_STEALTHROCKDMG,
    [B_MSG_SHARPSTEELDMG]      = STRINGID_SHARPSTEELDMG,
    [B_MSG_POINTEDSTONESFLOAT] = STRINGID_POINTEDSTONESFLOAT,
    [B_MSG_SPIKESSCATTERED]    = STRINGID_SPIKESSCATTERED,
    [B_MSG_SHARPSTEELFLOATS]   = STRINGID_SHARPSTEELFLOATS,
};

const u16 gSwitchInAbilityStringIds[] =
{
    [B_MSG_SWITCHIN_MOLDBREAKER] = STRINGID_MOLDBREAKERENTERS,
    [B_MSG_SWITCHIN_TERAVOLT] = STRINGID_TERAVOLTENTERS,
    [B_MSG_SWITCHIN_TURBOBLAZE] = STRINGID_TURBOBLAZEENTERS,
    [B_MSG_SWITCHIN_SLOWSTART] = STRINGID_SLOWSTARTENTERS,
    [B_MSG_SWITCHIN_UNNERVE] = STRINGID_UNNERVEENTERS,
    [B_MSG_SWITCHIN_ANTICIPATION] = STRINGID_ANTICIPATIONACTIVATES,
    [B_MSG_SWITCHIN_FOREWARN] = STRINGID_FOREWARNACTIVATES,
    [B_MSG_SWITCHIN_PRESSURE] = STRINGID_PRESSUREENTERS,
    [B_MSG_SWITCHIN_DARKAURA] = STRINGID_DARKAURAENTERS,
    [B_MSG_SWITCHIN_FAIRYAURA] = STRINGID_FAIRYAURAENTERS,
    [B_MSG_SWITCHIN_AURABREAK] = STRINGID_AURABREAKENTERS,
    [B_MSG_SWITCHIN_COMATOSE] = STRINGID_COMATOSEENTERS,
    [B_MSG_SWITCHIN_SCREENCLEANER] = STRINGID_SCREENCLEANERENTERS,
    [B_MSG_SWITCHIN_ASONE] = STRINGID_ASONEENTERS,
    [B_MSG_SWITCHIN_CURIOUS_MEDICINE] = STRINGID_CURIOUSMEDICINEENTERS,
    [B_MSG_SWITCHIN_PASTEL_VEIL] = STRINGID_PKMNHEALEDPOISON,
    [B_MSG_SWITCHIN_NEUTRALIZING_GAS] = STRINGID_NEUTRALIZINGGASENTERS,
};

const u16 gNoEscapeStringIds[] =
{
    [B_MSG_CANT_ESCAPE]          = STRINGID_CANTESCAPE,
    [B_MSG_DONT_LEAVE_BIRCH]     = STRINGID_DONTLEAVEBIRCH,
    [B_MSG_PREVENTS_ESCAPE]      = STRINGID_PREVENTSESCAPE,
    [B_MSG_CANT_ESCAPE_2]        = STRINGID_CANTESCAPE2,
    [B_MSG_ATTACKER_CANT_ESCAPE] = STRINGID_ATTACKERCANTESCAPE
};

const u16 gMoveWeatherChangeStringIds[] =
{
    [B_MSG_STARTED_RAIN]      = STRINGID_STARTEDTORAIN,
    [B_MSG_STARTED_DOWNPOUR]  = STRINGID_DOWNPOURSTARTED, // Unused
    [B_MSG_WEATHER_FAILED]    = STRINGID_BUTITFAILED,
    [B_MSG_STARTED_SANDSTORM] = STRINGID_SANDSTORMBREWED,
    [B_MSG_STARTED_SUNLIGHT]  = STRINGID_SUNLIGHTGOTBRIGHT,
    [B_MSG_STARTED_HAIL]      = STRINGID_STARTEDHAIL,
    [B_MSG_STARTED_SNOW]      = STRINGID_STARTEDSNOW,
    [B_MSG_STARTED_FOG]       = STRINGID_FOGCREPTUP, // Unused, can use for custom moves that set fog
};

const u16 gAbilityWeatherChangeStringId[] =
{
    [B_MSG_STARTED_DRIZZLE]        = STRINGID_STARTEDTORAIN,
    [B_MSG_STARTED_SAND_STREAM]    = STRINGID_SANDSTORMBREWED,
    [B_MSG_STARTED_DROUGHT]        = STRINGID_SUNLIGHTGOTBRIGHT,
    [B_MSG_STARTED_HAIL_WARNING]   = STRINGID_STARTEDHAIL,
    [B_MSG_STARTED_SNOW_WARNING]   = STRINGID_STARTEDSNOW,
    [B_MSG_STARTED_DESOLATE_LAND]  = STRINGID_EXTREMELYHARSHSUNLIGHT,
    [B_MSG_STARTED_PRIMORDIAL_SEA] = STRINGID_HEAVYRAIN,
    [B_MSG_STARTED_STRONG_WINDS]   = STRINGID_MYSTERIOUSAIRCURRENT,
};

const u16 gWeatherEndsStringIds[B_MSG_WEATHER_END_COUNT] =
{
    [B_MSG_WEATHER_END_RAIN]                       = STRINGID_RAINSTOPPED,
    [B_MSG_WEATHER_END_SUN]                        = STRINGID_SUNLIGHTFADED,
    [B_MSG_WEATHER_END_SANDSTORM]                  = STRINGID_SANDSTORMSUBSIDED,
    [B_MSG_WEATHER_END_HAIL]                       = STRINGID_HAILSTOPPED,
    [B_MSG_WEATHER_END_SNOW]                       = STRINGID_SNOWSTOPPED,
    [B_MSG_WEATHER_END_FOG]                        = STRINGID_FOGLIFTED,
    [B_MSG_WEATHER_END_EXTREMELY_HARSH_SUNLIGHT]   = STRINGID_EXTREMESUNLIGHTFADED,
    [B_MSG_WEATHER_END_HEAVY_RAIN]                 = STRINGID_HEAVYRAINLIFTED,
    [B_MSG_WEATHER_END_STRONG_WINDS]               = STRINGID_STRONGWINDSDISSIPATED,
};

const u16 gWeatherTurnStringIds[] =
{
    [B_MSG_WEATHER_TURN_RAIN]         = STRINGID_RAINCONTINUES,
    [B_MSG_WEATHER_TURN_DOWNPOUR]     = STRINGID_DOWNPOURCONTINUES,
    [B_MSG_WEATHER_TURN_SUN]          = STRINGID_SUNLIGHTSTRONG,
    [B_MSG_WEATHER_TURN_SANDSTORM]    = STRINGID_SANDSTORMRAGES,
    [B_MSG_WEATHER_TURN_HAIL]         = STRINGID_HAILCONTINUES,
    [B_MSG_WEATHER_TURN_SNOW]         = STRINGID_SNOWCONTINUES,
    [B_MSG_WEATHER_TURN_FOG]          = STRINGID_FOGISDEEP,
    [B_MSG_WEATHER_TURN_STRONG_WINDS] = STRINGID_MYSTERIOUSAIRCURRENTBLOWSON,
};

const u16 gSandStormHailDmgStringIds[] =
{
    [B_MSG_SANDSTORM] = STRINGID_PKMNBUFFETEDBYSANDSTORM,
    [B_MSG_HAIL]      = STRINGID_PKMNPELTEDBYHAIL
};

const u16 gBrokeProtectionStringIds[] =
{
    [B_MSG_FEINT]                 = STRINGID_FELLFORFEINT,
    [B_MSG_BROKE_THROUGH_PROTECT] = STRINGID_BROKETHROUGHPROTECTION,
};

const u16 gLeechSeedStringIds[] =
{
    [B_MSG_LEECH_SEED_DRAIN] = STRINGID_PKMNSAPPEDBYLEECHSEED,
    [B_MSG_LEECH_SEED_OOZE]  = STRINGID_ITSUCKEDLIQUIDOOZE,
};

const u16 gRestUsedStringIds[] =
{
    [B_MSG_REST]          = STRINGID_PKMNWENTTOSLEEP,
    [B_MSG_REST_STATUSED] = STRINGID_PKMNSLEPTHEALTHY
};

const u16 gUproarOverTurnStringIds[] =
{
    [B_MSG_UPROAR_CONTINUES] = STRINGID_PKMNMAKINGUPROAR,
    [B_MSG_UPROAR_ENDS]      = STRINGID_PKMNCALMEDDOWN
};

const u16 gWokeUpStringIds[] =
{
    [B_MSG_WOKE_UP]        = STRINGID_PKMNWOKEUP,
    [B_MSG_WOKE_UP_UPROAR] = STRINGID_PKMNWOKEUPINUPROAR
};

const u16 gUproarAwakeStringIds[] =
{
    [B_MSG_CANT_SLEEP_UPROAR]  = STRINGID_PKMNCANTSLEEPINUPROAR2,
    [B_MSG_UPROAR_KEPT_AWAKE]  = STRINGID_UPROARKEPTPKMNAWAKE,
};

const u16 gStatUpStringIds[] =
{
    [B_MSG_STAT_CHANGED]            = STRINGID_STATROSE,
    [B_MSG_STAT_WONT_CHANGE]        = STRINGID_STATSWONTINCREASE,
    [B_MSG_STAT_MAXED]              = STRINGID_STATWASMAXEDOUT,
    [B_MSG_STAT_CHANGE_EMPTY]       = STRINGID_EMPTYSTRING3,
    [B_MSG_STAT_CHANGED_ITEM]       = STRINGID_STATROSE,
    [B_MSG_STAT_CHANGED_BELLY_DRUM] = STRINGID_PKMNCUTHPMAXEDATTACK,
    [B_MSG_USED_DIRE_HIT]           = STRINGID_PKMNUSEDXTOGETPUMPED,
};

// Mostly redundant, combine with above in a future pr
const u16 gStatDownStringIds[] =
{
    [B_MSG_STAT_CHANGED]            = STRINGID_STATFELL,
    [B_MSG_STAT_WONT_CHANGE]        = STRINGID_STATSWONTDECREASE,
    [B_MSG_STAT_CHANGE_EMPTY]       = STRINGID_EMPTYSTRING3,
    [B_MSG_STAT_CHANGED_ITEM]       = STRINGID_STATFELL,
    [B_MSG_STAT_CHANGED_BELLY_DRUM] = STRINGID_PKMNCUTHPMAXEDATTACK, // Message for contrary is still printed
};

// Index copied from move's index in sTrappingMoves
const u16 gWrappedStringIds[NUM_TRAPPING_MOVES] =
{
    [B_MSG_WRAPPED_BIND]        = STRINGID_PKMNSQUEEZEDBYBIND,     // MOVE_BIND
    [B_MSG_WRAPPED_WRAP]        = STRINGID_PKMNWRAPPEDBY,          // MOVE_WRAP
    [B_MSG_WRAPPED_FIRE_SPIN]   = STRINGID_PKMNTRAPPEDINVORTEX,    // MOVE_FIRE_SPIN
    [B_MSG_WRAPPED_CLAMP]       = STRINGID_PKMNCLAMPED,            // MOVE_CLAMP
    [B_MSG_WRAPPED_WHIRLPOOL]   = STRINGID_PKMNTRAPPEDINVORTEX,    // MOVE_WHIRLPOOL
    [B_MSG_WRAPPED_SAND_TOMB]   = STRINGID_PKMNTRAPPEDBYSANDTOMB,  // MOVE_SAND_TOMB
    [B_MSG_WRAPPED_MAGMA_STORM] = STRINGID_TRAPPEDBYSWIRLINGMAGMA, // MOVE_MAGMA_STORM
    [B_MSG_WRAPPED_INFESTATION] = STRINGID_INFESTATION,            // MOVE_INFESTATION
    [B_MSG_WRAPPED_SNAP_TRAP]   = STRINGID_PKMNINSNAPTRAP,         // MOVE_SNAP_TRAP
    [B_MSG_WRAPPED_THUNDER_CAGE]= STRINGID_THUNDERCAGETRAPPED,     // MOVE_THUNDER_CAGE
};

const u16 gMistUsedStringIds[] =
{
    [B_MSG_SET_MIST]    = STRINGID_PKMNSHROUDEDINMIST,
    [B_MSG_MIST_FAILED] = STRINGID_BUTITFAILED
};

const u16 gFocusEnergyUsedStringIds[] =
{
    [B_MSG_GETTING_PUMPED]      = STRINGID_PKMNGETTINGPUMPED,
    [B_MSG_FOCUS_ENERGY_FAILED] = STRINGID_BUTITFAILED
};

const u16 gTransformUsedStringIds[] =
{
    [B_MSG_TRANSFORMED]      = STRINGID_PKMNTRANSFORMEDINTO,
    [B_MSG_TRANSFORM_FAILED] = STRINGID_BUTITFAILED
};

const u16 gGotPoisonedStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNWASPOISONED,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNPOISONEDBY
};

const u16 gGotParalyzedStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNWASPARALYZED,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNWASPARALYZEDBY
};

const u16 gFellAsleepStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNFELLASLEEP,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNMADESLEEP,
};

const u16 gGotBurnedStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNWASBURNED,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNBURNEDBY
};

const u16 gGotFrostbiteStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNGOTFROSTBITE,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNGOTFROSTBITE,
};

const u16 gFrostbiteHealedStringIds[] =
{
    [B_MSG_FROSTBITE_HEALED]         = STRINGID_PKMNFROSTBITEHEALED,
    [B_MSG_FROSTBITE_HEALED_BY_MOVE] = STRINGID_PKMNFROSTBITEHEALEDBY
};

const u16 gGotFrozenStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNWASFROZEN,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNFROZENBY
};

const u16 gGotDefrostedStringIds[] =
{
    [B_MSG_DEFROSTED]         = STRINGID_PKMNWASDEFROSTED,
    [B_MSG_DEFROSTED_BY_MOVE] = STRINGID_PKMNWASDEFROSTEDBY
};

const u16 gKOFailedStringIds[] =
{
    [B_MSG_KO_MISS]       = STRINGID_PKMNAVOIDEDATTACK,
    [B_MSG_KO_UNAFFECTED] = STRINGID_PKMNUNAFFECTED
};

const u16 gAttractUsedStringIds[] =
{
    [B_MSG_STATUSED]            = STRINGID_PKMNFELLINLOVE,
    [B_MSG_STATUSED_BY_ABILITY] = STRINGID_PKMNSXINFATUATEDY
};

const u16 gAbsorbDrainStringIds[] =
{
    [B_MSG_ABSORB]      = STRINGID_PKMNENERGYDRAINED,
    [B_MSG_ABSORB_OOZE] = STRINGID_ITSUCKEDLIQUIDOOZE
};

const u16 gPartyStatusHealStringIds[] =
{
    [B_MSG_BELL]                     = STRINGID_BELLCHIMED,
    [B_MSG_BELL_SOUNDPROOF_ATTACKER] = STRINGID_BELLCHIMED,
    [B_MSG_BELL_SOUNDPROOF_PARTNER]  = STRINGID_BELLCHIMED,
    [B_MSG_BELL_BOTH_SOUNDPROOF]     = STRINGID_BELLCHIMED,
    [B_MSG_SOOTHING_AROMA]           = STRINGID_SOOTHINGAROMA
};

const u16 gFutureMoveUsedStringIds[] =
{
    [B_MSG_FUTURE_SIGHT] = STRINGID_PKMNFORESAWATTACK,
    [B_MSG_DOOM_DESIRE]  = STRINGID_PKMNCHOSEXASDESTINY
};

const u16 gBallEscapeStringIds[] =
{
    [BALL_NO_SHAKES]     = STRINGID_PKMNBROKEFREE,
    [BALL_1_SHAKE]       = STRINGID_ITAPPEAREDCAUGHT,
    [BALL_2_SHAKES]      = STRINGID_AARGHALMOSTHADIT,
    [BALL_3_SHAKES_FAIL] = STRINGID_SHOOTSOCLOSE
};

// Overworld weathers that don't have an associated battle weather default to "It is raining."
const u16 gWeatherStartsStringIds[] =
{
    [WEATHER_NONE]               = STRINGID_ITISRAINING,
    [WEATHER_SUNNY_CLOUDS]       = STRINGID_ITISRAINING,
    [WEATHER_SUNNY]              = STRINGID_ITISRAINING,
    [WEATHER_RAIN]               = STRINGID_ITISRAINING,
    [WEATHER_SNOW]               = (B_OVERWORLD_SNOW >= GEN_9 ? STRINGID_ITISSNOWING : STRINGID_ITISHAILING),
    [WEATHER_RAIN_THUNDERSTORM]  = STRINGID_ITISRAINING,
    [WEATHER_FOG_HORIZONTAL]     = STRINGID_FOGISDEEP,
    [WEATHER_VOLCANIC_ASH]       = STRINGID_ITISRAINING,
    [WEATHER_SANDSTORM]          = STRINGID_SANDSTORMISRAGING,
    [WEATHER_FOG_DIAGONAL]       = STRINGID_FOGISDEEP,
    [WEATHER_UNDERWATER]         = STRINGID_ITISRAINING,
    [WEATHER_SHADE]              = STRINGID_ITISRAINING,
    [WEATHER_DROUGHT]            = STRINGID_SUNLIGHTISHARSH,
    [WEATHER_DOWNPOUR]           = STRINGID_ITISRAINING,
    [WEATHER_UNDERWATER_BUBBLES] = STRINGID_ITISRAINING,
    [WEATHER_ABNORMAL]           = STRINGID_ITISRAINING
};

const u16 gTerrainStartsStringIds[] =
{
    [B_MSG_TERRAIN_SET_MISTY]    = STRINGID_MISTSWIRLSAROUND,
    [B_MSG_TERRAIN_SET_ELECTRIC] = STRINGID_ELECTRICCURRENTISRUNNING,
    [B_MSG_TERRAIN_SET_PSYCHIC]  = STRINGID_SEEMSWEIRD,
    [B_MSG_TERRAIN_SET_GRASSY]   = STRINGID_ISCOVEREDWITHGRASS,
};

const u16 gPrimalWeatherBlocksStringIds[] =
{
    [B_MSG_PRIMAL_WEATHER_FIZZLED_BY_RAIN]      = STRINGID_MOVEFIZZLEDOUTINTHEHEAVYRAIN,
    [B_MSG_PRIMAL_WEATHER_EVAPORATED_IN_SUN]    = STRINGID_MOVEEVAPORATEDINTHEHARSHSUNLIGHT,
};

const u16 gInobedientStringIds[] =
{
    [B_MSG_LOAFING]            = STRINGID_PKMNLOAFING,
    [B_MSG_WONT_OBEY]          = STRINGID_PKMNWONTOBEY,
    [B_MSG_TURNED_AWAY]        = STRINGID_PKMNTURNEDAWAY,
    [B_MSG_PRETEND_NOT_NOTICE] = STRINGID_PKMNPRETENDNOTNOTICE,
    [B_MSG_INCAPABLE_OF_POWER] = STRINGID_PKMNINCAPABLEOFPOWER
};

const u16 gSafariReactionStringIds[NUM_SAFARI_REACTIONS] =
{
    [B_MSG_MON_WATCHING] = STRINGID_PKMNWATCHINGCAREFULLY,
    [B_MSG_MON_ANGRY]    = STRINGID_PKMNANGRY,
    [B_MSG_MON_EATING]   = STRINGID_PKMNEATING
};

const u16 gSafariGetNearStringIds[] =
{
    [B_MSG_CREPT_CLOSER]    = STRINGID_CREPTCLOSER,
    [B_MSG_CANT_GET_CLOSER] = STRINGID_CANTGETCLOSER
};

const u16 gSafariPokeblockResultStringIds[] =
{
    [B_MSG_MON_CURIOUS]    = STRINGID_PKMNCURIOUSABOUTX,
    [B_MSG_MON_ENTHRALLED] = STRINGID_PKMNENTHRALLEDBYX,
    [B_MSG_MON_IGNORED]    = STRINGID_PKMNIGNOREDX
};

const u16 CureStatusBerryEffectStringID[] =
{
    [B_MSG_CURED_PARALYSIS] = STRINGID_PKMNSITEMCUREDPARALYSIS,
    [B_MSG_CURED_POISON] = STRINGID_PKMNSITEMCUREDPOISON,
    [B_MSG_CURED_BURN] = STRINGID_PKMNSITEMHEALEDBURN,
    [B_MSG_CURED_FREEZE] = STRINGID_PKMNSITEMDEFROSTEDIT,
    [B_MSG_CURED_FROSTBITE] = STRINGID_PKMNSITEMHEALEDFROSTBITE,
    [B_MSG_CURED_SLEEP] = STRINGID_PKMNSITEMWOKEIT,
    [B_MSG_CURED_CONFUSION] = STRINGID_PKMNSITEMSNAPPEDOUT,
};

const u16 gItemSwapStringIds[] =
{
    [B_MSG_ITEM_SWAP_TAKEN] = STRINGID_PKMNOBTAINEDX,
    [B_MSG_ITEM_SWAP_GIVEN] = STRINGID_PKMNOBTAINEDX2,
    [B_MSG_ITEM_SWAP_BOTH]  = STRINGID_PKMNOBTAINEDXYOBTAINEDZ
};

const u16 gFlashFireStringIds[] =
{
    [B_MSG_FLASH_FIRE_BOOST]    = STRINGID_PKMNRAISEDFIREPOWERWITH,
    [B_MSG_FLASH_FIRE_NO_BOOST] = STRINGID_PKMNSXMADEITINEFFECTIVE
};

const u16 gCaughtMonStringIds[] =
{
    [B_MSG_SENT_SOMEONES_PC]   = STRINGID_PKMNTRANSFERREDSOMEONESPC,
    [B_MSG_SENT_LANETTES_PC]   = STRINGID_PKMNTRANSFERREDLANETTESPC,
    [B_MSG_SOMEONES_BOX_FULL]  = STRINGID_PKMNBOXSOMEONESPCFULL,
    [B_MSG_LANETTES_BOX_FULL]  = STRINGID_PKMNBOXLANETTESPCFULL,
    [B_MSG_SWAPPED_INTO_PARTY] = STRINGID_PKMNSENTTOPCAFTERCATCH,
};

const u16 gRoomsStringIds[] =
{
    STRINGID_PKMNTWISTEDDIMENSIONS, STRINGID_TRICKROOMENDS,
    STRINGID_SWAPSDEFANDSPDEFOFALLPOKEMON, STRINGID_WONDERROOMENDS,
    STRINGID_HELDITEMSLOSEEFFECTS, STRINGID_MAGICROOMENDS,
    STRINGID_EMPTYSTRING3
};

const u16 gStatusConditionsStringIds[] =
{
    STRINGID_PKMNWASPOISONED, STRINGID_PKMNBADLYPOISONED, STRINGID_PKMNWASBURNED, STRINGID_PKMNWASPARALYZED, STRINGID_PKMNFELLASLEEP, STRINGID_PKMNGOTFROSTBITE
};

const u16 gDamageNonTypesStartStringIds[] =
{
    [B_MSG_TRAPPED_WITH_VINES]  = STRINGID_TEAMTRAPPEDWITHVINES,
    [B_MSG_CAUGHT_IN_VORTEX]    = STRINGID_TEAMCAUGHTINVORTEX,
    [B_MSG_SURROUNDED_BY_FIRE]  = STRINGID_TEAMSURROUNDEDBYFIRE,
    [B_MSG_SURROUNDED_BY_ROCKS] = STRINGID_TEAMSURROUNDEDBYROCKS,
};

const u16 gDamageNonTypesDmgStringIds[] =
{
    [B_MSG_HURT_BY_VINES]        = STRINGID_PKMNHURTBYVINES,
    [B_MSG_HURT_BY_VORTEX]       = STRINGID_PKMNHURTBYVORTEX,
    [B_MSG_BURNING_UP]           = STRINGID_PKMNBURNINGUP,
    [B_MSG_HURT_BY_ROCKS_THROWN] = STRINGID_PKMNHURTBYROCKSTHROWN,
};

const u16 gRemoveHazardsStringIds[] =
{
    [HAZARDS_SPIKES] = STRINGID_SPIKESDISAPPEAREDFROMTEAM,
    [HAZARDS_STICKY_WEB] = STRINGID_STICKYWEBDISAPPEAREDFROMTEAM,
    [HAZARDS_TOXIC_SPIKES] = STRINGID_TOXICSPIKESDISAPPEAREDFROMTEAM,
    [HAZARDS_STEALTH_ROCK] = STRINGID_STEALTHROCKDISAPPEAREDFROMTEAM,
    [HAZARDS_STEELSURGE] = STRINGID_SHARPSTEELDISAPPEAREDFROMTEAM,
};

const u16 gZenModeStringIds[] =
{
    [B_MSG_ZEN_MODE_TRIGGERED] = STRINGID_ZENMODETRIGGERED,
    [B_MSG_ZEN_MODE_ENDED] = STRINGID_ZENMODEENDED
};

const u16 gCureStatusStringIds[] =
{
    [B_MSG_CURED_PARALYSIS] = STRINGID_SCRCUREDPARALYSIS,
    [B_MSG_CURED_POISON] = STRINGID_SCRCUREDPOISON,
    [B_MSG_CURED_BURN] = STRINGID_SCRCUREDBURN,
    [B_MSG_CURED_SLEEP] = STRINGID_SCRCUREDSLEEP,
    [B_MSG_CURED_FREEZE] = STRINGID_PKMNWASDEFROSTED,
    [B_MSG_CURED_FROSTBITE] = STRINGID_PKMNFROSTBITEHEALED,
    [B_MSG_CURED_CONFUSION] = STRINGID_SCRCUREDCONFUSION,
    [B_MSG_CURED_INFATUATION] = STRINGID_PKMNGOTOVERITSINFATUATION,
    [B_MSG_CURED_TAUNT] = STRINGID_PKMNSHOOKOFFTHETAUNT,
};

const u16 gPartyCureStatusStringIds[] =
{
    [B_MSG_CURED_PARALYSIS] = STRINGID_PARTYCUREDPARALYSIS,
    [B_MSG_CURED_POISON] = STRINGID_PARTYCUREDPOISON,
    [B_MSG_CURED_BURN] = STRINGID_PARTYCUREDBURN,
    [B_MSG_CURED_SLEEP] = STRINGID_PARTYCUREDSLEEP,
    [B_MSG_CURED_FREEZE] = STRINGID_PARTYCUREDFREEZE,
    [B_MSG_CURED_FROSTBITE] = STRINGID_PARTYCUREDFROSTBITE,
    [B_MSG_CURED_CONFUSION] = STRINGID_SCRCUREDCONFUSION,
    [B_MSG_CURED_INFATUATION] = STRINGID_PKMNGOTOVERITSINFATUATION,
    [B_MSG_CURED_TAUNT] = STRINGID_PKMNSHOOKOFFTHETAUNT,
};

const u16 gHurtByStringIds[] =
{
    [B_MSG_HURT] = STRINGID_PKMNWASHURT,
    [B_MSG_HURT_BY_ITEM] = STRINGID_PKMNHURTSWITH,
};

const u16 gBreakScreensStringIds[] =
{
    [B_MSG_BREAK_REFLECT] = STRINGID_REFLECTWOREOFF,
    [B_MSG_BREAK_LIGHT_SCREEN] = STRINGID_LIGHTSCREENWOREOFF,
    [B_MSG_BREAK_AURORA_VEIL] = STRINGID_AURORAVEILWOREOFF,
};

const u8 gText_PkmnIsEvolving[] = _("What?\n{STR_VAR_1} is evolving!");
const u8 gText_CongratsPkmnEvolved[] = _("Congratulations! Your {STR_VAR_1}\nevolved into {STR_VAR_2}!{WAIT_SE}\p");
const u8 gText_PkmnStoppedEvolving[] = _("Huh? {STR_VAR_1}\nstopped evolving!\p");
const u8 gText_EllipsisQuestionMark[] = _("……?\p");
const u8 gText_WhatWillPkmnDo[] = _("What will\n{B_BUFF1} do?");
const u8 gText_WhatWillPkmnDo2[] = _("What will\n{B_PLAYER_NAME} do?");
const u8 gText_WhatWillWallyDo[] = _("What will\nWALLY do?");
const u8 gText_LinkStandby[] = _("{PAUSE 16}Link standby…");
const u8 gText_BattleMenu[] = _("Battle{CLEAR_TO 56}Bag\nPokémon{CLEAR_TO 56}Run");
const u8 gText_SafariZoneMenu[] = _("Ball{CLEAR_TO 56}{POKEBLOCK}\nGo Near{CLEAR_TO 56}Run");
const u8 gText_SafariZoneMenuFrlg[] = _("{PALETTE 5}{COLOR_HIGHLIGHT_SHADOW 13 14 15}BALL{CLEAR_TO 56}BAIT\nROCK{CLEAR_TO 56}RUN");
const u8 gText_MoveInterfacePP[] = _("PP ");
const u8 gText_MoveInterfaceType[] = _("TYPE/");
const u8 gText_MoveInterfacePPType[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}PP\nTYPE/");
const u8 gText_MoveInterfaceDynamicColors[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}");
const u8 gText_WhichMoveToForget4[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}Which move should\nbe forgotten?");
const u8 gText_BattleCatchOrNot[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}Catch\nDon't catch");
const u8 gText_BattleYesNoChoice[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}Yes\nNo");
const u8 gText_BattleSwitchWhich[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}Switch\nwhich?");
const u8 gText_BattleSwitchWhich2[] = _("{PALETTE 5}{BACKGROUND DYNAMIC_COLOR5}{TEXT_COLORS DYNAMIC_COLOR4 DYNAMIC_COLOR6 DYNAMIC_COLOR5}");
const u8 gText_BattleSwitchWhich3[] = _("{UP_ARROW}");
const u8 gText_BattleSwitchWhich4[] = _("{ESCAPE 4}");
const u8 gText_BattleSwitchWhich5[] = _("-");
const u8 gText_SafariBalls[] = _("Safari Balls");
const u8 gText_SafariBallLeft[] = _("Left: $");
const u8 gText_Sleep[] = _("sleep");
const u8 gText_Poison[] = _("poison");
const u8 gText_Burn[] = _("burn");
const u8 gText_Paralysis[] = _("paralysis");
const u8 gText_Ice[] = _("ice");
const u8 gText_Confusion[] = _("confusion");
const u8 gText_Love[] = _("love");
const u8 gText_SpaceAndSpace[] = _(" and ");
const u8 gText_CommaSpace[] = _(", ");
const u8 gText_Space2[] = _(" ");
const u8 gText_LineBreak[] = _("\l");
const u8 gText_NewLine[] = _("\n");
const u8 gText_Are[] = _("are");
const u8 gText_Are2[] = _("are");
const u8 gText_BadEgg[] = _("Bad Egg");
const u8 gText_BattleWallyName[] = _("WALLY");
const u8 gText_Win[] = _("{BACKGROUND TRANSPARENT}{ACCENT TRANSPARENT}Win");
const u8 gText_Loss[] = _("{BACKGROUND TRANSPARENT}{ACCENT TRANSPARENT}Loss");
const u8 gText_Draw[] = _("{BACKGROUND TRANSPARENT}{ACCENT TRANSPARENT}Draw");
static const u8 sText_SpaceIs[] = _(" is");
static const u8 sText_ApostropheS[] = _("'s");
const u8 gText_BattleTourney[] = _("BATTLE TOURNEY");

const u8 *const gRoundsStringTable[DOME_ROUNDS_COUNT] =
{
    [DOME_ROUND1]    = COMPOUND_STRING("Round 1"),
    [DOME_ROUND2]    = COMPOUND_STRING("Round 2"),
    [DOME_SEMIFINAL] = COMPOUND_STRING("Semifinal"),
    [DOME_FINAL]     = COMPOUND_STRING("Final"),
};

const u8 gText_TheGreatNewHope[] = _("The great new hope!\p");
const u8 gText_WillChampionshipDreamComeTrue[] = _("Will the championship dream come true?!\p");
const u8 gText_AFormerChampion[] = _("A former champion!\p");
const u8 gText_ThePreviousChampion[] = _("The previous champion!\p");
const u8 gText_TheUnbeatenChampion[] = _("The unbeaten champion!\p");
const u8 gText_PlayerMon1Name[] = _("{B_PLAYER_MON1_NAME}");
const u8 gText_Vs[] = _("VS");
const u8 gText_OpponentMon1Name[] = _("{B_OPPONENT_MON1_NAME}");
const u8 gText_Mind[] = _("Mind");
const u8 gText_Skill[] = _("Skill");
const u8 gText_Body[] = _("Body");
const u8 gText_Judgment[] = _("{B_BUFF1}{CLEAR 13}Judgment{CLEAR 13}{B_BUFF2}");
static const u8 sText_TwoTrainersSentPkmn[] = _("{B_TRAINER1_NAME_WITH_CLASS} sent out {B_OPPONENT_MON1_NAME}!\p{B_TRAINER2_NAME_WITH_CLASS} sent out {B_OPPONENT_MON2_NAME}!");
static const u8 sText_Trainer2SentOutPkmn[] = _("{B_TRAINER2_NAME_WITH_CLASS} sent out {B_BUFF1}!");
static const u8 sText_TwoTrainersWantToBattle[] = _("You are challenged by {B_TRAINER1_NAME_WITH_CLASS} and {B_TRAINER2_NAME_WITH_CLASS}!\p");
static const u8 sText_InGamePartnerSentOutZGoN[] = _("{B_PARTNER_NAME_WITH_CLASS} sent out {B_PLAYER_MON2_NAME}! Go, {B_PLAYER_MON1_NAME}!");
static const u8 sText_InGamePartnerSentOutNGoZ[] = _("{B_PARTNER_NAME_WITH_CLASS} sent out {B_PLAYER_MON1_NAME}! Go, {B_PLAYER_MON2_NAME}!");
static const u8 sText_InGamePartnerSentOutPkmn1[] = _("{B_PARTNER_NAME_WITH_CLASS} sent out {B_PLAYER_MON1_NAME}!");
static const u8 sText_InGamePartnerSentOutPkmn2[] = _("{B_PARTNER_NAME_WITH_CLASS} sent out {B_PLAYER_MON2_NAME}!");
static const u8 sText_InGamePartnerWithdrewPkmn1[] = _("{B_PARTNER_NAME_WITH_CLASS} withdrew {B_PLAYER_MON1_NAME}!");
static const u8 sText_InGamePartnerWithdrewPkmn2[] = _("{B_PARTNER_NAME_WITH_CLASS} withdrew {B_PLAYER_MON2_NAME}!");

const u16 gBattlePalaceFlavorTextTable[] =
{
    [B_MSG_GLINT_IN_EYE]   = STRINGID_GLINTAPPEARSINEYE,
    [B_MSG_GETTING_IN_POS] = STRINGID_PKMNGETTINGINTOPOSITION,
    [B_MSG_GROWL_DEEPLY]   = STRINGID_PKMNBEGANGROWLINGDEEPLY,
    [B_MSG_EAGER_FOR_MORE] = STRINGID_PKMNEAGERFORMORE,
};

const u8 *const gRefereeStringsTable[] =
{
    [B_MSG_REF_NOTHING_IS_DECIDED] = COMPOUND_STRING("REFEREE: If nothing is decided in 3 turns, we will go to judging!"),
    [B_MSG_REF_THATS_IT]           = COMPOUND_STRING("REFEREE: That's it! We will now go to judging to determine the winner!"),
    [B_MSG_REF_JUDGE_MIND]         = COMPOUND_STRING("REFEREE: Judging category 1, Mind! The POKéMON showing the most guts!\p"),
    [B_MSG_REF_JUDGE_SKILL]        = COMPOUND_STRING("REFEREE: Judging category 2, Skill! The POKéMON using moves the best!\p"),
    [B_MSG_REF_JUDGE_BODY]         = COMPOUND_STRING("REFEREE: Judging category 3, Body! The POKéMON with the most vitality!\p"),
    [B_MSG_REF_PLAYER_WON]         = COMPOUND_STRING("REFEREE: Judgment: {B_BUFF1} to {B_BUFF2}! The winner is {B_PLAYER_NAME}'s {B_PLAYER_MON1_NAME}!\p"),
    [B_MSG_REF_OPPONENT_WON]       = COMPOUND_STRING("REFEREE: Judgment: {B_BUFF1} to {B_BUFF2}! The winner is {B_TRAINER1_NAME}'s {B_OPPONENT_MON1_NAME}!\p"),
    [B_MSG_REF_DRAW]               = COMPOUND_STRING("REFEREE: Judgment: 3 to 3! We have a draw!\p"),
    [B_MSG_REF_COMMENCE_BATTLE]    = COMPOUND_STRING("REFEREE: {B_PLAYER_MON1_NAME} VS {B_OPPONENT_MON1_NAME}! Commence battling!"),
};

static const u8 sText_Trainer1Fled[] = _( "{PLAY_SE SE_FLEE}{B_TRAINER1_NAME_WITH_CLASS} fled!");
static const u8 sText_PlayerLostAgainstTrainer1[] = _("You lost to {B_TRAINER1_NAME_WITH_CLASS}!");
static const u8 sText_PlayerBattledToDrawTrainer1[] = _("You battled to a draw against {B_TRAINER1_NAME_WITH_CLASS}!");
const u8 gText_RecordBattleToPass[] = _("Would you like to record your battle\non your Frontier Pass?");
const u8 gText_BattleRecordedOnPass[] = _("{B_PLAYER_NAME}'s battle result was recorded\non the Frontier Pass.");
static const u8 sText_LinkTrainerWantsToBattlePause[] = _("You are challenged by {B_LINK_OPPONENT1_NAME}!\p");
static const u8 sText_TwoLinkTrainersWantToBattlePause[] = _("You are challenged by {B_LINK_OPPONENT1_NAME} and {B_LINK_OPPONENT2_NAME}!\p");
static const u8 sText_Your1[] = _("Your");
static const u8 sText_Opposing1[] = _("The opposing");
static const u8 sText_Your2[] = _("your");
static const u8 sText_Opposing2[] = _("the opposing");
static const u8 sText_EmptyStatus[] = _("$$$$$$$");

static const struct BattleWindowText sTextOnWindowsInfo_Normal[] =
{
    [B_WIN_MSG] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 1,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_PROMPT] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_MENU] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_1] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_2] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_3] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_4] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 13 : 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 15 : 11,
    },
    [B_WIN_DUMMY] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP_REMAINING] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 2,
        .y = 1,
        .speed = 0,
        .color.foreground = 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 11,
    },
    [B_WIN_MOVE_TYPE] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_SWITCH_PROMPT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_YESNO] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BOX] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BANNER] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = 32,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 2,
    },
    [B_WIN_VS_PLAYER] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_OPPONENT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_1] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_2] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_3] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_4] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_OUTCOME_DRAW] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_VS_OUTCOME_LEFT] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_VS_OUTCOME_RIGHT] = {
        .fillValue = PIXEL_FILL(0x0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_MOVE_DESCRIPTION] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .letterSpacing = 0,
        .lineSpacing = 0,
        .speed = 0,
        .color.foreground = TEXT_DYNAMIC_COLOR_4,
        .color.background = TEXT_DYNAMIC_COLOR_5,
        .color.accent = TEXT_DYNAMIC_COLOR_5,
        .color.shadow = TEXT_DYNAMIC_COLOR_6,
    },
    [B_CATCH_OR_NOT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
};

static const struct BattleWindowText sTextOnWindowsInfo_KantoTutorial[] =
{
    [B_WIN_MSG] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 1,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_PROMPT] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_MENU] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_1] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_2] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_3] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_4] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 13 : 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 15 : 11,
    },
    [B_WIN_DUMMY] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP_REMAINING] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 2,
        .y = 1,
        .speed = 0,
        .color.foreground = 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 11,
    },
    [B_WIN_MOVE_TYPE] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_SWITCH_PROMPT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_YESNO] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BOX] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BANNER] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = 32,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 2,
    },
    [B_WIN_VS_PLAYER] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_OPPONENT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_1] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_2] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_3] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_MULTI_PLAYER_4] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_VS_OUTCOME_DRAW] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_VS_OUTCOME_LEFT] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_VS_OUTCOME_RIGHT] = {
        .fillValue = PIXEL_FILL(0x0),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 6,
    },
    [B_WIN_MOVE_DESCRIPTION] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .letterSpacing = 0,
        .lineSpacing = 0,
        .speed = 0,
        .color.foreground = TEXT_DYNAMIC_COLOR_4,
        .color.background = TEXT_DYNAMIC_COLOR_5,
        .color.accent = TEXT_DYNAMIC_COLOR_5,
        .color.shadow = TEXT_DYNAMIC_COLOR_6,
    },
    [B_WIN_OAK_OLD_MAN] = {
        .fillValue = PIXEL_FILL(0x1),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .letterSpacing = 0,
        .lineSpacing = 1,
        .speed = 1,
        .fgColor = 2,
        .bgColor = 1,
        .shadowColor = 3,
    },
};

static const struct BattleWindowText sTextOnWindowsInfo_Arena[] =
{
    [B_WIN_MSG] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 1,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_PROMPT] = {
        .fillValue = PIXEL_FILL(0xF),
        .fontId = FONT_NORMAL,
        .x = 1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.background = 15,
        .color.accent = 15,
        .color.shadow = 6,
    },
    [B_WIN_ACTION_MENU] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_1] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_2] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_3] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_MOVE_NAME_4] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 13 : 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = B_SHOW_EFFECTIVENESS != SHOW_EFFECTIVENESS_NEVER ? 15 : 11,
    },
    [B_WIN_DUMMY] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_PP_REMAINING] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 2,
        .y = 1,
        .speed = 0,
        .color.foreground = 12,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 11,
    },
    [B_WIN_MOVE_TYPE] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_SWITCH_PROMPT] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_YESNO] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BOX] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [B_WIN_LEVEL_UP_BANNER] = {
        .fillValue = PIXEL_FILL(0),
        .fontId = FONT_NORMAL,
        .x = 32,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.shadow = 2,
    },
    [ARENA_WIN_PLAYER_NAME] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 1,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_VS] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_OPPONENT_NAME] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_MIND] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_SKILL] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_BODY] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_JUDGMENT_TITLE] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NORMAL,
        .x = -1,
        .y = 1,
        .speed = 0,
        .color.foreground = 13,
        .color.background = 14,
        .color.accent = 14,
        .color.shadow = 15,
    },
    [ARENA_WIN_JUDGMENT_TEXT] = {
        .fillValue = PIXEL_FILL(0x1),
        .fontId = FONT_NORMAL,
        .x = 0,
        .y = 1,
        .speed = 1,
        .color.foreground = 2,
        .color.background = 1,
        .color.accent = 1,
        .color.shadow = 3,
    },
    [B_WIN_MOVE_DESCRIPTION] = {
        .fillValue = PIXEL_FILL(0xE),
        .fontId = FONT_NARROW,
        .x = 0,
        .y = 1,
        .letterSpacing = 0,
        .lineSpacing = 0,
        .speed = 0,
        .color.foreground = TEXT_DYNAMIC_COLOR_4,
        .color.background = TEXT_DYNAMIC_COLOR_5,
        .color.accent = TEXT_DYNAMIC_COLOR_5,
        .color.shadow = TEXT_DYNAMIC_COLOR_6,
    },
};

static const struct BattleWindowText *const sBattleTextOnWindowsInfo[] =
{
    [B_WIN_TYPE_NORMAL] = sTextOnWindowsInfo_Normal,
    [B_WIN_TYPE_ARENA]  = sTextOnWindowsInfo_Arena,
    [B_WIN_TYPE_KANTO_TUTORIAL] = sTextOnWindowsInfo_KantoTutorial,
};

static const u8 sRecordedBattleTextSpeeds[] = {8, 4, 1, 0};

void BufferStringBattle(enum StringID stringID, enum BattlerId battler)
{
    s32 i;
    const u8 *stringPtr = NULL;

    gBattleMsgDataPtr = (struct BattleMsgData *)(&gBattleResources->bufferA[battler][4]);
    gLastUsedItem = gBattleMsgDataPtr->lastItem;
    gLastUsedAbility = gBattleMsgDataPtr->lastAbility;
    gBattleScripting.battler = gBattleMsgDataPtr->scrActive;
    gBattleStruct->scriptPartyIdx = gBattleMsgDataPtr->bakScriptPartyIdx;
    gBattleStruct->hpScale = gBattleMsgDataPtr->hpScale;
    gPotentialItemEffectBattler = gBattleMsgDataPtr->itemEffectBattler;
    gBattleStruct->stringMoveType = gBattleMsgDataPtr->moveType;

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        sBattlerAbilities[i] = gBattleMsgDataPtr->abilities[i];
    }
    for (i = 0; i < TEXT_BUFF_ARRAY_COUNT; i++)
    {
        gBattleTextBuff1[i] = gBattleMsgDataPtr->textBuffs[0][i];
        gBattleTextBuff2[i] = gBattleMsgDataPtr->textBuffs[1][i];
        gBattleTextBuff3[i] = gBattleMsgDataPtr->textBuffs[2][i];
    }

    switch (stringID)
    {
    case STRINGID_INTROMSG: // first battle msg
        if (IsTrainerBattle())
        {
            if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
            {
                if (IsTowerLinkMulti())
                {
                    stringPtr = sText_TwoTrainersWantToBattle;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
                {
                    stringPtr = sText_TwoLinkTrainersWantToBattle;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_MULTI))
                {
                    if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED))
                    {
                        if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
                            stringPtr = sText_LinkTrainerWantsToBattle;
                        else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
                            stringPtr = sText_TwoTrainersWantToBattle;
                        else if (!HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
                            stringPtr = sText_LinkTrainerWantsToBattlePause;
                        else
                            stringPtr = sText_TwoLinkTrainersWantToBattlePause;
                    }
                    else
                    {
                        stringPtr = sText_TwoLinkTrainersWantToBattle;
                    }
                }
                else
                {
                    if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_UNION_ROOM)
                        stringPtr = sText_Trainer1WantsToBattle;
                    else if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED))
                        stringPtr = sText_LinkTrainerWantsToBattlePause;
                    else
                        stringPtr = sText_LinkTrainerWantsToBattle;
                }
            }
            else
            {
                if (IsMultiVsOneOpponentBattle())
                    stringPtr = sText_Trainer1WantsToBattle;
                else if (HasAnyBattleFlags(BATTLE_TYPE_MULTI | BATTLE_TYPE_INGAME_PARTNER))
                    stringPtr = sText_TwoTrainersWantToBattle;
                else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS))
                    stringPtr = sText_TwoTrainersWantToBattle;
                else
                    stringPtr = sText_Trainer1WantsToBattle;
            }
        }
        else
        {
            if (IsGhostBattleWithoutScope())
                stringPtr = sText_GhostAppearedCantId;
            else if (HasAnyBattleFlags(BATTLE_TYPE_GHOST))
                stringPtr = sText_TheGhostAppeared;
            else if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))
                stringPtr = sText_LegendaryPkmnAppeared;
            else if (IsDoubleBattle() && IsMonValidAndAliveForBattle(GetBattlerMon(GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT))))
                stringPtr = sText_TwoWildPkmnAppeared;
            else if (HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL))
                stringPtr = sText_WildPkmnAppearedPause;
            else
                stringPtr = sText_WildPkmnAppeared;
        }
        break;
    case STRINGID_INTROSENDOUT: // poke first send-out
        if (IsOnPlayerSide(battler))
        {
            if (IsDoubleBattle() && IsMonValidAndAliveForBattle(GetBattlerMon(GetPartnerBattler(battler))))
            {
                if (HasAnyBattleFlags(BATTLE_TYPE_MULTI) && (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK) || HasAnyBattleFlags(BATTLE_TYPE_LINK)))
                {
                    if (BattlerIsPlayer(battler))
                        stringPtr = sText_LinkPartnerSentOutPkmn2GoPkmn; // Player is on left
                    else
                        stringPtr = sText_LinkPartnerSentOutPkmn1GoPkmn; // Link Partner on left
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER))
                {
                    if (BattlerIsPlayer(battler) && (battler & BIT_FLANK) == B_FLANK_LEFT)
                        stringPtr = sText_InGamePartnerSentOutZGoN; // Player is on left
                    else
                        stringPtr = sText_InGamePartnerSentOutNGoZ; // Partner on left
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_RAID))
                {
                    stringPtr = sText_BeCarefulPkmn;
                }
                else
                {
                    stringPtr = sText_GoTwoPkmn;
                }
            }
            else
            {
                stringPtr = sText_GoPkmn;
            }
        }
        else
        {
            if (IsDoubleBattle() && IsMonValidAndAliveForBattle(GetBattlerMon(GetPartnerBattler(battler))))
            {
                if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK) && IsMultiVsOneOpponentBattle())
                    stringPtr = sText_LinkTrainerSentOutTwoPkmn;
                else if (IsMultiVsOneOpponentBattle())
                    stringPtr = sText_Trainer1SentOutTwoPkmn;
                else if (HasAllBattleFlags(BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_TWO_OPPONENTS) || HasAllBattleFlags(BATTLE_TYPE_MULTI | BATTLE_TYPE_RECORDED_LINK) || HasAnyBattleFlags(BATTLE_TYPE_LINK))
                    stringPtr = sText_TwoLinkTrainersIntroSendOutPkmn;
                else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS) || IsTowerLinkMulti())
                    stringPtr = sText_TwoTrainersSentPkmn;
                else if (BattlerIsLink(battler) || (BattlerIsRecorded(battler) && BattlerIsOpponent(battler))) // Link Opponent doubles and test opponent
                    stringPtr = sText_LinkTrainerSentOutTwoPkmn;
                else
                    stringPtr = sText_Trainer1SentOutTwoPkmn;
            }
            else if (BattlerIsLink(battler) || (BattlerIsRecorded(battler) && BattlerIsOpponent(battler)))
            {
                if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_UNION_ROOM)
                    stringPtr = sText_Trainer1SentOutPkmn;
                else
                    stringPtr = sText_LinkTrainerIntroSendOutPkmn;
            }
            else
            {
                stringPtr = sText_Trainer1SentOutPkmn;
            }
        }
        break;
    case STRINGID_RETURNMON: // sending poke to ball msg
        if ((GetBattlerPosition(battler) & BIT_FLANK) == B_FLANK_LEFT) // battler 0 and 1
        {
            if (BattlerIsPlayer(battler) || BattlerIsWally(battler)) // Player
            {
                if (*(&gBattleStruct->hpScale) == 0)
                    stringPtr = sText_PkmnThatsEnough;
                else if (*(&gBattleStruct->hpScale) == 1 || IsDoubleBattle())
                    stringPtr = sText_PkmnComeBack;
                else if (*(&gBattleStruct->hpScale) == 2)
                    stringPtr = sText_PkmnOkComeBack;
                else
                    stringPtr = sText_PkmnGoodComeBack;
            }
            else if (BattlerIsPartner(battler)) // Link or Ingame Partner
            {
                if (BattlerIsLink(battler) || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
                    stringPtr = sText_LinkPartnerWithdrewPkmn1;
                else
                    stringPtr = sText_InGamePartnerWithdrewPkmn1;
            }
            else if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_LINK_OPPONENT
             || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK)) // Link Opponent A and test opponent
            {
                stringPtr = sText_LinkTrainer1WithdrewPkmn;
            }
            else // Opponent A
            {
                stringPtr = sText_Trainer1WithdrewPkmn;
            }
        }
        else // battler 2 and 3
        {
            if (BattlerIsPlayer(battler)) // Player
            {
                if (*(&gBattleStruct->hpScale) == 0)
                    stringPtr = sText_PkmnThatsEnough;
                else if (*(&gBattleStruct->hpScale) == 1 || IsDoubleBattle())
                    stringPtr = sText_PkmnComeBack;
                else if (*(&gBattleStruct->hpScale) == 2)
                    stringPtr = sText_PkmnOkComeBack;
                else
                    stringPtr = sText_PkmnGoodComeBack;
            }
            else if (BattlerIsPartner(battler)) // Link or Ingame Partner
            {
                if (BattlerIsLink(battler) || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
                    stringPtr = sText_LinkPartnerWithdrewPkmn2;
                else
                    stringPtr = sText_InGamePartnerWithdrewPkmn2;
            }
            else if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_LINK_OPPONENT
             || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK)) // Link Opponent B and test opponent
            {
                if (BattleSideHasTwoTrainers(B_SIDE_OPPONENT))
                    stringPtr = sText_LinkTrainer2WithdrewPkmn;
                else
                    stringPtr = sText_LinkTrainer1WithdrewPkmn;
            }
            else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS)) // Opponent B
            {
                stringPtr = sText_Trainer2WithdrewPkmn;
            }
            else // Opponent A
            {
                stringPtr = sText_Trainer1WithdrewPkmn;
            }
        }
        break;
    case STRINGID_SWITCHINMON: // switch-in msg
        if ((GetBattlerPosition(gBattleScripting.battler) & BIT_FLANK) == B_FLANK_LEFT) // battler 0 and 1
        {
            if (BattlerIsPlayer(gBattleScripting.battler)) // Player
            {
                if (*(&gBattleStruct->hpScale) == 0)
                    stringPtr = sText_GoPkmn2;
                else if (*(&gBattleStruct->hpScale) == 1 || IsDoubleBattle())
                    stringPtr = sText_DoItPkmn;
                else if (*(&gBattleStruct->hpScale) == 2)
                    stringPtr = sText_GoForItPkmn;
                else
                    stringPtr = sText_YourFoesWeakGetEmPkmn;
            }
            else if (BattlerIsPartner(gBattleScripting.battler)) // Link or Ingame Partner
            {
                if (BattlerIsLink(gBattleScripting.battler) || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
                    stringPtr = sText_LinkPartnerSentOutPkmn1;
                else
                    stringPtr = sText_InGamePartnerSentOutPkmn1;
            }
            else if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_LINK_OPPONENT
             || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK)) // Link Opponent A and test opponent
            {
                stringPtr = sText_LinkTrainerSentOutPkmn;
            }
            else // Opponent A
            {
                stringPtr = sText_Trainer1SentOutPkmn;
            }
        }
        else // battler 2 and 3
        {
            if (BattlerIsPlayer(gBattleScripting.battler)) // Player
            {
                if (*(&gBattleStruct->hpScale) == 0)
                    stringPtr = sText_GoPkmn2;
                else if (*(&gBattleStruct->hpScale) == 1 || IsDoubleBattle())
                    stringPtr = sText_DoItPkmn;
                else if (*(&gBattleStruct->hpScale) == 2)
                    stringPtr = sText_GoForItPkmn;
                else
                    stringPtr = sText_YourFoesWeakGetEmPkmn;
            }
            else if (BattlerIsPartner(gBattleScripting.battler)) // Link or Ingame Partner
            {
                if (BattlerIsLink(gBattleScripting.battler) || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
                    stringPtr = sText_LinkPartnerSentOutPkmn2;
                else
                    stringPtr = sText_InGamePartnerSentOutPkmn2;
            }
            else if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_LINK_OPPONENT
             || HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK)) // Link Opponent B and test opponent
            {
                if (BattleSideHasTwoTrainers(B_SIDE_OPPONENT))
                    stringPtr = sText_LinkTrainer2SentOutPkmn2;
                else
                    stringPtr = sText_LinkTrainerSentOutPkmn2;
            }
            else if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS)) // Opponent B
            {
                stringPtr = sText_Trainer2SentOutPkmn;
            }
            else // Single trainer double Opponent A
            {
                stringPtr = sText_Trainer1SentOutPkmn2;
            }
        }
        break;
    case STRINGID_USEDMOVE: // Pokémon used a move msg
        if (gBattleMsgDataPtr->currentMove >= MOVES_COUNT
         && !IsZMove(gBattleMsgDataPtr->currentMove)
         && !IsMaxMove(gBattleMsgDataPtr->currentMove))
            StringCopy(gBattleTextBuff3, gTypesInfo[*(&gBattleStruct->stringMoveType)].generic);
        else
            StringCopy(gBattleTextBuff3, GetMoveName(gBattleMsgDataPtr->currentMove));
        stringPtr = sText_AttackerUsedX;
        break;
    case STRINGID_BATTLEEND: // battle end
        if (gBattleTextBuff1[0] & B_OUTCOME_LINK_BATTLE_RAN)
        {
            gBattleTextBuff1[0] &= ~(B_OUTCOME_LINK_BATTLE_RAN);
            if (!(BattlerIsPlayer(battler) || BattlerIsPlayer(GetPartnerBattler(battler))) && gBattleTextBuff1[0] != B_OUTCOME_DREW)
                gBattleTextBuff1[0] ^= (B_OUTCOME_LOST | B_OUTCOME_WON);

            if (gBattleTextBuff1[0] == B_OUTCOME_LOST || gBattleTextBuff1[0] == B_OUTCOME_DREW)
                stringPtr = sText_GotAwaySafely;
            else if (HasAnyBattleFlags(BATTLE_TYPE_MULTI))
                stringPtr = sText_TwoWildFled;
            else
                stringPtr = sText_WildFled;
        }
        else
        {
            if (!(BattlerIsPlayer(battler) || BattlerIsPlayer(GetPartnerBattler(battler))) && gBattleTextBuff1[0] != B_OUTCOME_DREW)
                gBattleTextBuff1[0] ^= (B_OUTCOME_LOST | B_OUTCOME_WON);

            if (HasAnyBattleFlags(BATTLE_TYPE_MULTI))
            {
                switch (gBattleTextBuff1[0])
                {
                case B_OUTCOME_WON:
                    if (IsTowerLinkMulti())
                        stringPtr = sText_TwoInGameTrainersDefeated;
                    else
                        stringPtr = sText_TwoLinkTrainersDefeated;
                    break;
                case B_OUTCOME_LOST:
                    stringPtr = sText_PlayerLostToTwo;
                    break;
                case B_OUTCOME_DREW:
                    stringPtr = sText_PlayerBattledToDrawVsTwo;
                    break;
                }
            }
            else if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_UNION_ROOM)
            {
                switch (gBattleTextBuff1[0])
                {
                case B_OUTCOME_WON:
                    stringPtr = sText_PlayerDefeatedLinkTrainerTrainer1;
                    break;
                case B_OUTCOME_LOST:
                    stringPtr = sText_PlayerLostAgainstTrainer1;
                    break;
                case B_OUTCOME_DREW:
                    stringPtr = sText_PlayerBattledToDrawTrainer1;
                    break;
                }
            }
            else
            {
                switch (gBattleTextBuff1[0])
                {
                case B_OUTCOME_WON:
                    stringPtr = sText_PlayerDefeatedLinkTrainer;
                    break;
                case B_OUTCOME_LOST:
                    stringPtr = sText_PlayerLostAgainstLinkTrainer;
                    break;
                case B_OUTCOME_DREW:
                    stringPtr = sText_PlayerBattledToDrawLinkTrainer;
                    break;
                }
            }
        }
        break;
    case STRINGID_TRAINERSLIDE:
        stringPtr = gBattleStruct->trainerSlideMsg;
        break;
    default: // load a string from the table
        if (stringID >= STRINGID_COUNT)
        {
            gDisplayedStringBattle[0] = EOS;
            return;
        }
        else
        {
            stringPtr = gBattleStringsTable[stringID];
        }
        break;
    }

    BattleStringExpandPlaceholdersToDisplayedString(stringPtr);
}

u32 BattleStringExpandPlaceholdersToDisplayedString(const u8 *src)
{
#ifndef NDEBUG
    u32 j, strWidth;
    u32 dstID = BattleStringExpandPlaceholders(src, gDisplayedStringBattle, sizeof(gDisplayedStringBattle));
    for (j = 1;; j++)
    {
        strWidth = GetStringLineWidth(0, gDisplayedStringBattle, 0, j, sizeof(gDisplayedStringBattle));
        if (strWidth == 0)
            break;
    }
    return dstID;
#else
    return BattleStringExpandPlaceholders(src, gDisplayedStringBattle, sizeof(gDisplayedStringBattle));
#endif
}

static const u8 *TryGetStatusString(u8 *src)
{
    u32 i;
    u8 status[8];
    u32 chars1, chars2;
    u8 *statusPtr;

    memcpy(status, sText_EmptyStatus, min(ARRAY_COUNT(status), ARRAY_COUNT(sText_EmptyStatus)));

    statusPtr = status;
    for (i = 0; i < ARRAY_COUNT(status); i++)
    {
        if (*src == EOS) break; // one line required to match -g
        *statusPtr = *src;
        src++;
        statusPtr++;
    }

    chars1 = *(u32 *)(&status[0]);
    chars2 = *(u32 *)(&status[4]);

    for (i = 0; i < ARRAY_COUNT(gStatusConditionStringsTable); i++)
    {
        if (chars1 == *(u32 *)(&gStatusConditionStringsTable[i][0][0])
            && chars2 == *(u32 *)(&gStatusConditionStringsTable[i][0][4]))
            return gStatusConditionStringsTable[i][1];
    }
    return NULL;
}

static void GetBattlerNick(enum BattlerId battler, u8 *dst)
{
    struct Pokemon *illusionMon = GetIllusionMonPtr(battler);
    struct Pokemon *mon = GetBattlerMon(battler);

    if (illusionMon != NULL)
        mon = illusionMon;
    GetMonData(mon, MON_DATA_NICKNAME, dst);
    StringGet_Nickname(dst);
}

#define HANDLE_NICKNAME_STRING_CASE(battler)                            \
    if (!IsOnPlayerSide(battler))                                       \
    {                                                                   \
        if (IsTrainerBattle())                     \
            toCpy = sText_FoePkmnPrefix;                                \
        else                                                            \
            toCpy = sText_WildPkmnPrefix;                               \
        while (*toCpy != EOS)                                           \
        {                                                               \
            dst[dstID] = *toCpy;                                        \
            dstID++;                                                    \
            toCpy++;                                                    \
        }                                                               \
    }                                                                   \
    GetBattlerNick(battler, text);                                      \
    toCpy = text;

#define HANDLE_NICKNAME_STRING_LOWERCASE(battler)                       \
    if (!IsOnPlayerSide(battler))                       \
    {                                                                   \
        if (IsTrainerBattle())                     \
            toCpy = sText_FoePkmnPrefixLower;                           \
        else                                                            \
            toCpy = sText_WildPkmnPrefixLower;                          \
        while (*toCpy != EOS)                                           \
        {                                                               \
            dst[dstID] = *toCpy;                                        \
            dstID++;                                                    \
            toCpy++;                                                    \
        }                                                               \
    }                                                                   \
    GetBattlerNick(battler, text);                                      \
    toCpy = text;

static const u8 *BattleStringGetOpponentNameByTrainerId(u16 trainerId, u8 *text, u8 multiplayerId, enum BattlerId battler)
{
    const u8 *toCpy = NULL;

    if (HasAnyBattleFlags(BATTLE_TYPE_SECRET_BASE))
    {
        u32 i;
        for (i = 0; i < ARRAY_COUNT(gBattleResources->secretBase->trainerName); i++)
            text[i] = gBattleResources->secretBase->trainerName[i];
        text[i] = EOS;
        ConvertInternationalString(text, gBattleResources->secretBase->language);
        toCpy = text;
    }
    else if (trainerId == TRAINER_UNION_ROOM)
    {
        toCpy = gLinkPlayers[multiplayerId ^ BIT_SIDE].name;
    }
    else if (trainerId == TRAINER_LINK_OPPONENT)
    {
        if (HasAnyBattleFlags(BATTLE_TYPE_MULTI))
            toCpy = gLinkPlayers[GetBattlerMultiplayerId(battler)].name;
        else
            toCpy = gLinkPlayers[GetBattlerMultiplayerId(battler) & BIT_SIDE].name;
    }
    else if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
    {
        GetFrontierTrainerName(text, trainerId);
        toCpy = text;
    }
    else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
    {
        GetTrainerTowerOpponentName(text);
        toCpy = text;
    }
    else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
    {
        GetTrainerHillTrainerName(text, trainerId);
        toCpy = text;
    }
    else if (HasAnyBattleFlags(BATTLE_TYPE_EREADER_TRAINER))
    {
        GetEreaderTrainerName(text);
        toCpy = text;
    }
    else
    {
        enum TrainerClassID trainerClass = GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA);

        if (trainerClass == TRAINER_CLASS_RIVAL_EARLY_FRLG || trainerClass == TRAINER_CLASS_RIVAL_LATE_FRLG || trainerClass == TRAINER_CLASS_CHAMPION_FRLG)
            toCpy = GetExpandedPlaceholder(PLACEHOLDER_ID_RIVAL);
        else
            toCpy = GetTrainerNameFromId(trainerId);
    }

    assertf(DoesStringProperlyTerminate(toCpy, TRAINER_NAME_LENGTH + 1),"Opponent needs a valid name")
    {
        return sText_EmptyString4;
    }

    return toCpy;
}

static const u8 *BattleStringGetOpponentName(u8 *text, u8 multiplayerId, enum BattlerId battler)
{
    const u8 *toCpy = NULL;

    switch (GetBattlerPosition(battler))
    {
    case B_POSITION_OPPONENT_LEFT:
        toCpy = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentA, text, multiplayerId, battler);
        break;
    case B_POSITION_OPPONENT_RIGHT:
        if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS | BATTLE_TYPE_MULTI) && !IsMultiVsOneOpponentBattle())
            toCpy = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentB, text, multiplayerId, battler);
        else
            toCpy = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentA, text, multiplayerId, battler);
        break;
    default:
        break;
    }

    return toCpy;
}

static const u8 *BattleStringGetPlayerName(u8 *text, enum BattlerId battler)
{
    const u8 *toCpy = NULL;

    switch (GetBattlerPosition(battler))
    {
    case B_POSITION_PLAYER_LEFT:
        if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED))
            toCpy = gLinkPlayers[0].name;
        else
            toCpy = gSaveBlock2Ptr->playerName;
        break;
    case B_POSITION_PLAYER_RIGHT:
        if ((HasAnyBattleFlags(BATTLE_TYPE_RECORDED) && !HasAnyBattleFlags(BATTLE_TYPE_MULTI | BATTLE_TYPE_INGAME_PARTNER))
            || gTestRunnerEnabled)
        {
            toCpy = gLinkPlayers[0].name;
        }
        else if (HasAnyBattleFlags(BATTLE_TYPE_LINK) && HasAnyBattleFlags(BATTLE_TYPE_RECORDED | BATTLE_TYPE_MULTI))
        {
            toCpy = gLinkPlayers[2].name;
        }
        else if (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER))
        {
            GetInGamePartnerName(text, gPartnerTrainerId);
            toCpy = text;
        }
        else
        {
            toCpy = gSaveBlock2Ptr->playerName;
        }
        break;
    default:
        break;
    }

    return toCpy;
}

static const u8 *BattleStringGetTrainerName(u8 *text, u8 multiplayerId, enum BattlerId battler)
{
    if (IsOnPlayerSide(battler))
        return BattleStringGetPlayerName(text, battler);
    else
        return BattleStringGetOpponentName(text, multiplayerId, battler);
}

static const u8 *BattleStringGetOpponentClassByTrainerId(u16 trainerId)
{
    const u8 *toCpy;

    if (HasAnyBattleFlags(BATTLE_TYPE_SECRET_BASE))
        toCpy = gTrainerClasses[GetSecretBaseTrainerClass()].name;
    else if (trainerId == TRAINER_UNION_ROOM)
        toCpy = gTrainerClasses[GetUnionRoomTrainerClass()].name;
    else if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
        toCpy = gTrainerClasses[GetFrontierOpponentClass(trainerId)].name;
    else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
        toCpy = gTrainerClasses[GetTrainerTowerOpponentClass()].name;
    else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
        toCpy = gTrainerClasses[GetTrainerHillOpponentClass(trainerId)].name;
    else if (HasAnyBattleFlags(BATTLE_TYPE_EREADER_TRAINER))
        toCpy = gTrainerClasses[GetEreaderTrainerClassId()].name;
    else if (trainerId == TRAINER_LINK_OPPONENT)
        toCpy = gTrainerClasses[TRAINER_NONE].name;
    else
        toCpy = gTrainerClasses[GetTrainerClassFromId(trainerId)].name;

    return toCpy;
}

// Ensure the defined length for an item name can contain the full defined length of a berry name.
// This ensures that custom Enigma Berry names will fit in the text buffer at the top of BattleStringExpandPlaceholders.
STATIC_ASSERT(BERRY_NAME_LENGTH + ARRAY_COUNT(sText_BerrySuffix) <= ITEM_NAME_LENGTH, BerryNameTooLong);

u32 BattleStringExpandPlaceholders(const u8 *src, u8 *dst, u32 dstSize)
{
    u32 dstID = 0; // if they used dstID, why not use srcID as well?
    const u8 *toCpy = NULL;
    u8 text[max(max(max(32, TRAINER_NAME_LENGTH + 1), POKEMON_NAME_LENGTH + 1), ITEM_NAME_LENGTH)];
    u8 *textStart = &text[0];
    u8 multiplayerId;
    u8 fontId = FONT_NORMAL;

    if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))
        multiplayerId = gRecordedBattleMultiplayerId;
    else
        multiplayerId = GetMultiplayerId();

    // Clear destination first
    while (dstID < dstSize)
    {
        dst[dstID] = EOS;
        dstID++;
    }

    dstID = 0;
    while (*src != EOS)
    {
        toCpy = NULL;

        if (*src == PLACEHOLDER_BEGIN)
        {
            src++;
            u32 classLength = 0;
            u32 nameLength = 0;
            const u8 *classString;
            const u8 *nameString;
            switch (*src)
            {
            case B_TXT_BUFF1:
                if (gBattleTextBuff1[0] == B_BUFF_PLACEHOLDER_BEGIN)
                {
                    ExpandBattleTextBuffPlaceholders(gBattleTextBuff1, gStringVar1);
                    toCpy = gStringVar1;
                }
                else
                {
                    toCpy = TryGetStatusString(gBattleTextBuff1);
                    if (toCpy == NULL)
                        toCpy = gBattleTextBuff1;
                }
                break;
            case B_TXT_BUFF2:
                if (gBattleTextBuff2[0] == B_BUFF_PLACEHOLDER_BEGIN)
                {
                    ExpandBattleTextBuffPlaceholders(gBattleTextBuff2, gStringVar2);
                    toCpy = gStringVar2;
                }
                else
                {
                    toCpy = gBattleTextBuff2;
                }
                break;
            case B_TXT_BUFF3:
                if (gBattleTextBuff3[0] == B_BUFF_PLACEHOLDER_BEGIN)
                {
                    ExpandBattleTextBuffPlaceholders(gBattleTextBuff3, gStringVar3);
                    toCpy = gStringVar3;
                }
                else
                {
                    toCpy = gBattleTextBuff3;
                }
                break;
            case B_TXT_COPY_VAR_1:
                toCpy = gStringVar1;
                break;
            case B_TXT_COPY_VAR_2:
                toCpy = gStringVar2;
                break;
            case B_TXT_COPY_VAR_3:
                toCpy = gStringVar3;
                break;
            case B_TXT_PLAYER_MON1_NAME: // first player poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), text);
                toCpy = text;
                break;
            case B_TXT_OPPONENT_MON1_NAME: // first enemy poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT), text);
                toCpy = text;
                break;
            case B_TXT_PLAYER_MON2_NAME: // second player poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT), text);
                toCpy = text;
                break;
            case B_TXT_OPPONENT_MON2_NAME: // second enemy poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT), text);
                toCpy = text;
                break;
            case B_TXT_LINK_PLAYER_MON1_NAME: // link first player poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), text);
                toCpy = text;
                break;
            case B_TXT_LINK_OPPONENT_MON1_NAME: // link first opponent poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT), text);
                toCpy = text;
                break;
            case B_TXT_LINK_PLAYER_MON2_NAME: // link second player poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT), text);
                toCpy = text;
                break;
            case B_TXT_LINK_OPPONENT_MON2_NAME: // link second opponent poke name
                GetBattlerNick(GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT), text);
                toCpy = text;
                break;
            case B_TXT_ATK_NAME_WITH_PREFIX_MON1: // Unused, to change into sth else.
                break;
            case B_TXT_ATK_PARTNER_NAME: // attacker partner name
                GetBattlerNick(GetPartnerBattler(gBattlerAttacker), text);
                toCpy = text;
                break;
            case B_TXT_ATK_NAME_WITH_PREFIX: // attacker name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattlerAttacker)
                break;
            case B_TXT_DEF_NAME_WITH_PREFIX: // target name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattlerTarget)
                break;
            case B_TXT_DEF_NAME: // target name
                GetBattlerNick(gBattlerTarget, text);
                toCpy = text;
                break;
            case B_TXT_EFF_NAME_WITH_PREFIX: // effect battler name with prefix
                HANDLE_NICKNAME_STRING_CASE(gEffectBattler)
                break;
            case B_TXT_SCR_ACTIVE_NAME_WITH_PREFIX: // scripting active battler name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattleScripting.battler)
                break;
            case B_TXT_SCR_PARTNER_NAME:
                GetBattlerNick(GetPartnerBattler(gBattleScripting.battler), text);
                toCpy = text;
                break;
            case B_TXT_CURRENT_MOVE: // current move name
                if (gBattleMsgDataPtr->currentMove >= MOVES_COUNT
                 && !IsZMove(gBattleMsgDataPtr->currentMove)
                 && !IsMaxMove(gBattleMsgDataPtr->currentMove))
                    toCpy = gTypesInfo[gBattleStruct->stringMoveType].generic;
                else
                    toCpy = GetMoveName(gBattleMsgDataPtr->currentMove);
                break;
            case B_TXT_LAST_MOVE: // originally used move name
                if (gBattleMsgDataPtr->originallyUsedMove >= MOVES_COUNT
                 && !IsZMove(gBattleMsgDataPtr->currentMove)
                 && !IsMaxMove(gBattleMsgDataPtr->currentMove))
                    toCpy = gTypesInfo[gBattleStruct->stringMoveType].generic;
                else
                    toCpy = GetMoveName(gBattleMsgDataPtr->originallyUsedMove);
                break;
            case B_TXT_LAST_ITEM: // last used item
                if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
                {
                    if (gLastUsedItem == ITEM_ENIGMA_BERRY_E_READER)
                    {
                        if (!HasAnyBattleFlags(BATTLE_TYPE_MULTI))
                        {
                            if ((gBattleScripting.multiplayerId != 0 && (gPotentialItemEffectBattler & BIT_SIDE))
                                || (gBattleScripting.multiplayerId == 0 && !(gPotentialItemEffectBattler & BIT_SIDE)))
                            {
                                StringCopy(text, gEnigmaBerries[gPotentialItemEffectBattler].name);
                                StringAppend(text, sText_BerrySuffix);
                                toCpy = text;
                            }
                            else
                            {
                                toCpy = sText_EnigmaBerry;
                            }
                        }
                        else
                        {
                            if (gLinkPlayers[gBattleScripting.multiplayerId].id == gPotentialItemEffectBattler)
                            {
                                StringCopy(text, gEnigmaBerries[gPotentialItemEffectBattler].name);
                                StringAppend(text, sText_BerrySuffix);
                                toCpy = text;
                            }
                            else
                            {
                                toCpy = sText_EnigmaBerry;
                            }
                        }
                    }
                    else
                    {
                        CopyItemName(gLastUsedItem, text);
                        toCpy = text;
                    }
                }
                else
                {
                    CopyItemName(gLastUsedItem, text);
                    toCpy = text;
                }
                break;
            case B_TXT_LAST_ABILITY: // last used ability
                toCpy = gAbilitiesInfo[gLastUsedAbility].name;
                break;
            case B_TXT_ATK_ABILITY: // attacker ability
                toCpy = gAbilitiesInfo[sBattlerAbilities[gBattlerAttacker]].name;
                break;
            case B_TXT_DEF_ABILITY: // target ability
                toCpy = gAbilitiesInfo[sBattlerAbilities[gBattlerTarget]].name;
                break;
            case B_TXT_SCR_ACTIVE_ABILITY: // scripting active ability
                toCpy = gAbilitiesInfo[sBattlerAbilities[gBattleScripting.battler]].name;
                break;
            case B_TXT_EFF_ABILITY: // effect battler ability
                toCpy = gAbilitiesInfo[sBattlerAbilities[gEffectBattler]].name;
                break;
            case B_TXT_TRAINER1_CLASS: // trainer class name
                toCpy = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                break;
            case B_TXT_TRAINER1_NAME: // trainer1 name
                toCpy = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentA, text, multiplayerId, GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT));
                break;
            case B_TXT_TRAINER1_NAME_WITH_CLASS: // trainer1 name with trainer class
                toCpy = textStart;
                classString = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                while (classString[classLength] != EOS)
                {
                    textStart[classLength] = classString[classLength];
                    classLength++;
                }
                textStart[classLength] = CHAR_SPACE;
                textStart += classLength + 1;
                nameString = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentA, textStart, multiplayerId, GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT));
                if (nameString != textStart)
                {
                    while (nameString[nameLength] != EOS)
                    {
                        textStart[nameLength] = nameString[nameLength];
                        nameLength++;
                    }
                    textStart[nameLength] = EOS;
                }
                break;
            case B_TXT_LINK_PLAYER_NAME: // link player name
                toCpy = gLinkPlayers[multiplayerId].name;
                break;
            case B_TXT_LINK_PARTNER_NAME: // link partner name
                toCpy = gLinkPlayers[GetBattlerMultiplayerId(GetPartnerPosition(gLinkPlayers[multiplayerId].id))].name;
                break;
            case B_TXT_LINK_OPPONENT1_NAME: // link opponent 1 name
                toCpy = gLinkPlayers[GetBattlerMultiplayerId(GetBattlerLeftFoe(gLinkPlayers[multiplayerId].id))].name;
                break;
            case B_TXT_LINK_OPPONENT2_NAME: // link opponent 2 name
                toCpy = gLinkPlayers[GetBattlerMultiplayerId(GetBattlerRightFoe(gLinkPlayers[multiplayerId].id))].name;
                break;
            case B_TXT_LINK_SCR_TRAINER_NAME: // link scripting active name
                toCpy = gLinkPlayers[GetBattlerMultiplayerId(gBattleScripting.battler)].name;
                break;
            case B_TXT_PLAYER_NAME: // player name
                toCpy = BattleStringGetPlayerName(text, GetBattlerAtPosition(B_POSITION_PLAYER_LEFT));
                break;
            case B_TXT_TRAINER1_LOSE_TEXT: // trainerA lose text
                if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
                {
                    CopyFrontierTrainerText(FRONTIER_PLAYER_WON_TEXT, TRAINER_BATTLE_PARAM.opponentA);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
                {
                    GetTrainerTowerOpponentLoseText(gStringVar4, 0);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
                {
                    CopyTrainerHillTrainerText(TRAINER_HILL_TEXT_PLAYER_WON, TRAINER_BATTLE_PARAM.opponentA);
                    toCpy = gStringVar4;
                }
                else
                {
                    toCpy = GetTrainerALoseText();
                }
                break;
            case B_TXT_TRAINER1_WIN_TEXT: // trainerA win text
                if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
                {
                    CopyFrontierTrainerText(FRONTIER_PLAYER_LOST_TEXT, TRAINER_BATTLE_PARAM.opponentA);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
                {
                    GetTrainerTowerOpponentWinText(gStringVar4, 0);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
                {
                    CopyTrainerHillTrainerText(TRAINER_HILL_TEXT_PLAYER_LOST, TRAINER_BATTLE_PARAM.opponentA);
                    toCpy = gStringVar4;
                }
                else
                {
                    toCpy = GetTrainerWonSpeech();
                }
                break;
            case B_TXT_26: // ?
                if (!IsOnPlayerSide(gBattleScripting.battler))
                {
                    if (IsTrainerBattle())
                        toCpy = sText_FoePkmnPrefix;
                    else
                        toCpy = sText_WildPkmnPrefix;
                    while (*toCpy != EOS)
                    {
                        dst[dstID] = *toCpy;
                        dstID++;
                        toCpy++;
                    }
                }
                GetMonData(&GetBattlerParty(gBattleScripting.battler)[gBattleStruct->scriptPartyIdx], MON_DATA_NICKNAME, text);
                StringGet_Nickname(text);
                toCpy = text;
                break;
            case B_TXT_PC_CREATOR_NAME: // lanette pc
                if (FlagGet(FLAG_SYS_PC_LANETTE))
                    toCpy = IS_FRLG ? sText_Bills : sText_Lanettes;
                else
                    toCpy = sText_Someones;
                break;
            case B_TXT_ATK_PREFIX2:
                if (IsOnPlayerSide(gBattlerAttacker))
                    toCpy = sText_AllyPkmnPrefix2;
                else
                    toCpy = sText_FoePkmnPrefix3;
                break;
            case B_TXT_DEF_PREFIX2:
                if (IsOnPlayerSide(gBattlerTarget))
                    toCpy = sText_AllyPkmnPrefix2;
                else
                    toCpy = sText_FoePkmnPrefix3;
                break;
            case B_TXT_ATK_PREFIX1:
                if (IsOnPlayerSide(gBattlerAttacker))
                    toCpy = sText_AllyPkmnPrefix;
                else
                    toCpy = sText_FoePkmnPrefix2;
                break;
            case B_TXT_DEF_PREFIX1:
                if (IsOnPlayerSide(gBattlerTarget))
                    toCpy = sText_AllyPkmnPrefix;
                else
                    toCpy = sText_FoePkmnPrefix2;
                break;
            case B_TXT_ATK_PREFIX3:
                if (IsOnPlayerSide(gBattlerAttacker))
                    toCpy = sText_AllyPkmnPrefix3;
                else
                    toCpy = sText_FoePkmnPrefix4;
                break;
            case B_TXT_DEF_PREFIX3:
                if (IsOnPlayerSide(gBattlerTarget))
                    toCpy = sText_AllyPkmnPrefix3;
                else
                    toCpy = sText_FoePkmnPrefix4;
                break;
            case B_TXT_TRAINER2_CLASS:
                toCpy = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentB);
                break;
            case B_TXT_TRAINER2_NAME:
                toCpy = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentB, text, multiplayerId, GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT));
                break;
            case B_TXT_TRAINER2_NAME_WITH_CLASS:
                toCpy = textStart;
                classString = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentB);
                while (classString[classLength] != EOS)
                {
                    textStart[classLength] = classString[classLength];
                    classLength++;
                }
                textStart[classLength] = CHAR_SPACE;
                textStart += classLength + 1;
                nameString = BattleStringGetOpponentNameByTrainerId(TRAINER_BATTLE_PARAM.opponentB, textStart, multiplayerId, GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT));
                if (nameString != textStart)
                {
                    while (nameString[nameLength] != EOS)
                    {
                        textStart[nameLength] = nameString[nameLength];
                        nameLength++;
                    }
                    textStart[nameLength] = EOS;
                }
                break;
            case B_TXT_TRAINER2_LOSE_TEXT:
                if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
                {
                    CopyFrontierTrainerText(FRONTIER_PLAYER_WON_TEXT, TRAINER_BATTLE_PARAM.opponentB);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
                {
                    GetTrainerTowerOpponentLoseText(gStringVar4, 1);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
                {
                    CopyTrainerHillTrainerText(TRAINER_HILL_TEXT_PLAYER_WON, TRAINER_BATTLE_PARAM.opponentB);
                    toCpy = gStringVar4;
                }
                else
                {
                    toCpy = GetTrainerBLoseText();
                }
                break;
            case B_TXT_TRAINER2_WIN_TEXT:
                if (HasAnyBattleFlags(BATTLE_TYPE_FRONTIER))
                {
                    CopyFrontierTrainerText(FRONTIER_PLAYER_LOST_TEXT, TRAINER_BATTLE_PARAM.opponentB);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_TOWER) && gMapHeader.regionMapSectionId == MAPSEC_TRAINER_TOWER_2)
                {
                    GetTrainerTowerOpponentWinText(gStringVar4, 1);
                    toCpy = gStringVar4;
                }
                else if (HasAnyBattleFlags(BATTLE_TYPE_TRAINER_HILL))
                {
                    CopyTrainerHillTrainerText(TRAINER_HILL_TEXT_PLAYER_LOST, TRAINER_BATTLE_PARAM.opponentB);
                    toCpy = gStringVar4;
                }
                break;
            case B_TXT_PARTNER_CLASS:
                toCpy = gTrainerClasses[GetPartnerClass(gPartnerTrainerId)].name;
                break;
            case B_TXT_PARTNER_NAME:
                toCpy = BattleStringGetPlayerName(text, GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT));
                break;
            case B_TXT_PARTNER_NAME_WITH_CLASS:
                toCpy = textStart;
                classString = gTrainerClasses[GetPartnerClass(gPartnerTrainerId)].name;
                while (classString[classLength] != EOS)
                {
                    textStart[classLength] = classString[classLength];
                    classLength++;
                }
                textStart[classLength] = CHAR_SPACE;
                textStart += classLength + 1;
                nameString = BattleStringGetPlayerName(textStart, GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT));
                if (nameString != textStart)
                {
                    while (nameString[nameLength] != EOS)
                    {
                        textStart[nameLength] = nameString[nameLength];
                        nameLength++;
                    }
                    textStart[nameLength] = EOS;
                }
                break;
            case B_TXT_ATK_TRAINER_NAME:
                toCpy = BattleStringGetTrainerName(text, multiplayerId, gBattlerAttacker);
                break;
            case B_TXT_ATK_TRAINER_CLASS:
                switch (GetBattlerPosition(gBattlerAttacker))
                {
                case B_POSITION_PLAYER_RIGHT:
                    if (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER))
                        toCpy = gTrainerClasses[GetPartnerClass(gPartnerTrainerId)].name;
                    break;
                case B_POSITION_OPPONENT_LEFT:
                    toCpy = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                    break;
                case B_POSITION_OPPONENT_RIGHT:
                    if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS) && !IsMultiVsOneOpponentBattle())
                        toCpy = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentB);
                    else
                        toCpy = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                    break;
                default:
                    break;
                }
                break;
            case B_TXT_ATK_TRAINER_NAME_WITH_CLASS:
                toCpy = textStart;
                if (HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL))
                {
                    if (IS_FRLG)
                        textStart = StringCopy(textStart, COMPOUND_STRING("The old man"));
                    else
                        textStart = StringCopy(textStart, COMPOUND_STRING("WALLY"));
                }
                else if (GetBattlerPosition(gBattlerAttacker) == B_POSITION_PLAYER_LEFT)
                {
                    textStart = StringCopy(textStart, BattleStringGetTrainerName(textStart, multiplayerId, gBattlerAttacker));
                }
                else
                {
                    classString = NULL;
                    switch (GetBattlerPosition(gBattlerAttacker))
                    {
                    case B_POSITION_PLAYER_RIGHT:
                        if (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER))
                            classString = gTrainerClasses[GetPartnerClass(gPartnerTrainerId)].name;
                        break;
                    case B_POSITION_OPPONENT_LEFT:
                        classString = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                        break;
                    case B_POSITION_OPPONENT_RIGHT:
                        if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS) && !IsMultiVsOneOpponentBattle())
                            classString = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentB);
                        else
                            classString = BattleStringGetOpponentClassByTrainerId(TRAINER_BATTLE_PARAM.opponentA);
                        break;
                    default:
                        break;
                    }
                    classLength = 0;
                    nameLength = 0;
                    while (classString[classLength] != EOS)
                    {
                        textStart[classLength] = classString[classLength];
                        classLength++;
                    }
                    textStart[classLength] = CHAR_SPACE;
                    textStart += 1 + classLength;
                    nameString = BattleStringGetTrainerName(textStart, multiplayerId, gBattlerAttacker);
                    if (nameString != textStart)
                    {
                        while (nameString[nameLength] != EOS)
                        {
                            textStart[nameLength] = nameString[nameLength];
                            nameLength++;
                        }
                        textStart[nameLength] = EOS;
                    }
                }
                break;
            case B_TXT_ATK_TEAM1:
                if (IsOnPlayerSide(gBattlerAttacker))
                    toCpy = sText_Your1;
                else
                    toCpy = sText_Opposing1;
                break;
            case B_TXT_ATK_TEAM2:
                if (IsOnPlayerSide(gBattlerAttacker))
                    toCpy = sText_Your2;
                else
                    toCpy = sText_Opposing2;
                break;
            case B_TXT_DEF_TEAM1:
                if (IsOnPlayerSide(gBattlerTarget))
                    toCpy = sText_Your1;
                else
                    toCpy = sText_Opposing1;
                break;
            case B_TXT_DEF_TEAM2:
                if (IsOnPlayerSide(gBattlerTarget))
                    toCpy = sText_Your2;
                else
                    toCpy = sText_Opposing2;
                break;
            case B_TXT_EFF_TEAM1:
                if (IsOnPlayerSide(gEffectBattler))
                    toCpy = sText_Your1;
                else
                    toCpy = sText_Opposing1;
                break;
            case B_TXT_EFF_TEAM2:
                if (IsOnPlayerSide(gEffectBattler))
                    toCpy = sText_Your2;
                else
                    toCpy = sText_Opposing2;
                break;
            case B_TXT_ATK_NAME_WITH_PREFIX2:
                HANDLE_NICKNAME_STRING_LOWERCASE(gBattlerAttacker)
                break;
            case B_TXT_DEF_NAME_WITH_PREFIX2:
                HANDLE_NICKNAME_STRING_LOWERCASE(gBattlerTarget)
                break;
            case B_TXT_EFF_NAME_WITH_PREFIX2:
                HANDLE_NICKNAME_STRING_LOWERCASE(gEffectBattler)
                break;
            case B_TXT_SCR_ACTIVE_NAME_WITH_PREFIX2:
                HANDLE_NICKNAME_STRING_LOWERCASE(gBattleScripting.battler)
                break;
            }

            if (toCpy != NULL)
            {
                while (*toCpy != EOS)
                {
                    if (*toCpy == CHAR_SPACE)
                        dst[dstID] = CHAR_NBSP;
                    else
                        dst[dstID] = *toCpy;
                    dstID++;
                    toCpy++;
                }
            }

            if (*src == B_TXT_TRAINER1_LOSE_TEXT || *src == B_TXT_TRAINER2_LOSE_TEXT
                || *src == B_TXT_TRAINER1_WIN_TEXT || *src == B_TXT_TRAINER2_WIN_TEXT)
            {
                dst[dstID] = EXT_CTRL_CODE_BEGIN;
                dstID++;
                dst[dstID] = EXT_CTRL_CODE_PAUSE_UNTIL_PRESS;
                dstID++;
            }
        }
        else
        {
            dst[dstID] = *src;
            dstID++;
        }
        src++;
    }

    dst[dstID] = *src;
    dstID++;

    BreakStringAutomatic(dst, BATTLE_MSG_MAX_WIDTH, BATTLE_MSG_MAX_LINES, fontId, SHOW_SCROLL_PROMPT);

    return dstID;
}

static void IllusionNickHack(enum BattlerId battler, enum PartySlot partyId, u8 *dst)
{
    enum PartySlot id = PARTY_SLOT_NONE;
    struct Pokemon *party = GetBattlerParty(battler);
    struct Pokemon *mon = &party[partyId], *partnerMon;

    if (GetMonAbility(mon) == ABILITY_ILLUSION)
    {
        if (IsBattlerAlive(GetPartnerBattler(battler)))
            partnerMon = GetBattlerMon(GetPartnerBattler(battler));
        else
            partnerMon = mon;

        id = GetIllusionMonPartyId(party, mon, partnerMon, battler);
    }

    if (id != PARTY_SLOT_NONE)
        GetMonData(&party[id], MON_DATA_NICKNAME, dst);
    else
        GetMonData(mon, MON_DATA_NICKNAME, dst);
}

void ExpandBattleTextBuffPlaceholders(const u8 *src, u8 *dst)
{
    u32 srcID = 1;
    u32 value = 0;
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    u16 hword;

    *dst = EOS;
    while (src[srcID] != B_BUFF_EOS)
    {
        switch (src[srcID])
        {
        case B_BUFF_STRING: // battle string
            hword = T1_READ_16(&src[srcID + 1]);
            StringAppend(dst, gBattleStringsTable[hword]);
            srcID += 3;
            break;
        case B_BUFF_NUMBER: // int to string
            switch (src[srcID + 1])
            {
            case 1:
                value = src[srcID + 3];
                break;
            case 2:
                value = T1_READ_16(&src[srcID + 3]);
                break;
            case 4:
                value = T1_READ_32(&src[srcID + 3]);
                break;
            }
            ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_LEFT_ALIGN, src[srcID + 2]);
            srcID += src[srcID + 1] + 3;
            break;
        case B_BUFF_MOVE: // move name
            StringAppend(dst, GetMoveName(T1_READ_16(&src[srcID + 1])));
            srcID += 3;
            break;
        case B_BUFF_TYPE: // type name
            StringAppend(dst, gTypesInfo[src[srcID + 1]].name);
            srcID += 2;
            break;
        case B_BUFF_MON_NICK_WITH_PREFIX: // poke nick with prefix
        case B_BUFF_MON_NICK_WITH_PREFIX_LOWER: // poke nick with lowercase prefix
            if (!IsOnPlayerSide(src[srcID + 1]))
            {
                if (src[srcID] == B_BUFF_MON_NICK_WITH_PREFIX_LOWER)
                {
                    if (IsTrainerBattle())
                        StringAppend(dst, sText_FoePkmnPrefixLower);
                    else
                        StringAppend(dst, sText_WildPkmnPrefixLower);
                }
                else
                {
                    if (IsTrainerBattle())
                        StringAppend(dst, sText_FoePkmnPrefix);
                    else
                        StringAppend(dst, sText_WildPkmnPrefix);
                }
            }
            GetMonData(&GetBattlerParty(src[srcID + 1])[src[srcID + 2]], MON_DATA_NICKNAME, nickname);
            StringGet_Nickname(nickname);
            StringAppend(dst, nickname);
            srcID += 3;
            break;
        case B_BUFF_STAT: // stats
            StringAppend(dst, gStatNamesTable[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_SPECIES: // species name
            StringCopy(dst, GetSpeciesName(T1_READ_16(&src[srcID + 1])));
            srcID += 3;
            break;
        case B_BUFF_MON_NICK: // poke nick without prefix
            if (src[srcID + 2] == gBattlerPartyIndexes[src[srcID + 1]])
            {
                GetBattlerNick(src[srcID + 1], dst);
            }
            else if (gBattleScripting.illusionNickHack) // for STRINGID_ENEMYABOUTTOSWITCHPKMN
            {
                gBattleScripting.illusionNickHack = 0;
                IllusionNickHack(src[srcID + 1], src[srcID + 2], dst);
                StringGet_Nickname(dst);
            }
            else
            {
                GetMonData(&GetBattlerParty(src[srcID + 1])[src[srcID + 2]], MON_DATA_NICKNAME, dst);
                StringGet_Nickname(dst);
            }
            srcID += 3;
            break;
        case B_BUFF_NEGATIVE_FLAVOR: // flavor table
            StringAppend(dst, gPokeblockWasTooXStringTable[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_ABILITY: // ability names
            StringAppend(dst, gAbilitiesInfo[T1_READ_16(&src[srcID + 1])].name);
            srcID += 3;
            break;
        case B_BUFF_ITEM: // item name
            hword = T1_READ_16(&src[srcID + 1]);
            if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
            {
                if (hword == ITEM_ENIGMA_BERRY_E_READER)
                {
                    if (gLinkPlayers[gBattleScripting.multiplayerId].id == gPotentialItemEffectBattler)
                    {
                        StringCopy(dst, gEnigmaBerries[gPotentialItemEffectBattler].name);
                        StringAppend(dst, sText_BerrySuffix);
                    }
                    else
                    {
                        StringAppend(dst, sText_EnigmaBerry);
                    }
                }
                else
                {
                    CopyItemName(hword, dst);
                }
            }
            else
            {
                CopyItemName(hword, dst);
            }
            srcID += 3;
            break;
        }
    }
}

void BattlePutTextOnWindow(const u8 *text, u8 windowId)
{
    const struct BattleWindowText *textInfo = sBattleTextOnWindowsInfo[gBattleScripting.windowsType];
    bool32 copyToVram;
    struct TextPrinterTemplate printerTemplate;
    u8 speed;

    if (windowId & B_WIN_COPYTOVRAM)
    {
        windowId &= ~B_WIN_COPYTOVRAM;
        copyToVram = FALSE;
    }
    else
    {
        FillWindowPixelBuffer(windowId, textInfo[windowId].fillValue);
        copyToVram = TRUE;
    }

    printerTemplate.currentChar = text;
    printerTemplate.type = WINDOW_TEXT_PRINTER;
    printerTemplate.windowId = windowId;
    printerTemplate.fontId = textInfo[windowId].fontId;
    printerTemplate.x = textInfo[windowId].x;
    printerTemplate.y = textInfo[windowId].y;
    printerTemplate.currentX = printerTemplate.x;
    printerTemplate.currentY = printerTemplate.y;
    printerTemplate.letterSpacing = textInfo[windowId].letterSpacing;
    printerTemplate.lineSpacing = textInfo[windowId].lineSpacing;
    printerTemplate.color = textInfo[windowId].color;

    if (B_WIN_MOVE_NAME_1 <= windowId && windowId <= B_WIN_MOVE_NAME_4)
    {
        // We cannot check the actual width of the window because
        // B_WIN_MOVE_NAME_1 and B_WIN_MOVE_NAME_3 are 16 wide for
        // Z-move details.
        if (gBattleStruct->zmove.viewing && windowId == B_WIN_MOVE_NAME_1)
            printerTemplate.fontId = GetFontIdToFit(text, printerTemplate.fontId, printerTemplate.letterSpacing, 16 * TILE_WIDTH);
        else
            printerTemplate.fontId = GetFontIdToFit(text, printerTemplate.fontId, printerTemplate.letterSpacing, 8 * TILE_WIDTH);
    }

    if (printerTemplate.x == 0xFF)
    {
        u32 width = GetBattleWindowTemplatePixelWidth(gBattleScripting.windowsType, windowId);
        s32 alignX = GetStringCenterAlignXOffsetWithLetterSpacing(printerTemplate.fontId, printerTemplate.currentChar, width, printerTemplate.letterSpacing);
        printerTemplate.x = printerTemplate.currentX = alignX;
    }

    if (windowId == ARENA_WIN_JUDGMENT_TEXT || windowId == B_WIN_OAK_OLD_MAN)
        gTextFlags.useAlternateDownArrow = FALSE;
    else
        gTextFlags.useAlternateDownArrow = TRUE;

    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED) || gTestRunnerEnabled || (HasAnyBattleFlags(BATTLE_TYPE_POKEDUDE) && windowId != B_WIN_OAK_OLD_MAN))
        gTextFlags.autoScroll = TRUE;
    else
        gTextFlags.autoScroll = FALSE;

    if (windowId == B_WIN_MSG || windowId == ARENA_WIN_JUDGMENT_TEXT || windowId == B_WIN_OAK_OLD_MAN)
    {
        if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
            speed = 1;
        else if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED))
            speed = sRecordedBattleTextSpeeds[GetTextSpeedInRecordedBattle()];
        else
            speed = GetPlayerTextSpeedDelay();

        gTextFlags.canABSpeedUpPrint = 1;
    }
    else
    {
        speed = textInfo[windowId].speed;
        gTextFlags.canABSpeedUpPrint = 0;
    }

    AddTextPrinter(&printerTemplate, speed, NULL);

    if (copyToVram)
    {
        PutWindowTilemap(windowId);
        CopyWindowToVram(windowId, COPYWIN_FULL);
    }
}

void SetPPNumbersPaletteInMoveSelection(enum BattlerId battler)
{
    struct ChooseMoveStruct *chooseMoveStruct = (struct ChooseMoveStruct *)(&gBattleResources->bufferA[battler][4]);
    const u16 *palPtr = gPPTextPalette;
    u8 var;

    if (!gBattleStruct->zmove.viewing)
        var = GetCurrentPPToMaxPPState(chooseMoveStruct->currentPP[gMoveSelectionCursor[battler]],
                         chooseMoveStruct->maxPP[gMoveSelectionCursor[battler]]);
    else
        var = 3;

    gPlttBufferUnfaded[BG_PLTT_ID(5) + 12] = palPtr[(var * 2) + 0];
    gPlttBufferUnfaded[BG_PLTT_ID(5) + 11] = palPtr[(var * 2) + 1];

    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(5) + 12], &gPlttBufferFaded[BG_PLTT_ID(5) + 12], PLTT_SIZEOF(1));
    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(5) + 11], &gPlttBufferFaded[BG_PLTT_ID(5) + 11], PLTT_SIZEOF(1));
}

u8 GetCurrentPPToMaxPPState(u8 currentPP, u8 maxPP)
{
    if (maxPP == currentPP)
    {
        return 3;
    }
    else if (maxPP <= 2)
    {
        if (currentPP > 1)
            return 3;
        else
            return 2 - currentPP;
    }
    else if (maxPP <= 7)
    {
        if (currentPP > 2)
            return 3;
        else
            return 2 - currentPP;
    }
    else
    {
        if (currentPP == 0)
            return 2;
        if (currentPP <= maxPP / 4)
            return 1;
        if (currentPP > maxPP / 2)
            return 3;
    }

    return 0;
}
