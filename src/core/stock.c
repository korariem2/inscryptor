/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the host's stock: categories and entries
*/

#include <string.h>
#include "stock.h"

static struct move_result not_done(void)
{
    struct move_result result = {MOVE_ERROR, "Not implemented."};

    return result;
}

void stock_init(struct stock *stock)
{
    memset(stock, 0, sizeof(*stock));
}

struct move_result stock_add_category(struct stock *stock, const char *name)
{
    (void)stock;
    (void)name;
    return not_done();
}

struct move_result stock_rename_category(struct stock *stock, size_t index,
    const char *name)
{
    (void)stock;
    (void)index;
    (void)name;
    return not_done();
}

struct move_result stock_remove_category(struct stock *stock, size_t index)
{
    (void)stock;
    (void)index;
    return not_done();
}

struct move_result stock_add_card(struct stock *stock, size_t category,
    const struct card *base, int quantity)
{
    (void)stock;
    (void)category;
    (void)base;
    (void)quantity;
    return not_done();
}

struct move_result stock_add_item(struct stock *stock, size_t category,
    enum item item, int quantity)
{
    (void)stock;
    (void)category;
    (void)item;
    (void)quantity;
    return not_done();
}

struct move_result stock_add_other(struct stock *stock, size_t category,
    const char *name, int quantity)
{
    (void)stock;
    (void)category;
    (void)name;
    (void)quantity;
    return not_done();
}

struct move_result stock_remove_entry(struct stock *stock, size_t index,
    int in_use)
{
    (void)stock;
    (void)index;
    (void)in_use;
    return not_done();
}

struct move_result stock_set_quantity(struct stock *stock, size_t index,
    int quantity, int in_use)
{
    (void)stock;
    (void)index;
    (void)quantity;
    (void)in_use;
    return not_done();
}

size_t stock_list_rows(const struct stock *stock, struct stock_row *rows,
    size_t max)
{
    (void)stock;
    (void)rows;
    (void)max;
    return 0;
}
