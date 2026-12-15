/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** availability: stock quantity minus copies in use
*/

#include <stdio.h>
#include <string.h>
#include "stock.h"

/* 1 if the stock holds at least one entry of this kind (caps apply). */
static int has_kind(const struct stock *stock, enum stock_kind kind)
{
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == kind)
            return 1;
    }
    return 0;
}

/* Quantity minus in use, never below 0 (a save may use more). */
static int left_over(int quantity, int in_use)
{
    return quantity > in_use ? quantity - in_use : 0;
}

static int count_units(const struct unit *units, const char *card_id)
{
    int count = 0;

    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (units[lane].present && strcmp(units[lane].card.id, card_id) == 0)
            count++;
    }
    return count;
}

int stock_card_in_use(const struct run *run, const struct battle *b,
    const char *card_id)
{
    int count = 0;

    for (size_t i = 0; i < run->deck_count; i++) {
        if (strcmp(run->deck[i].id, card_id) == 0)
            count++;
    }
    if (b == NULL)
        return count;
    count += count_units(b->host_row, card_id);
    count += count_units(b->host_queue, card_id);
    if (strcmp(card_id, SQUIRREL_ID) == 0)
        count += SIDE_DECK_SIZE + b->bottle_squirrels;
    return count;
}

int stock_card_available(const struct stock *stock, const struct run *run,
    const struct battle *b, const char *card_id)
{
    if (!has_kind(stock, STOCK_CARD))
        return STOCK_UNCAPPED;
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == STOCK_CARD
            && strcmp(stock->entries[i].card_id, card_id) == 0)
            return left_over(stock->entries[i].quantity,
                stock_card_in_use(run, b, card_id));
    }
    return 0;
}

int stock_item_in_use(const struct run *run, enum item item)
{
    int count = 0;

    for (size_t i = 0; i < run->item_count; i++) {
        if (run->items[i] == item)
            count++;
    }
    return count;
}

int stock_item_available(const struct stock *stock, const struct run *run,
    enum item item)
{
    if (!has_kind(stock, STOCK_ITEM))
        return STOCK_UNCAPPED;
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == STOCK_ITEM
            && stock->entries[i].item == item)
            return left_over(stock->entries[i].quantity,
                stock_item_in_use(run, item));
    }
    return 0;
}

int stock_entry_in_use(const struct stock *stock, const struct run *run,
    const struct battle *b, size_t index)
{
    const struct stock_entry *entry = &stock->entries[index];

    if (entry->kind == STOCK_CARD)
        return stock_card_in_use(run, b, entry->card_id);
    if (entry->kind == STOCK_ITEM)
        return stock_item_in_use(run, entry->item);
    return 0;
}

/* Copies of the card the stock holds (0 without an entry). */
static int card_quantity(const struct stock *stock, const char *card_id)
{
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == STOCK_CARD
            && strcmp(stock->entries[i].card_id, card_id) == 0)
            return stock->entries[i].quantity;
    }
    return 0;
}

static int item_quantity(const struct stock *stock, enum item item)
{
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == STOCK_ITEM
            && stock->entries[i].item == item)
            return stock->entries[i].quantity;
    }
    return 0;
}

int stock_overused(const struct stock *stock, const struct run *run,
    char *name, size_t size)
{
    const struct card *card;

    for (size_t i = 0; has_kind(stock, STOCK_CARD) && i < run->deck_count;
        i++) {
        card = &run->deck[i];
        if (stock_card_in_use(run, NULL, card->id)
            > card_quantity(stock, card->id)) {
            snprintf(name, size, "%s", card->name);
            return 1;
        }
    }
    for (size_t i = 0; has_kind(stock, STOCK_ITEM) && i < run->item_count;
        i++) {
        if (stock_item_in_use(run, run->items[i])
            > item_quantity(stock, run->items[i])) {
            snprintf(name, size, "%s", item_name(run->items[i]));
            return 1;
        }
    }
    return 0;
}
