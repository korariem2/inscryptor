/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** prompt line of each tab: what the host is asked for
*/

#include <stdio.h>
#include <string.h>
#include "views.h"

static const char *const BATTLE_PROMPTS[MODE_COUNT] = {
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

static const char *const DECK_PROMPTS[DECK_MODE_COUNT] = {
    [DECK_MODE_ADD] = "Add which card? [Up/Down] choose, [Enter] add, "
        "[Esc] cancel",
    [DECK_MODE_COST_TYPE] = "Cost type: [b] blood  [o] bones  [f] free  "
        "[Esc] cancel",
    [DECK_MODE_SIGILS] = "Sigils: [1-8] toggle, [Enter] done"
};

static const char *number_name(enum deck_mode mode)
{
    if (mode == DECK_MODE_ATTACK)
        return "ATK (0-99)";
    if (mode == DECK_MODE_HEALTH)
        return "HP (1-99)";
    return "cost (1-99)";
}

static void confirm_prompt(enum deck_mode mode, const char *name, char *out,
    size_t size)
{
    if (mode == DECK_MODE_REMOVE)
        snprintf(out, size, "Remove %s from the deck? [y] yes, any other "
            "key: no", name);
    else
        snprintf(out, size, "Reset %s to its base card? [y] yes, any other "
            "key: no", name);
}

static void deck_prompt(const struct app *app, char *out, size_t size)
{
    const struct deck_ui *ui = &app->deck_ui;
    const char *name = app->run.deck[ui->cursor].name;

    if (DECK_PROMPTS[ui->mode] != NULL)
        snprintf(out, size, "%s", DECK_PROMPTS[ui->mode]);
    if (ui->mode == DECK_MODE_EDIT)
        snprintf(out, size, "Edit %s: [n] name  [a] ATK  [h] HP  [c] cost  "
            "[s] sigils  [Esc] cancel", name);
    if (ui->mode == DECK_MODE_NAME)
        snprintf(out, size, "New name: %s   [Enter] confirm   [Esc] cancel",
            entry_text(&ui->entry));
    if (ui->mode == DECK_MODE_ATTACK || ui->mode == DECK_MODE_HEALTH
        || ui->mode == DECK_MODE_COST)
        snprintf(out, size, "New %s: %s   [Enter] confirm   [Esc] "
            "cancel", number_name(ui->mode), entry_text(&ui->entry));
    if (ui->mode == DECK_MODE_REMOVE || ui->mode == DECK_MODE_RESET)
        confirm_prompt(ui->mode, name, out, size);
}

static void inventory_prompt(const struct app *app, char *out, size_t size)
{
    const struct inventory_ui *ui = &app->inventory_ui;

    if (ui->mode == INVENTORY_MODE_SAVE_NAME)
        snprintf(out, size, "Save as (letters, digits, - or _): %s   "
            "[Enter] save   [Esc] cancel", entry_text(&ui->entry));
    if (ui->mode == INVENTORY_MODE_LOAD_LIST)
        snprintf(out, size, "Load which save? [Up/Down] choose, [Enter] "
            "pick, [Esc] cancel");
    if (ui->mode == INVENTORY_MODE_LOAD_CONFIRM)
        snprintf(out, size, "Load \"%s\"? It replaces the current run and "
            "battle. [y] yes, any other key: no",
            ui->saves[ui->save_cursor]);
    if (ui->mode == INVENTORY_MODE_END_CONFIRM)
        snprintf(out, size, "End this run? A new run starts from the starter "
            "deck. [y] yes, any other key: no");
}

static void stock_prompt(const struct app *app, char *out, size_t size)
{
    const struct stock_ui *ui = &app->stock_ui;
    const char *typed = entry_text(&ui->entry);

    if (ui->mode == STOCK_MODE_CATEGORY_NAME)
        snprintf(out, size, "New category name: %s", typed);
    if (ui->mode == STOCK_MODE_RENAME)
        snprintf(out, size, "Rename the category: %s", typed);
    if (ui->mode == STOCK_MODE_OTHER_NAME)
        snprintf(out, size, "Name of the entry (Mat, Bell...): %s", typed);
    if (ui->mode == STOCK_MODE_QUANTITY)
        snprintf(out, size, "Quantity (0-%d): %s", STOCK_QUANTITY_MAX,
            typed);
    if (out[0] != '\0')
        strncat(out, "   [Enter] confirm   [Esc] cancel",
            size - strlen(out) - 1);
}

void prompt_text(const struct app *app, char *out, size_t size)
{
    const char *battle = BATTLE_PROMPTS[app->battle_ui.mode];

    out[0] = '\0';
    if (app->quitting)
        snprintf(out, size, "Quit Inscryptor? [y] yes   any other key: no");
    else if (app->tab == TAB_BATTLE && battle != NULL)
        snprintf(out, size, "%s", battle);
    else if (app->tab == TAB_DECK)
        deck_prompt(app, out, size);
    else if (app->tab == TAB_INVENTORY)
        inventory_prompt(app, out, size);
    else if (app->tab == TAB_STOCK)
        stock_prompt(app, out, size);
}
