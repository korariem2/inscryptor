/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the Deck tab input
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"
#include "deck-input.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct run run;
static struct deck_ui ui;

static void setup_deck(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    deck_ui_init(&ui);
}

static void press(const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        deck_ui_key(&ui, &run, test_db(), keys[i]);
}

static void key(int code)
{
    deck_ui_key(&ui, &run, test_db(), code);
}

static void erase_text(void)
{
    for (int i = 0; i < TEXT_ENTRY_SIZE; i++)
        key(UI_KEY_BACKSPACE);
}

Test(deck_input, cursor_stays_in_the_deck, .init = setup_deck)
{
    key(UI_KEY_UP);
    cr_assert_eq(ui.cursor, 0);
    for (int i = 0; i < 9; i++)
        key(UI_KEY_DOWN);
    cr_assert_eq(ui.cursor, 3);
}

Test(deck_input, add_from_the_catalog, .init = setup_deck)
{
    press("a");
    cr_assert_eq(ui.mode, DECK_MODE_ADD);
    key(UI_KEY_DOWN);
    key(UI_KEY_DOWN);
    key(UI_KEY_ENTER);
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    cr_assert_eq(run.deck_count, 5);
    cr_assert_str_eq(run.deck[4].id, "wolf");
    cr_assert_eq(ui.cursor, 4);
    cr_assert_neq(ui.status[0], '\0');
}

static int hide_stoat(const void *context, size_t index)
{
    (void)context;
    return index == 1;
}

static int hide_all(const void *context, size_t index)
{
    (void)context;
    (void)index;
    return 1;
}

Test(deck_input, the_catalog_skips_hidden_cards, .init = setup_deck)
{
    ui.filter = (struct catalog_filter){hide_stoat, NULL};
    press("a");
    key(UI_KEY_DOWN);
    key(UI_KEY_ENTER);
    cr_assert_str_eq(run.deck[4].id, "wolf");
    ui.filter = (struct catalog_filter){hide_all, NULL};
    press("a");
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    cr_assert_not_null(strstr(ui.status, "No card"), "%s", ui.status);
}

Test(deck_input, remove_asks_first, .init = setup_deck)
{
    key(UI_KEY_DOWN);
    press("x");
    cr_assert_eq(ui.mode, DECK_MODE_REMOVE);
    press("n");
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    press("xy");
    cr_assert_eq(run.deck_count, 3);
    cr_assert_str_eq(run.deck[1].id, "wolf_cub");
    for (int i = 0; i < 3; i++)
        key(UI_KEY_DOWN);
    press("xy");
    cr_assert_eq(ui.cursor, 1);
}

Test(deck_input, last_card_cannot_be_removed, .init = setup_deck)
{
    for (int i = 0; i < 4; i++)
        press("xy");
    cr_assert_eq(run.deck_count, 1);
    cr_assert_not_null(strstr(ui.status, "at least one"), "%s", ui.status);
}

Test(deck_input, rename_a_copy, .init = setup_deck)
{
    press("en");
    cr_assert_eq(ui.mode, DECK_MODE_NAME);
    cr_assert_str_eq(ui.entry.text, "Stoat");
    erase_text();
    press("Lord Stoat");
    key(UI_KEY_ENTER);
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    cr_assert_str_eq(run.deck[0].name, "Lord Stoat");
}

Test(deck_input, attack_and_health_by_number, .init = setup_deck)
{
    press("ea");
    cr_assert_eq(ui.mode, DECK_MODE_ATTACK);
    erase_text();
    press("5");
    key(UI_KEY_ENTER);
    cr_assert_eq(run.deck[0].attack, 5);
    press("eh");
    erase_text();
    press("12");
    key(UI_KEY_ENTER);
    cr_assert_eq(run.deck[0].health, 12);
}

Test(deck_input, refused_edit_shows_why, .init = setup_deck)
{
    press("eh");
    erase_text();
    press("0");
    key(UI_KEY_ENTER);
    cr_assert_eq(run.deck[0].health, 3);
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    cr_assert_not_null(strstr(ui.status, "health"), "%s", ui.status);
    press("eh");
    erase_text();
    key(UI_KEY_ENTER);
    cr_assert_eq(run.deck[0].health, 3);
    cr_assert_not_null(strstr(ui.status, "number"), "%s", ui.status);
}

Test(deck_input, cost_type_then_amount, .init = setup_deck)
{
    press("ec");
    cr_assert_eq(ui.mode, DECK_MODE_COST_TYPE);
    press("o");
    cr_assert_eq(ui.mode, DECK_MODE_COST);
    erase_text();
    press("4");
    key(UI_KEY_ENTER);
    cr_assert_eq(run.deck[0].cost_type, COST_BONES);
    cr_assert_eq(run.deck[0].cost, 4);
    press("ecf");
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
    cr_assert_eq(run.deck[0].cost_type, COST_FREE);
    cr_assert_eq(run.deck[0].cost, 0);
}

Test(deck_input, sigils_toggle_by_number, .init = setup_deck)
{
    press("es");
    cr_assert_eq(ui.mode, DECK_MODE_SIGILS);
    press("158");
    cr_assert_eq(run.deck[0].sigils, (unsigned int)(SIGIL_AIRBORNE
        | SIGIL_BIFURCATED_STRIKE | SIGIL_BONE_KING));
    press("5");
    cr_assert_eq(run.deck[0].sigils, (unsigned int)(SIGIL_AIRBORNE
        | SIGIL_BONE_KING));
    press("4");
    cr_assert_eq(run.deck[0].sigils, (unsigned int)(SIGIL_AIRBORNE
        | SIGIL_FLEDGLING | SIGIL_BONE_KING));
    cr_assert_eq(ui.mode, DECK_MODE_SIGILS);
    key(UI_KEY_ENTER);
    cr_assert_eq(ui.mode, DECK_MODE_LIST);
}

Test(deck_input, reset_asks_first, .init = setup_deck)
{
    press("eh");
    erase_text();
    press("9");
    key(UI_KEY_ENTER);
    press("rn");
    cr_assert_eq(run.deck[0].health, 9);
    press("ry");
    cr_assert_eq(run.deck[0].health, 3);
}

Test(deck_input, escape_cancels_every_prompt, .init = setup_deck)
{
    static const char *const prompts[] = {"a", "e", "en", "ea", "eh", "ec",
        "eco", "es", "x", "r"};
    struct card before = run.deck[0];

    for (size_t i = 0; i < sizeof(prompts) / sizeof(prompts[0]); i++) {
        press(prompts[i]);
        press("z");
        key(UI_KEY_ESC);
        cr_assert_eq(ui.mode, DECK_MODE_LIST, "prompt \"%s\"", prompts[i]);
    }
    cr_assert_eq(run.deck_count, 4);
    cr_assert(memcmp(&before, &run.deck[0], sizeof(before)) == 0);
}
