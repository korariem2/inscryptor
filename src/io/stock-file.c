/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading and saving the stock (saves/stock.json)
*/

#include "stock-file.h"

int stock_file_load(const char *path, const struct card_db *db,
    struct stock *stock, char *err, size_t err_size)
{
    (void)path;
    (void)db;
    (void)err;
    (void)err_size;
    stock_init(stock);
    return -1;
}

int stock_file_save(const char *path, const struct stock *stock, char *err,
    size_t err_size)
{
    (void)path;
    (void)stock;
    (void)err;
    (void)err_size;
    return -1;
}
