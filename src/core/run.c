/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** a run: the deck, items, teeth and lives that battles are part of
*/

#include <string.h>
#include "run.h"

void run_new(struct run *run, const struct starter_deck *starter)
{
    (void)starter;
    memset(run, 0, sizeof(*run));
}

void run_battle_setup(const struct run *run, unsigned int seed,
    struct battle_setup *setup)
{
    (void)run;
    (void)seed;
    memset(setup, 0, sizeof(*setup));
}

int run_end_battle(struct run *run, const struct battle *b, char *message,
    size_t size)
{
    (void)run;
    (void)b;
    (void)message;
    (void)size;
    return -1;
}

int run_is_over(const struct run *run)
{
    (void)run;
    return 0;
}

struct move_result run_add_teeth(struct run *run, int delta)
{
    struct move_result result = {MOVE_ERROR, "Not implemented."};

    (void)run;
    (void)delta;
    return result;
}
