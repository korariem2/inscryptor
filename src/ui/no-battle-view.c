/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab between battles: what n will start
*/

#include <ncurses.h>
#include "views.h"

#define NO_BATTLE_Y 4

static void draw_squirrels(const struct app *app, int y)
{
    int squirrels = stock_card_available(&app->stock, &app->run, NULL,
        SQUIRREL_ID);

    if (squirrels == STOCK_UNCAPPED)
        return;
    mvprintw(y, 2, "Squirrels for the side deck: %d available in the stock, "
        "%d needed.%s", squirrels, SIDE_DECK_SIZE, squirrels < SIDE_DECK_SIZE
        ? "   Add Squirrels in the Stock tab first." : "");
}

void draw_no_battle(const struct app *app)
{
    attron(A_BOLD);
    mvaddstr(NO_BATTLE_Y, 2, "NO BATTLE IN PROGRESS");
    attroff(A_BOLD);
    if (run_is_over(&app->run)) {
        mvaddstr(NO_BATTLE_Y + 2, 2, "The run is over (0 lives): press n to "
            "start a new run from the starter deck.");
        return;
    }
    mvprintw(NO_BATTLE_Y + 2, 2, "Press n to start a battle with the run's "
        "deck (%zu cards) and its %zu item(s).", app->run.deck_count,
        app->run.item_count);
    mvaddstr(NO_BATTLE_Y + 3, 2, "Between battles, the Events and Stock tabs "
        "can change the run and the stock.");
    draw_squirrels(app, NO_BATTLE_Y + 5);
}
