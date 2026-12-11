/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** seeded random generator (stub)
*/

#include "rng.h"

void rng_seed(struct rng *rng, unsigned int seed)
{
    rng->state = seed;
}

unsigned int rng_next(struct rng *rng)
{
    return rng->state;
}

unsigned int rng_below(struct rng *rng, unsigned int bound)
{
    (void)rng;
    (void)bound;
    return 0;
}

void rng_shuffle(struct rng *rng, struct card *cards, size_t count)
{
    (void)rng;
    (void)cards;
    (void)count;
}
