/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Settings tab
*/

#include <ncurses.h>
#include "views.h"

void draw_settings(const struct app *app)
{
    int y = SCREEN_MIN_LINES / 2 - 3;
    int x = SCREEN_MIN_COLS / 2 - 30;

    attron(A_BOLD);
    mvaddstr(y, x, "SETTINGS");
    attroff(A_BOLD);
    mvprintw(y + 2, x, "Rule warnings: %s", app->battle.warnings_on ?
        "ON  (illegal moves ask before they apply)" :
        "OFF (illegal moves apply without asking)");
    mvaddstr(y + 4, x, "Press w to toggle.");
}
