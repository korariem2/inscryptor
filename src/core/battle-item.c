/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: using items
*/

#include <string.h>
#include "battle-rules.h"

static int item_slot(const struct battle *b, enum item item)
{
    for (size_t i = 0; i < b->item_count; i++) {
        if (b->items[i] == item)
            return (int)i;
    }
    return -1;
}

static int item_error(const struct battle *b, enum item item, int lane,
    struct move_result *result)
{
    const char *name = item_name(item);

    if (item_slot(b, item) < 0)
        *result = move_error("The player has no %s.", name ? name : "such item");
    else if (item == ITEM_SCISSORS
        && (!lane_ok(lane) || !b->host_row[lane].present))
        *result = move_error("No host card in lane %d to cut.", lane + 1);
    else if (item == ITEM_SQUIRREL_BOTTLE && b->hand_count >= HAND_MAX)
        *result = move_error("The hand is full.");
    else if (item == ITEM_SQUIRREL_BOTTLE && b->squirrels_left == 0)
        *result = move_error("No Squirrel card left in the stock for "
            "Squirrel Bottle.");
    return result->status != MOVE_DONE;
}

static void apply_item(struct battle *b, enum item item, int lane)
{
    if (item == ITEM_PLIERS) {
        battle_note(b, "Player used Pliers: 1 damage to the host. Scale: %d",
            b->scale + 1);
        battle_scale_add(b, 1);
    } else if (item == ITEM_HOURGLASS) {
        b->skip_host_turn = 1;
        battle_note(b, "Player used Hourglass: the host skips their next "
            "turn.");
    } else if (item == ITEM_SQUIRREL_BOTTLE) {
        b->hand[b->hand_count++] = *battle_squirrel(b);
        b->bottle_squirrels++;
        if (b->squirrels_left > 0)
            b->squirrels_left--;
        battle_note(b, "Player used Squirrel Bottle: a Squirrel joins the "
            "hand.");
    } else {
        battle_note(b, "Player used Scissors on Lane %d %s (host).", lane + 1,
            b->host_row[lane].card.name);
        unit_die(b, HOST_SIDE, lane);
    }
}

struct move_result battle_use_item(struct battle *b, enum item item,
    int lane, int force)
{
    struct move_result result;
    int slot;

    if (!move_begin(b, &result) || item_error(b, item, lane, &result))
        return result;
    if (b->phase != PHASE_PLAYER_TURN && rule_broken(b, force, &result,
        "Items are used during the player's turn."))
        return result;
    if (item == ITEM_HOURGLASS && b->skip_host_turn && rule_broken(b, force,
        &result, "An Hourglass is already active: the host skips only one "
        "turn."))
        return result;
    slot = item_slot(b, item);
    memmove(&b->items[slot], &b->items[slot + 1],
        (b->item_count - (size_t)slot - 1) * sizeof(enum item));
    b->item_count--;
    apply_item(b, item, lane);
    return result;
}
