/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the Events tab input
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"
#include "events-input.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct run run;
static struct stock stock;
static struct rng rng;
static struct events_ui ui;
static struct events_context ctx;

static void setup_events(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    stock_init(&stock);
    rng_seed(&rng, 3);
    events_ui_init(&ui);
    ctx = (struct events_context){&run, &stock, &rng, 0};
}

static void key(int code)
{
    events_ui_key(&ui, &ctx, code);
}

static void press(const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        key(keys[i]);
}

static void pick(size_t index)
{
    for (int i = 0; i < 70; i++)
        key(UI_KEY_UP);
    for (size_t i = 0; i < index; i++)
        key(UI_KEY_DOWN);
    key(UI_KEY_ENTER);
}

Test(events_input, events_wait_for_the_battle, .init = setup_events)
{
    ctx.battle_in_progress = 1;
    press("1");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_not_null(strstr(ui.status, "between battles"), "%s",
        ui.status);
}

Test(events_input, sacrifice_flow, .init = setup_events)
{
    press("1");
    cr_assert_eq(ui.mode, EVENTS_MODE_PICK);
    pick(3);
    cr_assert_eq(ui.mode, EVENTS_MODE_PICK_SECOND);
    pick(0);
    cr_assert_eq(ui.mode, EVENTS_MODE_CONFIRM);
    press("y");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_eq(run.deck_count, 3);
    cr_assert_eq(run.deck[0].sigils, (unsigned int)SIGIL_AIRBORNE);
}

Test(events_input, campfire_flow, .init = setup_events)
{
    press("2");
    pick(1);
    cr_assert_eq(ui.mode, EVENTS_MODE_CAMPFIRE);
    press("h");
    cr_assert_eq(run.deck[1].health, 3);
    press("a");
    if (ui.visit.destroyed) {
        cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
        cr_assert_eq(run.deck_count, 3);
    } else {
        cr_assert_eq(run.deck[1].attack, 4);
        key(UI_KEY_ENTER);
        cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    }
}

Test(events_input, a_burnt_card_ends_the_campfire, .init = setup_events)
{
    int burnt = 0;

    for (unsigned int seed = 1; seed <= 20 && !burnt; seed++) {
        run_new(&run, &starter);
        rng_seed(&rng, seed);
        press("2");
        pick(1);
        press("hh");
        burnt = ui.visit.destroyed;
        if (!burnt)
            key(UI_KEY_ENTER);
    }
    cr_assert(burnt, "no seed burnt the card");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_eq(run.deck_count, 3);
    cr_assert_not_null(strstr(ui.status, "destroyed"), "%s", ui.status);
}

Test(events_input, one_campfire_visit_between_battles, .init = setup_events)
{
    press("2");
    pick(0);
    key(UI_KEY_ESC);
    press("2");
    cr_assert_eq(ui.mode, EVENTS_MODE_PICK, "no upgrade: not a visit");
    pick(0);
    press("h");
    key(UI_KEY_ENTER);
    press("2");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_not_null(strstr(ui.status, "once"), "%s", ui.status);
    events_ui_new_battle(&ui);
    press("2");
    cr_assert_eq(ui.mode, EVENTS_MODE_PICK);
}

Test(events_input, the_items_offer_stays, .init = setup_events)
{
    enum item first[ITEM_OFFER_COUNT];

    press("3");
    memcpy(first, ui.offer, sizeof(first));
    for (int i = 0; i < 5; i++) {
        key(UI_KEY_ESC);
        press("3");
        cr_assert(memcmp(first, ui.offer, sizeof(first)) == 0, "reroll %d",
            i);
    }
    key(UI_KEY_ESC);
    events_ui_new_battle(&ui);
    cr_assert_eq(ui.offer_count, 0);
}

Test(events_input, items_flow, .init = setup_events)
{
    press("3");
    cr_assert_eq(ui.mode, EVENTS_MODE_ITEMS);
    cr_assert_eq(ui.offer_count, 3);
    press("2");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_eq(run.item_count, 3);
    cr_assert_eq(run.items[2], ui.offer[1]);
    press("3");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_not_null(strstr(ui.status, "3 items"), "%s", ui.status);
}

Test(events_input, duplicate_flow, .init = setup_events)
{
    press("4");
    pick(1);
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_eq(run.deck_count, 5);
    cr_assert_str_eq(run.deck[4].id, "wolf");
}

Test(events_input, merge_flow, .init = setup_events)
{
    struct card stoat = test_card("stoat");

    run_deck_add(&run, &stoat);
    press("5");
    pick(0);
    pick(4);
    press("y");
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(run.deck[0].health, 6);
    press("5");
    pick(0);
    pick(1);
    press("y");
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_not_null(strstr(ui.status, "same card"), "%s", ui.status);
}

Test(events_input, escape_cancels_every_step, .init = setup_events)
{
    static const char *const starts[] = {"1", "2", "3", "4", "5"};

    for (size_t i = 0; i < 5; i++) {
        press(starts[i]);
        key(UI_KEY_ESC);
        cr_assert_eq(ui.mode, EVENTS_MODE_MENU, "event %zu", i + 1);
    }
    press("1");
    pick(3);
    pick(0);
    key(UI_KEY_ESC);
    cr_assert_eq(ui.mode, EVENTS_MODE_MENU);
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(run.item_count, 2);
}
