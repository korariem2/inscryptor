/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Stock tab input: categories, entries, quantities
*/

#include <string.h>
#include "stock-input.h"

void stock_ui_init(struct stock_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void stock_ui_key(struct stock_ui *ui, const struct stock_context *ctx,
    int key)
{
    (void)ui;
    (void)ctx;
    (void)key;
}
