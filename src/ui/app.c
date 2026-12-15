/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state shared by the screens (no ncurses)
*/

#include <stdio.h>
#include <string.h>
#include "app.h"
#include "run-file.h"
#include "stock-file.h"

void app_init(struct app *app, const struct card_db *db,
    const struct starter_deck *starter, unsigned int seed)
{
    memset(app, 0, sizeof(*app));
    app->db = db;
    app->starter = starter;
    app->save_dir = SAVE_DIR;
    snprintf(app->stock_path, sizeof(app->stock_path), "%s/%s", SAVE_DIR,
        STOCK_FILE);
    stock_init(&app->stock);
    app->battle.warnings_on = 1;
    app->seed = seed;
    rng_seed(&app->events_rng, seed);
    events_ui_init(&app->events_ui);
    stock_ui_init(&app->stock_ui);
    app_new_run(app);
}

int app_battle_in_progress(const struct app *app)
{
    return app->battle_active && app->battle.phase != PHASE_OVER;
}

int app_begin_battle(struct app *app)
{
    (void)app;
    return -1;
}

void app_refresh_caps(struct app *app)
{
    (void)app;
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

void app_new_run(struct app *app)
{
    run_new(&app->run, app->starter);
    deck_ui_init(&app->deck_ui);
    inventory_ui_init(&app->inventory_ui);
    app->battle_active = 0;
}

static void record_battle(struct app *app)
{
    char line[MOVE_MESSAGE_SIZE];

    if (!app->battle_active || app->battle.phase != PHASE_OVER
        || app->battle_recorded)
        return;
    if (run_end_battle(&app->run, &app->battle, line, sizeof(line)) != 0)
        return;
    battle_log_add(&app->battle.log, "%s", line);
    snprintf(app->battle_ui.status, sizeof(app->battle_ui.status), "%s",
        line);
    app->battle_recorded = 1;
}

void app_follow_battle(struct app *app)
{
    record_battle(app);
}
