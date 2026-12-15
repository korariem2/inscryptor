/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** one line of text typed by the host (names, numbers)
*/

#include <string.h>
#include "text-entry.h"

void text_entry_start(struct text_entry *entry, const char *initial,
    size_t max_length, int digits_only)
{
    (void)initial;
    memset(entry, 0, sizeof(*entry));
    entry->max_length = max_length;
    entry->digits_only = digits_only;
}

enum entry_status text_entry_key(struct text_entry *entry, int key)
{
    (void)entry;
    (void)key;
    return ENTRY_EDITING;
}
