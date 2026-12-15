/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the Stock tab input
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"
#include "run-helpers.h"
#include "stock-input.h"

static struct starter_deck starter;
static struct run run;
static struct stock stock;
static struct stock_ui ui;
static struct stock_context ctx;

static void setup_stock_tab(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    stock_init(&stock);
    stock_ui_init(&ui);
    ctx = (struct stock_context){&stock, &run, test_db(), 0};
}

static void key(int code)
{
    stock_ui_key(&ui, &ctx, code);
}

static void press(const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        key(keys[i]);
}

static void type_quantity(const char *digits)
{
    for (int i = 0; i < 4; i++)
        key(UI_KEY_BACKSPACE);
    press(digits);
    key(UI_KEY_ENTER);
}

Test(stock_input, new_category_then_entries, .init = setup_stock_tab)
{
    press("kCards");
    key(UI_KEY_ENTER);
    cr_assert_eq(stock.category_count, 1);
    cr_assert(ui.changed);
    press("ac");
    cr_assert_eq(ui.mode, STOCK_MODE_CARD);
    key(UI_KEY_DOWN);
    key(UI_KEY_ENTER);
    cr_assert_eq(ui.mode, STOCK_MODE_QUANTITY);
    type_quantity("2");
    cr_assert_eq(stock.entry_count, 1);
    cr_assert_str_eq(stock.entries[0].card_id, "stoat");
    cr_assert_eq(stock.entries[0].quantity, 2);
}

Test(stock_input, item_and_other_entries, .init = setup_stock_tab)
{
    stock_add_category(&stock, "Gear");
    press("ai4");
    type_quantity("1");
    cr_assert_eq(stock.entries[0].item, ITEM_SCISSORS);
    press("ao");
    press("Bell");
    key(UI_KEY_ENTER);
    type_quantity("1");
    cr_assert_str_eq(stock.entries[1].name, "Bell");
    cr_assert_eq(ui.mode, STOCK_MODE_LIST);
}

Test(stock_input, entries_need_a_category, .init = setup_stock_tab)
{
    press("a");
    cr_assert_eq(ui.mode, STOCK_MODE_LIST);
    cr_assert_not_null(strstr(ui.status, "category"), "%s", ui.status);
}

Test(stock_input, quantities_and_their_floor, .init = setup_stock_tab)
{
    struct card stoat = test_card("stoat");

    stock_add_category(&stock, "Cards");
    stock_add_card(&stock, 0, &stoat, 2);
    key(UI_KEY_DOWN);
    press("+");
    cr_assert_eq(stock.entries[0].quantity, 3);
    press("--");
    cr_assert_eq(stock.entries[0].quantity, 1);
    press("-");
    cr_assert_eq(stock.entries[0].quantity, 1);
    cr_assert_not_null(strstr(ui.status, "in use"), "%s", ui.status);
}

Test(stock_input, remove_and_rename, .init = setup_stock_tab)
{
    stock_add_category(&stock, "Gear");
    stock_add_category(&stock, "Empty");
    stock_add_other(&stock, 0, "Bell", 1);
    press("r");
    for (int i = 0; i < 10; i++)
        key(UI_KEY_BACKSPACE);
    press("Table");
    key(UI_KEY_ENTER);
    cr_assert_str_eq(stock.categories[0], "Table");
    key(UI_KEY_DOWN);
    press("xn");
    cr_assert_eq(stock.entry_count, 1);
    press("xy");
    cr_assert_eq(stock.entry_count, 0);
    press("xy");
    cr_assert_eq(stock.category_count, 1);
}

Test(stock_input, changes_wait_for_the_battle, .init = setup_stock_tab)
{
    stock_add_category(&stock, "Gear");
    stock_add_other(&stock, 0, "Bell", 1);
    ctx.battle_in_progress = 1;
    key(UI_KEY_DOWN);
    cr_assert_eq(ui.cursor, 1);
    press("+ka");
    cr_assert_eq(stock.entries[0].quantity, 1);
    cr_assert_eq(ui.mode, STOCK_MODE_LIST);
    cr_assert_not(ui.changed);
    cr_assert_not_null(strstr(ui.status, "between battles"), "%s",
        ui.status);
}

Test(stock_input, escape_cancels_every_prompt, .init = setup_stock_tab)
{
    static const char *const prompts[] = {"k", "r", "a", "ac", "ai", "ao",
        "aoX", "x"};

    stock_add_category(&stock, "Gear");
    for (size_t i = 0; i < sizeof(prompts) / sizeof(prompts[0]); i++) {
        press(prompts[i]);
        key(UI_KEY_ESC);
        cr_assert_eq(ui.mode, STOCK_MODE_LIST, "prompt %s", prompts[i]);
    }
    cr_assert_eq(stock.category_count, 1);
    cr_assert_eq(stock.entry_count, 0);
    cr_assert_str_eq(stock.categories[0], "Gear");
}
