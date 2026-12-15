/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading base cards from a JSON file
*/

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "card-check.h"
#include "card-json.h"
#include "json-file.h"
#include "card-db.h"

struct load_ctx {
    char *err;
    size_t err_size;
    int index;
    const char *id;
};

static int fail(struct load_ctx *ctx, const char *fmt, ...)
{
    va_list args;
    int len = 0;

    if (ctx->err == NULL || ctx->err_size == 0)
        return -1;
    if (ctx->index >= 0)
        len = snprintf(ctx->err, ctx->err_size, "card #%d (%s): ",
            ctx->index + 1, ctx->id != NULL && ctx->id[0] != '\0' ?
            ctx->id : "no id");
    if (len < 0 || (size_t)len >= ctx->err_size)
        return -1;
    va_start(args, fmt);
    vsnprintf(ctx->err + len, ctx->err_size - (size_t)len, fmt, args);
    va_end(args);
    return -1;
}

static int parse_card(const cJSON *item, struct card *card,
    struct load_ctx *ctx)
{
    char message[128];

    ctx->id = card->id;
    if (card_from_json(item, card, message, sizeof(message)) != 0)
        return fail(ctx, "%s", message);
    return 0;
}

/* Fledgling and evolves_into go together, towards another known card. */
static int check_evolution(const struct card_db *db, const struct card *card,
    struct load_ctx *ctx)
{
    char message[128];

    if (card->evolves_into[0] != '\0' && !(card->sigils & SIGIL_FLEDGLING))
        return fail(ctx, "has \"evolves_into\" but not the Fledgling sigil");
    if (card_check_evolution(card, db, message, sizeof(message)) != 0)
        return fail(ctx, "%s", message);
    return 0;
}

/* Duplicate ids and evolutions. */
static int check_links(const struct card_db *db, struct load_ctx *ctx)
{
    for (size_t i = 0; i < db->count; i++) {
        ctx->index = (int)i;
        ctx->id = db->cards[i].id;
        for (size_t j = 0; j < i; j++) {
            if (strcmp(db->cards[i].id, db->cards[j].id) == 0)
                return fail(ctx, "duplicate id \"%s\"", db->cards[i].id);
        }
        if (check_evolution(db, &db->cards[i], ctx) != 0)
            return -1;
    }
    return 0;
}

static int parse_cards(const cJSON *root, struct card_db *db,
    struct load_ctx *ctx)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(root, "cards");
    const cJSON *item;

    if (!cJSON_IsArray(list))
        return fail(ctx, "missing \"cards\" list at the top of the file");
    db->count = (size_t)cJSON_GetArraySize(list);
    if (db->count == 0)
        return 0;
    db->cards = calloc(db->count, sizeof(struct card));
    if (db->cards == NULL)
        return fail(ctx, "out of memory");
    ctx->index = 0;
    cJSON_ArrayForEach(item, list) {
        if (parse_card(item, &db->cards[ctx->index], ctx) != 0)
            return -1;
        ctx->index++;
    }
    return check_links(db, ctx);
}

int card_db_load(const char *path, struct card_db *db,
    char *err, size_t err_size)
{
    struct load_ctx ctx = {err, err_size, -1, NULL};
    cJSON *root;
    int status = -1;

    db->cards = NULL;
    db->count = 0;
    root = json_file_load(path, err, err_size);
    if (root == NULL)
        return -1;
    status = parse_cards(root, db, &ctx);
    cJSON_Delete(root);
    if (status != 0)
        card_db_free(db);
    return status;
}

const struct card *card_db_find(const struct card_db *db, const char *id)
{
    if (db == NULL || id == NULL)
        return NULL;
    for (size_t i = 0; i < db->count; i++) {
        if (strcmp(db->cards[i].id, id) == 0)
            return &db->cards[i];
    }
    return NULL;
}

void card_db_free(struct card_db *db)
{
    if (db == NULL)
        return;
    free(db->cards);
    db->cards = NULL;
    db->count = 0;
}
