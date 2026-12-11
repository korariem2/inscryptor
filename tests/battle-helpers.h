/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** shared helpers for the battle engine tests
*/

#ifndef BATTLE_HELPERS_H_
    #define BATTLE_HELPERS_H_

    #include "battle.h"

/* Cards of tests/fixtures/cards-battle.json, loaded once. */
const struct card_db *test_db(void);
/* Copy of a card of the test set (aborts the test if unknown). */
struct card test_card(const char *id);
/*
** Starts a battle with the given card ids as the deck (first = top),
** no shuffle, the given items, then ends the host setup if
** to_player_turn is set (the player has not drawn yet).
*/
void start_battle(struct battle *b, const char *const *ids, size_t count,
    int to_player_turn);
void start_battle_with_items(struct battle *b, const enum item *items,
    size_t item_count);
/* Puts a card straight on the board, bypassing the rules. */
void put_player(struct battle *b, const char *id, int lane);
void put_host(struct battle *b, const char *id, int lane);
void put_queue(struct battle *b, const char *id, int lane);
/* 1 if the log holds exactly this line. */
int log_has(const struct battle *b, const char *line);

#endif /* !BATTLE_HELPERS_H_ */
