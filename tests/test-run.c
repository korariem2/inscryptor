/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for runs: battles in a run, teeth, deck edits
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"
#include "run-helpers.h"
#include "run.h"

static struct starter_deck starter;
static struct run run;

static void setup_run(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
}

/* A finished battle as the engine leaves it. */
static void finish(struct battle *b, enum winner winner, int scale)
{
    memset(b, 0, sizeof(*b));
    b->phase = PHASE_OVER;
    b->winner = winner;
    b->scale = scale;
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

Test(run, new_run_takes_the_starter, .init = setup_run)
{
    cr_assert_eq(run.deck_count, 4);
    cr_assert_str_eq(run.deck[2].id, "wolf_cub");
    cr_assert_eq(run.item_count, 2);
    cr_assert_eq(run.items[1], ITEM_SCISSORS);
    cr_assert_eq(run.teeth, 0);
    cr_assert_eq(run.lives, RUN_LIVES);
    cr_assert_not(run_is_over(&run));
}

Test(run, battle_setup_uses_the_run, .init = setup_run)
{
    struct battle_setup setup;
    struct battle b;

    run.deck[0].health = 9;
    run_battle_setup(&run, 0, &setup);
    cr_assert_eq(setup.deck_count, 4);
    cr_assert_eq(setup.item_count, 2);
    cr_assert_eq(setup.seed, 0u);
    cr_assert_eq(battle_start(&b, test_db(), &setup), 0);
    cr_assert_eq(b.item_count, 2);
    cr_assert_eq(b.hand[1].health, 9);
}

Test(run, losing_costs_a_life, .init = setup_run)
{
    struct battle b;
    char line[128] = {0};

    finish(&b, WINNER_HOST, -5);
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.lives, 1);
    cr_assert_str_eq(line, "Run: battle lost, 1 life left.");
    cr_assert_not(run_is_over(&run));
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.lives, 0);
    cr_assert(run_is_over(&run));
    cr_assert_str_eq(line, "Run: battle lost, no lives left. The run is "
        "over.");
}

Test(run, winning_gives_teeth_for_the_overkill, .init = setup_run)
{
    struct battle b;
    char line[128] = {0};

    finish(&b, WINNER_PLAYER, 7);
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.teeth, 2);
    cr_assert_eq(run.lives, RUN_LIVES);
    cr_assert_str_eq(line, "Run: battle won, +2 teeth.");
    finish(&b, WINNER_PLAYER, 5);
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.teeth, 2);
    cr_assert_str_eq(line, "Run: battle won, +0 teeth.");
    run.teeth = TEETH_MAX - 1;
    finish(&b, WINNER_PLAYER, 9);
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.teeth, TEETH_MAX);
}

Test(run, items_left_in_the_battle_replace_the_run_items, .init = setup_run)
{
    struct battle b;
    char line[128] = {0};

    finish(&b, WINNER_PLAYER, 6);
    b.items[0] = ITEM_SCISSORS;
    b.item_count = 1;
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), 0);
    cr_assert_eq(run.item_count, 1);
    cr_assert_eq(run.items[0], ITEM_SCISSORS);
}

Test(run, a_battle_in_progress_changes_nothing, .init = setup_run)
{
    struct battle b;
    char line[128] = {0};

    finish(&b, WINNER_NONE, 0);
    b.phase = PHASE_PLAYER_TURN;
    cr_assert_eq(run_end_battle(&run, &b, line, sizeof(line)), -1);
    cr_assert_eq(run.lives, RUN_LIVES);
    cr_assert_eq(run.item_count, 2);
}

Test(run, teeth_stay_in_bounds, .init = setup_run)
{
    assert_done(run_add_teeth(&run, 3));
    assert_done(run_add_teeth(&run, -1));
    cr_assert_eq(run.teeth, 2);
    assert_refused(run_add_teeth(&run, -3), "teeth");
    cr_assert_eq(run.teeth, 2);
    assert_refused(run_add_teeth(&run, TEETH_MAX), "teeth");
    cr_assert_eq(run.teeth, 2);
}

