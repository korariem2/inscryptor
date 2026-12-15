/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the Battle tab input state machine
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-input.h"
#include "battle-helpers.h"

static const char *const STOATS[] = {"stoat", "stoat", "stoat", "stoat"};

static void press(struct battle_ui *ui, struct battle *b, const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        battle_ui_key(ui, b, keys[i]);
}

static const char *last_line(const struct battle *b)
{
    return b->log.count == 0 ? "" : b->log.lines[b->log.count - 1];
}

/* Player turn 1, drawn from the side: Squirrel, Stoat x3, Squirrel. */
static void ready(struct battle_ui *ui, struct battle *b)
{
    start_battle(b, STOATS, 4, 1);
    battle_ui_init(ui);
    press(ui, b, "ds");
    cr_assert_eq(b->hand_count, 5);
}

Test(input, play_a_stoat_in_lane_one_with_a_sacrifice)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    put_player(&b, "squirrel", 0);
    battle_ui_key(&ui, &b, UI_KEY_RIGHT);
    cr_assert_eq(ui.hand_cursor, 1);
    press(&ui, &b, "p11");
    cr_assert_eq(ui.mode, MODE_PLAY_SACRIFICE);
    cr_assert_eq(ui.move.sacrifices, 1u);
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(b.player_row[0].card.id, "stoat");
    cr_assert_str_eq(last_line(&b), "Player played Stoat in lane 1.");
}

Test(input, sacrifice_keys_toggle)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "p1");
    press(&ui, &b, "242");
    cr_assert_eq(ui.move.sacrifices, 1u << 3);
}

Test(input, draw_from_the_main_deck)
{
    struct battle_ui ui;
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    battle_ui_init(&ui);
    press(&ui, &b, "d");
    cr_assert_eq(ui.mode, MODE_DRAW);
    press(&ui, &b, "m");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(last_line(&b), "Player drew Stoat from the main deck.");
}

Test(input, escape_cancels_every_prompt)
{
    static const char *const prompts[] = {"d", "p", "p1", "i", "h", "hx"};
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    for (size_t i = 0; i < sizeof(prompts) / sizeof(prompts[0]); i++) {
        press(&ui, &b, prompts[i]);
        battle_ui_key(&ui, &b, UI_KEY_ESC);
        cr_assert_eq(ui.mode, MODE_NORMAL, "prompt \"%s\"", prompts[i]);
    }
    battle_ui_key(&ui, &b, 'h');
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    press(&ui, &b, "f");
    battle_ui_key(&ui, &b, UI_KEY_ESC);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_eq(b.hand_count, 5);
    for (int lane = 0; lane < LANE_COUNT; lane++)
        cr_assert_not(b.player_row[lane].present || b.host_row[lane].present);
}

static void play_stoat_without_blood(struct battle_ui *ui, struct battle *b)
{
    ready(ui, b);
    battle_ui_key(ui, b, UI_KEY_RIGHT);
    press(ui, b, "p1");
    battle_ui_key(ui, b, UI_KEY_ENTER);
}

Test(input, illegal_play_shows_a_warning_and_o_overrides)
{
    struct battle_ui ui;
    struct battle b;

    play_stoat_without_blood(&ui, &b);
    cr_assert_eq(ui.mode, MODE_WARNING);
    cr_assert_not_null(strstr(ui.warning, "blood"));
    cr_assert_not(b.player_row[0].present);
    press(&ui, &b, "o");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(b.player_row[0].card.id, "stoat");
    cr_assert_str_eq(last_line(&b),
        "Player played Stoat in lane 1. [override]");
}

Test(input, another_key_cancels_the_warning)
{
    struct battle_ui ui;
    struct battle b;

    play_stoat_without_blood(&ui, &b);
    press(&ui, &b, "x");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_not(b.player_row[0].present);
    cr_assert_eq(b.hand_count, 5);
    cr_assert_not_null(strstr(ui.status, "ancel"));
}

Test(input, warnings_off_applies_without_a_popup)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    press(&ui, &b, "w");
    cr_assert_eq(b.warnings_on, 0);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    battle_ui_key(&ui, &b, UI_KEY_RIGHT);
    press(&ui, &b, "p1");
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert(b.player_row[0].present);
    cr_assert_str_eq(last_line(&b), "Player played Stoat in lane 1.");
}

Test(input, errors_go_to_the_status_line)
{
    static const char *const three[] = {"stoat", "stoat", "stoat"};
    struct battle_ui ui;
    struct battle b;

    start_battle(&b, three, 3, 1);
    battle_ui_init(&ui);
    press(&ui, &b, "dm");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(ui.status, "The main deck is empty.");
    cr_assert_eq(b.hand_count, 4);
}

Test(input, bell_then_host_end_turn)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "b");
    cr_assert_eq(b.phase, PHASE_HOST_TURN);
    press(&ui, &b, "e");
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    cr_assert_eq(b.turn, 2);
}

Test(input, host_places_in_front_and_queue_during_setup)
{
    struct battle_ui ui;
    struct battle b;

    start_battle(&b, STOATS, 4, 0);
    battle_ui_init(&ui);
    press(&ui, &b, "h");
    battle_ui_key(&ui, &b, UI_KEY_DOWN);
    battle_ui_key(&ui, &b, UI_KEY_DOWN);
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    press(&ui, &b, "f2");
    cr_assert_str_eq(b.host_row[1].card.id, "wolf");
    press(&ui, &b, "h");
    battle_ui_key(&ui, &b, UI_KEY_UP);
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    press(&ui, &b, "u3");
    cr_assert_str_eq(b.host_queue[2].card.id, "stoat");
    press(&ui, &b, "e");
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
}

