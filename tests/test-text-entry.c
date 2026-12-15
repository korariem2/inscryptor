/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for typed text (names, numbers)
*/

#include <criterion/criterion.h>
#include "battle-input.h"
#include "text-entry.h"

static void type(struct text_entry *entry, const char *keys)
{
    for (size_t i = 0; keys[i] != '\0'; i++)
        cr_assert_eq(text_entry_key(entry, keys[i]), ENTRY_EDITING);
}

Test(text_entry, typing_and_backspace)
{
    struct text_entry entry;

    text_entry_start(&entry, "Stoat", 10, 0);
    cr_assert_str_eq(entry.text, "Stoat");
    text_entry_key(&entry, UI_KEY_BACKSPACE);
    text_entry_key(&entry, UI_KEY_BACKSPACE);
    type(&entry, "ry X");
    cr_assert_str_eq(entry.text, "Stoary X");
    cr_assert_eq(entry.length, 8);
    cr_assert_eq(text_entry_key(&entry, UI_KEY_ENTER), ENTRY_DONE);
    cr_assert_str_eq(entry.text, "Stoary X");
}

Test(text_entry, length_is_capped)
{
    struct text_entry entry;

    text_entry_start(&entry, "abcdef", 4, 0);
    cr_assert_str_eq(entry.text, "abcd");
    type(&entry, "xyz");
    cr_assert_str_eq(entry.text, "abcd");
    text_entry_start(&entry, "", 200, 0);
    cr_assert_eq(entry.max_length, TEXT_ENTRY_SIZE - 1);
}

Test(text_entry, digits_only_and_special_keys)
{
    struct text_entry entry;

    text_entry_start(&entry, "", 2, 1);
    type(&entry, "a1-b2");
    cr_assert_str_eq(entry.text, "12");
    text_entry_key(&entry, UI_KEY_LEFT);
    text_entry_key(&entry, '\t');
    cr_assert_str_eq(entry.text, "12");
    for (int i = 0; i < 5; i++)
        text_entry_key(&entry, UI_KEY_BACKSPACE);
    cr_assert_str_eq(entry.text, "");
    cr_assert_eq(text_entry_key(&entry, UI_KEY_ESC), ENTRY_CANCELLED);
}
