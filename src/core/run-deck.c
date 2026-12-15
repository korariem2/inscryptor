/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** deck edits: the run's copies of cards
*/

#include "run.h"

static struct move_result not_done(void)
{
    struct move_result result = {MOVE_ERROR, "Not implemented."};

    return result;
}

struct move_result run_deck_add(struct run *run, const struct card *base)
{
    (void)run;
    (void)base;
    return not_done();
}

struct move_result run_deck_remove(struct run *run, size_t index)
{
    (void)run;
    (void)index;
    return not_done();
}

struct move_result run_card_rename(struct run *run, size_t index,
    const char *name)
{
    (void)run;
    (void)index;
    (void)name;
    return not_done();
}

struct move_result run_card_set_attack(struct run *run, size_t index,
    int attack)
{
    (void)run;
    (void)index;
    (void)attack;
    return not_done();
}

struct move_result run_card_set_health(struct run *run, size_t index,
    int health)
{
    (void)run;
    (void)index;
    (void)health;
    return not_done();
}

struct move_result run_card_set_cost(struct run *run, size_t index,
    enum cost_type type, int cost)
{
    (void)run;
    (void)index;
    (void)type;
    (void)cost;
    return not_done();
}

struct move_result run_card_toggle_sigil(struct run *run, size_t index,
    unsigned int sigil)
{
    (void)run;
    (void)index;
    (void)sigil;
    return not_done();
}

struct move_result run_card_reset(struct run *run, size_t index,
    const struct card_db *db)
{
    (void)run;
    (void)index;
    (void)db;
    return not_done();
}
