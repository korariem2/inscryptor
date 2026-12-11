/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** seeded random generator, so battles and tests are reproducible
*/

#ifndef RNG_H_
    #define RNG_H_

    #include <stddef.h>
    #include "card.h"

struct rng {
    unsigned int state;
};

void rng_seed(struct rng *rng, unsigned int seed);
unsigned int rng_next(struct rng *rng);
/* Number in [0, bound), 0 if bound is 0. */
unsigned int rng_below(struct rng *rng, unsigned int bound);
/* Fisher-Yates shuffle of count cards. */
void rng_shuffle(struct rng *rng, struct card *cards, size_t count);

#endif /* !RNG_H_ */
