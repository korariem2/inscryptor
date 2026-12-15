/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading the starter deck (cards and items) from a JSON file
*/

#ifndef DECK_FILE_H_
    #define DECK_FILE_H_

    #include <stddef.h>
    #include "battle.h"

struct starter_deck {
    struct card cards[DECK_MAX];
    size_t count;
    enum item items[ITEM_MAX];
    size_t item_count;
};

/*
** Reads {"deck": [card ids], "items": [item names]} from path, using db
** for the cards. Returns 0, or -1 with a message for the host in err.
*/
int deck_file_load(const char *path, const struct card_db *db,
    struct starter_deck *deck, char *err, size_t err_size);

#endif /* !DECK_FILE_H_ */
