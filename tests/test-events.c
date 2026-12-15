/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the five events
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"
#include "events.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct run run;
static struct stock stock;
static struct rng rng;

static void setup_events(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    stock_init(&stock);
    rng_seed(&rng, 1);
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

Test(events, sacrifice_moves_the_sigils, .init = setup_events)
{
    assert_done(event_sacrifice(&run, 3, 0));
    cr_assert_eq(run.deck_count, 3);
    cr_assert_str_eq(run.deck[0].id, "stoat");
    cr_assert_eq(run.deck[0].sigils, (unsigned int)SIGIL_AIRBORNE);
    assert_done(event_sacrifice(&run, 2, 0));
    cr_assert_eq(run.deck[0].sigils, (unsigned int)(SIGIL_AIRBORNE
        | SIGIL_FLEDGLING));
    cr_assert_str_eq(run.deck[0].evolves_into, "");
    cr_assert_eq(run.deck_count, 2);
}

Test(events, sacrifice_refusals, .init = setup_events)
{
    assert_refused(event_sacrifice(&run, 1, 0), "no sigil");
    assert_refused(event_sacrifice(&run, 3, 3), "two different");
    assert_refused(event_sacrifice(&run, 9, 0), "No card");
    cr_assert_eq(run.deck_count, 4);
}

Test(events, campfire_first_upgrade_is_safe, .init = setup_events)
{
    struct campfire_visit visit;

    campfire_start(&visit, 0);
    assert_done(event_campfire(&run, &visit, CAMPFIRE_HEALTH, &rng));
    cr_assert_eq(run.deck[0].health, 4);
    cr_assert_eq(visit.upgrades, 1);
    cr_assert_not(visit.destroyed);
}

Test(events, campfire_repeats_risk_the_card, .init = setup_events)
{
    struct campfire_visit visit;
    int destroyed = 0;
    int survived = 0;

    for (unsigned int seed = 1; seed <= 40; seed++) {
        run_new(&run, &starter);
        rng_seed(&rng, seed);
        campfire_start(&visit, 0);
        event_campfire(&run, &visit, CAMPFIRE_ATTACK, &rng);
        event_campfire(&run, &visit, CAMPFIRE_ATTACK, &rng);
        destroyed += visit.destroyed;
        survived += !visit.destroyed;
        cr_assert_eq(run.deck_count, visit.destroyed ? 3u : 4u);
        if (!visit.destroyed)
            cr_assert_eq(run.deck[0].attack, 3);
    }
    cr_assert(destroyed > 5 && survived > 5, "%d destroyed, %d survived",
        destroyed, survived);
}

Test(events, campfire_limits, .init = setup_events)
{
    struct campfire_visit visit;

    run.deck[0].health = 99;
    campfire_start(&visit, 0);
    assert_refused(event_campfire(&run, &visit, CAMPFIRE_HEALTH, &rng),
        "99");
    run.deck_count = 1;
    assert_done(event_campfire(&run, &visit, CAMPFIRE_ATTACK, &rng));
    assert_refused(event_campfire(&run, &visit, CAMPFIRE_ATTACK, &rng),
        "last card");
    cr_assert_eq(run.deck[0].attack, 2);
}

Test(events, items_offer_three_different, .init = setup_events)
{
    enum item offer[ITEM_OFFER_COUNT];

    cr_assert_eq(event_items_offer(&stock, &run, &rng, offer), 3);
    cr_assert_neq(offer[0], offer[1]);
    cr_assert_neq(offer[0], offer[2]);
    cr_assert_neq(offer[1], offer[2]);
    for (int i = 0; i < 3; i++)
        cr_assert(offer[i] >= ITEM_PLIERS && offer[i] <= ITEM_SCISSORS);
}

Test(events, items_offer_only_what_is_available, .init = setup_events)
{
    enum item offer[ITEM_OFFER_COUNT];

    stock_add_category(&stock, "Items");
    stock_add_item(&stock, 0, ITEM_PLIERS, 1);
    stock_add_item(&stock, 0, ITEM_HOURGLASS, 1);
    cr_assert_eq(event_items_offer(&stock, &run, &rng, offer), 1);
    cr_assert_eq(offer[0], ITEM_HOURGLASS);
}

Test(events, taking_an_item, .init = setup_events)
{
    assert_done(event_items_take(&run, &stock, ITEM_HOURGLASS));
    cr_assert_eq(run.item_count, 3);
    cr_assert_eq(run.items[2], ITEM_HOURGLASS);
    assert_refused(event_items_take(&run, &stock, ITEM_PLIERS), "3 items");
}

Test(events, an_item_needs_a_copy_in_stock, .init = setup_events)
{
    stock_add_category(&stock, "Items");
    stock_add_item(&stock, 0, ITEM_PLIERS, 1);
    assert_refused(event_items_take(&run, &stock, ITEM_PLIERS), "stock");
    assert_refused(event_items_take(&run, &stock, ITEM_HOURGLASS), "stock");
    cr_assert_eq(run.item_count, 2);
}

Test(events, duplicate_with_teeth_at_the_top, .init = setup_events)
{
    struct card stoat = test_card("stoat");

    stock_add_category(&stock, "Cards");
    stock_add_card(&stock, 0, &stoat, 1);
    run.teeth = TEETH_MAX;
    assert_refused(event_duplicate(&run, &stock, 0), "teeth");
    cr_assert_eq(run.teeth, TEETH_MAX);
}

Test(events, duplicate_with_a_copy_available, .init = setup_events)
{
    struct card stoat = test_card("stoat");

    run.deck[0].health = 7;
    stock_add_category(&stock, "Cards");
    stock_add_card(&stock, 0, &stoat, 2);
    assert_done(event_duplicate(&run, &stock, 0));
    cr_assert_eq(run.deck_count, 5);
    cr_assert_str_eq(run.deck[4].id, "stoat");
    cr_assert_eq(run.deck[4].health, 7);
    cr_assert_eq(run.teeth, 0);
}

Test(events, duplicate_without_a_copy_gives_teeth, .init = setup_events)
{
    struct card stoat = test_card("stoat");
    struct move_result result;

    stock_add_category(&stock, "Cards");
    stock_add_card(&stock, 0, &stoat, 1);
    result = event_duplicate(&run, &stock, 0);
    assert_done(result);
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(run.teeth, DUPLICATE_TEETH);
    cr_assert_not_null(strstr(result.message, "teeth"), "%s",
        result.message);
}

Test(events, merge_fuses_two_copies, .init = setup_events)
{
    struct card stoat = test_card("stoat");

    run_deck_add(&run, &stoat);
    run_card_toggle_sigil(&run, 4, SIGIL_AIRBORNE);
    run_card_set_attack(&run, 4, 2);
    assert_done(event_merge(&run, 0, 4));
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(run.deck[0].attack, 3);
    cr_assert_eq(run.deck[0].health, 6);
    cr_assert_eq(run.deck[0].sigils, (unsigned int)SIGIL_AIRBORNE);
}

Test(events, merge_refusals, .init = setup_events)
{
    assert_refused(event_merge(&run, 0, 1), "same card");
    assert_refused(event_merge(&run, 0, 0), "two different");
    assert_refused(event_merge(&run, 0, 9), "No card");
    cr_assert_eq(run.deck_count, 4);
}

Test(events, merge_caps_at_99, .init = setup_events)
{
    struct card stoat = test_card("stoat");

    run_deck_add(&run, &stoat);
    run_card_set_health(&run, 4, 98);
    assert_done(event_merge(&run, 4, 0));
    cr_assert_eq(run.deck_count, 4);
    cr_assert_eq(run.deck[3].health, 99);
}
