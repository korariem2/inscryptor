/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** scripted battle: the log must match tests/fixtures/battle-script.log
*/

#include <criterion/criterion.h>
#include <stdio.h>
#include <string.h>
#include "battle-helpers.h"

#define EXPECTED "tests/fixtures/battle-script.log"

static void play_turn_one(struct battle *b)
{
    cr_assert_eq(battle_host_place(b, "bullfrog", 0, 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_host_place(b, "stoat", 2, 1, 0).status, MOVE_DONE);
    cr_assert_eq(battle_host_end_turn(b).status, MOVE_DONE);
    cr_assert_eq(battle_draw(b, DECK_MAIN, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 0, 1, 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 1, 1, 1u << 1, 0).status, MOVE_DONE);
    cr_assert_eq(battle_ring_bell(b, 0).status, MOVE_DONE);
    cr_assert_eq(battle_host_end_turn(b).status, MOVE_DONE);
}

/* Hand at turn 2: Stoat, Wolf, Wolf Cub, then the drawn Squirrel. */
static void play_turn_two(struct battle *b)
{
    cr_assert_eq(battle_draw(b, DECK_SIDE, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 3, 0, 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 2, 3, 1u << 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_use_item(b, ITEM_PLIERS, 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 0, 2, 0, 0).status, MOVE_WARNING);
    cr_assert_eq(battle_play(b, 0, 2, 0, 1).status, MOVE_DONE);
    cr_assert_eq(battle_ring_bell(b, 0).status, MOVE_DONE);
    cr_assert_eq(battle_host_end_turn(b).status, MOVE_DONE);
}

/* Hand at turn 3: Wolf, then the drawn Coyote (4 bones, only 2). */
static void play_turn_three(struct battle *b)
{
    cr_assert_eq(battle_draw(b, DECK_MAIN, 0).status, MOVE_DONE);
    cr_assert_eq(battle_play(b, 1, 0, 0, 0).status, MOVE_WARNING);
    cr_assert_eq(battle_ring_bell(b, 0).status, MOVE_DONE);
    cr_assert_eq(b->winner, WINNER_PLAYER);
    cr_assert_eq(battle_draw(b, DECK_SIDE, 1).status, MOVE_ERROR);
}

static void compare_with_file(const struct battle *b)
{
    FILE *file = fopen(EXPECTED, "r");
    char line[LOG_LINE_SIZE + 2];
    size_t i = 0;

    cr_assert_not_null(file, "cannot open %s", EXPECTED);
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        cr_assert_lt(i, b->log.count, "log ends before line %zu: %s",
            i + 1, line);
        cr_assert_str_eq(b->log.lines[i], line, "line %zu differs", i + 1);
        i++;
    }
    fclose(file);
    cr_assert_eq(i, b->log.count, "log has %zu lines, file has %zu",
        b->log.count, i);
}

Test(script, full_battle_log_matches_the_expected_file)
{
    static const char *const ids[] = {"stoat", "sparrow", "wolf",
        "wolf_cub", "coyote"};
    struct card deck[5];
    enum item items[1] = {ITEM_PLIERS};
    struct battle_setup setup = {deck, 5, items, 1, 0};
    struct battle b;

    for (int i = 0; i < 5; i++)
        deck[i] = test_card(ids[i]);
    cr_assert_eq(battle_start(&b, test_db(), &setup), 0);
    play_turn_one(&b);
    play_turn_two(&b);
    play_turn_three(&b);
    compare_with_file(&b);
}
