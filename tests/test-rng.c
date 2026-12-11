/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the random generator and item names
*/

#include <criterion/criterion.h>
#include <string.h>
#include "rng.h"
#include "item.h"

Test(rng, same_seed_gives_same_sequence)
{
    struct rng a;
    struct rng b;
    unsigned int first;

    rng_seed(&a, 42);
    rng_seed(&b, 42);
    first = rng_next(&b);
    cr_assert_eq(rng_next(&a), first);
    for (int i = 0; i < 10; i++)
        cr_assert_eq(rng_next(&a), rng_next(&b));
    cr_assert_neq(rng_next(&a), first);
    rng_seed(&b, 43);
    rng_seed(&a, 42);
    cr_assert_neq(rng_next(&a), rng_next(&b));
}

Test(rng, below_stays_in_bounds)
{
    struct rng rng;
    int seen[6] = {0};
    unsigned int value;

    rng_seed(&rng, 7);
    for (int i = 0; i < 1000; i++) {
        value = rng_below(&rng, 6);
        cr_assert_lt(value, 6u);
        seen[value]++;
    }
    for (int i = 0; i < 6; i++)
        cr_assert_gt(seen[i], 0, "value %d never drawn", i);
    cr_assert_eq(rng_below(&rng, 0), 0u);
}

Test(rng, seed_zero_is_not_stuck)
{
    struct rng rng;
    unsigned int first;

    rng_seed(&rng, 0);
    first = rng_next(&rng);
    cr_assert_neq(first, rng_next(&rng));
}

Test(rng, shuffle_keeps_every_card)
{
    struct card cards[8] = {0};
    struct rng rng;
    int seen[8] = {0};
    int moved = 0;

    for (int i = 0; i < 8; i++)
        cards[i].attack = i;
    rng_seed(&rng, 5);
    rng_shuffle(&rng, cards, 8);
    for (int i = 0; i < 8; i++) {
        seen[cards[i].attack]++;
        moved += cards[i].attack != i;
    }
    for (int i = 0; i < 8; i++)
        cr_assert_eq(seen[i], 1);
    cr_assert_gt(moved, 0);
}

Test(item, names_round_trip)
{
    enum item items[] = {ITEM_PLIERS, ITEM_HOURGLASS, ITEM_SQUIRREL_BOTTLE,
        ITEM_SCISSORS};

    for (int i = 0; i < ITEM_KIND_COUNT; i++)
        cr_assert_eq(item_from_name(item_name(items[i])), items[i]);
    cr_assert_str_eq(item_name(ITEM_SQUIRREL_BOTTLE), "Squirrel Bottle");
    cr_assert_null(item_name(ITEM_NONE));
    cr_assert_eq(item_from_name("Magnifier"), ITEM_NONE);
}
