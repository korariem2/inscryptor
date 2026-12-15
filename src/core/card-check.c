/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** checks on one card: stat ranges, name, evolution
*/

#include <stdio.h>
#include <string.h>
#include "card-check.h"

static int fail(char *err, size_t err_size, const char *message)
{
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "%s", message);
    return -1;
}

int text_is_printable(const char *text)
{
    for (; *text != '\0'; text++) {
        if (*text < 0x20 || *text > 0x7E)
            return 0;
    }
    return 1;
}

static int check_cost(const struct card *card, char *err, size_t err_size)
{
    int min_cost = card->cost_type == COST_FREE ? 0 : 1;
    int max_cost = card->cost_type == COST_FREE ? 0 : STAT_MAX;

    if (card->cost >= min_cost && card->cost <= max_cost)
        return 0;
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "cost must be between %d and %d for this "
            "cost type", min_cost, max_cost);
    return -1;
}

int card_check_stats(const struct card *card, char *err, size_t err_size)
{
    if (card->name[0] == '\0')
        return fail(err, err_size, "the name cannot be empty");
    if (!text_is_printable(card->name))
        return fail(err, err_size,
            "name must use printable ASCII characters only");
    if (card->attack < 0 || card->attack > STAT_MAX)
        return fail(err, err_size, "attack must be between 0 and "
            STAT_MAX_TEXT);
    if (card->health < 1 || card->health > STAT_MAX)
        return fail(err, err_size, "health must be between 1 and "
            STAT_MAX_TEXT);
    return check_cost(card, err, err_size);
}

int card_check_evolution(const struct card *card, const struct card_db *db,
    char *err, size_t err_size)
{
    char message[96];

    if ((card->sigils & SIGIL_FLEDGLING) && card->evolves_into[0] == '\0')
        return fail(err, err_size, "has Fledgling but no evolved form "
            "(\"evolves_into\")");
    if (card->evolves_into[0] == '\0')
        return 0;
    if (strcmp(card->evolves_into, card->id) == 0)
        return fail(err, err_size, "cannot evolve into itself");
    if (card_db_find(db, card->evolves_into) != NULL)
        return 0;
    snprintf(message, sizeof(message), "evolves into unknown card \"%s\"",
        card->evolves_into);
    return fail(err, err_size, message);
}
