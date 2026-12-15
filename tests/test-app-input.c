/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the whole app: tabs, quit, runs, saves
*/

#include <criterion/criterion.h>
#include <string.h>
#include "app.h"
#include "battle-helpers.h"
#include "run-file.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct app app;
static char dir[128];

static void setup_app(void)
{
    test_starter(&starter);
    cr_assert_eq(app_init(&app, test_db(), &starter, 7), 0);
}

static void press(const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        app_key(&app, keys[i]);
}

static void go_to(enum app_tab tab)
{
    for (int i = 0; i < TAB_COUNT && app.tab != tab; i++)
        app_key(&app, UI_KEY_TAB);
    cr_assert_eq(app.tab, tab, "cannot reach tab %d", tab);
}

static void lose_battle(void)
{
    app.battle.phase = PHASE_OVER;
    app.battle.winner = WINNER_HOST;
    app.battle.scale = -5;
    app_key(&app, UI_KEY_LEFT);
}

Test(app, starts_a_run_and_a_battle, .init = setup_app)
{
    cr_assert_eq(app.run.deck_count, 4);
    cr_assert_eq(app.run.lives, RUN_LIVES);
    cr_assert_eq(app.battle.phase, PHASE_HOST_SETUP);
    cr_assert_eq(app.battle.item_count, 2);
    cr_assert_eq(app.battle.warnings_on, 1);
    cr_assert_eq(app.tab, TAB_BATTLE);
    cr_assert_eq(app.seed, 7u);
}

Test(app, tab_cycles_through_the_four_tabs, .init = setup_app)
{
    static const enum app_tab order[] = {TAB_DECK, TAB_INVENTORY,
        TAB_SETTINGS, TAB_BATTLE};

    for (size_t i = 0; i < 4; i++) {
        app_key(&app, UI_KEY_TAB);
        cr_assert_eq(app.tab, order[i]);
    }
}

Test(app, tab_waits_for_open_prompts, .init = setup_app)
{
    press("d");
    app_key(&app, UI_KEY_TAB);
    cr_assert_eq(app.tab, TAB_BATTLE);
    app_key(&app, UI_KEY_ESC);
    go_to(TAB_DECK);
    press("a");
    app_key(&app, UI_KEY_TAB);
    cr_assert_eq(app.tab, TAB_DECK);
}

Test(app, quit_asks_for_confirmation, .init = setup_app)
{
    press("q");
    cr_assert(app.quitting);
    press("n");
    cr_assert_not(app.quitting);
    cr_assert_not(app.quit);
    go_to(TAB_SETTINGS);
    press("qy");
    cr_assert(app.quit);
}

Test(app, q_is_text_inside_a_prompt, .init = setup_app)
{
    go_to(TAB_DECK);
    press("enq");
    cr_assert_not(app.quitting);
    cr_assert_str_eq(app.deck_ui.entry.text, "Stoatq");
}

Test(app, settings_toggle_warnings_for_this_and_next_battles,
    .init = setup_app)
{
    go_to(TAB_SETTINGS);
    press("w");
    cr_assert_eq(app.battle.warnings_on, 0);
    cr_assert_not_null(strstr(app.status, "off"), "%s", app.status);
    press("b");
    cr_assert_eq(app.battle.phase, PHASE_HOST_SETUP);
    cr_assert_eq(app_start_battle(&app, 8), 0);
    cr_assert_eq(app.battle.warnings_on, 0);
}

Test(app, a_finished_battle_counts_once, .init = setup_app)
{
    lose_battle();
    cr_assert_eq(app.run.lives, 1);
    cr_assert(log_has(&app.battle, "Run: battle lost, 1 life left."));
    app_key(&app, UI_KEY_LEFT);
    app_key(&app, UI_KEY_RIGHT);
    cr_assert_eq(app.run.lives, 1);
}

Test(app, new_battle_keeps_the_run, .init = setup_app)
{
    go_to(TAB_DECK);
    press("eh");
    app_key(&app, UI_KEY_BACKSPACE);
    press("8");
    app_key(&app, UI_KEY_ENTER);
    go_to(TAB_BATTLE);
    lose_battle();
    press("n");
    cr_assert_eq(app.battle.phase, PHASE_HOST_SETUP);
    cr_assert_eq(app.run.lives, 1);
    cr_assert_eq(app.run.deck[0].health, 8);
    cr_assert_neq(app.seed, 7u);
    lose_battle();
    cr_assert(run_is_over(&app.run));
    press("n");
    cr_assert_eq(app.run.lives, RUN_LIVES);
    cr_assert_eq(app.run.deck[0].health, 3);
    cr_assert_not_null(strstr(app.battle_ui.status, "new run"), "%s",
        app.battle_ui.status);
}

