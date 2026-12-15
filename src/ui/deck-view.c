/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Deck tab: the deck, the selected copy, its base card, sigils
*/

#include <ncurses.h>
#include <stdio.h>
#include "views.h"

#define SIGILS_Y (LIST_Y + CARD_RENDER_LINES + 2)
#define CATALOG_Y SIGILS_Y
#define CATALOG_ROWS 38

static void draw_sigil_choices(const struct card *card)
{
    unsigned int sigil;

    attron(A_BOLD);
    mvaddstr(SIGILS_Y, PANEL_COL, "SIGILS (e, s, then 1-8 to toggle)");
    attroff(A_BOLD);
    for (int i = 0; i < SIGIL_COUNT; i++) {
        sigil = sigil_at(i);
        mvprintw(SIGILS_Y + 1 + i, PANEL_COL, "%d [%c] %s", i + 1,
            (card->sigils & sigil) ? 'x' : ' ', sigil_name(sigil));
    }
    mvaddstr(SIGILS_Y + SIGIL_COUNT + 2, PANEL_COL,
        "Fledgling with no evolved form: becomes an Elder.");
}

static void draw_catalog_row(const struct card *card, size_t row,
    int selected)
{
    char line[160];

    format_card_line(card, line, sizeof(line));
    if (selected)
        attron(A_REVERSE);
    mvprintw(CATALOG_Y + 1 + (int)row, PANEL_COL, "%-51.51s", line);
    if (selected)
        attroff(A_REVERSE);
}

/* Cards with no copy available in the stock are not listed. */
static void draw_catalog(const struct app *app)
{
    const struct catalog_filter *filter = &app->deck_ui.filter;
    size_t cursor = app->deck_ui.catalog_cursor;
    size_t at = catalog_place(filter, cursor);
    size_t first = at < CATALOG_ROWS ? 0 : at - CATALOG_ROWS + 1;
    size_t place = 0;

    attron(A_BOLD);
    mvaddstr(CATALOG_Y, PANEL_COL, "ADD A CARD (base cards in stock)");
    attroff(A_BOLD);
    for (size_t i = 0; i < app->db->count; i++) {
        if (catalog_hidden(filter, i))
            continue;
        if (place >= first && place < first + CATALOG_ROWS)
            draw_catalog_row(&app->db->cards[i], place - first, i == cursor);
        place++;
    }
}

static void draw_cards(const struct app *app, const struct card *copy)
{
    const struct card *base = card_db_find(app->db, copy->id);

    attron(A_BOLD);
    mvaddstr(LIST_Y - 1, PANEL_COL, "THIS COPY");
    mvaddstr(LIST_Y - 1, BASE_COL, app->deck_ui.mode == DECK_MODE_ADD ?
        "CARD TO ADD" : "BASE CARD");
    attroff(A_BOLD);
    draw_card_box(LIST_Y, PANEL_COL, copy, copy->health, 0);
    if (app->deck_ui.mode == DECK_MODE_ADD && app->db->count > 0)
        base = &app->db->cards[app->deck_ui.catalog_cursor];
    if (base != NULL)
        draw_card_box(LIST_Y, BASE_COL, base, base->health, 0);
    else
        mvaddstr(LIST_Y + 1, BASE_COL, "(no base card)");
}

void draw_deck(const struct app *app)
{
    const struct run *run = &app->run;
    const struct card *copy = &run->deck[app->deck_ui.cursor];

    attron(A_BOLD);
    mvprintw(LIST_Y - 1, 0, "DECK: %zu card(s), * = changed copy. Changes "
        "apply from the next battle.", run->deck_count);
    attroff(A_BOLD);
    draw_deck_list(app, LIST_Y, LIST_ROWS, (int)app->deck_ui.cursor);
    if (run->deck_count == 0)
        return;
    draw_cards(app, copy);
    if (app->deck_ui.mode == DECK_MODE_ADD)
        draw_catalog(app);
    else
        draw_sigil_choices(copy);
}
