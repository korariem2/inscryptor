/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle log (stub)
*/

#include "battle-log.h"

void battle_log_clear(struct battle_log *log)
{
    log->count = 0;
}

void battle_log_add(struct battle_log *log, const char *fmt, ...)
{
    (void)log;
    (void)fmt;
}
