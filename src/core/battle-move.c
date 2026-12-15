/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: move results, warnings and small helpers
*/

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "battle-rules.h"

struct move_result move_done(void)
{
    struct move_result result = {MOVE_DONE, ""};

    return result;
}

struct move_result move_error(const char *fmt, ...)
{
    struct move_result result = {MOVE_ERROR, ""};
    va_list args;

    va_start(args, fmt);
    vsnprintf(result.message, MOVE_MESSAGE_SIZE, fmt, args);
    va_end(args);
    return result;
}

struct move_result move_result_make(enum move_status status,
    const char *fmt, ...)
{
    struct move_result result = {status, ""};
    va_list args;

    va_start(args, fmt);
    vsnprintf(result.message, MOVE_MESSAGE_SIZE, fmt, args);
    va_end(args);
    return result;
}

int move_begin(struct battle *b, struct move_result *result)
{
    b->suffix = "";
    *result = move_done();
    if (b->phase != PHASE_OVER)
        return 1;
    *result = move_error("The battle is over.");
    return 0;
}

int rule_broken(struct battle *b, int force, struct move_result *result,
    const char *fmt, ...)
{
    va_list args;

    if (!b->warnings_on)
        return 0;
    if (force) {
        b->suffix = " [override]";
        return 0;
    }
    result->status = MOVE_WARNING;
    va_start(args, fmt);
    vsnprintf(result->message, MOVE_MESSAGE_SIZE, fmt, args);
    va_end(args);
    return 1;
}

void battle_note(struct battle *b, const char *fmt, ...)
{
    char line[LOG_LINE_SIZE];
    va_list args;

    va_start(args, fmt);
    vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    battle_log_add(&b->log, "%s%s", line, b->suffix);
}

const char *side_name(int side)
{
    return side == PLAYER_SIDE ? "player" : "host";
}

int lane_ok(int lane)
{
    return lane >= 0 && lane < LANE_COUNT;
}

void unit_set(struct unit *unit, const struct card *card, int turn)
{
    unit->present = 1;
    unit->card = *card;
    unit->health = card->health;
    unit->placed_turn = turn;
}

const struct card *battle_squirrel(const struct battle *b)
{
    return card_db_find(b->db, SQUIRREL_ID);
}
