/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Inventory tab input: teeth, save, load, end run (no file access)
*/

#include <string.h>
#include "inventory-input.h"

void inventory_ui_init(struct inventory_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void inventory_ui_key(struct inventory_ui *ui, struct run *run, int key)
{
    (void)ui;
    (void)run;
    (void)key;
}
