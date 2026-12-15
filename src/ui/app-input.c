/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** keys of the whole app: tabs, quit, Settings, then the open tab
*/

#include <stdio.h>
#include "app.h"

static int prompt_open(const struct app *app)
{
    if (app->tab == TAB_BATTLE)
        return app->battle_ui.mode != MODE_NORMAL;
    if (app->tab == TAB_DECK)
        return app->deck_ui.mode != DECK_MODE_LIST;
    if (app->tab == TAB_INVENTORY)
        return app->inventory_ui.mode != INVENTORY_MODE_VIEW;
    return 0;
}

static void settings_key(struct app *app, int key)
{
    if (key != 'w')
        return;
    app->battle.warnings_on = !app->battle.warnings_on;
    snprintf(app->status, sizeof(app->status), "Rule warnings: %s.",
        app->battle.warnings_on ? "on" : "off");
}

static void tab_key(struct app *app, int key)
{
    if (app->tab == TAB_BATTLE)
        battle_ui_key(&app->battle_ui, &app->battle, key);
    if (app->tab == TAB_DECK)
        deck_ui_key(&app->deck_ui, &app->run, app->db, key);
    if (app->tab == TAB_INVENTORY)
        inventory_ui_key(&app->inventory_ui, &app->run, key);
    if (app->tab == TAB_SETTINGS)
        settings_key(app, key);
}

/* Returns 1 if the key was Tab or quit, handled here. */
static int global_key(struct app *app, int key)
{
    if (prompt_open(app))
        return 0;
    if (key == UI_KEY_TAB) {
        app->tab = (app->tab + 1) % TAB_COUNT;
        return 1;
    }
    if (key == 'q') {
        app->quitting = 1;
        return 1;
    }
    return 0;
}

void app_key(struct app *app, int key)
{
    if (app->quitting) {
        app->quit = key == 'y';
        app->quitting = 0;
        return;
    }
    if (!global_key(app, key))
        tab_key(app, key);
    app_follow_battle(app);
    app_do_request(app);
}
