/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for loading base cards from JSON
*/

#include <criterion/criterion.h>
#include <string.h>
#include "card-db.h"

#define FIXTURE(name) "tests/fixtures/" name

/* Loading must fail, leave db empty and give a message containing word. */
static void expect_error(const char *path, const char *word)
{
    struct card_db db = {0};
    char err[256] = {0};

    cr_assert_eq(card_db_load(path, &db, err, sizeof(err)), -1,
        "%s should not load", path);
    cr_assert_null(db.cards);
    cr_assert_eq(db.count, 0);
    cr_assert_not_null(strstr(err, word),
        "message for %s is \"%s\", expected it to mention \"%s\"",
        path, err, word);
}

static void check_pup(const struct card *pup)
{
    cr_assert_not_null(pup);
    cr_assert_str_eq(pup->name, "Test Pup");
    cr_assert_eq(pup->cost_type, COST_BONES);
    cr_assert_eq(pup->cost, 2);
    cr_assert_eq(pup->attack, 1);
    cr_assert_eq(pup->health, 1);
    cr_assert_eq(pup->sigils, SIGIL_FLEDGLING | SIGIL_AIRBORNE);
    cr_assert_str_eq(pup->evolves_into, "test_mole");
}

Test(card_db, valid_file_loads_every_field)
{
    struct card_db db = {0};
    char err[256] = {0};

    cr_assert_eq(card_db_load(FIXTURE("cards-valid.json"), &db,
        err, sizeof(err)), 0, "error: %s", err);
    cr_assert_eq(db.count, 3);
    check_pup(card_db_find(&db, "test_pup"));
    cr_assert_eq(card_db_find(&db, "test_nut")->cost_type, COST_FREE);
    cr_assert_str_eq(card_db_find(&db, "test_mole")->evolves_into, "");
    card_db_free(&db);
    cr_assert_null(db.cards);
    cr_assert_eq(db.count, 0);
}

Test(card_db, unknown_id_is_not_found)
{
    struct card_db db = {0};
    char err[256] = {0};

    cr_assert_eq(card_db_load(FIXTURE("cards-valid.json"), &db,
        err, sizeof(err)), 0);
    cr_assert_null(card_db_find(&db, "test_ghost"));
    cr_assert_null(card_db_find(&db, NULL));
    card_db_free(&db);
}

Test(card_db, missing_file)
{
    expect_error(FIXTURE("does-not-exist.json"), "does-not-exist.json");
}

Test(card_db, invalid_json)
{
    expect_error(FIXTURE("cards-invalid-json.json"), "invalid JSON");
    expect_error(FIXTURE("cards-invalid-json.json"), "line 3");
}

Test(card_db, missing_field)
{
    expect_error(FIXTURE("cards-missing-field.json"), "health");
}

Test(card_db, unknown_sigil)
{
    expect_error(FIXTURE("cards-unknown-sigil.json"), "Burrower");
}

Test(card_db, unknown_cost_type)
{
    expect_error(FIXTURE("cards-unknown-cost.json"), "gold");
}

Test(card_db, duplicate_id)
{
    expect_error(FIXTURE("cards-duplicate-id.json"), "duplicate");
}

Test(card_db, evolution_to_unknown_card)
{
    expect_error(FIXTURE("cards-bad-evolution.json"), "test_ghost");
}

Test(card_db, attack_out_of_range)
{
    expect_error(FIXTURE("cards-bad-attack.json"), "attack");
}

Test(card_db, health_out_of_range)
{
    expect_error(FIXTURE("cards-bad-health.json"), "health");
}

Test(card_db, cost_must_match_cost_type)
{
    expect_error(FIXTURE("cards-free-with-cost.json"), "cost must be");
    expect_error(FIXTURE("cards-blood-zero-cost.json"), "cost must be");
}

Test(card_db, non_integer_number)
{
    expect_error(FIXTURE("cards-non-integer.json"), "\"attack\"");
}

Test(card_db, sigils_not_a_list)
{
    expect_error(FIXTURE("cards-sigils-not-list.json"), "\"sigils\"");
}

Test(card_db, evolution_not_text)
{
    expect_error(FIXTURE("cards-evolution-not-text.json"),
        "\"evolves_into\"");
}

Test(card_db, evolution_needs_fledgling)
{
    expect_error(FIXTURE("cards-evolution-no-fledgling.json"), "Fledgling");
}

Test(card_db, fledgling_without_evolution_loads)
{
    struct card_db db = {0};
    char err[256] = {0};

    cr_assert_eq(card_db_load(FIXTURE("cards-fledgling-no-evolution.json"),
        &db, err, sizeof(err)), 0, "%s", err);
    cr_assert_str_eq(db.cards[0].evolves_into, "");
    card_db_free(&db);
}

Test(card_db, card_cannot_evolve_into_itself)
{
    expect_error(FIXTURE("cards-self-evolution.json"), "itself");
}

Test(card_db, name_with_control_character)
{
    expect_error(FIXTURE("cards-control-char.json"), "printable");
}

Test(card_db, name_too_long)
{
    expect_error(FIXTURE("cards-name-too-long.json"), "longer than");
}

Test(card_db, seed_file_loads_with_stoat_and_squirrel)
{
    struct card_db db = {0};
    char err[256] = {0};
    const struct card *stoat;

    cr_assert_eq(card_db_load("data/cards.json", &db, err, sizeof(err)), 0,
        "error: %s", err);
    cr_assert_geq(db.count, 15);
    stoat = card_db_find(&db, "stoat");
    cr_assert_not_null(stoat);
    cr_assert_eq(stoat->cost_type, COST_BLOOD);
    cr_assert_eq(stoat->cost, 1);
    cr_assert_eq(stoat->attack, 1);
    cr_assert_eq(stoat->health, 3);
    cr_assert_not_null(card_db_find(&db, "squirrel"));
    cr_assert_eq(card_db_find(&db, "squirrel")->cost_type, COST_FREE);
    card_db_free(&db);
}
