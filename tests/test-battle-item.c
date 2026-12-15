/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for items
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

static void ready_with(struct battle *b, enum item item)
{
    enum item items[1] = {item};

    start_battle_with_items(b, items, 1);
}

Test(item, pliers_deal_one_damage_to_the_host)
{
    struct battle b;

    ready_with(&b, ITEM_PLIERS);
    cr_assert_eq(battle_use_item(&b, ITEM_PLIERS, 0, 0).status, MOVE_DONE);
    cr_assert_eq(b.scale, 1);
    cr_assert_eq(b.item_count, 0);
    cr_assert(log_has(&b, "Player used Pliers: 1 damage to the host. Scale: 1"));
}

Test(item, pliers_can_win_the_battle)
{
    struct battle b;

    ready_with(&b, ITEM_PLIERS);
    b.scale = 4;
    battle_use_item(&b, ITEM_PLIERS, 0, 0);
    cr_assert_eq(b.winner, WINNER_PLAYER);
    cr_assert_eq(b.phase, PHASE_OVER);
}

Test(item, hourglass_skips_one_host_turn)
{
    struct battle b;

    ready_with(&b, ITEM_HOURGLASS);
    put_host(&b, "grizzly", 0);
    put_queue(&b, "wolf", 1);
    cr_assert_eq(battle_use_item(&b, ITEM_HOURGLASS, 0, 0).status, MOVE_DONE);
    battle_ring_bell(&b, 0);
    cr_assert(log_has(&b, "Host skips this turn (Hourglass)."));
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    cr_assert_eq(b.turn, 2);
    cr_assert_eq(b.scale, 0);
    cr_assert(b.host_queue[1].present);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.phase, PHASE_HOST_TURN);
    cr_assert_not(b.host_queue[1].present);
}

Test(item, squirrel_bottle_adds_a_squirrel)
{
    struct battle b;
    size_t hand = 0;
    int side = 0;

    ready_with(&b, ITEM_SQUIRREL_BOTTLE);
    hand = b.hand_count;
    side = b.side_count;
    cr_assert_eq(battle_use_item(&b, ITEM_SQUIRREL_BOTTLE, 0, 0).status,
        MOVE_DONE);
    cr_assert_eq(b.hand_count, hand + 1);
    cr_assert_str_eq(b.hand[hand].id, "squirrel");
    cr_assert_eq(b.side_count, side);
}

Test(item, squirrel_bottle_is_uncapped_by_default)
{
    struct battle b;

    ready_with(&b, ITEM_SQUIRREL_BOTTLE);
    cr_assert_eq(b.squirrels_left, -1);
    cr_assert_eq(b.bottle_squirrels, 0);
}

Test(item, squirrel_bottle_needs_a_squirrel_in_stock)
{
    struct battle b;
    struct move_result result;

    ready_with(&b, ITEM_SQUIRREL_BOTTLE);
    b.squirrels_left = 0;
    result = battle_use_item(&b, ITEM_SQUIRREL_BOTTLE, 0, 1);
    cr_assert_eq(result.status, MOVE_ERROR);
    cr_assert_not_null(strstr(result.message, "stock"), "%s",
        result.message);
    b.squirrels_left = 1;
    cr_assert_eq(battle_use_item(&b, ITEM_SQUIRREL_BOTTLE, 0, 0).status,
        MOVE_DONE);
    cr_assert_eq(b.squirrels_left, 0);
    cr_assert_eq(b.bottle_squirrels, 1);
}

Test(item, scissors_destroy_a_host_card)
{
    struct battle b;

    ready_with(&b, ITEM_SCISSORS);
    cr_assert_eq(battle_use_item(&b, ITEM_SCISSORS, 2, 1).status, MOVE_ERROR);
    cr_assert_eq(b.item_count, 1);
    put_host(&b, "grizzly", 2);
    cr_assert_eq(battle_use_item(&b, ITEM_SCISSORS, 2, 0).status, MOVE_DONE);
    cr_assert_not(b.host_row[2].present);
    cr_assert(log_has(&b, "Player used Scissors on Lane 3 Grizzly (host)."));
    cr_assert(log_has(&b, "Lane 3 Grizzly (host) died."));
}

Test(item, item_not_held_is_an_error)
{
    struct battle b;

    ready_with(&b, ITEM_PLIERS);
    cr_assert_eq(battle_use_item(&b, ITEM_HOURGLASS, 0, 1).status,
        MOVE_ERROR);
    cr_assert_eq(b.item_count, 1);
}

Test(item, items_are_used_on_the_player_turn)
{
    struct battle b;

    ready_with(&b, ITEM_PLIERS);
    battle_ring_bell(&b, 0);
    cr_assert_eq(battle_use_item(&b, ITEM_PLIERS, 0, 0).status,
        MOVE_WARNING);
    cr_assert_eq(battle_use_item(&b, ITEM_PLIERS, 0, 1).status, MOVE_DONE);
    cr_assert(log_has(&b,
        "Player used Pliers: 1 damage to the host. Scale: 1 [override]"));
}

Test(item, scissors_need_a_real_lane)
{
    struct battle b;

    ready_with(&b, ITEM_SCISSORS);
    cr_assert_eq(battle_use_item(&b, ITEM_SCISSORS, -1, 1).status,
        MOVE_ERROR);
    cr_assert_eq(battle_use_item(&b, ITEM_SCISSORS, LANE_COUNT, 1).status,
        MOVE_ERROR);
    cr_assert_eq(b.item_count, 1);
}

Test(item, squirrel_bottle_with_a_full_hand)
{
    struct battle b;

    ready_with(&b, ITEM_SQUIRREL_BOTTLE);
    b.hand_count = HAND_MAX;
    cr_assert_eq(battle_use_item(&b, ITEM_SQUIRREL_BOTTLE, 0, 1).status,
        MOVE_ERROR);
    cr_assert_eq(b.item_count, 1);
    cr_assert_eq(b.hand_count, HAND_MAX);
}

Test(item, second_hourglass_warns_while_one_is_active)
{
    static const enum item two[] = {ITEM_HOURGLASS, ITEM_HOURGLASS};
    struct battle b;
    struct move_result result;

    start_battle_with_items(&b, two, 2);
    battle_use_item(&b, ITEM_HOURGLASS, 0, 0);
    result = battle_use_item(&b, ITEM_HOURGLASS, 0, 0);
    cr_assert_eq(result.status, MOVE_WARNING);
    cr_assert_not_null(strstr(result.message, "Hourglass"));
    cr_assert_eq(b.item_count, 1);
    cr_assert_eq(battle_use_item(&b, ITEM_HOURGLASS, 0, 1).status, MOVE_DONE);
    cr_assert_eq(b.item_count, 0);
    battle_ring_bell(&b, 0);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.phase, PHASE_HOST_TURN, "only one host turn is skipped");
}
