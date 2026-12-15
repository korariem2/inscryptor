/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** saving runs as JSON
*/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "card-json.h"
#include "run-file.h"

#define SAVE_VERSION 1

static int add_items(cJSON *root, const struct run *run)
{
    cJSON *list = cJSON_AddArrayToObject(root, "items");

    if (list == NULL)
        return -1;
    for (size_t i = 0; i < run->item_count; i++) {
        if (!cJSON_AddItemToArray(list,
            cJSON_CreateString(item_name(run->items[i]))))
            return -1;
    }
    return 0;
}

static int add_deck(cJSON *root, const struct run *run)
{
    cJSON *list = cJSON_AddArrayToObject(root, "deck");

    if (list == NULL)
        return -1;
    for (size_t i = 0; i < run->deck_count; i++) {
        if (!cJSON_AddItemToArray(list, card_to_json(&run->deck[i])))
            return -1;
    }
    return 0;
}

/* The whole save as text (free it), or NULL if out of memory. */
static char *run_to_text(const struct run *run)
{
    cJSON *root = cJSON_CreateObject();
    char *text = NULL;

    if (root != NULL
        && cJSON_AddNumberToObject(root, "version", SAVE_VERSION) != NULL
        && cJSON_AddNumberToObject(root, "lives", run->lives) != NULL
        && cJSON_AddNumberToObject(root, "teeth", run->teeth) != NULL
        && add_items(root, run) == 0 && add_deck(root, run) == 0)
        text = cJSON_Print(root);
    cJSON_Delete(root);
    return text;
}

static int write_text(const char *path, const char *text, char *err,
    size_t err_size)
{
    FILE *file = fopen(path, "w");
    int status = 0;

    if (file == NULL) {
        snprintf(err, err_size, "Cannot save to %s: %s", path,
            strerror(errno));
        return -1;
    }
    if (fputs(text, file) < 0 || fputc('\n', file) == EOF)
        status = -1;
    if (fclose(file) != 0)
        status = -1;
    if (status != 0)
        snprintf(err, err_size, "Cannot write %s completely.", path);
    return status;
}

int run_file_save(const char *path, const struct run *run, char *err,
    size_t err_size)
{
    char *text = run_to_text(run);
    int status;

    if (text == NULL) {
        snprintf(err, err_size, "Cannot save %s: out of memory.", path);
        return -1;
    }
    status = write_text(path, text, err, err_size);
    free(text);
    return status;
}
