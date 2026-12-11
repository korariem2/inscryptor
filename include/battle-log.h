/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle log: one line per resolved action
*/

#ifndef BATTLE_LOG_H_
    #define BATTLE_LOG_H_

    #include <stddef.h>

    #define LOG_LINE_SIZE 128
    #define LOG_MAX_LINES 512

struct battle_log {
    char lines[LOG_MAX_LINES][LOG_LINE_SIZE];
    size_t count;
};

void battle_log_clear(struct battle_log *log);
/* Adds a formatted line; when full, the oldest line is dropped. */
void battle_log_add(struct battle_log *log, const char *fmt, ...)
    __attribute__((format(printf, 2, 3)));

#endif /* !BATTLE_LOG_H_ */
