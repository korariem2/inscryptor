/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Stock tab input: prompts for names, kinds, cards and quantities
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stock-input.h"

static void start_quantity(struct stock_ui *ui, enum stock_kind kind)
{
    ui->kind = kind;
    ui->mode = STOCK_MODE_QUANTITY;
    text_entry_start(&ui->entry, "1", STOCK_QUANTITY_DIGITS, 1);
    snprintf(ui->status, sizeof(ui->status), "Quantity (0-%d), Enter.",
        STOCK_QUANTITY_MAX);
}

static void kind_key(struct stock_ui *ui, int key)
{
    if (key == 'c') {
        ui->mode = STOCK_MODE_CARD;
        snprintf(ui->status, sizeof(ui->status), "Pick a card, Enter.");
    }
    if (key == 'i') {
        ui->mode = STOCK_MODE_ITEM;
        snprintf(ui->status, sizeof(ui->status), "1 Pliers, 2 Hourglass, "
            "3 Squirrel Bottle, 4 Scissors.");
    }
    if (key == 'o') {
        text_entry_start(&ui->entry, "", STOCK_NAME_SIZE - 1, 0);
        ui->mode = STOCK_MODE_OTHER_NAME;
        snprintf(ui->status, sizeof(ui->status), "Type its name (Mat, "
            "Bell...), Enter.");
    }
}

static void card_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    if (key == UI_KEY_UP && ui->catalog_cursor > 0)
        ui->catalog_cursor--;
    if (key == UI_KEY_DOWN && ui->catalog_cursor + 1 < ctx->db->count)
        ui->catalog_cursor++;
    if (key != UI_KEY_ENTER || ctx->db->count == 0)
        return;
    ui->card_index = ui->catalog_cursor;
    start_quantity(ui, STOCK_CARD);
}

static void add_entry(struct stock_ui *ui, const struct stock_context *ctx,
    int quantity)
{
    struct stock *stock = ctx->stock;

    if (ui->kind == STOCK_CARD)
        stock_ui_show(ui, stock_add_card(stock, ui->category,
            &ctx->db->cards[ui->card_index], quantity));
    if (ui->kind == STOCK_ITEM)
        stock_ui_show(ui, stock_add_item(stock, ui->category, ui->item,
            quantity));
    if (ui->kind == STOCK_OTHER)
        stock_ui_show(ui, stock_add_other(stock, ui->category,
            ui->other_name, quantity));
}

/* Name and quantity prompts: their text is used once Enter is pressed. */
static void text_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    const char *text = ui->entry.text;

    if (text_entry_key(&ui->entry, key) != ENTRY_DONE)
        return;
    if (ui->mode == STOCK_MODE_CATEGORY_NAME)
        stock_ui_show(ui, stock_add_category(ctx->stock, text));
    else if (ui->mode == STOCK_MODE_RENAME)
        stock_ui_show(ui, stock_rename_category(ctx->stock, ui->category,
            text));
    else if (ui->mode == STOCK_MODE_OTHER_NAME) {
        strncpy(ui->other_name, text, sizeof(ui->other_name) - 1);
        ui->other_name[sizeof(ui->other_name) - 1] = '\0';
        start_quantity(ui, STOCK_OTHER);
    } else if (text[0] == '\0')
        stock_ui_to_list(ui, "No quantity typed: nothing added.");
    else
        add_entry(ui, ctx, atoi(text));
}

static void remove_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    struct stock_row row;

    if (key != 'y' || !stock_ui_row(ui, ctx->stock, &row)) {
        stock_ui_to_list(ui, "Nothing removed.");
        return;
    }
    if (row.is_category)
        stock_ui_show(ui, stock_remove_category(ctx->stock, row.index));
    else
        stock_ui_show(ui, stock_remove_entry(ctx->stock, row.index,
            stock_entry_in_use(ctx->stock, ctx->run, NULL, row.index)));
    if (ui->cursor > 0
        && ui->cursor >= ctx->stock->category_count + ctx->stock->entry_count)
        ui->cursor--;
}

void stock_ui_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    if (key == UI_KEY_ESC && ui->mode != STOCK_MODE_LIST) {
        stock_ui_to_list(ui, "Cancelled.");
        return;
    }
    if (ui->mode == STOCK_MODE_LIST)
        stock_list_key(ui, ctx, key);
    else if (ui->mode == STOCK_MODE_KIND)
        kind_key(ui, key);
    else if (ui->mode == STOCK_MODE_CARD)
        card_key(ui, ctx, key);
    else if (ui->mode == STOCK_MODE_ITEM && key >= '1' && key <= '4') {
        ui->item = (enum item)(key - '0');
        start_quantity(ui, STOCK_ITEM);
    } else if (ui->mode == STOCK_MODE_REMOVE)
        remove_key(ui, ctx, key);
    else if (ui->mode != STOCK_MODE_ITEM)
        text_key(ui, ctx, key);
}
