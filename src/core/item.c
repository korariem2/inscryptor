/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** consumable items: names
*/

#include <stddef.h>
#include <string.h>
#include "item.h"

static const char *const ITEM_NAMES[ITEM_KIND_COUNT + 1] = {
    NULL,
    "Pliers",
    "Hourglass",
    "Squirrel Bottle",
    "Scissors"
};

const char *item_name(enum item item)
{
    if ((int)item <= ITEM_NONE || (int)item > ITEM_KIND_COUNT)
        return NULL;
    return ITEM_NAMES[item];
}

enum item item_from_name(const char *name)
{
    if (name == NULL)
        return ITEM_NONE;
    for (int i = 1; i <= ITEM_KIND_COUNT; i++) {
        if (strcmp(name, ITEM_NAMES[i]) == 0)
            return (enum item)i;
    }
    return ITEM_NONE;
}
