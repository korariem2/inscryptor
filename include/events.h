/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the five events: Sacrifice, Campfire, Items, Duplicate, Merge
*/

#ifndef EVENTS_H_
    #define EVENTS_H_

    #include <stddef.h>
    #include "rng.h"
    #include "stock.h"

    #define DUPLICATE_TEETH 3
    #define ITEM_OFFER_COUNT 3
    #define CAMPFIRE_RISK_ONE_IN 2

enum campfire_stat {
    CAMPFIRE_ATTACK,
    CAMPFIRE_HEALTH
};

/* One campfire visit: the card being upgraded and how many times. */
struct campfire_visit {
    size_t index;
    int upgrades;
    int destroyed;
};

/*
** Each event returns MOVE_DONE with a message for the host, or MOVE_ERROR
** with the reason (nothing changed). Indexes are positions in the deck.
*/
struct move_result event_sacrifice(struct run *run, size_t donor,
    size_t receiver);
/* Starts a visit for the card at index. */
void campfire_start(struct campfire_visit *visit, size_t index);
/*
** +1 ATK or +1 HP. The first upgrade of a visit is safe; each next one
** has a 1 in 2 chance (rng) of destroying the card (visit->destroyed).
*/
struct move_result event_campfire(struct run *run,
    struct campfire_visit *visit, enum campfire_stat stat, struct rng *rng);
/*
** Up to 3 different item kinds with a copy available, picked at random.
** Returns how many were put into offer.
*/
size_t event_items_offer(const struct stock *stock, const struct run *run,
    struct rng *rng, enum item *offer);
/* Refused without a copy available in the stock, or at 3 items held. */
struct move_result event_items_take(struct run *run, const struct stock *stock,
    enum item item);
/* A copy of the deck card at index, or 3 teeth if none is available. */
struct move_result event_duplicate(struct run *run, const struct stock *stock,
    size_t index);
/* Fuses second into first (same id): ATK and HP added, sigils combined. */
struct move_result event_merge(struct run *run, size_t first, size_t second);

#endif /* !EVENTS_H_ */
