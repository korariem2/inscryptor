/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** one line of text typed by the host (names, numbers)
*/

#include <ctype.h>
#include <string.h>
#include "battle-input.h"
#include "text-entry.h"

void text_entry_start(struct text_entry *entry, const char *initial,
    size_t max_length, int digits_only)
{
    memset(entry, 0, sizeof(*entry));
    entry->max_length = max_length;
    if (entry->max_length > TEXT_ENTRY_SIZE - 1)
        entry->max_length = TEXT_ENTRY_SIZE - 1;
    entry->digits_only = digits_only;
    for (size_t i = 0; initial[i] != '\0' && i < entry->max_length; i++)
        entry->text[entry->length++] = initial[i];
}

static void add_char(struct text_entry *entry, int key)
{
    if (key < ' ' || key > '~')
        return;
    if (entry->digits_only && !isdigit(key))
        return;
    if (entry->length >= entry->max_length)
        return;
    entry->text[entry->length++] = (char)key;
}

enum entry_status text_entry_key(struct text_entry *entry, int key)
{
    if (key == UI_KEY_ESC)
        return ENTRY_CANCELLED;
    if (key == UI_KEY_ENTER)
        return ENTRY_DONE;
    if (key == UI_KEY_BACKSPACE && entry->length > 0)
        entry->text[--entry->length] = '\0';
    else
        add_char(entry, key);
    return ENTRY_EDITING;
}
