/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** a run: the deck, items, teeth and lives that battles are part of
*/

#include <stdio.h>
#include <string.h>
#include "run.h"

void run_new(struct run *run, const struct starter_deck *starter)
{
    memset(run, 0, sizeof(*run));
    for (size_t i = 0; i < starter->count && i < DECK_MAX; i++)
        run->deck[run->deck_count++] = starter->cards[i];
    for (size_t i = 0; i < starter->item_count && i < ITEM_MAX; i++)
        run->items[run->item_count++] = starter->items[i];
    run->lives = RUN_LIVES;
}

void run_battle_setup(const struct run *run, unsigned int seed,
    struct battle_setup *setup)
{
    setup->deck = run->deck;
    setup->deck_count = run->deck_count;
    setup->items = run->items;
    setup->item_count = run->item_count;
    setup->seed = seed;
}

static void keep_items_left(struct run *run, const struct battle *b)
{
    memset(run->items, 0, sizeof(run->items));
    run->item_count = 0;
    for (size_t i = 0; i < b->item_count && i < ITEM_MAX; i++)
        run->items[run->item_count++] = b->items[i];
}

static void lose_life(struct run *run, char *message, size_t size)
{
    if (run->lives > 0)
        run->lives--;
    if (run->lives == 0)
        snprintf(message, size, "Run: battle lost, no lives left. The run "
            "is over.");
    else
        snprintf(message, size, "Run: battle lost, %d %s left.", run->lives,
            run->lives == 1 ? "life" : "lives");
}

int run_end_battle(struct run *run, const struct battle *b, char *message,
    size_t size)
{
    int overkill = b->scale - SCALE_LIMIT;

    if (b->phase != PHASE_OVER)
        return -1;
    keep_items_left(run, b);
    if (b->winner != WINNER_PLAYER) {
        lose_life(run, message, size);
        return 0;
    }
    if (overkill < 0)
        overkill = 0;
    if (run->teeth + overkill > TEETH_MAX)
        overkill = TEETH_MAX - run->teeth;
    run->teeth += overkill;
    snprintf(message, size, "Run: battle won, +%d teeth.", overkill);
    return 0;
}

int run_is_over(const struct run *run)
{
    return run->lives <= 0;
}

struct move_result run_add_teeth(struct run *run, int delta)
{
    struct move_result result = {MOVE_DONE, ""};
    int teeth = run->teeth + delta;

    if (teeth < 0 || teeth > TEETH_MAX) {
        result.status = MOVE_ERROR;
        snprintf(result.message, sizeof(result.message), "The teeth must "
            "stay between 0 and %d (now %d).", TEETH_MAX, run->teeth);
        return result;
    }
    run->teeth = teeth;
    snprintf(result.message, sizeof(result.message), "Teeth: %d.", teeth);
    return result;
}
