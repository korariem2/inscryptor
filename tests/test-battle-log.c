/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the battle log
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-log.h"

static struct battle_log log;

Test(battle_log, keeps_lines_in_order)
{
    battle_log_clear(&log);
    battle_log_add(&log, "Lane %d %s died.", 2, "Cat");
    battle_log_add(&log, "second");
    cr_assert_eq(log.count, 2);
    cr_assert_str_eq(log.lines[0], "Lane 2 Cat died.");
    cr_assert_str_eq(log.lines[1], "second");
}

Test(battle_log, drops_the_oldest_line_when_full)
{
    battle_log_clear(&log);
    for (int i = 0; i <= LOG_MAX_LINES; i++)
        battle_log_add(&log, "line %d", i);
    cr_assert_eq(log.count, LOG_MAX_LINES);
    cr_assert_str_eq(log.lines[0], "line 1");
    cr_assert_str_eq(log.lines[LOG_MAX_LINES - 1], "line 512");
}

Test(battle_log, long_lines_are_cut_safely)
{
    char big[LOG_LINE_SIZE * 2];

    memset(big, 'x', sizeof(big) - 1);
    big[sizeof(big) - 1] = '\0';
    battle_log_clear(&log);
    battle_log_add(&log, "%s", big);
    cr_assert_eq(strlen(log.lines[0]), LOG_LINE_SIZE - 1);
}