Test(run, add_and_remove_cards, .init = setup_run)
{
    struct card grizzly = test_card("grizzly");

    assert_done(run_deck_add(&run, &grizzly));
    cr_assert_eq(run.deck_count, 5);
    cr_assert_str_eq(run.deck[4].id, "grizzly");
    assert_done(run_deck_remove(&run, 0));
    cr_assert_eq(run.deck_count, 4);
    cr_assert_str_eq(run.deck[0].id, "wolf");
    assert_refused(run_deck_remove(&run, 9), "No card");
    for (int i = 0; i < 3; i++)
        assert_done(run_deck_remove(&run, 0));
    assert_refused(run_deck_remove(&run, 0), "at least one");
    cr_assert_eq(run.deck_count, 1);
}

Test(run, deck_is_capped, .init = setup_run)
{
    struct card stoat = test_card("stoat");

    for (size_t i = run.deck_count; i < DECK_MAX; i++)
        assert_done(run_deck_add(&run, &stoat));
    assert_refused(run_deck_add(&run, &stoat), "full");
}

Test(run, edit_a_copy_never_the_base, .init = setup_run)
{
    assert_done(run_card_rename(&run, 0, "Sir Stoat"));
    assert_done(run_card_set_attack(&run, 0, 4));
    assert_done(run_card_set_health(&run, 0, 9));
    assert_done(run_card_set_cost(&run, 0, COST_BONES, 3));
    assert_done(run_card_toggle_sigil(&run, 0, SIGIL_AIRBORNE));
    cr_assert_str_eq(run.deck[0].name, "Sir Stoat");
    cr_assert_eq(run.deck[0].attack, 4);
    cr_assert_eq(run.deck[0].health, 9);
    cr_assert_eq(run.deck[0].cost_type, COST_BONES);
    cr_assert_eq(run.deck[0].cost, 3);
    cr_assert_eq(run.deck[0].sigils, SIGIL_AIRBORNE);
    cr_assert_str_eq(run.deck[0].id, "stoat");
    cr_assert_str_eq(card_db_find(test_db(), "stoat")->name, "Stoat");
    assert_done(run_card_set_cost(&run, 0, COST_FREE, 5));
    cr_assert_eq(run.deck[0].cost, 0);
}

Test(run, bad_edits_are_refused, .init = setup_run)
{
    struct card before = run.deck[0];

    assert_refused(run_card_set_health(&run, 0, 0), "health");
    assert_refused(run_card_set_health(&run, 0, 100), "health");
    assert_refused(run_card_set_attack(&run, 0, -1), "attack");
    assert_refused(run_card_rename(&run, 0, ""), "name");
    assert_refused(run_card_rename(&run, 0, "A name far too long for a card"
        " box"), "name");
    assert_refused(run_card_rename(&run, 0, "Bad\tname"), "printable");
    assert_refused(run_card_rename(&run, 0, "abcdefghijklmnopqrstuvwxyz012345"),
        "31");
    assert_refused(run_card_set_cost(&run, 0, COST_BLOOD, 0), "cost");
    assert_refused(run_card_set_attack(&run, 7, 1), "No card");
    cr_assert(memcmp(&before, &run.deck[0], sizeof(before)) == 0);
}

Test(run, fledgling_needs_no_evolved_form, .init = setup_run)
{
    assert_done(run_card_toggle_sigil(&run, 0, SIGIL_FLEDGLING));
    cr_assert_eq(run.deck[0].sigils, (unsigned int)SIGIL_FLEDGLING);
    assert_done(run_card_toggle_sigil(&run, 2, SIGIL_FLEDGLING));
    cr_assert_eq(run.deck[2].sigils, 0u);
    cr_assert_str_eq(run.deck[2].evolves_into, "wolf");
    assert_done(run_card_toggle_sigil(&run, 2, SIGIL_FLEDGLING));
    cr_assert_eq(run.deck[2].sigils, (unsigned int)SIGIL_FLEDGLING);
}

Test(run, reset_gives_back_the_base_card, .init = setup_run)
{
    struct card base = test_card("wolf");

    assert_done(run_card_set_health(&run, 1, 9));
    assert_done(run_card_rename(&run, 1, "Big Wolf"));
    assert_done(run_card_reset(&run, 1, test_db()));
    cr_assert(memcmp(&base, &run.deck[1], sizeof(base)) == 0);
    strcpy(run.deck[1].id, "ghost");
    assert_refused(run_card_reset(&run, 1, test_db()), "ghost");
}

Test(run, longest_name_is_accepted, .init = setup_run)
{
    assert_done(run_card_rename(&run, 0, "abcdefghijklmnopqrstuvwxyz01234"));
    cr_assert_str_eq(run.deck[0].name, "abcdefghijklmnopqrstuvwxyz01234");
}
