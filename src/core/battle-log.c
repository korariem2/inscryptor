/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle log: one line per resolved action
*/

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "battle-log.h"

void battle_log_clear(struct battle_log *log)
{
    log->count = 0;
}

void battle_log_add(struct battle_log *log, const char *fmt, ...)
{
    va_list args;

    if (log->count == LOG_MAX_LINES) {
        memmove(log->lines[0], log->lines[1],
            (LOG_MAX_LINES - 1) * LOG_LINE_SIZE);
        log->count--;
    }
    va_start(args, fmt);
    vsnprintf(log->lines[log->count], LOG_LINE_SIZE, fmt, args);
    va_end(args);
    log->count++;
}
