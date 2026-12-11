/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for starvation
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

/* Host setup with both decks empty; the next host_end_turn starves. */
static void empty_decks(struct battle *b)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat"};

    start_battle(b, ids, 3, 0);
    cr_assert_eq(b->main_count, 0);
    b->side_count = 0;
}

Test(starvation, first_card_goes_in_the_first_free_queue_slot)
{
    struct battle b;

    empty_decks(&b);
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.host_queue[0].card.name, "Starvation");
    cr_assert_eq(b.host_queue[0].card.attack, 1);
    cr_assert_eq(b.host_queue[0].health, 1);
    cr_assert_eq(b.has_drawn, 1);
    cr_assert(log_has(&b, "Both decks are empty: Starvation (1 ATK) "
        "appears in the queue of lane 1."));
    cr_assert_eq(battle_draw(&b, DECK_SIDE, 1).status, MOVE_ERROR);
}

Test(starvation, each_new_card_hits_harder)
{
    struct battle b;

    empty_decks(&b);
    battle_host_end_turn(&b);
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_eq(b.starvation_count, 2);
    cr_assert_eq(b.host_row[0].card.attack, 1);
    cr_assert_eq(b.host_queue[0].card.attack, 2);
}

Test(starvation, falls_back_to_the_front_row)
{
    struct battle b;

    empty_decks(&b);
    for (int lane = 0; lane < LANE_COUNT; lane++)
        put_queue(&b, "stoat", lane);
    put_host(&b, "stoat", 0);
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.host_row[1].card.name, "Starvation");
    cr_assert(log_has(&b, "Both decks are empty: Starvation (1 ATK) "
        "appears in lane 2."));
}

Test(starvation, no_room_on_the_host_side)
{
    struct battle b;

    empty_decks(&b);
    for (int lane = 0; lane < LANE_COUNT; lane++) {
        put_queue(&b, "stoat", lane);
        put_host(&b, "stoat", lane);
    }
    battle_host_end_turn(&b);
    cr_assert_eq(b.starvation_count, 1);
    cr_assert(log_has(&b, "Both decks are empty: Starvation finds no room "
        "on the host side."));
}
