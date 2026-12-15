/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the five events: Sacrifice, Campfire, Items, Duplicate, Merge
*/

#include "events.h"

static struct move_result not_done(void)
{
    struct move_result result = {MOVE_ERROR, "Not implemented."};

    return result;
}

struct move_result event_sacrifice(struct run *run, size_t donor,
    size_t receiver)
{
    (void)run;
    (void)donor;
    (void)receiver;
    return not_done();
}

void campfire_start(struct campfire_visit *visit, size_t index)
{
    visit->index = index;
    visit->upgrades = 0;
    visit->destroyed = 0;
}

struct move_result event_campfire(struct run *run,
    struct campfire_visit *visit, enum campfire_stat stat, struct rng *rng)
{
    (void)run;
    (void)visit;
    (void)stat;
    (void)rng;
    return not_done();
}

size_t event_items_offer(const struct stock *stock, const struct run *run,
    struct rng *rng, enum item *offer)
{
    (void)stock;
    (void)run;
    (void)rng;
    (void)offer;
    return 0;
}

struct move_result event_items_take(struct run *run, enum item item)
{
    (void)run;
    (void)item;
    return not_done();
}

struct move_result event_duplicate(struct run *run, const struct stock *stock,
    size_t index)
{
    (void)run;
    (void)stock;
    (void)index;
    return not_done();
}

struct move_result event_merge(struct run *run, size_t first, size_t second)
{
    (void)run;
    (void)first;
    (void)second;
    return not_done();
}
