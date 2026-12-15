/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Stock tab input: the list, its changes and their prompts
*/

#include <stdio.h>
#include <string.h>
#include "stock-input.h"

void stock_ui_init(struct stock_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void stock_ui_to_list(struct stock_ui *ui, const char *status)
{
    ui->mode = STOCK_MODE_LIST;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

void stock_ui_show(struct stock_ui *ui, struct move_result result)
{
    if (result.status == MOVE_DONE)
        ui->changed = 1;
    stock_ui_to_list(ui, result.message);
}

int stock_ui_row(const struct stock_ui *ui, const struct stock *stock,
    struct stock_row *row)
{
    struct stock_row rows[STOCK_ROW_MAX];
    size_t count = stock_list_rows(stock, rows, STOCK_ROW_MAX);

    if (ui->cursor >= count)
        return 0;
    *row = rows[ui->cursor];
    return 1;
}

/* The category of the selected row (an entry's own category), or -1. */
static int row_category(const struct stock_ui *ui, const struct stock *stock)
{
    struct stock_row row;

    if (!stock_ui_row(ui, stock, &row))
        return -1;
    if (row.is_category)
        return (int)row.index;
    return stock_find_category(stock, stock->entries[row.index].category);
}

static void change_quantity(struct stock_ui *ui,
    const struct stock_context *ctx, int delta)
{
    struct stock_row row;
    const struct stock_entry *entry;

    if (!stock_ui_row(ui, ctx->stock, &row) || row.is_category) {
        stock_ui_to_list(ui, "Select an entry to change its quantity.");
        return;
    }
    entry = &ctx->stock->entries[row.index];
    stock_ui_show(ui, stock_set_quantity(ctx->stock, row.index,
        entry->quantity + delta, stock_entry_in_use(ctx->stock, ctx->run,
        NULL, row.index)));
}

static void start_remove(struct stock_ui *ui, const struct stock *stock)
{
    struct stock_row row;

    if (!stock_ui_row(ui, stock, &row))
        return;
    ui->mode = STOCK_MODE_REMOVE;
    snprintf(ui->status, sizeof(ui->status), "Remove %s? y confirms.",
        row.is_category ? stock->categories[row.index]
        : stock->entries[row.index].name);
}

/* The prompt line shows what is typed (src/ui/prompt-view.c). */
static void start_text(struct stock_ui *ui, enum stock_mode mode,
    const char *initial)
{
    text_entry_start(&ui->entry, initial, STOCK_NAME_SIZE - 1, 0);
    ui->mode = mode;
    ui->status[0] = '\0';
}

static void start_change(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    int category = row_category(ui, ctx->stock);

    if (key == 'k')
        start_text(ui, STOCK_MODE_CATEGORY_NAME, "");
    if ((key == 'a' || key == 'r') && category < 0)
        stock_ui_to_list(ui, "Make a category first (k).");
    else if (key == 'a') {
        ui->category = (size_t)category;
        stock_ui_to_list(ui, "New entry: c card, i item, o other.");
        ui->mode = STOCK_MODE_KIND;
    } else if (key == 'r') {
        ui->category = (size_t)category;
        start_text(ui, STOCK_MODE_RENAME, ctx->stock->categories[category]);
    }
}

/* The keys that change the stock (k, a, +, -, x, r). */
static int is_change_key(int key)
{
    return key == 'k' || key == 'a' || key == '+' || key == '-'
        || key == 'x' || key == 'r';
}

void stock_list_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    struct stock_row rows[STOCK_ROW_MAX];
    size_t count = stock_list_rows(ctx->stock, rows, STOCK_ROW_MAX);

    if (key == UI_KEY_UP && ui->cursor > 0)
        ui->cursor--;
    if (key == UI_KEY_DOWN && ui->cursor + 1 < count)
        ui->cursor++;
    if (!is_change_key(key))
        return;
    if (ctx->battle_in_progress) {
        stock_ui_to_list(ui, "The stock changes between battles only: "
            "finish the battle first.");
        return;
    }
    if (key == '+' || key == '-')
        change_quantity(ui, ctx, key == '+' ? 1 : -1);
    else if (key == 'x' && count > 0)
        start_remove(ui, ctx->stock);
    else if (key != 'x')
        start_change(ui, ctx, key);
}
