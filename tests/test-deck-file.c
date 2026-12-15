/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for loading the starter deck
*/

#include <criterion/criterion.h>
#include <string.h>
#include "deck-file.h"
#include "battle-helpers.h"

#define FIXTURE(name) "tests/fixtures/" name

static struct starter_deck deck;

static void expect_error(const char *path, const char *word)
{
    char err[256] = {0};

    cr_assert_eq(deck_file_load(path, test_db(), &deck, err, sizeof(err)),
        -1, "%s should not load", path);
    cr_assert_not_null(strstr(err, word),
        "message for %s is \"%s\", expected \"%s\"", path, err, word);
}

Test(deck_file, valid_file_loads_cards_and_items)
{
    char err[256] = {0};

    cr_assert_eq(deck_file_load(FIXTURE("starter-valid.json"), test_db(),
        &deck, err, sizeof(err)), 0, "error: %s", err);
    cr_assert_eq(deck.count, 3);
    cr_assert_str_eq(deck.cards[0].id, "stoat");
    cr_assert_str_eq(deck.cards[2].id, "sparrow");
    cr_assert_eq(deck.cards[1].attack, 3);
    cr_assert_eq(deck.item_count, 2);
    cr_assert_eq(deck.items[1], ITEM_SCISSORS);
}

Test(deck_file, items_list_is_optional)
{
    char err[256] = {0};

    cr_assert_eq(deck_file_load(FIXTURE("starter-no-items.json"), test_db(),
        &deck, err, sizeof(err)), 0, "error: %s", err);
    cr_assert_eq(deck.item_count, 0);
}

Test(deck_file, broken_files_are_refused_with_a_message)
{
    expect_error(FIXTURE("does-not-exist.json"), "does-not-exist.json");
    expect_error(FIXTURE("cards-invalid-json.json"), "invalid JSON");
    expect_error(FIXTURE("starter-unknown-card.json"), "dragon");
    expect_error(FIXTURE("starter-unknown-item.json"), "Magnifier");
    expect_error(FIXTURE("starter-too-many-items.json"), "too many items");
    expect_error(FIXTURE("starter-too-many-cards.json"), "too many cards");
    expect_error(FIXTURE("starter-card-not-text.json"), "card id");
    expect_error(FIXTURE("starter-items-not-list.json"), "list of names");
    expect_error(FIXTURE("starter-item-not-text.json"), "(not text)");
    expect_error(FIXTURE("starter-empty-deck.json"), "empty");
    expect_error(FIXTURE("starter-no-deck.json"), "\"deck\"");
}

Test(deck_file, real_starter_deck_loads_with_a_playable_card)
{
    struct card_db db = {0};
    char err[256] = {0};
    int playable = 0;

    cr_assert_eq(card_db_load("data/cards.json", &db, err, sizeof(err)), 0);
    cr_assert_eq(deck_file_load("data/starter-deck.json", &db, &deck, err,
        sizeof(err)), 0, "error: %s", err);
    cr_assert_geq(deck.count, 8);
    for (size_t i = 0; i < deck.count; i++)
        playable += battle_is_playable(&deck.cards[i]);
    cr_assert_gt(playable, 0);
    card_db_free(&db);
}