Test(app, save_then_load_restores_the_run, .init = setup_app)
{
    app.save_dir = fresh_dir("app-save", dir, sizeof(dir));
    app.run.teeth = 5;
    lose_battle();
    go_to(TAB_INVENTORY);
    press("sdemo");
    app_key(&app, UI_KEY_ENTER);
    cr_assert(save_exists(dir, "demo"), "%s", app.inventory_ui.status);
    cr_assert_not_null(strstr(app.inventory_ui.status, "demo"));
    press("+++x");
    press("y");
    cr_assert_eq(app.run.teeth, 0);
    cr_assert_eq(app.run.lives, RUN_LIVES);
    press("l");
    cr_assert_eq(app.inventory_ui.save_count, 1);
    app_key(&app, UI_KEY_ENTER);
    press("y");
    cr_assert_eq(app.run.teeth, 5, "%s", app.inventory_ui.status);
    cr_assert_eq(app.run.lives, 1);
    cr_assert_eq(app.battle.phase, PHASE_HOST_SETUP);
    remove_dir(dir);
}

Test(app, save_problems_are_reported, .init = setup_app)
{
    app.save_dir = fresh_dir("app-names", dir, sizeof(dir));
    go_to(TAB_INVENTORY);
    press("sa b");
    app_key(&app, UI_KEY_ENTER);
    cr_assert_not_null(strstr(app.inventory_ui.status, "name"), "%s",
        app.inventory_ui.status);
    press("l");
    cr_assert_eq(app.inventory_ui.mode, INVENTORY_MODE_VIEW);
    cr_assert_not_null(strstr(app.inventory_ui.status, "No saves"), "%s",
        app.inventory_ui.status);
    press("sx");
    app_key(&app, UI_KEY_ENTER);
    press("sx");
    app_key(&app, UI_KEY_ENTER);
    cr_assert_not_null(strstr(app.inventory_ui.status, "replaced"), "%s",
        app.inventory_ui.status);
    remove_dir(dir);
}

Test(app, broken_save_leaves_the_run_alone, .init = setup_app)
{
    app.save_dir = fresh_dir("app-broken", dir, sizeof(dir));
    write_file(dir, "bad.json", "{ nope");
    app.run.teeth = 4;
    go_to(TAB_INVENTORY);
    press("l");
    app_key(&app, UI_KEY_ENTER);
    press("y");
    cr_assert_eq(app.run.teeth, 4);
    cr_assert_not_null(strstr(app.inventory_ui.status, "invalid JSON"), "%s",
        app.inventory_ui.status);
    remove_dir(dir);
}

Test(app, a_finished_run_cannot_be_saved, .init = setup_app)
{
    app.save_dir = fresh_dir("app-dead", dir, sizeof(dir));
    lose_battle();
    press("n");
    lose_battle();
    lose_battle();
    cr_assert(run_is_over(&app.run));
    go_to(TAB_INVENTORY);
    press("sdead");
    app_key(&app, UI_KEY_ENTER);
    cr_assert_not(save_exists(dir, "dead"));
    cr_assert_not_null(strstr(app.inventory_ui.status, "run is over"), "%s",
        app.inventory_ui.status);
    remove_dir(dir);
}

Test(app, longest_save_name_goes_through_the_ui, .init = setup_app)
{
    app.save_dir = fresh_dir("app-long", dir, sizeof(dir));
    go_to(TAB_INVENTORY);
    press("s");
    press("abcdefghijklmnopqrstuvwxyz0123456789");
    app_key(&app, UI_KEY_ENTER);
    cr_assert(save_exists(dir, "abcdefghijklmnopqrstuvwxyz012345"), "%s",
        app.inventory_ui.status);
    remove_dir(dir);
}

Test(app, unusable_save_folder_is_reported, .init = setup_app)
{
    fresh_dir("app-file", dir, sizeof(dir));
    write_file(dir, "plain", "x");
    strcat(dir, "/plain");
    app.save_dir = dir;
    go_to(TAB_INVENTORY);
    press("l");
    cr_assert_not_null(strstr(app.inventory_ui.status, "Cannot read"), "%s",
        app.inventory_ui.status);
    press("sx");
    app_key(&app, UI_KEY_ENTER);
    cr_assert_not_null(strstr(app.inventory_ui.status, "Cannot create"),
        "%s", app.inventory_ui.status);
    dir[strlen(dir) - strlen("/plain")] = '\0';
    remove_dir(dir);
}
