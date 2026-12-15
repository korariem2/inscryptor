/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** one line of text typed by the host (names, numbers)
*/

#ifndef TEXT_ENTRY_H_
    #define TEXT_ENTRY_H_

    #include <stddef.h>

    #define TEXT_ENTRY_SIZE 40

enum entry_status {
    ENTRY_EDITING,
    ENTRY_DONE,
    ENTRY_CANCELLED
};

struct text_entry {
    char text[TEXT_ENTRY_SIZE];
    size_t length;
    size_t max_length;
    int digits_only;
};

/* Starts with initial text (cut to max_length, below TEXT_ENTRY_SIZE). */
void text_entry_start(struct text_entry *entry, const char *initial,
    size_t max_length, int digits_only);
/*
** Printable keys are added (digits only if digits_only), Backspace
** removes the last one, Enter is DONE, Esc is CANCELLED.
*/
enum entry_status text_entry_key(struct text_entry *entry, int key);

#endif /* !TEXT_ENTRY_H_ */
