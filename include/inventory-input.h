/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Inventory tab input: teeth, save, load, end run (no file access)
*/

#ifndef INVENTORY_INPUT_H_
    #define INVENTORY_INPUT_H_

    #include "battle-input.h"
    #include "run-file.h"
    #include "text-entry.h"

    #define SAVE_LIST_MAX 64

enum inventory_mode {
    INVENTORY_MODE_VIEW,
    INVENTORY_MODE_SAVE_NAME,
    INVENTORY_MODE_LOAD_LIST,
    INVENTORY_MODE_LOAD_CONFIRM,
    INVENTORY_MODE_END_CONFIRM,
    INVENTORY_MODE_COUNT
};

/* File work asked by the tab, done by the app (src/ui/app.c). */
enum inventory_request {
    REQUEST_NONE,
    REQUEST_SAVE,
    REQUEST_LIST,
    REQUEST_LOAD,
    REQUEST_END_RUN
};

struct inventory_ui {
    enum inventory_mode mode;
    enum inventory_request request;
    char request_name[SAVE_NAME_SIZE];
    char saves[SAVE_LIST_MAX][SAVE_NAME_SIZE];
    size_t save_count;
    size_t save_cursor;
    struct text_entry entry;
    char status[MOVE_MESSAGE_SIZE];
};

void inventory_ui_init(struct inventory_ui *ui);
/* Handles one key of the Inventory tab; may leave a request to carry out. */
void inventory_ui_key(struct inventory_ui *ui, struct run *run, int key);

#endif /* !INVENTORY_INPUT_H_ */
