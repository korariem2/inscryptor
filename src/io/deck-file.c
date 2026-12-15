/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading the starter deck (stub)
*/

#include "deck-file.h"

int deck_file_load(const char *path, const struct card_db *db,
    struct starter_deck *deck, char *err, size_t err_size)
{
    (void)path;
    (void)db;
    (void)err;
    (void)err_size;
    deck->count = 0;
    deck->item_count = 0;
    return -1;
}
