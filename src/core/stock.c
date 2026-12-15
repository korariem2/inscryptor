/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the host's stock: categories
*/

#include <string.h>
#include "card-check.h"
#include "stock.h"

void stock_init(struct stock *stock)
{
    memset(stock, 0, sizeof(*stock));
}

int stock_find_category(const struct stock *stock, const char *name)
{
    for (size_t i = 0; i < stock->category_count; i++) {
        if (strcmp(stock->categories[i], name) == 0)
            return (int)i;
    }
    return -1;
}

int stock_name_check(const char *name, struct move_result *result)
{
    if (name[0] == '\0' || strlen(name) >= STOCK_NAME_SIZE)
        *result = move_result_make(MOVE_ERROR, "A name has 1 to %d "
            "characters.", STOCK_NAME_SIZE - 1);
    else if (!text_is_printable(name))
        *result = move_result_make(MOVE_ERROR, "A name has printable "
            "characters only.");
    else
        return 1;
    return 0;
}

struct move_result stock_add_category(struct stock *stock, const char *name)
{
    struct move_result result;

    if (!stock_name_check(name, &result))
        return result;
    if (stock->category_count >= STOCK_CATEGORY_MAX)
        return move_result_make(MOVE_ERROR, "The stock has at most %d "
            "categories.", STOCK_CATEGORY_MAX);
    if (stock_find_category(stock, name) >= 0)
        return move_result_make(MOVE_ERROR, "Category \"%s\" already "
            "exists.", name);
    strcpy(stock->categories[stock->category_count], name);
    stock->category_count++;
    return move_result_make(MOVE_DONE, "Category \"%s\" added.", name);
}

struct move_result stock_rename_category(struct stock *stock, size_t index,
    const char *name)
{
    struct move_result result;
    int other = stock_find_category(stock, name);
    char *old;

    if (index >= stock->category_count)
        return move_result_make(MOVE_ERROR, "No category there.");
    if (!stock_name_check(name, &result))
        return result;
    if (other >= 0 && (size_t)other != index)
        return move_result_make(MOVE_ERROR, "Category \"%s\" already "
            "exists.", name);
    old = stock->categories[index];
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (strcmp(stock->entries[i].category, old) == 0)
            strcpy(stock->entries[i].category, name);
    }
    strcpy(old, name);
    return move_result_make(MOVE_DONE, "Category renamed to \"%s\".", name);
}

struct move_result stock_remove_category(struct stock *stock, size_t index)
{
    char name[STOCK_NAME_SIZE];

    if (index >= stock->category_count)
        return move_result_make(MOVE_ERROR, "No category there.");
    strcpy(name, stock->categories[index]);
    for (size_t i = 0; i < stock->entry_count; i++) {
        if (strcmp(stock->entries[i].category, name) == 0)
            return move_result_make(MOVE_ERROR, "Category \"%s\" is not "
                "empty: remove its entries first.", name);
    }
    for (size_t i = index; i + 1 < stock->category_count; i++)
        strcpy(stock->categories[i], stock->categories[i + 1]);
    stock->category_count--;
    return move_result_make(MOVE_DONE, "Category \"%s\" removed.", name);
}

size_t stock_list_rows(const struct stock *stock, struct stock_row *rows,
    size_t max)
{
    size_t count = 0;

    for (size_t c = 0; c < stock->category_count && count < max; c++) {
        rows[count] = (struct stock_row){1, c};
        count++;
        for (size_t e = 0; e < stock->entry_count && count < max; e++) {
            if (strcmp(stock->entries[e].category,
                stock->categories[c]) != 0)
                continue;
            rows[count] = (struct stock_row){0, e};
            count++;
        }
    }
    return count;
}
