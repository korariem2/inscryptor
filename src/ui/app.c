/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state shared by the screens (no ncurses)
*/

#include "app.h"

int app_start_battle(struct app *app, unsigned int seed)
{
    struct battle_setup setup = {app->deck->cards, app->deck->count,
        app->deck->items, app->deck->item_count, seed};
    int warnings_on = app->started ? app->battle.warnings_on : 1;
    enum ui_tab tab = app->started ? app->ui.tab : TAB_BATTLE;

    if (battle_start(&app->battle, app->db, &setup) != 0)
        return -1;
    app->battle.warnings_on = warnings_on;
    battle_ui_init(&app->ui);
    app->ui.tab = tab;
    app->seed = seed;
    app->started = 1;
    return 0;
}