Test(input, catalog_cursor_stays_in_the_list)
{
    struct battle_ui ui;
    struct battle b;

    start_battle(&b, STOATS, 4, 0);
    battle_ui_init(&ui);
    press(&ui, &b, "h");
    battle_ui_key(&ui, &b, UI_KEY_UP);
    cr_assert_eq(ui.catalog_cursor, 0);
    for (size_t i = 0; i < test_db()->count + 3; i++)
        battle_ui_key(&ui, &b, UI_KEY_DOWN);
    cr_assert_eq(ui.catalog_cursor, test_db()->count - 1);
}

Test(input, items_by_number_and_scissors_by_lane)
{
    static const enum item items[] = {ITEM_PLIERS, ITEM_SCISSORS};
    struct battle_ui ui;
    struct battle b;

    start_battle_with_items(&b, items, 2);
    battle_ui_init(&ui);
    put_host(&b, "grizzly", 2);
    press(&ui, &b, "i2");
    cr_assert_eq(ui.mode, MODE_ITEM_LANE);
    press(&ui, &b, "3");
    cr_assert_not(b.host_row[2].present);
    press(&ui, &b, "i2");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(ui.status, "No item in slot 2.");
    press(&ui, &b, "i1");
    cr_assert_eq(b.scale, 1);
}

Test(input, hand_cursor_stays_in_the_hand)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    battle_ui_key(&ui, &b, UI_KEY_LEFT);
    cr_assert_eq(ui.hand_cursor, 0);
    for (int i = 0; i < 10; i++)
        battle_ui_key(&ui, &b, UI_KEY_RIGHT);
    cr_assert_eq(ui.hand_cursor, 4);
    press(&ui, &b, "p3");
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    cr_assert(b.player_row[2].present);
    cr_assert_eq(ui.hand_cursor, 3);
}

Test(input, playing_with_an_empty_hand)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    b.hand_count = 0;
    press(&ui, &b, "p");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(ui.status, "The hand is empty.");
}

Test(input, settings_tab_toggles_warnings)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "w");
    cr_assert_eq(b.warnings_on, 1);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    cr_assert_eq(ui.tab, TAB_SETTINGS);
    press(&ui, &b, "ww");
    cr_assert_eq(b.warnings_on, 1);
    press(&ui, &b, "w");
    cr_assert_eq(b.warnings_on, 0);
    press(&ui, &b, "b");
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    cr_assert_eq(ui.tab, TAB_BATTLE);
}

Test(input, quit_asks_for_confirmation)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "q");
    cr_assert_eq(ui.mode, MODE_QUIT);
    press(&ui, &b, "n");
    cr_assert_eq(ui.quit, 0);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    press(&ui, &b, "qy");
    cr_assert_eq(ui.quit, 1);
}

Test(input, new_battle_only_once_it_is_over)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "n");
    cr_assert_eq(ui.new_battle, 0);
    b.phase = PHASE_OVER;
    press(&ui, &b, "b");
    cr_assert_str_eq(ui.status, "The battle is over.");
    press(&ui, &b, "n");
    cr_assert_eq(ui.new_battle, 1);
}

Test(input, override_replays_the_bell)
{
    struct battle_ui ui;
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    battle_ui_init(&ui);
    press(&ui, &b, "b");
    cr_assert_eq(ui.mode, MODE_WARNING);
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    press(&ui, &b, "o");
    cr_assert_eq(b.phase, PHASE_HOST_TURN);
    cr_assert(log_has(&b, "Player rang the bell. [override]"));
}

Test(input, escape_cancels_the_late_prompts)
{
    static const enum item items[] = {ITEM_SCISSORS};
    struct battle_ui ui;
    struct battle b;

    start_battle_with_items(&b, items, 1);
    battle_ui_init(&ui);
    press(&ui, &b, "i1");
    cr_assert_eq(ui.mode, MODE_ITEM_LANE);
    battle_ui_key(&ui, &b, UI_KEY_ESC);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    press(&ui, &b, "h");
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    press(&ui, &b, "f");
    cr_assert_eq(ui.mode, MODE_HOST_LANE);
    battle_ui_key(&ui, &b, UI_KEY_ESC);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_eq(b.item_count, 1);
}

Test(input, escape_and_tab_cancel_the_warning)
{
    struct battle_ui ui;
    struct battle b;

    play_stoat_without_blood(&ui, &b);
    battle_ui_key(&ui, &b, UI_KEY_ESC);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_not(b.player_row[0].present);
    press(&ui, &b, "p1");
    battle_ui_key(&ui, &b, UI_KEY_ENTER);
    cr_assert_eq(ui.mode, MODE_WARNING);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_eq(ui.tab, TAB_BATTLE);
    cr_assert_not(b.player_row[0].present);
}

Test(input, tab_is_ignored_inside_a_prompt)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "p");
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    cr_assert_eq(ui.tab, TAB_BATTLE);
    cr_assert_eq(ui.mode, MODE_PLAY_LANE);
}

Test(input, ending_the_host_turn_out_of_turn_is_an_error)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    press(&ui, &b, "e");
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    cr_assert_neq(ui.status[0], '\0');
    cr_assert_eq(ui.mode, MODE_NORMAL);
}

Test(input, quit_from_the_settings_tab)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    battle_ui_key(&ui, &b, UI_KEY_TAB);
    press(&ui, &b, "qy");
    cr_assert_eq(ui.quit, 1);
}

Test(input, item_key_without_items_is_refused_at_once)
{
    struct battle_ui ui;
    struct battle b;

    ready(&ui, &b);
    b.item_count = 0;
    press(&ui, &b, "i");
    cr_assert_eq(ui.mode, MODE_NORMAL);
    cr_assert_str_eq(ui.status, "No items left.");
}
