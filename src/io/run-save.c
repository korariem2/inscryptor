/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** saving runs as JSON
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "card-json.h"
#include "run-file.h"
#include "text-file.h"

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

int run_file_save(const char *path, const struct run *run, char *err,
    size_t err_size)
{
    char *text = run_to_text(run);
    int status;

    if (text == NULL) {
        snprintf(err, err_size, "Cannot save %s: out of memory.", path);
        return -1;
    }
    status = text_file_write(path, text, err, err_size);
    free(text);
    return status;
}
