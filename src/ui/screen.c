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
#define ESC_DELAY_MS 25

static int translate_key(int key)
{
    switch (key) {
    case KEY_LEFT:
        return UI_KEY_LEFT;
    case KEY_RIGHT:
        return UI_KEY_RIGHT;
    case KEY_UP:
        return UI_KEY_UP;
    case KEY_DOWN:
        return UI_KEY_DOWN;
    case '\n':
    case '\r':
    case KEY_ENTER:
        return UI_KEY_ENTER;
    case KEY_ESCAPE:
        return UI_KEY_ESC;
    case '\t':
        return UI_KEY_TAB;
    default:
        return key;
    }
}

static int is_too_small(void)
{
    return LINES < SCREEN_MIN_LINES || COLS < SCREEN_MIN_COLS;
}

static void draw_screen(const struct app *app)
{
    erase();
    if (is_too_small()) {
        mvprintw(0, 0, "Terminal too small: need %dx%d, have %dx%d.",
            SCREEN_MIN_COLS, SCREEN_MIN_LINES, COLS, LINES);
        mvaddstr(1, 0, "Enlarge the window or reduce the font size. "
            "(Esc cancels a prompt, q then y quits)");
    } else if (app->ui.tab == TAB_SETTINGS) {
        draw_settings(app);
        draw_bars(app);
    } else {
        draw_board(app);
        draw_side_panel(app);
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
    return key == 'q' || key == KEY_ESCAPE || app->ui.mode == MODE_QUIT;
}

static void handle_key(struct app *app, int key)
{
    if (!key_allowed(app, key))
        return;
    battle_ui_key(&app->ui, &app->battle, translate_key(key));
    if (app->ui.new_battle && app_start_battle(app,
        (unsigned int)time(NULL)) != 0) {
        app->ui.new_battle = 0;
        snprintf(app->ui.status, sizeof(app->ui.status),
            "Cannot start a new battle.");
    }
}

/* Runs until the host quits; -1 if input stops (no terminal, closed). */
static int run_loop(struct app *app)
{
    int key;

    while (!app->ui.quit) {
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
