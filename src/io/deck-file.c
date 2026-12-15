/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading the starter deck (cards and items) from a JSON file
*/

#include <stdio.h>
#include <string.h>
#include "cJSON.h"
#include "json-file.h"
#include "deck-file.h"

static int fail(char *err, size_t err_size, const char *message,
    const char *name)
{
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "%s%s%s", message, name ? " " : "",
            name ? name : "");
    return -1;
}

static int read_cards(const cJSON *list, const struct card_db *db,
    struct starter_deck *deck, char *err, size_t err_size)
{
    const cJSON *entry;
    const struct card *card;

    if (!cJSON_IsArray(list))
        return fail(err, err_size, "missing \"deck\" list of card ids", NULL);
    cJSON_ArrayForEach(entry, list) {
        if (!cJSON_IsString(entry))
            return fail(err, err_size, "every deck entry must be a card id",
                NULL);
        card = card_db_find(db, entry->valuestring);
        if (card == NULL)
            return fail(err, err_size, "unknown card id:", entry->valuestring);
        if (deck->count == DECK_MAX)
            return fail(err, err_size, "too many cards in the deck", NULL);
        deck->cards[deck->count++] = *card;
    }
    if (deck->count == 0)
        return fail(err, err_size, "the deck is empty", NULL);
    return 0;
}

static int read_items(const cJSON *list, struct starter_deck *deck,
    char *err, size_t err_size)
{
    const cJSON *entry;
    enum item item;

    if (list == NULL)
        return 0;
    if (!cJSON_IsArray(list))
        return fail(err, err_size, "\"items\" must be a list of names", NULL);
    cJSON_ArrayForEach(entry, list) {
        item = cJSON_IsString(entry) ?
            item_from_name(entry->valuestring) : ITEM_NONE;
        if (item == ITEM_NONE)
            return fail(err, err_size, "unknown item:",
                cJSON_IsString(entry) ? entry->valuestring : "(not text)");
        if (deck->item_count == ITEM_MAX)
            return fail(err, err_size, "too many items (3 at most)", NULL);
        deck->items[deck->item_count++] = item;
    }
    return 0;
}

int deck_file_load(const char *path, const struct card_db *db,
    struct starter_deck *deck, char *err, size_t err_size)
{
    cJSON *root = json_file_load(path, err, err_size);
    int status;

    deck->count = 0;
    deck->item_count = 0;
    if (root == NULL)
        return -1;
    status = read_cards(cJSON_GetObjectItemCaseSensitive(root, "deck"), db,
        deck, err, err_size);
    if (status == 0)
        status = read_items(cJSON_GetObjectItemCaseSensitive(root, "items"),
            deck, err, err_size);
    cJSON_Delete(root);
    return status;
}
