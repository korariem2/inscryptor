/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** entry point
*/

#include <stdio.h>
#include <string.h>
#include "card-db.h"
#include "card-render.h"

#define EXIT_ERROR 84
#define CARDS_PATH "data/cards.json"

static int usage(const char *name)
{
    fprintf(stderr, "Usage: %s [--print-card <card id>]\n", name);
    return EXIT_ERROR;
}

static int show_card(const struct card_db *db, const char *id)
{
    const struct card *card = card_db_find(db, id);
    char box[CARD_RENDER_SIZE];

    if (card == NULL) {
        fprintf(stderr, "Unknown card \"%s\" in %s\n", id, CARDS_PATH);
        return EXIT_ERROR;
    }
    if (card_render(card, box, sizeof(box)) < 0) {
        fprintf(stderr, "Card \"%s\" cannot be displayed\n", id);
        return EXIT_ERROR;
    }
    fputs(box, stdout);
    return 0;
}

static int print_card(const char *id)
{
    struct card_db db = {0};
    char err[256] = {0};
    int status;

    if (card_db_load(CARDS_PATH, &db, err, sizeof(err)) != 0) {
        fprintf(stderr, "Cannot load cards: %s\n", err);
        return EXIT_ERROR;
    }
    status = show_card(&db, id);
    card_db_free(&db);
    return status;
}

int main(int argc, char **argv)
{
    if (argc == 1) {
        printf("UI not implemented yet (step 3)\n");
        return 0;
    }
    if (argc == 3 && strcmp(argv[1], "--print-card") == 0)
        return print_card(argv[2]);
    return usage(argv[0]);
}
