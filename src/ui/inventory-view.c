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
    attron(A_BOLD);
    mvaddstr(RUN_Y - 1, PANEL_COL, "SAVES");
    attroff(A_BOLD);
    for (size_t i = 0; i < ui->save_count && i < SAVES_ROWS; i++) {
        if (i == ui->save_cursor)
            attron(A_REVERSE);
        mvprintw(RUN_Y + (int)i, PANEL_COL, " %-40s ", ui->saves[i]);
        if (i == ui->save_cursor)
            attroff(A_REVERSE);
    }
}

void draw_inventory(const struct app *app)
{
    enum inventory_mode mode = app->inventory_ui.mode;

    draw_run(&app->run);
    attron(A_BOLD);
    mvprintw(INVENTORY_LIST_Y - 1, 0, "DECK (read-only here, edit it in "
        "the Deck tab): %zu card(s)", app->run.deck_count);
    attroff(A_BOLD);
    draw_deck_list(app, INVENTORY_LIST_Y, STATUS_LINE - INVENTORY_LIST_Y - 1,
        -1);
    if (mode == INVENTORY_MODE_LOAD_LIST || mode == INVENTORY_MODE_LOAD_CONFIRM)
        draw_saves(&app->inventory_ui);
}
