/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: turns, evolutions, the queue and starvation
*/

#include <string.h>
#include "battle-rules.h"
#include "card-check.h"

static int add_capped(int value, int bonus)
{
    return value + bonus > STAT_MAX ? STAT_MAX : value + bonus;
}

/* "Elder <name>" (cut to fit), +1 ATK, +2 HP, without Fledgling. */
static void make_elder(const struct card *young, struct card *elder)
{
    *elder = *young;
    strcpy(elder->name, ELDER_PREFIX);
    strncat(elder->name, young->name,
        CARD_NAME_SIZE - 1 - strlen(ELDER_PREFIX));
    elder->attack = add_capped(young->attack, ELDER_ATTACK_BONUS);
    elder->health = add_capped(young->health, ELDER_HEALTH_BONUS);
    elder->sigils &= ~(unsigned int)SIGIL_FLEDGLING;
}

/* The evolved form of a unit: its card, an Elder, or NULL if unknown. */
static const struct card *evolved_form(const struct battle *b,
    const struct unit *unit, struct card *elder)
{
    if (unit->card.evolves_into[0] != '\0')
        return card_db_find(b->db, unit->card.evolves_into);
    make_elder(&unit->card, elder);
    return elder;
}

static void evolve_row(struct battle *b, int side)
{
    struct unit *row = side == PLAYER_SIDE ? b->player_row : b->host_row;
    const struct card *evolved;
    struct card elder;

    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (!row[lane].present
            || !(row[lane].card.sigils & SIGIL_FLEDGLING)
            || row[lane].placed_turn >= b->turn)
            continue;
        evolved = evolved_form(b, &row[lane], &elder);
        if (evolved == NULL) {
            battle_log_add(&b->log, "Lane %d %s (%s) cannot evolve: unknown "
                "card \"%s\".", lane + 1, row[lane].card.name,
                side_name(side), row[lane].card.evolves_into);
            continue;
        }
        battle_log_add(&b->log, "Lane %d %s (%s) evolved into %s.", lane + 1,
            row[lane].card.name, side_name(side), evolved->name);
        unit_set(&row[lane], evolved, b->turn);
    }
}

static void advance_queue(struct battle *b)
{
    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (!b->host_queue[lane].present || b->host_row[lane].present)
            continue;
        b->host_row[lane] = b->host_queue[lane];
        b->host_row[lane].placed_turn = b->turn;
        memset(&b->host_queue[lane], 0, sizeof(struct unit));
        battle_log_add(&b->log, "Lane %d %s (host) moved up from the queue.",
            lane + 1, b->host_row[lane].card.name);
    }
}

static struct unit *starvation_slot(struct battle *b, int *in_queue)
{
    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (!b->host_queue[lane].present) {
            *in_queue = 1;
            return &b->host_queue[lane];
        }
    }
    *in_queue = 0;
    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (!b->host_row[lane].present)
            return &b->host_row[lane];
    }
    return NULL;
}

static void starve(struct battle *b)
{
    struct card card = {.id = "starvation", .name = "Starvation",
        .cost_type = COST_FREE, .health = 1};
    int in_queue = 0;
    struct unit *slot = starvation_slot(b, &in_queue);
    int lane;

    b->starvation_count++;
    card.attack = b->starvation_count;
    if (slot == NULL) {
        battle_log_add(&b->log, "Both decks are empty: Starvation finds no "
            "room on the host side.");
        return;
    }
    unit_set(slot, &card, b->turn);
    lane = (int)(slot - (in_queue ? b->host_queue : b->host_row)) + 1;
    battle_log_add(&b->log, "Both decks are empty: Starvation (%d ATK) "
        "appears in %s%d.", card.attack, in_queue ? "the queue of lane " :
        "lane ", lane);
}

void battle_start_player_turn(struct battle *b)
{
    b->turn++;
    b->phase = PHASE_PLAYER_TURN;
    b->has_drawn = 0;
    battle_log_add(&b->log, "Turn %d: the player's turn.", b->turn);
    evolve_row(b, PLAYER_SIDE);
    if (b->main_count == 0 && b->side_count == 0) {
        starve(b);
        b->has_drawn = 1;
    }
}

void battle_start_host_turn(struct battle *b)
{
    if (b->skip_host_turn) {
        b->skip_host_turn = 0;
        battle_log_add(&b->log, "Host skips this turn (Hourglass).");
        battle_start_player_turn(b);
        return;
    }
    b->phase = PHASE_HOST_TURN;
    battle_log_add(&b->log, "Host's turn.");
    evolve_row(b, HOST_SIDE);
    advance_queue(b);
}

struct move_result battle_ring_bell(struct battle *b, int force)
{
    struct move_result result;

    if (!move_begin(b, &result))
        return result;
    if (b->phase != PHASE_PLAYER_TURN)
        return move_error("It is not the player's turn.");
    if (!b->has_drawn && rule_broken(b, force, &result,
        "Draw a card before ringing the bell."))
        return result;
    battle_note(b, "Player rang the bell.");
    battle_attack(b, PLAYER_SIDE);
    if (b->phase != PHASE_OVER)
        battle_start_host_turn(b);
    return result;
}

struct move_result battle_host_end_turn(struct battle *b)
{
    struct move_result result;

    if (!move_begin(b, &result))
        return result;
    if (b->phase == PHASE_HOST_SETUP) {
        battle_log_add(&b->log, "Host setup done.");
        battle_start_player_turn(b);
        return result;
    }
    if (b->phase != PHASE_HOST_TURN)
        return move_error("It is not the host's turn.");
    battle_log_add(&b->log, "Host's cards attack.");
    battle_attack(b, HOST_SIDE);
    if (b->phase != PHASE_OVER)
        battle_start_player_turn(b);
    return result;
}
