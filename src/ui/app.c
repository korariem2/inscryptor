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
    app->next_seed = seed;
    rng_seed(&app->events_rng, seed);
    events_ui_init(&app->events_ui);
    stock_ui_init(&app->stock_ui);
    app_new_run(app);
}

int app_battle_in_progress(const struct app *app)
{
    return app->battle_active && app->battle.phase != PHASE_OVER;
}

static void say(struct app *app, const char *text)
{
    snprintf(app->battle_ui.status, sizeof(app->battle_ui.status), "%s",
        text);
}

/* 1 if the stock has the 10 Squirrels of the side deck (or no caps). */
static int side_deck_ready(struct app *app, char *problem, size_t size)
{
    int squirrels = stock_card_available(&app->stock, &app->run, NULL,
        SQUIRREL_ID);

    if (squirrels == STOCK_UNCAPPED || squirrels >= SIDE_DECK_SIZE)
        return 1;
    snprintf(problem, size, "Cannot start a battle: the side deck needs %d "
        "Squirrels, the stock has %d available.", SIDE_DECK_SIZE, squirrels);
    return 0;
}

void app_new_run_note(struct app *app, const char *start, char *out,
    size_t size)
{
    char over[STOCK_NAME_SIZE];

    if (stock_overused(&app->stock, &app->run, over, sizeof(over)))
        snprintf(out, size, "%s Warning: it uses more %s than the stock.",
            start, over);
    else
        snprintf(out, size, "%s", start);
}

/* After the start (outcome) of n, with the new run's note first if any. */
static int begin_outcome(struct app *app, const char *run_note,
    const char *outcome, int status)
{
    char text[2 * MOVE_MESSAGE_SIZE];

    snprintf(text, sizeof(text), "%s%s%s", run_note, run_note[0] ? " " : "",
        outcome);
    say(app, text);
    return status;
}

int app_begin_battle(struct app *app)
{
    char note[MOVE_MESSAGE_SIZE] = "";
    char problem[MOVE_MESSAGE_SIZE];

    if (app_battle_in_progress(app))
        return -1;
    if (run_is_over(&app->run)) {
        app_new_run(app);
        app_new_run_note(app, "The run was over: new run.", note,
            sizeof(note));
    }
    if (!side_deck_ready(app, problem, sizeof(problem)))
        return begin_outcome(app, note, problem, -1);
    if (app_start_battle(app, app->next_seed) != 0)
        return begin_outcome(app, note, "Cannot start a battle: "
            CARDS_FILE " needs a \"" SQUIRREL_ID "\" card.", -1);
    app->next_seed++;
    events_ui_new_battle(&app->events_ui);
    app_refresh_caps(app);
    return begin_outcome(app, note, "A new battle starts.", 0);
}

/* Host evolutions: 1 if the stock has a copy of the card (or no caps). */
static int card_available(const void *context, const char *card_id)
{
    const struct app *app = context;

    return stock_card_available(&app->stock, &app->run, &app->battle,
        card_id) != 0;
}

/* Catalog filter: a card with no copy available is hidden. */
static int card_hidden(const void *context, size_t index)
{
    const struct app *app = context;
    const struct battle *b = app_battle_in_progress(app) ? &app->battle
        : NULL;

    return stock_card_available(&app->stock, &app->run, b,
        app->db->cards[index].id) == 0;
}

void app_refresh_caps(struct app *app)
{
    struct catalog_filter filter = {card_hidden, app};

    app->battle_ui.filter = filter;
    app->deck_ui.filter = filter;
    if (!app_battle_in_progress(app))
        return;
    app->battle.squirrels_left = stock_card_available(&app->stock, &app->run,
        &app->battle, SQUIRREL_ID);
    app->battle.host_evolve = (struct evolve_check){card_available, app};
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
    app->battle_active = 1;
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
