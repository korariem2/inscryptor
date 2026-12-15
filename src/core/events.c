/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** deck events: Sacrifice, Campfire, Merge
*/

#include <string.h>
#include "card-check.h"
#include "events.h"

static const char *const STAT_NAMES[] = {"ATK", "HP"};

static struct move_result no_card(void)
{
    return move_result_make(MOVE_ERROR, "No card there.");
}

static int add_capped(int value, int bonus)
{
    return value + bonus > STAT_MAX ? STAT_MAX : value + bonus;
}

struct move_result event_sacrifice(struct run *run, size_t donor,
    size_t receiver)
{
    struct move_result result;
    char donor_name[CARD_NAME_SIZE];

    if (donor >= run->deck_count || receiver >= run->deck_count)
        return no_card();
    if (donor == receiver)
        return move_result_make(MOVE_ERROR, "Pick two different cards.");
    if (run->deck[donor].sigils == 0)
        return move_result_make(MOVE_ERROR, "%s has no sigil to give.",
            run->deck[donor].name);
    strcpy(donor_name, run->deck[donor].name);
    run->deck[receiver].sigils |= run->deck[donor].sigils;
    result = move_result_make(MOVE_DONE, "Sacrifice: %s gives its sigils "
        "to %s and leaves the deck.", donor_name, run->deck[receiver].name);
    run_deck_remove(run, donor);
    return result;
}

void campfire_start(struct campfire_visit *visit, size_t index)
{
    visit->index = index;
    visit->upgrades = 0;
    visit->destroyed = 0;
}

/* After the first upgrade of a visit, the card may burn (1 in 2). */
static int campfire_burns(const struct campfire_visit *visit, struct rng *rng)
{
    return visit->upgrades > 0 && rng_below(rng, CAMPFIRE_RISK_ONE_IN) == 0;
}

/* 1 if the upgrade cannot happen (result set), else 0. */
static int campfire_refused(const struct run *run,
    const struct campfire_visit *visit, enum campfire_stat stat,
    struct move_result *result)
{
    const struct card *card = &run->deck[visit->index];
    int value = stat == CAMPFIRE_ATTACK ? card->attack : card->health;

    if (value >= STAT_MAX)
        *result = move_result_make(MOVE_ERROR, "%s already has %d %s.",
            card->name, STAT_MAX, STAT_NAMES[stat]);
    else if (visit->upgrades > 0 && run->deck_count <= 1)
        *result = move_result_make(MOVE_ERROR, "%s is the last card of the "
            "deck: it cannot be put at risk.", card->name);
    else
        return 0;
    return 1;
}

static struct move_result campfire_burn(struct run *run,
    struct campfire_visit *visit)
{
    struct move_result result = move_result_make(MOVE_DONE, "Campfire: %s "
        "was destroyed.", run->deck[visit->index].name);

    visit->destroyed = 1;
    run_deck_remove(run, visit->index);
    return result;
}

struct move_result event_campfire(struct run *run,
    struct campfire_visit *visit, enum campfire_stat stat, struct rng *rng)
{
    struct move_result result;
    struct card *card;
    int *value;

    if (visit->destroyed || visit->index >= run->deck_count)
        return no_card();
    if (campfire_refused(run, visit, stat, &result))
        return result;
    if (campfire_burns(visit, rng))
        return campfire_burn(run, visit);
    card = &run->deck[visit->index];
    value = stat == CAMPFIRE_ATTACK ? &card->attack : &card->health;
    (*value)++;
    visit->upgrades++;
    return move_result_make(MOVE_DONE, "Campfire: %s +1 %s (%d).",
        card->name, STAT_NAMES[stat], *value);
}

struct move_result event_merge(struct run *run, size_t first, size_t second)
{
    struct card *kept;
    const struct card *gone;
    struct move_result result;

    if (first >= run->deck_count || second >= run->deck_count)
        return no_card();
    if (first == second)
        return move_result_make(MOVE_ERROR, "Pick two different copies.");
    kept = &run->deck[first];
    gone = &run->deck[second];
    if (strcmp(kept->id, gone->id) != 0)
        return move_result_make(MOVE_ERROR, "%s and %s are not the same "
            "card.", kept->name, gone->name);
    kept->attack = add_capped(kept->attack, gone->attack);
    kept->health = add_capped(kept->health, gone->health);
    kept->sigils |= gone->sigils;
    result = move_result_make(MOVE_DONE, "Merge: %s now has %d ATK and %d "
        "HP.", kept->name, kept->attack, kept->health);
    run_deck_remove(run, second);
    return result;
}
