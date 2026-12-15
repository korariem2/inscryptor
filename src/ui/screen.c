/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** terminal setup, main loop and key translation
*/

#include <ncurses.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "views.h"

#define KEY_ESCAPE 27
#define KEY_DELETE_CHAR 127
#define KEY_CTRL_H 8
#define ESC_DELAY_MS 25

/* ncurses key codes and the app's own (src/ui/battle-input.h). */
static const int KEY_PAIRS[][2] = {
    {KEY_LEFT, UI_KEY_LEFT}, {KEY_RIGHT, UI_KEY_RIGHT},
    {KEY_UP, UI_KEY_UP}, {KEY_DOWN, UI_KEY_DOWN},
    {'\n', UI_KEY_ENTER}, {'\r', UI_KEY_ENTER}, {KEY_ENTER, UI_KEY_ENTER},
    {KEY_ESCAPE, UI_KEY_ESC}, {'\t', UI_KEY_TAB},
    {KEY_BACKSPACE, UI_KEY_BACKSPACE}, {KEY_DELETE_CHAR, UI_KEY_BACKSPACE},
    {KEY_CTRL_H, UI_KEY_BACKSPACE}
};

static int translate_key(int key)
{
    for (size_t i = 0; i < sizeof(KEY_PAIRS) / sizeof(KEY_PAIRS[0]); i++) {
        if (KEY_PAIRS[i][0] == key)
            return KEY_PAIRS[i][1];
    }
    return key;
}

static int is_too_small(void)
{
    return LINES < SCREEN_MIN_LINES || COLS < SCREEN_MIN_COLS;
}

static void draw_tab(const struct app *app)
{
    if (app->tab == TAB_BATTLE && !app->battle_active)
        draw_no_battle(app);
    else if (app->tab == TAB_BATTLE) {
        draw_board(app);
        draw_side_panel(app);
    }
    if (app->tab == TAB_DECK)
        draw_deck(app);
    if (app->tab == TAB_INVENTORY)
        draw_inventory(app);
    if (app->tab == TAB_EVENTS)
        draw_events(app);
    if (app->tab == TAB_STOCK)
        draw_stock(app);
    if (app->tab == TAB_SETTINGS)
        draw_settings(app);
}

static void draw_screen(const struct app *app)
{
    erase();
    if (is_too_small()) {
        mvprintw(0, 0, "Terminal too small: need %dx%d, have %dx%d.",
            SCREEN_MIN_COLS, SCREEN_MIN_LINES, COLS, LINES);
        mvaddstr(1, 0, "Enlarge the window or reduce the font size. "
            "(Esc cancels a prompt, q then y quits)");
    } else {
        draw_tab(app);
        draw_bars(app);
    }
    refresh();
}

/* A hidden board takes no move: only cancel and quit keys pass. */
static int key_allowed(const struct app *app, int key)
{
    if (key == KEY_RESIZE)
        return 0;
    if (!is_too_small())
        return 1;
    return key == 'q' || key == KEY_ESCAPE || app->quitting;
}

static void handle_key(struct app *app, int key)
{
    if (!key_allowed(app, key))
        return;
    app_key(app, translate_key(key));
}

/* Runs until the host quits; -1 if input stops (no terminal, closed). */
static int run_loop(struct app *app)
{
    int key;

    while (!app->quit) {
        draw_screen(app);
        key = getch();
        if (key == ERR)
            return -1;
        handle_key(app, key);
    }
    return 0;
}

int screen_run(struct app *app)
{
    SCREEN *screen;
    int status;

    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
        return -1;
    screen = newterm(NULL, stdout, stdin);
    if (screen == NULL)
        return -1;
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    set_escdelay(ESC_DELAY_MS);
    status = run_loop(app);
    endwin();
    delscreen(screen);
    return status;
}
