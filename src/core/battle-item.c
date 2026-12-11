/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: items (not implemented yet)
*/

#include "battle-rules.h"

struct move_result battle_use_item(struct battle *b, enum item item,
    int lane, int force)
{
    (void)b;
    (void)item;
    (void)lane;
    (void)force;
    return move_error("Items are not implemented yet.");
}
