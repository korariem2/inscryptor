/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the Inventory tab input
*/

#include <criterion/criterion.h>
#include <string.h>
#include "inventory-input.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct run run;
static struct inventory_ui ui;

static void setup_inventory(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    inventory_ui_init(&ui);
}

static void press(const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        inventory_ui_key(&ui, &run, keys[i]);
}

/* What the app does with a LIST request. */
static void answer_list(void)
{
    cr_assert_eq(ui.request, REQUEST_LIST);
    strcpy(ui.saves[0], "alpha");
    strcpy(ui.saves[1], "demo");
    ui.save_count = 2;
    ui.request = REQUEST_NONE;
}

Test(inventory_input, teeth_by_hand, .init = setup_inventory)
{
    press("+++-");
    cr_assert_eq(run.teeth, 2);
    press("---");
    cr_assert_eq(run.teeth, 0);
    cr_assert_not_null(strstr(ui.status, "teeth"), "%s", ui.status);
}

Test(inventory_input, save_asks_for_a_name, .init = setup_inventory)
{
    press("s");
    cr_assert_eq(ui.mode, INVENTORY_MODE_SAVE_NAME);
    press("demo");
    cr_assert_eq(ui.request, REQUEST_NONE);
    inventory_ui_key(&ui, &run, UI_KEY_ENTER);
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
    cr_assert_eq(ui.request, REQUEST_SAVE);
    cr_assert_str_eq(ui.request_name, "demo");
}

Test(inventory_input, load_lists_then_confirms, .init = setup_inventory)
{
    press("l");
    cr_assert_eq(ui.mode, INVENTORY_MODE_LOAD_LIST);
    answer_list();
    inventory_ui_key(&ui, &run, UI_KEY_DOWN);
    inventory_ui_key(&ui, &run, UI_KEY_DOWN);
    cr_assert_eq(ui.save_cursor, 1);
    inventory_ui_key(&ui, &run, UI_KEY_ENTER);
    cr_assert_eq(ui.mode, INVENTORY_MODE_LOAD_CONFIRM);
    press("y");
    cr_assert_eq(ui.request, REQUEST_LOAD);
    cr_assert_str_eq(ui.request_name, "demo");
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
}

Test(inventory_input, load_can_be_declined, .init = setup_inventory)
{
    press("l");
    answer_list();
    inventory_ui_key(&ui, &run, UI_KEY_ENTER);
    press("n");
    cr_assert_eq(ui.request, REQUEST_NONE);
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
}

Test(inventory_input, end_run_asks_first, .init = setup_inventory)
{
    press("xn");
    cr_assert_eq(ui.request, REQUEST_NONE);
    press("x");
    cr_assert_eq(ui.mode, INVENTORY_MODE_END_CONFIRM);
    press("y");
    cr_assert_eq(ui.request, REQUEST_END_RUN);
}

Test(inventory_input, escape_cancels_every_prompt, .init = setup_inventory)
{
    press("sab");
    inventory_ui_key(&ui, &run, UI_KEY_ESC);
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
    press("l");
    answer_list();
    inventory_ui_key(&ui, &run, UI_KEY_ESC);
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
    press("x");
    inventory_ui_key(&ui, &run, UI_KEY_ESC);
    cr_assert_eq(ui.mode, INVENTORY_MODE_VIEW);
    cr_assert_eq(ui.request, REQUEST_NONE);
}
