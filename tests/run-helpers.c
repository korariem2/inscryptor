/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** shared helpers for the run, save and app tests
*/

#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battle-helpers.h"
#include "run-helpers.h"

void test_starter(struct starter_deck *starter)
{
    static const char *const ids[] = {"stoat", "wolf", "wolf_cub",
        "sparrow"};

    memset(starter, 0, sizeof(*starter));
    for (size_t i = 0; i < 4; i++)
        starter->cards[starter->count++] = test_card(ids[i]);
    starter->items[starter->item_count++] = ITEM_PLIERS;
    starter->items[starter->item_count++] = ITEM_SCISSORS;
}

const char *fresh_dir(const char *tag, char *out, size_t size)
{
    snprintf(out, size, "tests/tmp-%s", tag);
    remove_dir(out);
    return out;
}

void remove_dir(const char *dir)
{
    char command[256];

    cr_assert(strncmp(dir, "tests/tmp-", 10) == 0, "unsafe dir %s", dir);
    snprintf(command, sizeof(command), "rm -rf '%s'", dir);
    cr_assert_eq(system(command), 0);
}

void write_file(const char *dir, const char *file, const char *text)
{
    char path[256];
    char command[512];
    FILE *stream;

    snprintf(path, sizeof(path), "%s/%s", dir, file);
    snprintf(command, sizeof(command), "mkdir -p \"$(dirname '%s')\"", path);
    cr_assert_eq(system(command), 0);
    stream = fopen(path, "w");
    cr_assert_not_null(stream, "cannot write %s", path);
    fputs(text, stream);
    fclose(stream);
}
