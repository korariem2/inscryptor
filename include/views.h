/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the application state and the ncurses screens (header has no ncurses)
*/

#ifndef VIEWS_H_
    #define VIEWS_H_

    #include "app.h"
    #include "card-render.h"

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
    #define LIST_Y 2
    #define LIST_ROWS 57
    #define PANEL_COL 108
    #define BASE_COL (PANEL_COL + CARD_RENDER_WIDTH + 1)

/*
** Runs the terminal UI until the host quits. Returns 0, or -1 when
** there is no usable terminal or its input stops.
*/
int screen_run(struct app *app);

/* Drawing (ncurses), one entry point per screen area. */
void draw_card_box(int y, int x, const struct card *card, int health,
    int highlight);
void draw_board(const struct app *app);
void draw_side_panel(const struct app *app);
void draw_bars(const struct app *app);
void draw_settings(const struct app *app);
void draw_deck(const struct app *app);
void draw_inventory(const struct app *app);
void draw_no_battle(const struct app *app);
void draw_events(const struct app *app);
void draw_stock(const struct app *app);
/* One line about a card: name, cost, ATK/HP, sigils. */
void format_card_line(const struct card *card, char *out, size_t size);
/* Draws the run's deck as a list from row y, rows rows high. */
void draw_deck_list(const struct app *app, int y, int rows, int cursor);
/* Prompt of the open tab (empty if none) into out. */
void prompt_text(const struct app *app, char *out, size_t size);
/* The text being typed, with a cursor mark ("Stoat_"). */
const char *entry_text(const struct text_entry *entry);

#endif /* !VIEWS_H_ */
