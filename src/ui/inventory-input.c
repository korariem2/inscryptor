/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Inventory tab input: teeth, save, load, end run (no file access)
*/

#include <stdio.h>
#include <string.h>
#include "inventory-input.h"

typedef void (*inventory_handler_t)(struct inventory_ui *ui,
    struct run *run, int key);

void inventory_ui_init(struct inventory_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

static void to_view(struct inventory_ui *ui, const char *status)
{
    ui->mode = INVENTORY_MODE_VIEW;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

static void ask(struct inventory_ui *ui, enum inventory_request request,
    const char *name)
{
    ui->request = request;
    snprintf(ui->request_name, sizeof(ui->request_name), "%s", name);
}

static void view_key(struct inventory_ui *ui, struct run *run, int key)
{
    if (key == '+' || key == '-')
        to_view(ui, run_add_teeth(run, key == '+' ? 1 : -1).message);
    if (key == 's') {
        text_entry_start(&ui->entry, "", SAVE_NAME_MAX, 0);
        ui->mode = INVENTORY_MODE_SAVE_NAME;
        ui->status[0] = '\0';
    }
    if (key == 'l') {
        ui->save_cursor = 0;
        ui->save_count = 0;
        ui->mode = INVENTORY_MODE_LOAD_LIST;
        ask(ui, REQUEST_LIST, "");
    }
    if (key == 'x')
        ui->mode = INVENTORY_MODE_END_CONFIRM;
}

static void save_name_key(struct inventory_ui *ui, struct run *run, int key)
{
    (void)run;
    if (text_entry_key(&ui->entry, key) != ENTRY_DONE)
        return;
    to_view(ui, "");
    ask(ui, REQUEST_SAVE, ui->entry.text);
}

static void load_list_key(struct inventory_ui *ui, struct run *run, int key)
{
    (void)run;
    if (key == UI_KEY_UP && ui->save_cursor > 0)
        ui->save_cursor--;
    if (key == UI_KEY_DOWN && ui->save_cursor + 1 < ui->save_count)
        ui->save_cursor++;
    if (key == UI_KEY_ENTER && ui->save_count > 0)
        ui->mode = INVENTORY_MODE_LOAD_CONFIRM;
}

static void load_confirm_key(struct inventory_ui *ui, struct run *run,
    int key)
{
    (void)run;
    if (key != 'y') {
        to_view(ui, "Nothing loaded.");
        return;
    }
    to_view(ui, "");
    ask(ui, REQUEST_LOAD, ui->saves[ui->save_cursor]);
}

static void end_confirm_key(struct inventory_ui *ui, struct run *run,
    int key)
{
    (void)run;
    if (key != 'y') {
        to_view(ui, "The run goes on.");
        return;
    }
    to_view(ui, "");
    ask(ui, REQUEST_END_RUN, "");
}

static const inventory_handler_t HANDLERS[INVENTORY_MODE_COUNT] = {
    [INVENTORY_MODE_VIEW] = view_key,
    [INVENTORY_MODE_SAVE_NAME] = save_name_key,
    [INVENTORY_MODE_LOAD_LIST] = load_list_key,
    [INVENTORY_MODE_LOAD_CONFIRM] = load_confirm_key,
    [INVENTORY_MODE_END_CONFIRM] = end_confirm_key
};

void inventory_ui_key(struct inventory_ui *ui, struct run *run, int key)
{
    if (key == UI_KEY_ESC && ui->mode != INVENTORY_MODE_VIEW)
        to_view(ui, "Cancelled.");
    else
        HANDLERS[ui->mode](ui, run, key);
}
