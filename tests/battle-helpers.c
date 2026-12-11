/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** shared helpers for the battle engine tests
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

static struct card_db db;
static int db_loaded = 0;

const struct card_db *test_db(void)
{
    char err[256] = {0};

    if (!db_loaded) {
        cr_assert_eq(card_db_load("tests/fixtures/cards-battle.json", &db,
            err, sizeof(err)), 0, "test cards: %s", err);
        db_loaded = 1;
    }
    return &db;
}

struct card test_card(const char *id)
{
    const struct card *card = card_db_find(test_db(), id);

    cr_assert_not_null(card, "no test card \"%s\"", id);
    return *card;
}

static void start(struct battle *b, const char *const *ids, size_t count,
    const struct battle_setup *base)
{
    struct card deck[DECK_MAX];
    struct battle_setup setup = *base;

    for (size_t i = 0; i < count; i++)
        deck[i] = test_card(ids[i]);
    setup.deck = deck;
    setup.deck_count = count;
    cr_assert_eq(battle_start(b, test_db(), &setup), 0);
}

void start_battle(struct battle *b, const char *const *ids, size_t count,
    int to_player_turn)
{
    struct battle_setup setup = {NULL, 0, NULL, 0, 0};

    start(b, ids, count, &setup);
    if (to_player_turn)
        cr_assert_eq(battle_host_end_turn(b).status, MOVE_DONE);
}

void start_battle_with_items(struct battle *b, const enum item *items,
    size_t item_count)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat", "stoat"};
    struct battle_setup setup = {NULL, 0, items, item_count, 0};

    start(b, ids, 4, &setup);
    cr_assert_eq(battle_host_end_turn(b).status, MOVE_DONE);
    cr_assert_eq(battle_draw(b, DECK_SIDE, 0).status, MOVE_DONE);
}

static void put(struct unit *unit, const char *id, int turn)
{
    unit->present = 1;
    unit->card = test_card(id);
    unit->health = unit->card.health;
    unit->placed_turn = turn;
}

void put_player(struct battle *b, const char *id, int lane)
{
    put(&b->player_row[lane], id, b->turn);
}

void put_host(struct battle *b, const char *id, int lane)
{
    put(&b->host_row[lane], id, b->turn);
}

void put_queue(struct battle *b, const char *id, int lane)
{
    put(&b->host_queue[lane], id, b->turn);
}

int log_has(const struct battle *b, const char *line)
{
    for (size_t i = 0; i < b->log.count; i++) {
        if (strcmp(b->log.lines[i], line) == 0)
            return 1;
    }
    return 0;
}
