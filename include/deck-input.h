/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Deck tab input: select, add, remove, edit and reset deck copies
*/

#ifndef DECK_INPUT_H_
    #define DECK_INPUT_H_

    #include "battle-input.h"
    #include "run.h"
    #include "text-entry.h"

enum deck_mode {
    DECK_MODE_LIST,
    DECK_MODE_ADD,
    DECK_MODE_EDIT,
    DECK_MODE_NAME,
    DECK_MODE_ATTACK,
    DECK_MODE_HEALTH,
    DECK_MODE_COST_TYPE,
    DECK_MODE_COST,
    DECK_MODE_SIGILS,
    DECK_MODE_REMOVE,
    DECK_MODE_RESET,
    DECK_MODE_COUNT
};

struct deck_ui {
    enum deck_mode mode;
    size_t cursor;
    size_t catalog_cursor;
    enum cost_type cost_type;
    struct text_entry entry;
    struct catalog_filter filter;
    char status[MOVE_MESSAGE_SIZE];
};

void deck_ui_init(struct deck_ui *ui);
/* Handles one key of the Deck tab; db is the catalog for adding. */
void deck_ui_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key);

#endif /* !DECK_INPUT_H_ */
