/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading base cards from a JSON file
*/

#include <stddef.h>
#include "card-db.h"

int card_db_load(const char *path, struct card_db *db,
    char *err, size_t err_size)
{
    (void)path;
    (void)err;
    (void)err_size;
    db->cards = NULL;
    db->count = 0;
    return -1;
}

const struct card *card_db_find(const struct card_db *db, const char *id)
{
    (void)db;
    (void)id;
    return NULL;
}

void card_db_free(struct card_db *db)
{
    (void)db;
}
