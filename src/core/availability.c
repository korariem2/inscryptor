/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** availability: stock quantity minus copies in use
*/

#include "stock.h"

int stock_card_in_use(const struct run *run, const struct battle *b,
    const char *card_id)
{
    (void)run;
    (void)b;
    (void)card_id;
    return 0;
}

int stock_card_available(const struct stock *stock, const struct run *run,
    const struct battle *b, const char *card_id)
{
    (void)stock;
    (void)run;
    (void)b;
    (void)card_id;
    return STOCK_UNCAPPED;
}

int stock_item_in_use(const struct run *run, enum item item)
{
    (void)run;
    (void)item;
    return 0;
}

int stock_item_available(const struct stock *stock, const struct run *run,
    enum item item)
{
    (void)stock;
    (void)run;
    (void)item;
    return STOCK_UNCAPPED;
}

int stock_entry_in_use(const struct stock *stock, const struct run *run,
    const struct battle *b, size_t index)
{
    (void)stock;
    (void)run;
    (void)b;
    (void)index;
    return 0;
}
