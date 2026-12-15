/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** terminal setup, main loop and key translation
*/

#include <ncurses.h>
#include <stdio.h>
#include <time.h>
#include "views.h"

int app_start_battle(struct app *app, unsigned int seed)
{
    struct battle_setup setup = {app->deck->cards, app->deck->count,
        app->deck->items, app->deck->item_count, seed};
    int warnings_on = app->started ? app->battle.warnings_on : 1;
    enum ui_tab tab = app->started ? app->ui.tab : TAB_BATTLE;

    if (battle_start(&app->battle, app->db, &setup) != 0)
        return -1;
    app->battle.warnings_on = warnings_on;
    battle_ui_init(&app->ui);
    app->ui.tab = tab;
    app->seed = seed;
    app->started = 1;
    return 0;
}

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
    case 27:
        return UI_KEY_ESC;
    case '\t':
        return UI_KEY_TAB;
    default:
        return key;
    }
}

static void draw_screen(const struct app *app)
{
    erase();
    if (LINES < SCREEN_MIN_LINES || COLS < SCREEN_MIN_COLS) {
        mvprintw(0, 0, "Terminal too small: need %dx%d, have %dx%d.",
            SCREEN_MIN_COLS, SCREEN_MIN_LINES, COLS, LINES);
        mvaddstr(1, 0, "Enlarge the window or reduce the font size. "
            "(q then y quits)");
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

static void handle_key(struct app *app, int key)
{
    battle_ui_key(&app->ui, &app->battle, translate_key(key));
    if (app->ui.new_battle && app_start_battle(app,
        (unsigned int)time(NULL)) != 0) {
        app->ui.new_battle = 0;
        snprintf(app->ui.status, sizeof(app->ui.status),
            "Cannot start a new battle.");
    }
}

int screen_run(struct app *app)
{
    if (initscr() == NULL)
        return -1;
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    set_escdelay(25);
    while (!app->ui.quit) {
        draw_screen(app);
        handle_key(app, getch());
    }
    endwin();
    return 0;
}
