/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading runs saved as JSON
*/

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "cJSON.h"
#include "card-check.h"
#include "card-json.h"
#include "json-file.h"
#include "run-file.h"

#define SAVE_VERSION 1

/* Message for the host, always starting with the file's path. */
struct file_error {
    const char *path;
    char *err;
    size_t err_size;
};

static int fail(const struct file_error *error, const char *fmt, ...)
{
    va_list args;
    int length;

    if (error->err == NULL || error->err_size == 0)
        return -1;
    length = snprintf(error->err, error->err_size, "%s: ", error->path);
    if (length < 0 || (size_t)length >= error->err_size)
        return -1;
    va_start(args, fmt);
    vsnprintf(error->err + length, error->err_size - (size_t)length, fmt,
        args);
    va_end(args);
    return -1;
}

static int read_int(const cJSON *root, const char *key, int *out)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(root, key);

    if (!cJSON_IsNumber(field) || field->valuedouble != (double)field->valueint)
        return -1;
    *out = field->valueint;
    return 0;
}

static int read_counters(const cJSON *root, struct run *run,
    const struct file_error *error)
{
    int version = 0;

    if (read_int(root, "version", &version) != 0 || version != SAVE_VERSION)
        return fail(error, "unsupported save version (expected %d)",
            SAVE_VERSION);
    if (read_int(root, "lives", &run->lives) != 0 || run->lives < 1
        || run->lives > RUN_LIVES)
        return fail(error, "lives must be a number between 1 and %d",
            RUN_LIVES);
    if (read_int(root, "teeth", &run->teeth) != 0 || run->teeth < 0
        || run->teeth > TEETH_MAX)
        return fail(error, "teeth must be a number between 0 and %d",
            TEETH_MAX);
    return 0;
}

static int read_items(const cJSON *root, struct run *run,
    const struct file_error *error)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "items");
    const cJSON *entry;
    enum item item;

    if (!cJSON_IsArray(list))
        return fail(error, "missing \"items\" list");
    cJSON_ArrayForEach(entry, list) {
        item = cJSON_IsString(entry) ?
            item_from_name(entry->valuestring) : ITEM_NONE;
        if (item == ITEM_NONE)
            return fail(error, "unknown item in \"items\"");
        if (run->item_count == ITEM_MAX)
            return fail(error, "too many items (%d at most)", ITEM_MAX);
        run->items[run->item_count++] = item;
    }
    return 0;
}

static int read_card(const cJSON *item, const struct card_db *db,
    struct card *card, const struct file_error *error)
{
    char reason[MOVE_MESSAGE_SIZE];

    if (card_from_json(item, card, reason, sizeof(reason)) != 0)
        return fail(error, "deck card (%s): %s",
            card->id[0] ? card->id : "no id", reason);
    if (card_db_find(db, card->id) == NULL)
        return fail(error, "deck card (%s): unknown card id \"%s\"",
            card->id, card->id);
    if (card_check_evolution(card, db, reason, sizeof(reason)) != 0)
        return fail(error, "deck card (%s): %s", card->id, reason);
    return 0;
}

static int read_deck(const cJSON *root, const struct card_db *db,
    struct run *run, const struct file_error *error)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "deck");
    const cJSON *entry;

    if (!cJSON_IsArray(list))
        return fail(error, "missing \"deck\" list");
    cJSON_ArrayForEach(entry, list) {
        if (run->deck_count == DECK_MAX)
            return fail(error, "too many cards in the deck (%d at most)",
                DECK_MAX);
        if (read_card(entry, db, &run->deck[run->deck_count], error) != 0)
            return -1;
        run->deck_count++;
    }
    if (run->deck_count == 0)
        return fail(error, "the deck is empty");
    return 0;
}

int run_file_load(const char *path, const struct card_db *db,
    struct run *run, char *err, size_t err_size)
{
    struct run loaded;
    const struct file_error error = {path, err, err_size};
    cJSON *root = json_file_load(path, err, err_size);
    int status;

    if (root == NULL)
        return -1;
    memset(&loaded, 0, sizeof(loaded));
    status = read_counters(root, &loaded, &error);
    if (status == 0)
        status = read_items(root, &loaded, &error);
    if (status == 0)
        status = read_deck(root, db, &loaded, &error);
    cJSON_Delete(root);
    if (status == 0)
        *run = loaded;
    return status;
}
