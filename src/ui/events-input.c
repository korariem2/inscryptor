/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Events tab input: pick an event, then its cards and choices
*/

#include <string.h>
#include "events-input.h"

void events_ui_init(struct events_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void events_ui_key(struct events_ui *ui, const struct events_context *ctx,
    int key)
{
    (void)ui;
    (void)ctx;
    (void)key;
}
