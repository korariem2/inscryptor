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
    #include "inventory-input.h"
    #include "run.h"

    #define CARDS_FILE "data/cards.json"

enum app_tab {
    TAB_BATTLE,
    TAB_DECK,
    TAB_INVENTORY,
    TAB_SETTINGS,
    TAB_COUNT
};

struct app {
    const struct card_db *db;
    const struct starter_deck *starter;
    const char *save_dir;
    struct run run;
    struct battle battle;
    unsigned int seed;
    int battle_recorded;
    enum app_tab tab;
    int quitting;
    int quit;
    struct battle_ui battle_ui;
    struct deck_ui deck_ui;
    struct inventory_ui inventory_ui;
    char status[MOVE_MESSAGE_SIZE];
};

/*
** Sets up the app with a new run and its first battle; saves go to
** SAVE_DIR (change app->save_dir after, for tests). starter and db must
** outlive app. Returns 0, or -1 if the battle cannot start.
*/
int app_init(struct app *app, const struct card_db *db,
    const struct starter_deck *starter, unsigned int seed);
/*
** Starts a new battle with the run's deck. Keeps the warnings setting.
** Returns 0, or -1 if it cannot start.
*/
int app_start_battle(struct app *app, unsigned int seed);
/* Replaces the run with a new one from the starter deck, then a battle. */
int app_new_run(struct app *app, unsigned int seed);
/*
** Handles one key: tabs, quit, Settings, or the open tab. Then records a
** finished battle in the run (once) and carries out inventory requests.
*/
void app_key(struct app *app, int key);
/* After a key: a finished battle counts once; n starts a battle or run. */
void app_follow_battle(struct app *app);
/* Carries out the Inventory tab's request (save, list, load, end run). */
void app_do_request(struct app *app);

#endif /* !APP_H_ */
