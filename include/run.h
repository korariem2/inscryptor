/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** a run: the deck, items, teeth and lives that battles are part of
*/

#ifndef RUN_H_
    #define RUN_H_

    #include <stddef.h>
    #include "battle.h"
    #include "deck-file.h"

    #define RUN_LIVES 2
    #define TEETH_MAX 9999

struct run {
    struct card deck[DECK_MAX];
    size_t deck_count;
    enum item items[ITEM_MAX];
    size_t item_count;
    int teeth;
    int lives;
};

/* A new run: the starter deck and items, 0 teeth, 2 lives. */
void run_new(struct run *run, const struct starter_deck *starter);
/* What battle_start() needs to start a battle with the run's deck. */
void run_battle_setup(const struct run *run, unsigned int seed,
    struct battle_setup *setup);
/*
** Applies a finished battle: items left, a life lost, or teeth for the
** scale past 5. Writes the "Run: ..." log line into message.
** Returns 0, or -1 (nothing changed) if the battle is not over.
*/
int run_end_battle(struct run *run, const struct battle *b, char *message,
    size_t size);
/* 1 once the run has no lives left. */
int run_is_over(const struct run *run);
/* Adds delta teeth (negative removes); refused outside 0 to TEETH_MAX. */
struct move_result run_add_teeth(struct run *run, int delta);

/*
** Deck edits (src/core/run-deck.c). Each applies to the deck's copy only,
** is checked like data/cards.json, and returns MOVE_DONE with a message
** for the host, or MOVE_ERROR with the reason (nothing changed).
*/
struct move_result run_deck_add(struct run *run, const struct card *base);
struct move_result run_deck_remove(struct run *run, size_t index);
struct move_result run_card_rename(struct run *run, size_t index,
    const char *name);
struct move_result run_card_set_attack(struct run *run, size_t index,
    int attack);
struct move_result run_card_set_health(struct run *run, size_t index,
    int health);
struct move_result run_card_set_cost(struct run *run, size_t index,
    enum cost_type type, int cost);
struct move_result run_card_toggle_sigil(struct run *run, size_t index,
    unsigned int sigil);
/* Back to the base card of db with the same id. */
struct move_result run_card_reset(struct run *run, size_t index,
    const struct card_db *db);

#endif /* !RUN_H_ */
