/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state shared by the screens (no ncurses)
*/

#include <string.h>
#include "app.h"
#include "run-file.h"

int app_init(struct app *app, const struct card_db *db,
    const struct starter_deck *starter, unsigned int seed)
{
    memset(app, 0, sizeof(*app));
    app->db = db;
    app->starter = starter;
    app->save_dir = SAVE_DIR;
    app->battle.warnings_on = 1;
    return app_new_run(app, seed);
}

int app_start_battle(struct app *app, unsigned int seed)
{
    struct battle_setup setup;
    int warnings_on = app->battle.warnings_on;

    run_battle_setup(&app->run, seed, &setup);
    if (battle_start(&app->battle, app->db, &setup) != 0)
        return -1;
    app->battle.warnings_on = warnings_on;
    battle_ui_init(&app->battle_ui);
    app->seed = seed;
    app->battle_recorded = 0;
    return 0;
}

int app_new_run(struct app *app, unsigned int seed)
{
    run_new(&app->run, app->starter);
    deck_ui_init(&app->deck_ui);
    inventory_ui_init(&app->inventory_ui);
    return app_start_battle(app, seed);
}
