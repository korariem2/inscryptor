/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the host's stock: entries and quantities
*/

#include <stdio.h>
#include <string.h>
#include "stock.h"

static int same_entry(const struct stock_entry *a, const struct stock_entry *b)
{
    if (a->kind != b->kind)
        return 0;
    if (a->kind == STOCK_CARD)
        return strcmp(a->card_id, b->card_id) == 0;
    if (a->kind == STOCK_ITEM)
        return a->item == b->item;
    return strcmp(a->name, b->name) == 0;
}

static int quantity_ok(int quantity, struct move_result *result)
{
    if (quantity >= 0 && quantity <= STOCK_QUANTITY_MAX)
        return 1;
    *result = move_result_make(MOVE_ERROR, "A quantity is between 0 and "
        "%d.", STOCK_QUANTITY_MAX);
    return 0;
}

static int has_kind(const struct stock *stock, enum stock_kind kind)
{
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (stock->entries[i].kind == kind)
            return 1;
    }
    return 0;
}

/* The done message; the first card or item entry turns the caps on. */
static struct move_result added(const struct stock_entry *entry,
    int caps_on)
{
    static const char *const CAPPED[] = {"Cards", "Items", ""};

    if (entry->kind == STOCK_OTHER || !caps_on)
        return move_result_make(MOVE_DONE, "%s x%d added to %s.",
            entry->name, entry->quantity, entry->category);
    return move_result_make(MOVE_DONE, "%s x%d added. %s are now capped: "
        "one without an entry has 0 available.", entry->name,
        entry->quantity, CAPPED[entry->kind]);
}

/* Checks then appends entry (category, quantity and kind data filled). */
static struct move_result add_entry(struct stock *stock, size_t category,
    struct stock_entry *entry)
{
    struct move_result result;
    int caps_on;

    if (category >= stock->category_count)
        return move_result_make(MOVE_ERROR, "No category there.");
    if (!quantity_ok(entry->quantity, &result))
        return result;
    if (stock->entry_count >= STOCK_ENTRY_MAX)
        return move_result_make(MOVE_ERROR, "The stock has at most %d "
            "entries.", STOCK_ENTRY_MAX);
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (same_entry(&stock->entries[i], entry))
            return move_result_make(MOVE_ERROR, "%s is already in the "
                "stock.", entry->name);
    }
    caps_on = !has_kind(stock, entry->kind);
    strcpy(entry->category, stock->categories[category]);
    stock->entries[stock->entry_count] = *entry;
    stock->entry_count++;
    return added(entry, caps_on);
}

struct move_result stock_add_card(struct stock *stock, size_t category,
    const struct card *base, int quantity)
{
    struct stock_entry entry;

    memset(&entry, 0, sizeof(entry));
    entry.kind = STOCK_CARD;
    snprintf(entry.name, sizeof(entry.name), "%s", base->name);
    snprintf(entry.card_id, sizeof(entry.card_id), "%s", base->id);
    entry.quantity = quantity;
    return add_entry(stock, category, &entry);
}

struct move_result stock_add_item(struct stock *stock, size_t category,
    enum item item, int quantity)
{
    struct stock_entry entry;

    if (item_name(item) == NULL)
        return move_result_make(MOVE_ERROR, "Unknown item.");
    memset(&entry, 0, sizeof(entry));
    entry.kind = STOCK_ITEM;
    snprintf(entry.name, sizeof(entry.name), "%s", item_name(item));
    entry.item = item;
    entry.quantity = quantity;
    return add_entry(stock, category, &entry);
}

struct move_result stock_add_other(struct stock *stock, size_t category,
    const char *name, int quantity)
{
    struct stock_entry entry;
    struct move_result result;

    if (!stock_name_check(name, &result))
        return result;
    memset(&entry, 0, sizeof(entry));
    entry.kind = STOCK_OTHER;
    strcpy(entry.name, name);
    entry.quantity = quantity;
    return add_entry(stock, category, &entry);
}

struct move_result stock_remove_entry(struct stock *stock, size_t index,
    int in_use)
{
    char name[STOCK_NAME_SIZE];

    if (index >= stock->entry_count)
        return move_result_make(MOVE_ERROR, "No entry there.");
    strcpy(name, stock->entries[index].name);
    if (in_use > 0)
        return move_result_make(MOVE_ERROR, "%s: %d in use, it cannot be "
            "removed.", name, in_use);
    for (size_t i = index; i + 1 < stock->entry_count; i++)
        stock->entries[i] = stock->entries[i + 1];
    stock->entry_count--;
    return move_result_make(MOVE_DONE, "%s removed from the stock.", name);
}

struct move_result stock_set_quantity(struct stock *stock, size_t index,
    int quantity, int in_use)
{
    struct stock_entry *entry;
    struct move_result result;

    if (index >= stock->entry_count)
        return move_result_make(MOVE_ERROR, "No entry there.");
    entry = &stock->entries[index];
    if (!quantity_ok(quantity, &result))
        return result;
    if (quantity < in_use)
        return move_result_make(MOVE_ERROR, "%s: %d in use, the quantity "
            "cannot go below %d.", entry->name, in_use, in_use);
    entry->quantity = quantity;
    return move_result_make(MOVE_DONE, "%s: quantity %d.", entry->name,
        quantity);
}
