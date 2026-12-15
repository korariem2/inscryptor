/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the host's stock: categories, entries, availability
*/

#ifndef STOCK_H_
    #define STOCK_H_

    #include <stddef.h>
    #include "run.h"

    #define STOCK_ENTRY_MAX 128
    #define STOCK_CATEGORY_MAX 16
    #define STOCK_NAME_SIZE 32
    #define STOCK_QUANTITY_MAX 999
    #define STOCK_ROW_MAX (STOCK_ENTRY_MAX + STOCK_CATEGORY_MAX)
    #define STOCK_UNCAPPED (-1)

enum stock_kind {
    STOCK_CARD,
    STOCK_ITEM,
    STOCK_OTHER
};

/* A card (card_id), an item, or free text (name only). */
struct stock_entry {
    char category[STOCK_NAME_SIZE];
    char name[STOCK_NAME_SIZE];
    enum stock_kind kind;
    char card_id[CARD_ID_SIZE];
    enum item item;
    int quantity;
};

struct stock {
    char categories[STOCK_CATEGORY_MAX][STOCK_NAME_SIZE];
    size_t category_count;
    struct stock_entry entries[STOCK_ENTRY_MAX];
    size_t entry_count;
};

/* One line of the Stock tab: a category, or an entry under it. */
struct stock_row {
    int is_category;
    size_t index;
};

void stock_init(struct stock *stock);
/* Index of the category with this name, or -1. */
int stock_find_category(const struct stock *stock, const char *name);
/* 1 if name has 1-31 printable characters, else 0 with result set. */
int stock_name_check(const char *name, struct move_result *result);

/*
** Edits (src/core/stock.c, src/core/stock-entry.c). Each returns
** MOVE_DONE with a message for the host, or MOVE_ERROR with the reason
** (nothing changed). Names are 1-31 printable characters; a card, an
** item or an "other" name appears once.
*/
struct move_result stock_add_category(struct stock *stock, const char *name);
struct move_result stock_rename_category(struct stock *stock, size_t index,
    const char *name);
/* Only an empty category can be removed. */
struct move_result stock_remove_category(struct stock *stock, size_t index);
struct move_result stock_add_card(struct stock *stock, size_t category,
    const struct card *base, int quantity);
struct move_result stock_add_item(struct stock *stock, size_t category,
    enum item item, int quantity);
struct move_result stock_add_other(struct stock *stock, size_t category,
    const char *name, int quantity);
/* in_use: copies in use now; an entry in use cannot be removed. */
struct move_result stock_remove_entry(struct stock *stock, size_t index,
    int in_use);
/* The quantity cannot go below in_use, nor outside 0-999. */
struct move_result stock_set_quantity(struct stock *stock, size_t index,
    int quantity, int in_use);
/* Categories, each followed by its entries, into rows. Returns the count. */
size_t stock_list_rows(const struct stock *stock, struct stock_row *rows,
    size_t max);

/*
** Availability (src/core/availability.c). b is the battle in progress,
** or NULL between battles. Available = quantity - in use, or
** STOCK_UNCAPPED while the stock has no entry of that kind (card / item).
** It never goes below 0, even when more copies are in use.
*/
int stock_card_in_use(const struct run *run, const struct battle *b,
    const char *card_id);
int stock_card_available(const struct stock *stock, const struct run *run,
    const struct battle *b, const char *card_id);
int stock_item_in_use(const struct run *run, enum item item);
int stock_item_available(const struct stock *stock, const struct run *run,
    enum item item);
/*
** 1 if the run uses more copies of a card or item than the stock holds
** (its name goes to name), else 0. Between battles.
*/
int stock_overused(const struct stock *stock, const struct run *run,
    char *name, size_t size);
/* In use for one entry (0 for "other" entries). */
int stock_entry_in_use(const struct stock *stock, const struct run *run,
    const struct battle *b, size_t index);

#endif /* !STOCK_H_ */
