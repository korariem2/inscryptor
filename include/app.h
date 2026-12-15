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

struct app {
    const struct card_db *db;
    const struct starter_deck *deck;
    struct battle battle;
    struct battle_ui ui;
    unsigned int seed;
    int started;
};

/*
** Starts a new battle with the starter deck. A new battle keeps the
** warnings setting and the open tab. Returns 0, or -1 if it cannot start.
*/
int app_start_battle(struct app *app, unsigned int seed);

#endif /* !APP_H_ */
