/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** loading and saving the stock (saves/stock.json)
*/

#ifndef STOCK_FILE_H_
    #define STOCK_FILE_H_

    #include <stddef.h>
    #include "stock.h"

    #define STOCK_FILE "stock.json"
    #define STOCK_VERSION 1

/*
** Reads the stock. A missing file gives an empty stock (returns 0).
** Returns -1 with a message naming the file if it cannot be used; db
** gives the cards (ids must exist).
*/
int stock_file_load(const char *path, const struct card_db *db,
    struct stock *stock, char *err, size_t err_size);
/* Writes the stock (through a temporary file). 0, or -1 with a message. */
int stock_file_save(const char *path, const struct stock *stock, char *err,
    size_t err_size);

#endif /* !STOCK_FILE_H_ */
