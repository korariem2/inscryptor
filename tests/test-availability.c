/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for availability: stock quantity minus copies in use
*/

#include <criterion/criterion.h>
#include "battle-helpers.h"
#include "run-helpers.h"
#include "stock.h"

static struct starter_deck starter;
static struct run run;
static struct stock stock;

static void setup_caps(void)
{
    struct card stoat = test_card("stoat");
    struct card squirrel = test_card("squirrel");

    test_starter(&starter);
    run_new(&run, &starter);
    stock_init(&stock);
    stock_add_category(&stock, "Cards");
    stock_add_card(&stock, 0, &stoat, 2);
    stock_add_card(&stock, 0, &squirrel, 12);
}

Test(availability, two_in_stock_one_in_the_deck, .init = setup_caps)
{
    cr_assert_eq(stock_card_in_use(&run, NULL, "stoat"), 1);
    cr_assert_eq(stock_card_available(&stock, &run, NULL, "stoat"), 1);
}

Test(availability, a_card_without_entry_has_none, .init = setup_caps)
{
    cr_assert_eq(stock_card_available(&stock, &run, NULL, "wolf"), 0);
    cr_assert_eq(stock_card_available(&stock, &run, NULL, "grizzly"), 0);
}

Test(availability, empty_stock_is_uncapped)
{
    struct stock empty;

    test_starter(&starter);
    run_new(&run, &starter);
    stock_init(&empty);
    stock_add_category(&empty, "Gear");
    stock_add_other(&empty, 0, "Bell", 1);
    cr_assert_eq(stock_card_available(&empty, &run, NULL, "stoat"),
        STOCK_UNCAPPED);
    cr_assert_eq(stock_item_available(&empty, &run, ITEM_PLIERS),
        STOCK_UNCAPPED);
}

Test(availability, host_cards_count_during_a_battle, .init = setup_caps)
{
    static const char *const ids[] = {"wolf", "wolf", "wolf", "wolf"};
    struct battle b;

    start_battle(&b, ids, 4, 0);
    put_host(&b, "stoat", 0);
    cr_assert_eq(stock_card_available(&stock, &run, &b, "stoat"), 0);
    put_queue(&b, "stoat", 1);
    cr_assert_eq(stock_card_available(&stock, &run, &b, "stoat"), 0);
    cr_assert_eq(stock_card_in_use(&run, &b, "stoat"), 3);
    cr_assert_eq(stock_card_available(&stock, &run, NULL, "stoat"), 1);
}

Test(availability, squirrels_of_the_side_deck_and_bottle, .init = setup_caps)
{
    static const char *const ids[] = {"wolf", "wolf", "wolf", "wolf"};
    struct battle b;

    cr_assert_eq(stock_card_available(&stock, &run, NULL, "squirrel"), 12);
    start_battle(&b, ids, 4, 0);
    cr_assert_eq(stock_card_available(&stock, &run, &b, "squirrel"), 2);
    b.bottle_squirrels = 1;
    cr_assert_eq(stock_card_available(&stock, &run, &b, "squirrel"), 1);
}

Test(availability, items_held_are_in_use, .init = setup_caps)
{
    cr_assert_eq(stock_item_available(&stock, &run, ITEM_PLIERS),
        STOCK_UNCAPPED);
    stock_add_item(&stock, 0, ITEM_PLIERS, 2);
    cr_assert_eq(stock_item_in_use(&run, ITEM_PLIERS), 1);
    cr_assert_eq(stock_item_available(&stock, &run, ITEM_PLIERS), 1);
    cr_assert_eq(stock_item_available(&stock, &run, ITEM_HOURGLASS), 0);
}

Test(availability, entry_in_use_by_kind, .init = setup_caps)
{
    stock_add_item(&stock, 0, ITEM_SCISSORS, 1);
    stock_add_other(&stock, 0, "Bell", 1);
    cr_assert_eq(stock_entry_in_use(&stock, &run, NULL, 0), 1);
    cr_assert_eq(stock_entry_in_use(&stock, &run, NULL, 2), 1);
    cr_assert_eq(stock_entry_in_use(&stock, &run, NULL, 3), 0);
}
