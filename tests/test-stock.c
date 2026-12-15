/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the stock: categories, entries, quantities
*/

#include <criterion/criterion.h>
#include <stdio.h>
#include <string.h>
#include "battle-helpers.h"
#include "stock.h"

static struct stock stock;

static void setup_stock(void)
{
    stock_init(&stock);
}

static void assert_done(struct move_result result)
{
    cr_assert_eq(result.status, MOVE_DONE, "refused: %s", result.message);
}

static void assert_refused(struct move_result result, const char *word)
{
    cr_assert_eq(result.status, MOVE_ERROR, "should be refused");
    cr_assert_not_null(strstr(result.message, word),
        "message \"%s\" should mention \"%s\"", result.message, word);
}

Test(stock, categories, .init = setup_stock)
{
    assert_done(stock_add_category(&stock, "Cards"));
    assert_done(stock_add_category(&stock, "Gear"));
    assert_refused(stock_add_category(&stock, "Cards"), "already");
    assert_refused(stock_add_category(&stock, ""), "name");
    assert_refused(stock_add_category(&stock, "Bad\tname"), "printable");
    cr_assert_eq(stock.category_count, 2);
    assert_done(stock_rename_category(&stock, 1, "Table"));
    cr_assert_str_eq(stock.categories[1], "Table");
    assert_refused(stock_rename_category(&stock, 1, "Cards"), "already");
    assert_refused(stock_rename_category(&stock, 5, "X"), "No category");
}

Test(stock, category_limit, .init = setup_stock)
{
    char name[16];

    for (int i = 0; i < STOCK_CATEGORY_MAX; i++) {
        snprintf(name, sizeof(name), "C%d", i);
        assert_done(stock_add_category(&stock, name));
    }
    assert_refused(stock_add_category(&stock, "More"), "16");
}

Test(stock, entries_of_each_kind, .init = setup_stock)
{
    struct card stoat = test_card("stoat");

    assert_done(stock_add_category(&stock, "Cards"));
    assert_done(stock_add_category(&stock, "Gear"));
    assert_done(stock_add_card(&stock, 0, &stoat, 2));
    assert_done(stock_add_item(&stock, 1, ITEM_PLIERS, 1));
    assert_done(stock_add_other(&stock, 1, "Bell", 1));
    cr_assert_eq(stock.entry_count, 3);
    cr_assert_str_eq(stock.entries[0].name, "Stoat");
    cr_assert_str_eq(stock.entries[0].card_id, "stoat");
    cr_assert_str_eq(stock.entries[0].category, "Cards");
    cr_assert_eq(stock.entries[1].kind, STOCK_ITEM);
    cr_assert_str_eq(stock.entries[1].name, "Pliers");
    cr_assert_eq(stock.entries[2].kind, STOCK_OTHER);
}

Test(stock, the_first_entry_of_a_kind_says_caps_are_on, .init = setup_stock)
{
    struct card stoat = test_card("stoat");
    struct card wolf = test_card("wolf");

    stock_add_category(&stock, "Cards");
    cr_assert_not_null(strstr(stock_add_other(&stock, 0, "Bell", 1).message,
        "Bell"));
    cr_assert_null(strstr(stock_add_other(&stock, 0, "Mat", 1).message,
        "capped"));
    cr_assert_not_null(strstr(stock_add_card(&stock, 0, &stoat, 1).message,
        "capped"));
    cr_assert_null(strstr(stock_add_card(&stock, 0, &wolf, 1).message,
        "capped"));
    cr_assert_not_null(strstr(stock_add_item(&stock, 0, ITEM_PLIERS,
        1).message, "capped"));
}

Test(stock, entry_refusals, .init = setup_stock)
{
    struct card stoat = test_card("stoat");

    stock_add_category(&stock, "Cards");
    stock_add_category(&stock, "Gear");
    stock_add_card(&stock, 0, &stoat, 2);
    stock_add_item(&stock, 1, ITEM_PLIERS, 1);
    stock_add_other(&stock, 1, "Bell", 1);
    assert_refused(stock_add_card(&stock, 1, &stoat, 1), "already");
    assert_refused(stock_add_item(&stock, 0, ITEM_PLIERS, 1), "already");
    assert_refused(stock_add_other(&stock, 1, "Bell", 1), "already");
    assert_refused(stock_add_other(&stock, 1, "", 1), "name");
    assert_refused(stock_add_card(&stock, 7, &stoat, 1), "No category");
    assert_refused(stock_add_other(&stock, 1, "Mat", -1), "0");
    assert_refused(stock_add_other(&stock, 1, "Mat", 1000), "999");
}

Test(stock, renaming_a_category_moves_its_entries, .init = setup_stock)
{
    assert_done(stock_add_category(&stock, "Gear"));
    assert_done(stock_add_other(&stock, 0, "Bell", 1));
    assert_done(stock_rename_category(&stock, 0, "Table"));
    cr_assert_str_eq(stock.entries[0].category, "Table");
}

Test(stock, only_empty_categories_go, .init = setup_stock)
{
    assert_done(stock_add_category(&stock, "Gear"));
    assert_done(stock_add_category(&stock, "Empty"));
    assert_done(stock_add_other(&stock, 0, "Bell", 1));
    assert_refused(stock_remove_category(&stock, 0), "empty");
    assert_done(stock_remove_category(&stock, 1));
    cr_assert_eq(stock.category_count, 1);
}

Test(stock, quantity_floor_is_what_is_in_use, .init = setup_stock)
{
    assert_done(stock_add_category(&stock, "Gear"));
    assert_done(stock_add_other(&stock, 0, "Bell", 3));
    assert_done(stock_set_quantity(&stock, 0, 1, 1));
    cr_assert_eq(stock.entries[0].quantity, 1);
    assert_refused(stock_set_quantity(&stock, 0, 0, 1), "in use");
    assert_refused(stock_set_quantity(&stock, 0, 1000, 0), "999");
    assert_refused(stock_remove_entry(&stock, 0, 1), "in use");
    assert_done(stock_remove_entry(&stock, 0, 0));
    cr_assert_eq(stock.entry_count, 0);
}

Test(stock, rows_group_entries_under_categories, .init = setup_stock)
{
    struct stock_row rows[STOCK_ROW_MAX];

    assert_done(stock_add_category(&stock, "Cards"));
    assert_done(stock_add_category(&stock, "Gear"));
    assert_done(stock_add_other(&stock, 1, "Bell", 1));
    assert_done(stock_add_other(&stock, 0, "Spare box", 1));
    assert_done(stock_add_other(&stock, 1, "Mat", 1));
    cr_assert_eq(stock_list_rows(&stock, rows, STOCK_ROW_MAX), 5);
    cr_assert(rows[0].is_category && rows[0].index == 0);
    cr_assert(!rows[1].is_category && rows[1].index == 1);
    cr_assert(rows[2].is_category && rows[2].index == 1);
    cr_assert(!rows[3].is_category && rows[3].index == 0);
    cr_assert(!rows[4].is_category && rows[4].index == 2);
    cr_assert_eq(stock_list_rows(&stock, rows, 2), 2);
}
