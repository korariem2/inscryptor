/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Stock tab input: categories, entries, quantities
*/

#ifndef STOCK_INPUT_H_
    #define STOCK_INPUT_H_

    #include "battle-input.h"
    #include "stock.h"
    #include "text-entry.h"

    #define STOCK_QUANTITY_DIGITS 3

enum stock_mode {
    STOCK_MODE_LIST,
    STOCK_MODE_CATEGORY_NAME,
    STOCK_MODE_RENAME,
    STOCK_MODE_KIND,
    STOCK_MODE_CARD,
    STOCK_MODE_ITEM,
    STOCK_MODE_OTHER_NAME,
    STOCK_MODE_QUANTITY,
    STOCK_MODE_REMOVE,
    STOCK_MODE_COUNT
};

/* What the tab works on; battle_in_progress refuses every change. */
struct stock_context {
    struct stock *stock;
    const struct run *run;
    const struct card_db *db;
    int battle_in_progress;
};

struct stock_ui {
    enum stock_mode mode;
    size_t cursor;
    size_t catalog_cursor;
    size_t category;
    enum stock_kind kind;
    size_t card_index;
    enum item item;
    char other_name[STOCK_NAME_SIZE];
    struct text_entry entry;
    int changed;
    char status[MOVE_MESSAGE_SIZE];
};

void stock_ui_init(struct stock_ui *ui);
/* Handles one key; sets changed when the stock was modified (to save). */
void stock_ui_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key);

#endif /* !STOCK_INPUT_H_ */
