/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab: the side panel (battle log, or the host card catalog)
*/

#include <ncurses.h>
#include <string.h>
#include "views.h"

#define CATALOG_ROWS 30

static int wrapped_height(const char *line)
{
    int len = (int)strlen(line);

    if (len == 0)
        return 1;
    return (len + LOG_WIDTH - 1) / LOG_WIDTH;
}

static void draw_log(const struct battle *b, unsigned int seed)
{
    int bottom = STATUS_LINE - 1;
    int height;
    const char *line;

    attron(A_BOLD);
    mvprintw(QUEUE_Y, LOG_COL, "BATTLE LOG (seed %u)", seed);
    attroff(A_BOLD);
    for (size_t i = b->log.count; i > 0; i--) {
        line = b->log.lines[i - 1];
        height = wrapped_height(line);
        if (bottom - height + 1 <= QUEUE_Y)
            return;
        for (int row = 0; row < height; row++)
            mvaddnstr(bottom - height + 1 + row, LOG_COL,
                line + row * LOG_WIDTH, LOG_WIDTH);
        bottom -= height;
    }
}

static void draw_catalog_row(const struct card *card, size_t row,
    int selected)
{
    if (selected)
        attron(A_REVERSE);
    mvprintw(QUEUE_Y + 1 + (int)row, LOG_COL, " %-20s %2d ATK %2d HP ",
        card->name, card->attack, card->health);
    if (selected)
        attroff(A_REVERSE);
}

/* Cards with no copy available in the stock are not listed. */
static void draw_catalog(const struct app *app)
{
    const struct card_db *db = app->db;
    const struct catalog_filter *filter = &app->battle_ui.filter;
    size_t cursor = app->battle_ui.catalog_cursor;
    size_t at = catalog_place(filter, cursor);
    size_t first = at < CATALOG_ROWS ? 0 : at - CATALOG_ROWS + 1;
    size_t place = 0;

    attron(A_BOLD);
    mvaddstr(QUEUE_Y, LOG_COL, "HOST CARD CATALOG (cards in stock)");
    attroff(A_BOLD);
    for (size_t i = 0; i < db->count; i++) {
        if (catalog_hidden(filter, i))
            continue;
        if (place >= first && place < first + CATALOG_ROWS)
            draw_catalog_row(&db->cards[i], place - first, i == cursor);
        place++;
    }
    if (cursor < db->count)
        draw_card_box(QUEUE_Y + CATALOG_ROWS + 2, LOG_COL,
            &db->cards[cursor], db->cards[cursor].health, 0);
}

void draw_side_panel(const struct app *app)
{
    enum ui_mode mode = app->battle_ui.mode;

    if (mode == MODE_HOST_CARD || mode == MODE_HOST_ROW
        || mode == MODE_HOST_LANE)
        draw_catalog(app);
    else
        draw_log(&app->battle, app->seed);
}
