/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state shared by the screens (no ncurses)
*/

#ifndef APP_H_
    #define APP_H_

    #include "battle-input.h"
    #include "deck-file.h"
    #include "deck-input.h"
    #include "events-input.h"
    #include "inventory-input.h"
    #include "run.h"
    #include "run-file.h"
    #include "stock-input.h"

    #define CARDS_FILE "data/cards.json"

enum app_tab {
    TAB_BATTLE,
    TAB_DECK,
    TAB_INVENTORY,
    TAB_EVENTS,
    TAB_STOCK,
    TAB_SETTINGS,
    TAB_COUNT
};

/*
** battle_active: a battle was started (it may be over). Between battles
** (none active, or the last one over) events and stock edits are allowed.
*/
struct app {
    const struct card_db *db;
    const struct starter_deck *starter;
    const char *save_dir;
    char stock_path[SAVE_PATH_SIZE];
    struct run run;
    struct stock stock;
    struct battle battle;
    int battle_active;
    int battle_recorded;
    unsigned int seed;
    unsigned int next_seed;
    struct rng events_rng;
    enum app_tab tab;
    int quitting;
    int quit;
    struct battle_ui battle_ui;
    struct deck_ui deck_ui;
    struct inventory_ui inventory_ui;
    struct events_ui events_ui;
    struct stock_ui stock_ui;
    char status[MOVE_MESSAGE_SIZE];
};

/*
** Sets up the app with a new run, an empty stock and no battle. Saves go
** to SAVE_DIR and the stock to SAVE_DIR/stock.json (tests change
** app->save_dir and app->stock_path after). starter and db must outlive
** app.
*/
void app_init(struct app *app, const struct card_db *db,
    const struct starter_deck *starter, unsigned int seed);
/* 1 while a battle is running (started and not over). */
int app_battle_in_progress(const struct app *app);
/*
** Starts a battle with the run's deck (a new run first if it is over),
** if the stock has 10 Squirrels for the side deck. Writes the outcome to
** the Battle tab's status. Returns 0, or -1 if no battle started.
*/
int app_begin_battle(struct app *app);
/*
** Starts a battle with the run's deck and this seed, with no stock check.
** Keeps the warnings setting. Returns 0, or -1 if it cannot start.
*/
int app_start_battle(struct app *app, unsigned int seed);
/* Replaces the run with a new one from the starter deck; no battle. */
void app_new_run(struct app *app);
/* start, plus a warning if the run uses more than the stock holds. */
void app_new_run_note(struct app *app, const char *start, char *out,
    size_t size);
/*
** Handles one key: tabs, quit, Settings, or the open tab. Then records a
** finished battle in the run (once), carries out inventory requests and
** saves a changed stock.
*/
void app_key(struct app *app, int key);
/* After a key: a finished battle counts once in the run. */
void app_follow_battle(struct app *app);
/* Carries out the Inventory tab's request (save, list, load, end run). */
void app_do_request(struct app *app);
/* Sets the catalog filters and the Squirrels left from the stock. */
void app_refresh_caps(struct app *app);
/* Saves the stock to app->stock_path; a problem goes to the Stock tab. */
void app_save_stock(struct app *app);

#endif /* !APP_H_ */
