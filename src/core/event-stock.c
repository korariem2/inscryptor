/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** stock events: Items, Duplicate
*/

#include "events.h"

static int item_offered(const struct stock *stock, const struct run *run,
    enum item item)
{
    int available = stock_item_available(stock, run, item);

    return available == STOCK_UNCAPPED || available > 0;
}

size_t event_items_offer(const struct stock *stock, const struct run *run,
    struct rng *rng, enum item *offer)
{
    enum item kinds[ITEM_KIND_COUNT];
    size_t count = 0;
    size_t picked = 0;
    size_t pick;
    enum item swap;

    for (int item = ITEM_PLIERS; item <= ITEM_SCISSORS; item++) {
        if (item_offered(stock, run, item))
            kinds[count++] = item;
    }
    for (; picked < ITEM_OFFER_COUNT && picked < count; picked++) {
        pick = picked + rng_below(rng, count - picked);
        swap = kinds[picked];
        kinds[picked] = kinds[pick];
        kinds[pick] = swap;
        offer[picked] = kinds[picked];
    }
    return picked;
}

struct move_result event_items_take(struct run *run, const struct stock *stock,
    enum item item)
{
    if (item_name(item) == NULL)
        return move_result_make(MOVE_ERROR, "Unknown item.");
    if (!item_offered(stock, run, item))
        return move_result_make(MOVE_ERROR, "No %s left in the stock.",
            item_name(item));
    if (run->item_count >= ITEM_MAX)
        return move_result_make(MOVE_ERROR, "The player already holds %d "
            "items.", ITEM_MAX);
    run->items[run->item_count] = item;
    run->item_count++;
    return move_result_make(MOVE_DONE, "Items: the player takes %s.",
        item_name(item));
}

struct move_result event_duplicate(struct run *run, const struct stock *stock,
    size_t index)
{
    struct card copy;
    struct move_result result;

    if (index >= run->deck_count)
        return move_result_make(MOVE_ERROR, "No card there.");
    copy = run->deck[index];
    if (stock_card_available(stock, run, NULL, copy.id) == 0) {
        result = run_add_teeth(run, DUPLICATE_TEETH);
        if (result.status != MOVE_DONE)
            return result;
        return move_result_make(MOVE_DONE, "Duplicate: no %s left in the "
            "stock, the player gets %d teeth instead.", copy.name,
            DUPLICATE_TEETH);
    }
    result = run_deck_add(run, &copy);
    if (result.status != MOVE_DONE)
        return result;
    return move_result_make(MOVE_DONE, "Duplicate: a copy of %s joins the "
        "deck.", copy.name);
}
