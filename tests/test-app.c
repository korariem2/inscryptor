/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for starting battles from the application state
*/

#include <criterion/criterion.h>
#include "app.h"
#include "battle-helpers.h"

static struct starter_deck deck;
static struct app app;

static void setup_app(void)
{
    deck.count = 0;
    deck.item_count = 0;
    for (int i = 0; i < 5; i++)
        deck.cards[deck.count++] = *card_db_find(test_db(), "stoat");
    app = (struct app){0};
    app.db = test_db();
    app.deck = &deck;
}

Test(app, first_battle_has_warnings_on, .init = setup_app)
{
    cr_assert_eq(app_start_battle(&app, 7), 0);
    cr_assert_eq(app.battle.warnings_on, 1);
    cr_assert_eq(app.battle.phase, PHASE_HOST_SETUP);
    cr_assert_eq(app.seed, 7u);
}

Test(app, new_battle_keeps_settings_and_tab, .init = setup_app)
{
    cr_assert_eq(app_start_battle(&app, 7), 0);
    app.battle.warnings_on = 0;
    app.ui.tab = TAB_SETTINGS;
    app.ui.new_battle = 1;
    cr_assert_eq(app_start_battle(&app, 8), 0);
    cr_assert_eq(app.battle.warnings_on, 0);
    cr_assert_eq(app.ui.tab, TAB_SETTINGS);
    cr_assert_eq(app.ui.new_battle, 0);
    cr_assert_eq(app.battle.turn, 0);
}
