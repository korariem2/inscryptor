/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading base cards from a JSON file
*/

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "card-db.h"

#define STAT_MAX 99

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
            ctx->index + 1, ctx->id != NULL ? ctx->id : "no id");
    if (len < 0 || (size_t)len >= ctx->err_size)
        return -1;
    va_start(args, fmt);
    vsnprintf(ctx->err + len, ctx->err_size - (size_t)len, fmt, args);
    va_end(args);
    return -1;
}

static char *read_file(const char *path, struct load_ctx *ctx)
{
    FILE *file = fopen(path, "rb");
    char *text = NULL;
    long size;

    if (file == NULL) {
        fail(ctx, "cannot open %s: %s", path, strerror(errno));
        return NULL;
    }
    if (fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) >= 0
        && fseek(file, 0, SEEK_SET) == 0)
        text = malloc((size_t)size + 1);
    if (text != NULL && fread(text, 1, (size_t)size, file) == (size_t)size)
        text[size] = '\0';
    else {
        free(text);
        text = NULL;
        fail(ctx, "cannot read %s", path);
    }
    fclose(file);
    return text;
}

static int is_printable(const char *text)
{
    for (; *text != '\0'; text++) {
        if (*text < 0x20 || *text > 0x7E)
            return 0;
    }
    return 1;
}

static int get_string(const cJSON *item, const char *key, char *out,
    size_t size, struct load_ctx *ctx)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item, key);

    if (!cJSON_IsString(field) || field->valuestring[0] == '\0')
        return fail(ctx, "missing or invalid field \"%s\" (text expected)",
            key);
    if (strlen(field->valuestring) >= size)
        return fail(ctx, "%s is longer than %zu characters", key, size - 1);
    if (!is_printable(field->valuestring))
        return fail(ctx, "%s must use printable ASCII characters only", key);
    strcpy(out, field->valuestring);
    return 0;
}

static int get_int(const cJSON *item, const char *key, int *out,
    struct load_ctx *ctx)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item, key);

    if (!cJSON_IsNumber(field) || field->valuedouble != (double)field->valueint)
        return fail(ctx, "missing or invalid field \"%s\" (integer expected)",
            key);
    *out = field->valueint;
    return 0;
}

static int get_cost_type(const cJSON *item, struct card *card,
    struct load_ctx *ctx)
{
    char type[16];

    if (get_string(item, "cost_type", type, sizeof(type), ctx) != 0)
        return -1;
    if (strcmp(type, "free") == 0)
        card->cost_type = COST_FREE;
    else if (strcmp(type, "blood") == 0)
        card->cost_type = COST_BLOOD;
    else if (strcmp(type, "bones") == 0)
        card->cost_type = COST_BONES;
    else
        return fail(ctx, "unknown cost type \"%s\" (expected free, blood "
            "or bones)", type);
    return 0;
}

static int get_sigils(const cJSON *item, struct card *card,
    struct load_ctx *ctx)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(item, "sigils");
    const cJSON *entry;
    unsigned int sigil;

    if (!cJSON_IsArray(list))
        return fail(ctx, "missing or invalid field \"sigils\" (list "
            "expected)");
    card->sigils = 0;
    cJSON_ArrayForEach(entry, list) {
        if (!cJSON_IsString(entry))
            return fail(ctx, "every sigil must be a name");
        sigil = sigil_from_name(entry->valuestring);
        if (sigil == 0)
            return fail(ctx, "unknown sigil \"%s\"", entry->valuestring);
        card->sigils |= sigil;
    }
    return 0;
}

static int get_evolution(const cJSON *item, struct card *card,
    struct load_ctx *ctx)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item,
        "evolves_into");

    card->evolves_into[0] = '\0';
    if (field == NULL || cJSON_IsNull(field))
        return 0;
    return get_string(item, "evolves_into", card->evolves_into,
        CARD_ID_SIZE, ctx);
}

static int check_ranges(const struct card *card, struct load_ctx *ctx)
{
    int min_cost = card->cost_type == COST_FREE ? 0 : 1;
    int max_cost = card->cost_type == COST_FREE ? 0 : STAT_MAX;

    if (card->attack < 0 || card->attack > STAT_MAX)
        return fail(ctx, "attack must be between 0 and %d", STAT_MAX);
    if (card->health < 1 || card->health > STAT_MAX)
        return fail(ctx, "health must be between 1 and %d", STAT_MAX);
    if (card->cost < min_cost || card->cost > max_cost)
        return fail(ctx, "cost must be between %d and %d for this cost "
            "type", min_cost, max_cost);
    return 0;
}

static int parse_card(const cJSON *item, struct card *card,
    struct load_ctx *ctx)
{
    memset(card, 0, sizeof(*card));
    if (get_string(item, "id", card->id, CARD_ID_SIZE, ctx) != 0)
        return -1;
    ctx->id = card->id;
    if (get_string(item, "name", card->name, CARD_NAME_SIZE, ctx) != 0
        || get_cost_type(item, card, ctx) != 0
        || get_int(item, "cost", &card->cost, ctx) != 0
        || get_int(item, "attack", &card->attack, ctx) != 0
        || get_int(item, "health", &card->health, ctx) != 0
        || get_sigils(item, card, ctx) != 0
        || get_evolution(item, card, ctx) != 0)
        return -1;
    return check_ranges(card, ctx);
}

/* Fledgling and evolves_into go together, towards another known card. */
static int check_evolution(const struct card_db *db, const struct card *card,
    struct load_ctx *ctx)
{
    int fledgling = (card->sigils & SIGIL_FLEDGLING) != 0;
    int evolves = card->evolves_into[0] != '\0';

    if (fledgling && !evolves)
        return fail(ctx, "has Fledgling but no \"evolves_into\"");
    if (evolves && !fledgling)
        return fail(ctx, "has \"evolves_into\" but not the Fledgling sigil");
    if (!evolves)
        return 0;
    if (strcmp(card->evolves_into, card->id) == 0)
        return fail(ctx, "cannot evolve into itself");
    if (card_db_find(db, card->evolves_into) == NULL)
        return fail(ctx, "evolves into unknown card \"%s\"",
            card->evolves_into);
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
        ctx->id = NULL;
        if (parse_card(item, &db->cards[ctx->index], ctx) != 0)
            return -1;
        ctx->index++;
    }
    return check_links(db, ctx);
}

/* Parses text; on error, says on which line the JSON breaks. */
static cJSON *parse_json(const char *text, const char *path,
    struct load_ctx *ctx)
{
    cJSON *root = cJSON_Parse(text);
    const char *where;
    int line = 1;

    if (root != NULL)
        return root;
    where = cJSON_GetErrorPtr();
    for (const char *c = text; where != NULL && c < where && *c; c++)
        line += *c == '\n';
    fail(ctx, "%s: invalid JSON near line %d", path, line);
    return NULL;
}

int card_db_load(const char *path, struct card_db *db,
    char *err, size_t err_size)
{
    struct load_ctx ctx = {err, err_size, -1, NULL};
    char *text;
    cJSON *root;
    int status = -1;

    db->cards = NULL;
    db->count = 0;
    text = read_file(path, &ctx);
    if (text == NULL)
        return -1;
    root = parse_json(text, path, &ctx);
    free(text);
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
