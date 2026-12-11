/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** consumable items (proof of concept: 4 of them)
*/

#ifndef ITEM_H_
    #define ITEM_H_

    #define ITEM_KIND_COUNT 4

enum item {
    ITEM_NONE,
    ITEM_PLIERS,
    ITEM_HOURGLASS,
    ITEM_SQUIRREL_BOTTLE,
    ITEM_SCISSORS
};

/* Display name ("Squirrel Bottle"), NULL for ITEM_NONE or unknown. */
const char *item_name(enum item item);
/* Item from its display name, ITEM_NONE if unknown. */
enum item item_from_name(const char *name);

#endif /* !ITEM_H_ */
