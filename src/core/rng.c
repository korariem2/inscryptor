/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** seeded random generator (xorshift32), so battles are reproducible
*/

#include "rng.h"

void rng_seed(struct rng *rng, unsigned int seed)
{
    rng->state = seed * 2654435761u ^ 0x9E3779B9u;
    if (rng->state == 0)
        rng->state = 1;
}

unsigned int rng_next(struct rng *rng)
{
    unsigned int x = rng->state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng->state = x;
    return x;
}

unsigned int rng_below(struct rng *rng, unsigned int bound)
{
    if (bound == 0)
        return 0;
    return rng_next(rng) % bound;
}

void rng_shuffle(struct rng *rng, struct card *cards, size_t count)
{
    struct card tmp;
    size_t j;

    for (size_t i = count; i > 1; i--) {
        j = rng_below(rng, (unsigned int)i);
        tmp = cards[i - 1];
        cards[i - 1] = cards[j];
        cards[j] = tmp;
    }
}
