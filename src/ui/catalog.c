/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** catalog filter: which catalog cards are shown
*/

#include "battle-input.h"

int catalog_hidden(const struct catalog_filter *filter, size_t index)
{
    (void)filter;
    (void)index;
    return 0;
}

size_t catalog_next(const struct catalog_filter *filter, size_t count,
    size_t index, int step)
{
    (void)filter;
    (void)step;
    return index < count ? index : count;
}
