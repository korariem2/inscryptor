/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for battle start and the fair hand
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

static int hand_has_playable(const struct battle *b)
{
    for (size_t i = 1; i < b->hand_count; i++) {
        if (battle_is_playable(&b->hand[i]))
            return 1;
    }
    return 0;
}

Test(fair_hand, squirrel_plus_three_in_deck_order)
{
    static const char *const ids[] = {"stoat", "wolf", "grizzly", "moose"};
    struct battle b;

    start_battle(&b, ids, 4, 0);
    cr_assert_eq(b.hand_count, 4);
    cr_assert_str_eq(b.hand[0].id, "squirrel");
    cr_assert_str_eq(b.hand[1].id, "stoat");
    cr_assert_str_eq(b.hand[2].id, "wolf");
    cr_assert_str_eq(b.hand[3].id, "grizzly");
    cr_assert_eq(b.side_count, SIDE_DECK_SIZE - 1);
    cr_assert_eq(b.main_count, 1);
    cr_assert_eq(b.phase, PHASE_HOST_SETUP);
    cr_assert_eq(b.turn, 0);
    cr_assert(log_has(&b, "Opening hand: Squirrel, Stoat, Wolf, Grizzly."));
}

Test(fair_hand, playable_cards)
{
    struct card coyote = test_card("coyote");
    struct card squirrel = test_card("squirrel");
    struct card stoat = test_card("stoat");
    struct card wolf = test_card("wolf");

    cr_assert(battle_is_playable(&squirrel));
    cr_assert(battle_is_playable(&stoat));
    cr_assert_not(battle_is_playable(&wolf));
    cr_assert_not(battle_is_playable(&coyote));
}

Test(fair_hand, playable_guaranteed_over_200_seeds)
{
    static const char *const ids[] = {"grizzly", "moose", "wolf", "adder",
        "grizzly", "moose", "wolf", "stoat", "grizzly", "moose"};
    struct card deck[10];
    struct battle b;

    for (int i = 0; i < 10; i++)
        deck[i] = test_card(ids[i]);
    for (unsigned int seed = 1; seed <= 200; seed++) {
        struct battle_setup setup = {deck, 10, NULL, 0, seed};

        cr_assert_eq(battle_start(&b, test_db(), &setup), 0);
        cr_assert(hand_has_playable(&b), "seed %u: no playable card", seed);
        cr_assert_eq(b.hand_count, 4);
        cr_assert_eq(b.main_count, 7);
    }
}

Test(fair_hand, bone_cards_do_not_count)
{
    static const char *const ids[] = {"coyote", "coyote", "coyote", "wolf",
        "stoat"};
    struct battle b;

    start_battle(&b, ids, 5, 0);
    cr_assert(hand_has_playable(&b));
    cr_assert_eq(b.hand_count, 4);
    cr_assert_eq(b.main_count, 2);
}

Test(fair_hand, small_deck_and_no_playable_card)
{
    static const char *const one[] = {"wolf"};
    static const char *const none[] = {"wolf", "grizzly", "moose", "wolf"};
    struct battle b;

    start_battle(&b, one, 1, 0);
    cr_assert_eq(b.hand_count, 2);
    cr_assert_eq(b.main_count, 0);
    start_battle(&b, none, 4, 0);
    cr_assert_eq(b.hand_count, 4);
    cr_assert_not(hand_has_playable(&b));
}

Test(battle_start, invalid_setups_are_refused)
{
    static const enum item four[] = {ITEM_PLIERS, ITEM_PLIERS, ITEM_PLIERS,
        ITEM_PLIERS};
    struct card deck[DECK_MAX + 1] = {0};
    struct card_db empty = {NULL, 0};
    struct battle_setup too_big = {deck, DECK_MAX + 1, NULL, 0, 1};
    struct battle_setup items = {deck, 0, four, 4, 1};
    struct battle_setup fine = {deck, 0, four, 3, 1};
    struct battle b;

    cr_assert_eq(battle_start(&b, test_db(), &too_big), -1);
    cr_assert_eq(battle_start(&b, test_db(), &items), -1);
    cr_assert_eq(battle_start(&b, &empty, &fine), -1);
    cr_assert_eq(battle_start(&b, test_db(), &fine), 0);
    cr_assert_eq(b.item_count, 3);
}
