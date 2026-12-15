/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading the stock (saves/stock.json)
*/

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "card-db.h"
#include "json-file.h"
#include "stock-file.h"

#define PROBLEM_SIZE (MOVE_MESSAGE_SIZE + 32)

static const char *text_of(const cJSON *object, const char *key)
{
    const cJSON *value = cJSON_GetObjectItemCaseSensitive(object, key);

    return cJSON_IsString(value) ? value->valuestring : NULL;
}

/*
** The whole-number quantity of an entry, or -1 if there is none or it is
** outside 0-999 (checked before the cast, which needs an int's range).
*/
static int quantity_of(const cJSON *entry)
{
    const cJSON *value = cJSON_GetObjectItemCaseSensitive(entry, "quantity");

    if (!cJSON_IsNumber(value) || value->valuedouble < 0
        || value->valuedouble > STOCK_QUANTITY_MAX
        || value->valuedouble != (int)value->valuedouble)
        return -1;
    return (int)value->valuedouble;
}

static struct move_result add_card(struct stock *stock, size_t category,
    const cJSON *entry, const struct card_db *db)
{
    const char *id = text_of(entry, "card");
    const struct card *card = id ? card_db_find(db, id) : NULL;

    if (card == NULL)
        return move_result_make(MOVE_ERROR, "unknown card \"%s\"",
            id ? id : "");
    return stock_add_card(stock, category, card, quantity_of(entry));
}

static struct move_result add_item(struct stock *stock, size_t category,
    const cJSON *entry)
{
    const char *name = text_of(entry, "item");
    enum item item = name ? item_from_name(name) : ITEM_NONE;

    if (item == ITEM_NONE)
        return move_result_make(MOVE_ERROR, "unknown item \"%s\"",
            name ? name : "");
    return stock_add_item(stock, category, item, quantity_of(entry));
}

static struct move_result add_entry(struct stock *stock, const cJSON *entry,
    const struct card_db *db)
{
    const char *category = text_of(entry, "category");
    const char *kind = text_of(entry, "kind");
    int index = category ? stock_find_category(stock, category) : -1;

    if (index < 0)
        return move_result_make(MOVE_ERROR, "No category \"%s\"",
            category ? category : "");
    if (kind != NULL && strcmp(kind, "card") == 0)
        return add_card(stock, index, entry, db);
    if (kind != NULL && strcmp(kind, "item") == 0)
        return add_item(stock, index, entry);
    if (kind != NULL && strcmp(kind, "other") == 0)
        return stock_add_other(stock, index, text_of(entry, "name") ?
            text_of(entry, "name") : "", quantity_of(entry));
    return move_result_make(MOVE_ERROR, "unknown kind (\"card\", \"item\" "
        "or \"other\")");
}

static int read_categories(const cJSON *root, struct stock *stock,
    struct move_result *result)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "categories");
    const cJSON *name;
    int index = 0;

    if (!cJSON_IsArray(list)) {
        *result = move_result_make(MOVE_ERROR, "\"categories\" must be a "
            "list");
        return -1;
    }
    cJSON_ArrayForEach(name, list) {
        index++;
        *result = stock_add_category(stock, cJSON_IsString(name) ?
            name->valuestring : "");
        if (result->status != MOVE_DONE)
            return index;
    }
    return 0;
}

static int read_entries(const cJSON *root, const struct card_db *db,
    struct stock *stock, struct move_result *result)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "entries");
    const cJSON *entry;
    int index = 0;

    if (!cJSON_IsArray(list)) {
        *result = move_result_make(MOVE_ERROR, "\"entries\" must be a list");
        return -1;
    }
    cJSON_ArrayForEach(entry, list) {
        index++;
        *result = add_entry(stock, entry, db);
        if (result->status != MOVE_DONE)
            return index;
    }
    return 0;
}

/* 0, or -1 with the problem written to err (after "<path>: "). */
static int read_stock(const cJSON *root, const struct card_db *db,
    struct stock *stock, char *err)
{
    const cJSON *version = cJSON_GetObjectItemCaseSensitive(root, "version");
    struct move_result result;
    int at;

    if (!cJSON_IsNumber(version) || version->valuedouble != STOCK_VERSION) {
        snprintf(err, PROBLEM_SIZE, "unsupported version (expected %d)",
            STOCK_VERSION);
        return -1;
    }
    at = read_categories(root, stock, &result);
    if (at != 0) {
        snprintf(err, PROBLEM_SIZE, "category #%d: %s", at, result.message);
        return -1;
    }
    at = read_entries(root, db, stock, &result);
    if (at != 0)
        snprintf(err, PROBLEM_SIZE, "entry #%d: %s", at, result.message);
    return at == 0 ? 0 : -1;
}

/* 1 if the file can be read, 0 if it is missing, -1 (message) else. */
static int file_state(const char *path, char *err, size_t err_size)
{
    if (access(path, F_OK) != 0 && errno == ENOENT)
        return 0;
    if (access(path, R_OK) == 0)
        return 1;
    snprintf(err, err_size, "Cannot read %s: %s", path, strerror(errno));
    return -1;
}

int stock_file_load(const char *path, const struct card_db *db,
    struct stock *stock, char *err, size_t err_size)
{
    char problem[PROBLEM_SIZE];
    cJSON *root;
    int status;

    stock_init(stock);
    status = file_state(path, err, err_size);
    if (status <= 0)
        return status;
    root = json_file_load(path, err, err_size);
    if (root == NULL)
        return -1;
    status = read_stock(root, db, stock, problem);
    cJSON_Delete(root);
    if (status != 0) {
        snprintf(err, err_size, "%s: %s", path, problem);
        stock_init(stock);
    }
    return status;
}
