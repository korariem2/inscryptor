/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** top bar, status and help lines of every tab, warning popup
*/

#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "views.h"

static const char *const TAB_NAMES[TAB_COUNT] = {"Battle", "Deck",
    "Inventory", "Events", "Stock", "Settings"};

static const char *const HELP[TAB_COUNT] = {
    "Left/Right select card   d draw   p play   b ring the bell   i item   "
        "h host card   e end host turn or setup   Tab next tab   q quit",
    "Up/Down select   a add   x remove   r reset   e edit (name, ATK, HP, "
        "cost, sigils)   Tab next tab   q quit",
    "+/- teeth   s save   l load   x end run   Tab next tab   q quit",
    "1 Sacrifice   2 Campfire   3 Items   4 Duplicate   5 Merge   "
        "Tab next tab   q quit",
    "Up/Down select   k new category   a new entry   +/- quantity   "
        "x remove   r rename category   Tab next tab   q quit",
    "w toggle rule warnings   Tab next tab   q quit"
};

static const char *phase_name(enum phase phase)
{
    if (phase == PHASE_HOST_SETUP)
        return "host setup";
    if (phase == PHASE_PLAYER_TURN)
        return "player's turn";
    if (phase == PHASE_HOST_TURN)
        return "host's turn";
    return "battle over";
}

/*
** 11 slots for -5..+5, '|' in the middle, '#' where the scale is.
** Drawn as P[...]H: the side the '#' reaches 5 toward loses.
*/
static void fill_scale_bar(int scale, char *bar)
{
    int at = scale + SCALE_LIMIT;

    memset(bar, '-', 2 * SCALE_LIMIT + 1);
    bar[SCALE_LIMIT] = '|';
    if (at < 0)
        at = 0;
    if (at > 2 * SCALE_LIMIT)
        at = 2 * SCALE_LIMIT;
    bar[at] = '#';
    bar[2 * SCALE_LIMIT + 1] = '\0';
}

static void fill_tabs(enum app_tab current, char *out, size_t size)
{
    char name[16];

    out[0] = '\0';
    for (int i = 0; i < TAB_COUNT; i++) {
        snprintf(name, sizeof(name), i == (int)current ? "[%s] " : "%s ",
            TAB_NAMES[i]);
        strncat(out, name, size - strlen(out) - 1);
    }
}

static void draw_top_bar(const struct app *app)
{
    const struct battle *b = &app->battle;
    char bar[2 * SCALE_LIMIT + 2];
    char tabs[64];
    char line[256];

    fill_scale_bar(b->scale, bar);
    fill_tabs(app->tab, tabs, sizeof(tabs));
    if (!app->battle_active)
        snprintf(line, sizeof(line), "%s| Lives %d | Teeth %d | No battle "
            "in progress", tabs, app->run.lives, app->run.teeth);
    else
        snprintf(line, sizeof(line), "%s| Lives %d | Teeth %d | Turn %d, "
            "%s | Scale %+d P[%s]H | Bones %d", tabs, app->run.lives,
            app->run.teeth, b->turn, phase_name(b->phase), b->scale, bar,
            b->bones);
    attron(A_BOLD);
    mvaddnstr(0, 0, line, SCREEN_MIN_COLS);
    attroff(A_BOLD);
}

static void draw_warning(const struct app *app)
{
    int y = SCREEN_MIN_LINES / 2 - 2;
    int x = SCREEN_MIN_COLS / 2 - 40;

    attron(A_REVERSE | A_BOLD);
    mvprintw(y, x, "%-80s", "");
    mvprintw(y + 1, x, "  RULE WARNING: %-64.64s", app->battle_ui.warning);
    mvprintw(y + 2, x, "%-80s", "");
    mvprintw(y + 3, x, "  %-78s", "[o] override the rule   any other "
        "key: cancel the move");
    mvprintw(y + 4, x, "%-80s", "");
    attroff(A_REVERSE | A_BOLD);
}

static const char *status_of(const struct app *app)
{
    if (app->tab == TAB_BATTLE)
        return app->battle_ui.status;
    if (app->tab == TAB_DECK)
        return app->deck_ui.status;
    if (app->tab == TAB_INVENTORY)
        return app->inventory_ui.status;
    if (app->tab == TAB_EVENTS)
        return app->events_ui.status;
    if (app->tab == TAB_STOCK)
        return app->stock_ui.status;
    return app->status;
}

static void draw_help(const struct app *app)
{
    const struct battle *b = &app->battle;

    if (app->tab == TAB_BATTLE && !app->battle_active) {
        mvprintw(HELP_LINE, 0, "n %s   Tab next tab   q quit",
            run_is_over(&app->run) ? "new run (no lives left)"
            : "start a battle");
        return;
    }
    if (app->tab != TAB_BATTLE || b->phase != PHASE_OVER) {
        mvaddnstr(HELP_LINE, 0, HELP[app->tab], SCREEN_MIN_COLS);
        return;
    }
    mvprintw(HELP_LINE, 0, "Battle over: the %s wins.   n %s   Tab next "
        "tab   q quit", b->winner == WINNER_PLAYER ? "player" : "host",
        run_is_over(&app->run) ? "new run (no lives left)" : "new battle");
}

void draw_bars(const struct app *app)
{
    char prompt[256];
    char line[512];

    draw_top_bar(app);
    if (app->tab == TAB_BATTLE && app->battle_ui.mode == MODE_WARNING)
        draw_warning(app);
    prompt_text(app, prompt, sizeof(prompt));
    if (prompt[0] != '\0' && status_of(app)[0] != '\0')
        snprintf(line, sizeof(line), "%s   (%s)", prompt, status_of(app));
    else
        snprintf(line, sizeof(line), "%s%s", prompt, status_of(app));
    attron(A_BOLD);
    mvaddnstr(STATUS_LINE, 0, line, SCREEN_MIN_COLS);
    attroff(A_BOLD);
    draw_help(app);
}
