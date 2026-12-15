/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** entry point
*/

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "card-db.h"
#include "card-render.h"
#include "deck-file.h"
#include "stock-file.h"
#include "views.h"

#define EXIT_ERROR 84
#define CARDS_PATH "data/cards.json"
#define DECK_PATH "data/starter-deck.json"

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

static int start_app(struct app *app, struct card_db *db,
    struct starter_deck *deck)
{
    char err[256] = {0};

    if (card_db_load(CARDS_PATH, db, err, sizeof(err)) != 0) {
        fprintf(stderr, "Cannot load cards: %s\n", err);
        return -1;
    }
    if (deck_file_load(DECK_PATH, db, deck, err, sizeof(err)) != 0) {
        fprintf(stderr, "Cannot load the starter deck %s: %s\n",
            DECK_PATH, err);
        return -1;
    }
    app_init(app, db, deck, (unsigned int)time(NULL));
    if (stock_file_load(app->stock_path, db, &app->stock, err,
        sizeof(err)) != 0) {
        fprintf(stderr, "Cannot load the stock: %s\n", err);
        return -1;
    }
    return 0;
}

static int run_app(void)
{
    static struct app app;
    static struct starter_deck deck;
    struct card_db db = {0};
    int status = EXIT_ERROR;

    if (start_app(&app, &db, &deck) != 0) {
        card_db_free(&db);
        return EXIT_ERROR;
    }
    if (screen_run(&app) == 0)
        status = 0;
    else
        fprintf(stderr, "Cannot run the terminal UI: run ./inscryptor "
            "in an interactive terminal (TERM is set and supported).\n");
    card_db_free(&db);
    return status;
}

int main(int argc, char **argv)
{
    if (argc == 1)
        return run_app();
    if (argc == 3 && strcmp(argv[1], "--print-card") == 0)
        return print_card(argv[2]);
    return usage(argv[0]);
}
