/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** saving the stock (saves/stock.json)
*/

#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"
#include "stock-file.h"
#include "text-file.h"

static const char *const KIND_NAMES[] = {"card", "item", "other"};

/* The entry's own field: its card id, item name or free text. */
static int add_kind_field(cJSON *object, const struct stock_entry *entry)
{
    if (entry->kind == STOCK_CARD)
        return cJSON_AddStringToObject(object, "card", entry->card_id)
            != NULL;
    if (entry->kind == STOCK_ITEM)
        return cJSON_AddStringToObject(object, "item",
            item_name(entry->item)) != NULL;
    return cJSON_AddStringToObject(object, "name", entry->name) != NULL;
}

static cJSON *entry_to_json(const struct stock_entry *entry)
{
    cJSON *object = cJSON_CreateObject();

    if (object != NULL
        && cJSON_AddStringToObject(object, "category", entry->category)
        && cJSON_AddStringToObject(object, "kind", KIND_NAMES[entry->kind])
        && add_kind_field(object, entry)
        && cJSON_AddNumberToObject(object, "quantity", entry->quantity))
        return object;
    cJSON_Delete(object);
    return NULL;
}

static int add_lists(cJSON *root, const struct stock *stock)
{
    cJSON *categories = cJSON_AddArrayToObject(root, "categories");
    cJSON *entries = cJSON_AddArrayToObject(root, "entries");

    if (categories == NULL || entries == NULL)
        return -1;
    for (size_t i = 0; i < stock->category_count; i++) {
        if (!cJSON_AddItemToArray(categories,
            cJSON_CreateString(stock->categories[i])))
            return -1;
    }
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (!cJSON_AddItemToArray(entries,
            entry_to_json(&stock->entries[i])))
            return -1;
    }
    return 0;
}

/* The whole stock as text (free it), or NULL if out of memory. */
static char *stock_to_text(const struct stock *stock)
{
    cJSON *root = cJSON_CreateObject();
    char *text = NULL;

    if (root != NULL
        && cJSON_AddNumberToObject(root, "version", STOCK_VERSION) != NULL
        && add_lists(root, stock) == 0)
        text = cJSON_Print(root);
    cJSON_Delete(root);
    return text;
}

int stock_file_save(const char *path, const struct stock *stock, char *err,
    size_t err_size)
{
    char *text = stock_to_text(stock);
    int status;

    if (text == NULL) {
        snprintf(err, err_size, "Cannot save %s: out of memory.", path);
        return -1;
    }
    status = text_file_write(path, text, err, err_size);
    free(text);
    return status;
}
