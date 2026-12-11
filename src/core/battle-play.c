/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: host placement, draws, playing cards, sacrifices
*/

#include <string.h>
#include "battle-rules.h"

/* Free slot for a host card, or NULL with the error in result. */
static struct unit *host_slot(struct battle *b, int lane, int to_queue,
    struct move_result *result)
{
    struct unit *slot;

    if (!lane_ok(lane)) {
        *result = move_error("There is no lane %d.", lane + 1);
        return NULL;
    }
    slot = to_queue ? &b->host_queue[lane] : &b->host_row[lane];
    if (slot->present) {
        *result = move_error("This slot of lane %d is taken.", lane + 1);
        return NULL;
    }
    return slot;
}

struct move_result battle_host_place(struct battle *b, const char *card_id,
    int lane, int to_queue, int force)
{
    struct move_result result;
    const struct card *card;
    struct unit *slot;

    if (!move_begin(b, &result))
        return result;
    card = card_db_find(b->db, card_id);
    if (card == NULL)
        return move_error("Unknown card \"%s\".", card_id ? card_id : "");
    slot = host_slot(b, lane, to_queue, &result);
    if (slot == NULL)
        return result;
    if (b->phase == PHASE_PLAYER_TURN && rule_broken(b, force, &result,
        "It is the player's turn, not the host's."))
        return result;
    unit_set(slot, card, b->turn);
    battle_note(b, "Host placed %s in %s%d.", card->name,
        to_queue ? "the queue of lane " : "lane ", lane + 1);
    return result;
}

static int draw_error(const struct battle *b, enum deck_choice deck,
    struct move_result *result)
{
    if (deck == DECK_MAIN && b->main_count == 0)
        *result = move_error("The main deck is empty.");
    else if (deck != DECK_MAIN && b->side_count == 0)
        *result = move_error("The side deck is empty.");
    else if (b->hand_count >= HAND_MAX)
        *result = move_error("The hand is full.");
    else
        return 0;
    return 1;
}

static void take_card(struct battle *b, enum deck_choice deck)
{
    if (deck == DECK_MAIN) {
        b->main_count--;
        b->hand[b->hand_count] = b->main_deck[b->main_count];
    } else {
        b->side_count--;
        b->hand[b->hand_count] = *battle_squirrel(b);
    }
    b->hand_count++;
}

struct move_result battle_draw(struct battle *b, enum deck_choice deck,
    int force)
{
    struct move_result result;

    if (!move_begin(b, &result) || draw_error(b, deck, &result))
        return result;
    if (b->phase != PHASE_PLAYER_TURN && rule_broken(b, force, &result,
        "Cards are drawn during the player's turn."))
        return result;
    if (b->has_drawn && rule_broken(b, force, &result,
        "The player already drew this turn."))
        return result;
    take_card(b, deck);
    b->has_drawn = 1;
    battle_note(b, "Player drew %s from the %s deck.",
        b->hand[b->hand_count - 1].name, deck == DECK_MAIN ? "main" : "side");
    return result;
}

static int sacrifice_value(const struct unit *unit)
{
    return (unit->card.sigils & SIGIL_WORTHY_SACRIFICE) ? 3 : 1;
}

static int play_error(const struct battle *b, size_t hand_index, int lane,
    unsigned int sacrifices, struct move_result *result)
{
    const struct unit *target;

    if (hand_index >= b->hand_count)
        *result = move_error("No card at position %zu in the hand.",
            hand_index + 1);
    else if (!lane_ok(lane))
        *result = move_error("There is no lane %d.", lane + 1);
    else if (sacrifices & ~((1u << LANE_COUNT) - 1))
        *result = move_error("Sacrifices must be in lanes 1 to 4.");
    for (int i = 0; result->status == MOVE_DONE && i < LANE_COUNT; i++) {
        if ((sacrifices & (1u << i)) && !b->player_row[i].present)
            *result = move_error("No card to sacrifice in lane %d.", i + 1);
    }
    if (result->status != MOVE_DONE)
        return 1;
    target = &b->player_row[lane];
    if (target->present && (!(sacrifices & (1u << lane))
        || (target->card.sigils & SIGIL_MANY_LIVES)))
        *result = move_error("Lane %d is taken.", lane + 1);
    return result->status != MOVE_DONE;
}

/* Blood given by the sacrifices, and whether one of them is not needed. */
static int blood_of(const struct battle *b, unsigned int sacrifices,
    int need, int *extra)
{
    int blood = 0;

    for (int i = 0; i < LANE_COUNT; i++) {
        if (sacrifices & (1u << i))
            blood += sacrifice_value(&b->player_row[i]);
    }
    *extra = 0;
    for (int i = 0; i < LANE_COUNT; i++) {
        if ((sacrifices & (1u << i))
            && blood - sacrifice_value(&b->player_row[i]) >= need)
            *extra = 1;
    }
    return blood;
}

static int cost_broken(struct battle *b, const struct card *card,
    unsigned int sacrifices, int force, struct move_result *result)
{
    int need = card->cost_type == COST_BLOOD ? card->cost : 0;
    int extra = 0;
    int blood = blood_of(b, sacrifices, need, &extra);

    if (blood < need && rule_broken(b, force, result,
        "Not enough blood: %d needed, %d sacrificed.", need, blood))
        return 1;
    if (extra && rule_broken(b, force, result,
        "More sacrifices than needed."))
        return 1;
    if (card->cost_type == COST_BONES && b->bones < card->cost
        && rule_broken(b, force, result,
        "Not enough bones: %d needed, %d available.", card->cost, b->bones))
        return 1;
    return 0;
}

static int play_broken(struct battle *b, const struct card *card,
    unsigned int sacrifices, int force, struct move_result *result)
{
    if (b->phase != PHASE_PLAYER_TURN && rule_broken(b, force, result,
        "Cards are played during the player's turn."))
        return 1;
    if (!b->has_drawn && rule_broken(b, force, result,
        "Draw a card before playing."))
        return 1;
    return cost_broken(b, card, sacrifices, force, result);
}

static void sacrifice_all(struct battle *b, unsigned int sacrifices)
{
    struct unit *unit;

    for (int i = 0; i < LANE_COUNT; i++) {
        unit = &b->player_row[i];
        if (!(sacrifices & (1u << i)))
            continue;
        battle_log_add(&b->log, "Player sacrificed Lane %d %s (player).", i + 1,
            unit->card.name);
        if (unit->card.sigils & SIGIL_MANY_LIVES)
            battle_log_add(&b->log, "Lane %d %s (player) survives the sacrifice "
                "(Many Lives).", i + 1, unit->card.name);
        else
            unit_die(b, PLAYER_SIDE, i);
    }
}

struct move_result battle_play(struct battle *b, size_t hand_index,
    int lane, unsigned int sacrifices, int force)
{
    struct move_result result;
    struct card card;

    if (!move_begin(b, &result)
        || play_error(b, hand_index, lane, sacrifices, &result))
        return result;
    card = b->hand[hand_index];
    if (play_broken(b, &card, sacrifices, force, &result))
        return result;
    memmove(&b->hand[hand_index], &b->hand[hand_index + 1],
        (b->hand_count - hand_index - 1) * sizeof(struct card));
    b->hand_count--;
    sacrifice_all(b, sacrifices);
    if (card.cost_type == COST_BONES)
        b->bones = b->bones > card.cost ? b->bones - card.cost : 0;
    unit_set(&b->player_row[lane], &card, b->turn);
    battle_note(b, "Player played %s in lane %d.", card.name, lane + 1);
    return result;
}
