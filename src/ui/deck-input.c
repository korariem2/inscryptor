/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Deck tab input: select, add, remove, edit and reset deck copies
*/

#include <string.h>
#include "deck-input.h"

void deck_ui_init(struct deck_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void deck_ui_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    (void)ui;
    (void)run;
    (void)db;
    (void)key;
}
