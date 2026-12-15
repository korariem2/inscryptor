/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** shared helpers for the run, save and app tests
*/

#ifndef RUN_HELPERS_H_
    #define RUN_HELPERS_H_

    #include <stddef.h>
    #include "run.h"

/* Stoat, Wolf, Wolf Cub, Sparrow from the test cards; Pliers, Scissors. */
void test_starter(struct starter_deck *starter);
/* "tests/tmp-<tag>" into out, removed first if left over. */
const char *fresh_dir(const char *tag, char *out, size_t size);
/* Removes a folder made by fresh_dir and everything in it. */
void remove_dir(const char *dir);
/* Writes text into dir/file, making folders as needed. */
void write_file(const char *dir, const char *file, const char *text);

#endif /* !RUN_HELPERS_H_ */
