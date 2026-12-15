/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the Inventory tab's file work: save, list, load, end run
*/

#include <stdio.h>
#include <string.h>
#include "app.h"
#include "run-file.h"
#include "stock-file.h"

static void say(struct app *app, const char *text)
{
    snprintf(app->inventory_ui.status, sizeof(app->inventory_ui.status),
        "%s", text);
}

/* Checks the run and the name, and builds the save's path. */
static int can_save(struct app *app, const char *name, char *path,
    size_t size)
{
    if (run_is_over(&app->run)) {
        say(app, "The run is over (0 lives): press n in the Battle tab for a "
            "new run, then save.");
        return 0;
    }
    if (!save_name_ok(name) || save_path(app->save_dir, name, path,
        size) != 0) {
        say(app, "A save name has 1 to 32 letters, digits, - or _.");
        return 0;
    }
    return 1;
}

static void save_run(struct app *app, const char *name)
{
    char path[SAVE_PATH_SIZE];
    char err[MOVE_MESSAGE_SIZE] = {0};
    int replaced;

    if (!can_save(app, name, path, sizeof(path)))
        return;
    replaced = save_exists(app->save_dir, name);
    if (save_dir_create(app->save_dir, err, sizeof(err)) != 0
        || run_file_save(path, &app->run, err, sizeof(err)) != 0) {
        say(app, err);
        return;
    }
    snprintf(err, sizeof(err), "Saved \"%s\"%s. The battle in progress is "
        "not saved.", name, replaced ? " (replaced the old save)" : "");
    say(app, err);
}

static void list_saves(struct app *app)
{
    struct inventory_ui *ui = &app->inventory_ui;
    char text[MOVE_MESSAGE_SIZE] = {0};
    int count = save_list(app->save_dir, ui->saves, SAVE_LIST_MAX, text,
        sizeof(text));

    ui->save_count = count > 0 ? (size_t)count : 0;
    ui->save_cursor = 0;
    if (count > 0)
        return;
    ui->mode = INVENTORY_MODE_VIEW;
    if (count == 0)
        snprintf(text, sizeof(text), "No saves in %s/ yet.", app->save_dir);
    say(app, text);
}

/* After a load: a dropped battle, then a warning if over the stock. */
static void say_loaded(struct app *app, const char *name, int dropped)
{
    char text[MOVE_MESSAGE_SIZE];
    char over[STOCK_NAME_SIZE];
    const char *note = dropped ? " (battle dropped)" : "";

    if (stock_overused(&app->stock, &app->run, over, sizeof(over)))
        snprintf(text, sizeof(text), "Loaded \"%s\"%s. Warning: it uses "
            "more %s than the stock holds.", name, note, over);
    else
        snprintf(text, sizeof(text), "Loaded \"%s\"%s. Press n in the "
            "Battle tab to start a battle.", name, note);
    say(app, text);
}

static void load_run(struct app *app, const char *name)
{
    char path[SAVE_PATH_SIZE];
    char text[MOVE_MESSAGE_SIZE] = {0};
    int dropped = app_battle_in_progress(app);

    if (save_path(app->save_dir, name, path, sizeof(path)) != 0
        || run_file_load(path, app->db, &app->run, text,
        sizeof(text)) != 0) {
        say(app, text[0] ? text : "That save cannot be read.");
        return;
    }
    deck_ui_init(&app->deck_ui);
    app->battle_active = 0;
    say_loaded(app, name, dropped);
}

/* Makes the folder holding path (the part before the last '/'). */
static int make_parent_dir(const char *path, char *err, size_t err_size)
{
    char dir[SAVE_PATH_SIZE];
    char *slash;

    snprintf(dir, sizeof(dir), "%s", path);
    slash = strrchr(dir, '/');
    if (slash == NULL)
        return 0;
    *slash = '\0';
    return save_dir_create(dir, err, err_size);
}

void app_save_stock(struct app *app)
{
    char err[MOVE_MESSAGE_SIZE] = {0};

    app->stock_ui.changed = 0;
    if (make_parent_dir(app->stock_path, err, sizeof(err)) == 0
        && stock_file_save(app->stock_path, &app->stock, err,
        sizeof(err)) == 0)
        return;
    snprintf(app->stock_ui.status, sizeof(app->stock_ui.status),
        "The stock is NOT saved: %.100s", err);
}

/* A battle in progress is dropped: the host is told, no life is lost. */
static void end_run(struct app *app)
{
    char text[MOVE_MESSAGE_SIZE];
    const char *start = app_battle_in_progress(app) ? "The run ended "
        "(battle dropped). A new run starts from the starter deck."
        : "The run ended. A new run starts from the starter deck.";

    app_new_run(app);
    app_new_run_note(app, start, text, sizeof(text));
    say(app, text);
}

void app_do_request(struct app *app)
{
    struct inventory_ui *ui = &app->inventory_ui;
    enum inventory_request request = ui->request;
    char name[SAVE_NAME_SIZE];

    snprintf(name, sizeof(name), "%s", ui->request_name);
    ui->request = REQUEST_NONE;
    if (request == REQUEST_SAVE)
        save_run(app, name);
    if (request == REQUEST_LIST)
        list_saves(app);
    if (request == REQUEST_LOAD)
        load_run(app, name);
    if (request == REQUEST_END_RUN)
        end_run(app);
}
