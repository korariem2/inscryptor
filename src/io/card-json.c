/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** one card to and from its JSON object (the format of data/cards.json)
*/

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "card-check.h"
#include "card-json.h"

static const char *const COST_NAMES[] = {"free", "blood", "bones"};

static int fail(char *err, size_t err_size, const char *fmt, ...)
{
    va_list args;

    if (err == NULL || err_size == 0)
        return -1;
    va_start(args, fmt);
    vsnprintf(err, err_size, fmt, args);
    va_end(args);
    return -1;
}

static int get_string(const cJSON *item, const char *key, char *out,
    size_t size, char *err, size_t err_size)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item, key);

    if (!cJSON_IsString(field) || field->valuestring[0] == '\0')
        return fail(err, err_size, "missing or invalid field \"%s\" (text "
            "expected)", key);
    if (strlen(field->valuestring) >= size)
        return fail(err, err_size, "%s is longer than %zu characters", key,
            size - 1);
    if (!text_is_printable(field->valuestring))
        return fail(err, err_size, "%s must use printable ASCII characters "
            "only", key);
    strcpy(out, field->valuestring);
    return 0;
}

static int get_int(const cJSON *item, const char *key, int *out,
    char *err, size_t err_size)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item, key);

    if (!cJSON_IsNumber(field) || field->valuedouble != (double)field->valueint)
        return fail(err, err_size, "missing or invalid field \"%s\" (integer "
            "expected)", key);
    *out = field->valueint;
    return 0;
}

static int get_cost_type(const cJSON *item, struct card *card,
    char *err, size_t err_size)
{
    char type[16];

    if (get_string(item, "cost_type", type, sizeof(type), err, err_size) != 0)
        return -1;
    for (int i = COST_FREE; i <= COST_BONES; i++) {
        if (strcmp(type, COST_NAMES[i]) == 0) {
            card->cost_type = (enum cost_type)i;
            return 0;
        }
    }
    return fail(err, err_size, "unknown cost type \"%s\" (expected free, "
        "blood or bones)", type);
}

static int get_sigils(const cJSON *item, struct card *card,
    char *err, size_t err_size)
{
    const cJSON *list = cJSON_GetObjectItemCaseSensitive(item, "sigils");
    const cJSON *entry;
    unsigned int sigil;

    if (!cJSON_IsArray(list))
        return fail(err, err_size, "missing or invalid field \"sigils\" "
            "(list expected)");
    card->sigils = 0;
    cJSON_ArrayForEach(entry, list) {
        if (!cJSON_IsString(entry))
            return fail(err, err_size, "every sigil must be a name");
        sigil = sigil_from_name(entry->valuestring);
        if (sigil == 0)
            return fail(err, err_size, "unknown sigil \"%s\"",
                entry->valuestring);
        card->sigils |= sigil;
    }
    return 0;
}

static int get_evolution(const cJSON *item, struct card *card,
    char *err, size_t err_size)
{
    const cJSON *field = cJSON_GetObjectItemCaseSensitive(item,
        "evolves_into");

    card->evolves_into[0] = '\0';
    if (field == NULL || cJSON_IsNull(field))
        return 0;
    return get_string(item, "evolves_into", card->evolves_into,
        CARD_ID_SIZE, err, err_size);
}

int card_from_json(const cJSON *item, struct card *card, char *err,
    size_t err_size)
{
    memset(card, 0, sizeof(*card));
    if (get_string(item, "id", card->id, CARD_ID_SIZE, err, err_size) != 0)
        return -1;
    if (get_string(item, "name", card->name, CARD_NAME_SIZE, err,
        err_size) != 0
        || get_cost_type(item, card, err, err_size) != 0
        || get_int(item, "cost", &card->cost, err, err_size) != 0
        || get_int(item, "attack", &card->attack, err, err_size) != 0
        || get_int(item, "health", &card->health, err, err_size) != 0
        || get_sigils(item, card, err, err_size) != 0
        || get_evolution(item, card, err, err_size) != 0)
        return -1;
    return card_check_stats(card, err, err_size);
}

static int add_sigils(cJSON *object, unsigned int sigils)
{
    cJSON *list = cJSON_AddArrayToObject(object, "sigils");
    unsigned int sigil;

    if (list == NULL)
        return -1;
    for (int i = 0; i < SIGIL_COUNT; i++) {
        sigil = sigil_at(i);
        if ((sigils & sigil) && !cJSON_AddItemToArray(list,
            cJSON_CreateString(sigil_name(sigil))))
            return -1;
    }
    return 0;
}

static int add_evolution(cJSON *object, const char *evolves_into)
{
    if (evolves_into[0] == '\0')
        return cJSON_AddNullToObject(object, "evolves_into") != NULL;
    return cJSON_AddStringToObject(object, "evolves_into",
        evolves_into) != NULL;
}

static int add_fields(cJSON *object, const struct card *card)
{
    return cJSON_AddStringToObject(object, "id", card->id) != NULL
        && cJSON_AddStringToObject(object, "name", card->name) != NULL
        && cJSON_AddStringToObject(object, "cost_type",
            COST_NAMES[card->cost_type]) != NULL
        && cJSON_AddNumberToObject(object, "cost", card->cost) != NULL
        && cJSON_AddNumberToObject(object, "attack", card->attack) != NULL
        && cJSON_AddNumberToObject(object, "health", card->health) != NULL
        && add_sigils(object, card->sigils) == 0
        && add_evolution(object, card->evolves_into);
}

cJSON *card_to_json(const struct card *card)
{
    cJSON *object = cJSON_CreateObject();

    if (object != NULL && !add_fields(object, card)) {
        cJSON_Delete(object);
        return NULL;
    }
    return object;
}
