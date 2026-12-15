/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab input state machine (stub)
*/

#include <string.h>
#include "battle-input.h"

void battle_ui_init(struct battle_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void battle_ui_key(struct battle_ui *ui, struct battle *b, int key)
{
    (void)ui;
    (void)b;
    (void)key;
}
