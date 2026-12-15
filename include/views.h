/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state and the ncurses screens (header has no ncurses)
*/

#ifndef VIEWS_H_
    #define VIEWS_H_

    #include "battle-input.h"
    #include "card-render.h"
    #include "deck-file.h"

    #define SCREEN_MIN_COLS 160
    #define SCREEN_MIN_LINES 63
    #define LANE_STEP (CARD_RENDER_WIDTH + 2)
    #define BOARD_COLS (LANE_COUNT * LANE_STEP)
    #define LOG_COL (BOARD_COLS + 2)
    #define LOG_WIDTH (SCREEN_MIN_COLS - LOG_COL - 1)
    #define QUEUE_Y 1
    #define HOST_Y 16
    #define PLAYER_Y 31
    #define HAND_Y 46
    #define STATUS_LINE 61
    #define HELP_LINE 62

struct app {
    const struct card_db *db;
    const struct starter_deck *deck;
    struct battle battle;
    struct battle_ui ui;
    unsigned int seed;
    int started;
};

/* Starts a new battle with the starter deck; keeps the warnings setting. */
int app_start_battle(struct app *app, unsigned int seed);
/* Runs the terminal UI until the host quits. Returns 0, or -1. */
int screen_run(struct app *app);

/* Drawing (ncurses), one entry point per screen area. */
void draw_card_box(int y, int x, const struct card *card, int health,
    int highlight);
void draw_board(const struct app *app);
void draw_side_panel(const struct app *app);
void draw_bars(const struct app *app);
void draw_settings(const struct app *app);

#endif /* !VIEWS_H_ */
