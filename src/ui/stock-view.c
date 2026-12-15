/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Stock tab: categories and entries, with what is in use and left
*/

#include <ncurses.h>
#include <stdio.h>
#include "views.h"

#define STOCK_LIST_Y 3
#define STOCK_ROWS (STATUS_LINE - STOCK_LIST_Y - 1)
#define STOCK_CATALOG_ROWS 50

static const char *const KIND_NAMES[] = {"card", "item", "other"};

/* "  2" or "  -" (no cap) for the available column. */
static void fill_available(const struct app *app,
    const struct stock_entry *entry, char *out, size_t size)
{
    const struct battle *b = app_battle_in_progress(app) ? &app->battle
        : NULL;
    int available = STOCK_UNCAPPED;

    if (entry->kind == STOCK_CARD)
        available = stock_card_available(&app->stock, &app->run, b,
            entry->card_id);
    if (entry->kind == STOCK_ITEM)
        available = stock_item_available(&app->stock, &app->run,
            entry->item);
    if (available == STOCK_UNCAPPED)
        snprintf(out, size, "%9s", "-");
    else
        snprintf(out, size, "%9d", available);
}

static void draw_entry(const struct app *app, size_t index, int y)
{
    const struct stock_entry *entry = &app->stock.entries[index];
    const struct battle *b = app_battle_in_progress(app) ? &app->battle
        : NULL;
    char available[16];

    fill_available(app, entry, available, sizeof(available));
    mvprintw(y, 0, "    %-31s %-5s %8d %6d %s", entry->name,
        KIND_NAMES[entry->kind], entry->quantity,
        stock_entry_in_use(&app->stock, &app->run, b, index), available);
}

static void draw_row(const struct app *app, const struct stock_row *row,
    int y, int selected)
{
    if (selected)
        attron(A_REVERSE);
    if (row->is_category) {
        attron(A_BOLD);
        mvprintw(y, 0, "%-70s", app->stock.categories[row->index]);
        attroff(A_BOLD);
    } else
        draw_entry(app, row->index, y);
    if (selected)
        attroff(A_REVERSE);
}

static void draw_rows(const struct app *app)
{
    struct stock_row rows[STOCK_ROW_MAX];
    size_t count = stock_list_rows(&app->stock, rows, STOCK_ROW_MAX);
    size_t cursor = app->stock_ui.cursor;
    size_t first = cursor < STOCK_ROWS ? 0 : cursor - STOCK_ROWS + 1;

    attron(A_BOLD);
    mvprintw(STOCK_LIST_Y - 1, 0, "    %-31s %-5s %8s %6s %9s", "Name",
        "Kind", "Quantity", "In use", "Available");
    attroff(A_BOLD);
    if (count == 0)
        mvaddstr(STOCK_LIST_Y, 0, "The stock is empty: nothing is capped. "
            "Press k to make a category.");
    for (size_t i = 0; i < STOCK_ROWS && first + i < count; i++)
        draw_row(app, &rows[first + i], STOCK_LIST_Y + (int)i,
            first + i == cursor);
}

static void draw_card_catalog(const struct app *app)
{
    size_t cursor = app->stock_ui.catalog_cursor;
    size_t first = cursor < STOCK_CATALOG_ROWS ? 0
        : cursor - STOCK_CATALOG_ROWS + 1;
    char line[160];

    attron(A_BOLD);
    mvaddstr(STOCK_LIST_Y - 1, PANEL_COL, "BASE CARDS");
    attroff(A_BOLD);
    for (size_t i = 0; i < STOCK_CATALOG_ROWS && first + i < app->db->count;
        i++) {
        format_card_line(&app->db->cards[first + i], line, sizeof(line));
        if (first + i == cursor)
            attron(A_REVERSE);
        mvprintw(STOCK_LIST_Y + (int)i, PANEL_COL, "%-51.51s", line);
        if (first + i == cursor)
            attroff(A_REVERSE);
    }
}

/* What the stock caps, and what the columns mean. */
static void draw_notes(const struct app *app)
{
    attron(A_BOLD);
    mvaddstr(STOCK_LIST_Y - 1, PANEL_COL, "HOW THE STOCK CAPS THE GAME");
    attroff(A_BOLD);
    mvaddstr(STOCK_LIST_Y, PANEL_COL, "Cards are capped once the stock has a "
        "card entry,");
    mvaddstr(STOCK_LIST_Y + 1, PANEL_COL, "items once it has an item entry.");
    mvaddstr(STOCK_LIST_Y + 2, PANEL_COL, "In use: the run's deck and items,");
    mvaddstr(STOCK_LIST_Y + 3, PANEL_COL, "host cards and Squirrels in a "
        "battle.");
    mvaddstr(STOCK_LIST_Y + 4, PANEL_COL, "A battle needs 10 Squirrels for "
        "the side deck.");
    if (app_battle_in_progress(app))
        mvaddstr(STOCK_LIST_Y + 6, PANEL_COL, "A battle is in progress: the "
            "stock changes after it.");
}

void draw_stock(const struct app *app)
{
    attron(A_BOLD);
    mvprintw(STOCK_LIST_Y - 2, 0, "STOCK: %zu categories, %zu entries",
        app->stock.category_count, app->stock.entry_count);
    attroff(A_BOLD);
    draw_rows(app);
    if (app->stock_ui.mode == STOCK_MODE_CARD)
        draw_card_catalog(app);
    else
        draw_notes(app);
}
