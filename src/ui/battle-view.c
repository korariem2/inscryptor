/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** top bar, status and help lines, warning popup
*/

#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "views.h"

static const char *const PROMPTS[MODE_COUNT] = {
    [MODE_DRAW] = "Draw from: [m] main deck   [s] side deck   [Esc] cancel",
    [MODE_PLAY_LANE] = "Play in which lane? [1-4]   [Esc] cancel",
    [MODE_PLAY_SACRIFICE] = "Sacrifices: toggle lanes [1-4], [Enter] "
        "confirm, [Esc] cancel",
    [MODE_ITEM] = "Use which item? [1-3]   [Esc] cancel",
    [MODE_ITEM_LANE] = "Scissors on which host lane? [1-4]   [Esc] cancel",
    [MODE_HOST_CARD] = "Host card: [Up/Down] choose, [Enter] confirm, "
        "[Esc] cancel",
    [MODE_HOST_ROW] = "Place it in: [f] front row   [u] queue   [Esc] cancel",
    [MODE_HOST_LANE] = "In which lane? [1-4]   [Esc] cancel"
};

static const char BATTLE_HELP[] = "Left/Right select card   d draw   "
    "p play   b ring the bell   i item   h host card   e end host turn "
    "or setup   Tab settings   q quit (y confirms)";
static const char SETTINGS_HELP[] = "w toggle rule warnings   "
    "Tab back to the battle   q quit (y confirms)";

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

static void fill_items(const struct battle *b, char *out, size_t size)
{
    snprintf(out, size, "%s", b->item_count == 0 ? "none" : "");
    for (size_t i = 0; i < b->item_count; i++) {
        strncat(out, i == 0 ? "" : ", ", size - strlen(out) - 1);
        strncat(out, item_name(b->items[i]), size - strlen(out) - 1);
    }
}

static void draw_top_bar(const struct app *app)
{
    const struct battle *b = &app->battle;
    char bar[2 * SCALE_LIMIT + 2];
    char items[64];
    char line[256];

    fill_scale_bar(b->scale, bar);
    fill_items(b, items, sizeof(items));
    snprintf(line, sizeof(line), "%s| Turn %d, %s | Scale %+d P[%s]H "
        "| Bones %d | Items: %s | Seed %u",
        app->tab == TAB_BATTLE ? "[Battle] Settings " :
        "Battle [Settings] ", b->turn, phase_name(b->phase), b->scale,
        bar, b->bones, items, app->seed);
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

static void draw_help(const struct app *app)
{
    const struct battle *b = &app->battle;

    if (app->tab == TAB_SETTINGS)
        mvaddstr(HELP_LINE, 0, SETTINGS_HELP);
    else if (b->phase == PHASE_OVER)
        mvprintw(HELP_LINE, 0, "Battle over: the %s wins.   n new battle   "
            "q quit", b->winner == WINNER_PLAYER ? "player" : "host");
    else
        mvaddstr(HELP_LINE, 0, BATTLE_HELP);
}

void draw_bars(const struct app *app)
{
    const char *prompt = PROMPTS[app->battle_ui.mode];

    if (app->quitting)
        prompt = "Quit Inscryptor? [y] yes   any other key: no";

    draw_top_bar(app);
    if (app->battle_ui.mode == MODE_WARNING)
        draw_warning(app);
    attron(A_BOLD);
    if (prompt != NULL)
        mvaddstr(STATUS_LINE, 0, prompt);
    else
        mvaddstr(STATUS_LINE, 0, app->battle_ui.status);
    attroff(A_BOLD);
    draw_help(app);
}
