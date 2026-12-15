/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: start of a battle and the fair hand
*/

#include <string.h>
#include "battle-rules.h"

int battle_is_playable(const struct card *card)
{
    if (card->cost_type == COST_FREE)
        return 1;
    return card->cost_type == COST_BLOOD && card->cost == 1;
}

static int setup_valid(const struct card_db *db,
    const struct battle_setup *setup)
{
    if (setup->deck_count > DECK_MAX || setup->item_count > ITEM_MAX)
        return 0;
    if ((setup->deck_count > 0 && setup->deck == NULL)
        || (setup->item_count > 0 && setup->items == NULL))
        return 0;
    for (size_t i = 0; i < setup->item_count; i++) {
        if (item_name(setup->items[i]) == NULL)
            return 0;
    }
    return card_db_find(db, SQUIRREL_ID) != NULL;
}

/* deck[0] is the top card, stored last; shuffled unless seed is 0. */
static void fill_deck(struct battle *b, const struct battle_setup *setup)
{
    for (size_t i = 0; i < setup->deck_count; i++)
        b->main_deck[setup->deck_count - 1 - i] = setup->deck[i];
    b->main_count = setup->deck_count;
    if (setup->seed != 0)
        rng_shuffle(&b->rng, b->main_deck, b->main_count);
    for (size_t i = 0; i < setup->item_count; i++)
        b->items[i] = setup->items[i];
    b->item_count = setup->item_count;
}

/* If none of the dealt top cards is playable, swap one in from below. */
static void ensure_playable(struct battle *b, size_t dealt)
{
    size_t first = b->main_count - dealt;
    size_t candidates[DECK_MAX];
    size_t count = 0;
    size_t pick;
    struct card tmp;

    for (size_t i = first; i < b->main_count; i++) {
        if (battle_is_playable(&b->main_deck[i]))
            return;
    }
    for (size_t i = 0; i < first; i++) {
        if (battle_is_playable(&b->main_deck[i]))
            candidates[count++] = i;
    }
    if (count == 0)
        return;
    pick = candidates[rng_below(&b->rng, (unsigned int)count)];
    tmp = b->main_deck[b->main_count - 1];
    b->main_deck[b->main_count - 1] = b->main_deck[pick];
    b->main_deck[pick] = tmp;
}

static void log_hand(struct battle *b)
{
    char line[LOG_LINE_SIZE] = "Opening hand: ";
    size_t room;

    for (size_t i = 0; i < b->hand_count; i++) {
        room = sizeof(line) - strlen(line) - 1;
        strncat(line, b->hand[i].name, room);
        room = sizeof(line) - strlen(line) - 1;
        strncat(line, i + 1 < b->hand_count ? ", " : ".", room);
    }
    battle_log_add(&b->log, "%s", line);
}

static void deal_opening_hand(struct battle *b)
{
    size_t dealt = b->main_count < OPENING_MAIN_CARDS ?
        b->main_count : OPENING_MAIN_CARDS;

    b->hand[0] = *battle_squirrel(b);
    b->hand_count = 1;
    b->side_count = SIDE_DECK_SIZE - 1;
    ensure_playable(b, dealt);
    for (size_t i = 0; i < dealt; i++) {
        b->main_count--;
        b->hand[b->hand_count] = b->main_deck[b->main_count];
        b->hand_count++;
    }
    log_hand(b);
}

int battle_start(struct battle *b, const struct card_db *db,
    const struct battle_setup *setup)
{
    if (b == NULL || db == NULL || setup == NULL || !setup_valid(db, setup))
        return -1;
    memset(b, 0, sizeof(*b));
    b->db = db;
    b->warnings_on = 1;
    b->suffix = "";
    b->phase = PHASE_HOST_SETUP;
    b->squirrels_left = -1;
    rng_seed(&b->rng, setup->seed);
    fill_deck(b, setup);
    deal_opening_hand(b);
    return 0;
}
