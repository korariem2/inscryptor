/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: state and moves (rules in CLAUDE.md, "Game rules")
*/

#ifndef BATTLE_H_
    #define BATTLE_H_

    #include <stddef.h>
    #include "card.h"
    #include "card-db.h"
    #include "item.h"
    #include "rng.h"
    #include "battle-log.h"

    #define LANE_COUNT 4
    #define SQUIRREL_ID "squirrel"
    #define SCALE_LIMIT 5
    #define SIDE_DECK_SIZE 10
    #define OPENING_MAIN_CARDS 3
    #define ITEM_MAX 3
    #define DECK_MAX 64
    #define HAND_MAX 64
    #define MOVE_MESSAGE_SIZE 128

/* A card on the board. present is 0 for an empty slot. */
struct unit {
    int present;
    struct card card;
    int health;
    int placed_turn;
};

enum phase {
    PHASE_HOST_SETUP,
    PHASE_PLAYER_TURN,
    PHASE_HOST_TURN,
    PHASE_OVER
};

enum winner {
    WINNER_NONE,
    WINNER_PLAYER,
    WINNER_HOST
};

enum deck_choice {
    DECK_MAIN,
    DECK_SIDE
};

enum move_status {
    MOVE_DONE,
    MOVE_WARNING,
    MOVE_ERROR
};

struct move_result {
    enum move_status status;
    char message[MOVE_MESSAGE_SIZE];
};

/* A result with a printf-style message (for edits outside battles). */
struct move_result move_result_make(enum move_status status,
    const char *fmt, ...);

/*
** What a battle starts with. deck[0] is the top of the deck.
** seed 0 keeps the deck in the given order (no shuffle).
*/
struct battle_setup {
    const struct card *deck;
    size_t deck_count;
    const enum item *items;
    size_t item_count;
    unsigned int seed;
};

/*
** squirrels_left: Squirrels the stock still has for Squirrel Bottle (-1:
** no limit, the default; the app sets it). bottle_squirrels: Squirrels
** that Squirrel Bottle added this battle.
** Main deck: main_deck[main_count - 1] is the top card.
** Scale: positive towards the host losing, negative towards the player.
** turn: player turn number (0 during host setup); the host turn that
** follows player turn N is host turn N.
*/
/*
** Asked before a host card evolves into its evolved form: 1 if a copy is
** available. available NULL: always (the default; the app sets it).
*/
struct evolve_check {
    int (*available)(const void *context, const char *card_id);
    const void *context;
};

struct battle {
    const struct card_db *db;
    struct unit player_row[LANE_COUNT];
    struct unit host_row[LANE_COUNT];
    struct unit host_queue[LANE_COUNT];
    struct card main_deck[DECK_MAX];
    size_t main_count;
    int side_count;
    struct card hand[HAND_MAX];
    size_t hand_count;
    enum item items[ITEM_MAX];
    size_t item_count;
    int bones;
    int scale;
    enum phase phase;
    enum winner winner;
    int turn;
    int has_drawn;
    int skip_host_turn;
    int starvation_count;
    int squirrels_left;
    int bottle_squirrels;
    struct evolve_check host_evolve;
    int warnings_on;
    const char *suffix;
    struct rng rng;
    struct battle_log log;
};

/*
** Starts a battle: shuffles the deck (unless seed is 0), deals the fair
** hand (1 Squirrel + 3 main cards, at least one playable if the deck has
** one), then enters the host setup phase. db must hold a "squirrel" card.
** Returns 0, or -1 if the setup is invalid (too many cards or items, no
** squirrel in db).
*/
int battle_start(struct battle *b, const struct card_db *db,
    const struct battle_setup *setup);

/*
** Moves. lane is 0 to 3 (shown as 1 to 4 in the log). force applies a
** move that only breaks a rule (MOVE_WARNING); errors are never applied.
*/
struct move_result battle_host_place(struct battle *b, const char *card_id,
    int lane, int to_queue, int force);
struct move_result battle_host_end_turn(struct battle *b);
struct move_result battle_draw(struct battle *b, enum deck_choice deck,
    int force);
/* sacrifices: bit i set = sacrifice the player's card in lane i. */
struct move_result battle_play(struct battle *b, size_t hand_index,
    int lane, unsigned int sacrifices, int force);
struct move_result battle_use_item(struct battle *b, enum item item,
    int lane, int force);
struct move_result battle_ring_bell(struct battle *b, int force);

/* 1 if the card can be played with no card on the board and no bones. */
int battle_is_playable(const struct card *card);

#endif /* !BATTLE_H_ */
