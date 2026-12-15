/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** catalog filter: which catalog cards are shown
*/

#include "battle-input.h"

int catalog_hidden(const struct catalog_filter *filter, size_t index)
{
    if (filter == NULL || filter->hidden == NULL)
        return 0;
    return filter->hidden(filter->context, index);
}

size_t catalog_next(const struct catalog_filter *filter, size_t count,
    size_t index, int step)
{
    while (index < count) {
        if (!catalog_hidden(filter, index))
            return index;
        if (step < 0 && index == 0)
            return count;
        index = step < 0 ? index - 1 : index + 1;
    }
    return count;
}

void catalog_key(const struct catalog_filter *filter, size_t count,
    size_t *cursor, int key)
{
    size_t next = count;

    if (key == UI_KEY_UP && *cursor > 0)
        next = catalog_next(filter, count, *cursor - 1, -1);
    if (key == UI_KEY_DOWN)
        next = catalog_next(filter, count, *cursor + 1, 1);
    if (next < count)
        *cursor = next;
}

int catalog_settle(const struct catalog_filter *filter, size_t count,
    size_t *cursor)
{
    size_t next;

    if (*cursor >= count)
        *cursor = count > 0 ? count - 1 : 0;
    next = catalog_next(filter, count, *cursor, 1);
    if (next == count)
        next = catalog_next(filter, count, *cursor, -1);
    if (next == count)
        return 0;
    *cursor = next;
    return 1;
}

size_t catalog_place(const struct catalog_filter *filter, size_t index)
{
    size_t place = 0;

    for (size_t i = 0; i < index; i++) {
        if (!catalog_hidden(filter, i))
            place++;
    }
    return place;
}
