/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Inventory tab: lives, teeth, items, the deck, saves
*/

#include <ncurses.h>
#include <stdio.h>
#include "views.h"

#define RUN_Y 2
#define INVENTORY_LIST_Y 12
#define SAVES_ROWS 50

static void draw_run(const struct run *run)
{
    attron(A_BOLD);
    mvaddstr(RUN_Y - 1, 0, "RUN");
    attroff(A_BOLD);
    mvprintw(RUN_Y, 0, "Lives: %d / %d%s", run->lives, RUN_LIVES,
        run_is_over(run) ? "   (the run is over)" : "");
    mvprintw(RUN_Y + 1, 0, "Teeth: %d", run->teeth);
    mvprintw(RUN_Y + 2, 0, "Items (%d at most):", ITEM_MAX);
    if (run->item_count == 0)
        mvaddstr(RUN_Y + 3, 2, "none");
    for (size_t i = 0; i < run->item_count; i++)
        mvprintw(RUN_Y + 3 + (int)i, 2, "%zu. %s", i + 1,
            item_name(run->items[i]));
    mvaddstr(RUN_Y + 7, 0, "A battle uses its own copy of the items; the "
        "ones used leave the run when it ends.");
}

static void draw_saves(const struct inventory_ui *ui)
{
    size_t first = ui->save_cursor < SAVES_ROWS ? 0 :
        ui->save_cursor - SAVES_ROWS + 1;

    attron(A_BOLD);
    mvprintw(RUN_Y - 1, PANEL_COL, "SAVES (%zu)", ui->save_count);
    attroff(A_BOLD);
    for (size_t i = 0; i < SAVES_ROWS && first + i < ui->save_count; i++) {
        if (first + i == ui->save_cursor)
            attron(A_REVERSE);
        mvprintw(RUN_Y + (int)i, PANEL_COL, " %-40s ", ui->saves[first + i]);
        if (first + i == ui->save_cursor)
            attroff(A_REVERSE);
    }
}

/* The deck, read-only; a last line says how many cards do not fit. */
static void draw_deck_part(const struct app *app)
{
    int rows = STATUS_LINE - INVENTORY_LIST_Y - 1;
    int hidden = (int)app->run.deck_count - rows;

    if (hidden > 0)
        rows--;
    draw_deck_list(app, INVENTORY_LIST_Y, rows, -1);
    if (hidden > 0)
        mvprintw(INVENTORY_LIST_Y + rows, 0, "... and %d more (see the Deck "
            "tab)", hidden + 1);
}

void draw_inventory(const struct app *app)
{
    enum inventory_mode mode = app->inventory_ui.mode;

    draw_run(&app->run);
    attron(A_BOLD);
    mvprintw(INVENTORY_LIST_Y - 1, 0, "DECK (read-only here, edit it in "
        "the Deck tab): %zu card(s)", app->run.deck_count);
    attroff(A_BOLD);
    draw_deck_part(app);
    if (mode == INVENTORY_MODE_LOAD_LIST || mode == INVENTORY_MODE_LOAD_CONFIRM)
        draw_saves(&app->inventory_ui);
}
