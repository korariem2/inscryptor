/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading base cards from a JSON file
*/

#ifndef CARD_DB_H_
    #define CARD_DB_H_

    #include <stddef.h>
    #include "card.h"

struct card_db {
    struct card *cards;
    size_t count;
};

/*
** Loads the cards of the JSON file at path into db.
** Returns 0 on success. On error returns -1, leaves db empty and writes
** a message for the host into err (at most err_size bytes).
*/
int card_db_load(const char *path, struct card_db *db,
    char *err, size_t err_size);
/* Card with this id, or NULL. */
const struct card *card_db_find(const struct card_db *db, const char *id);
/* Frees the cards and empties db. */
void card_db_free(struct card_db *db);

#endif /* !CARD_DB_H_ */
