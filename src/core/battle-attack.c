/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine: attacks, sigils, deaths and the scale
*/

#include <string.h>
#include "battle-rules.h"

static struct unit *row_of(struct battle *b, int side)
{
    return side == PLAYER_SIDE ? b->player_row : b->host_row;
}

void unit_die(struct battle *b, int side, int lane)
{
    struct unit *unit = &row_of(b, side)[lane];

    if (side == PLAYER_SIDE) {
        b->bones += (unit->card.sigils & SIGIL_BONE_KING) ? 4 : 1;
        battle_log_add(&b->log, "Lane %d %s (player) died. Bones: %d",
            lane + 1, unit->card.name, b->bones);
    } else
        battle_log_add(&b->log, "Lane %d %s (host) died.", lane + 1,
            unit->card.name);
    memset(unit, 0, sizeof(*unit));
}

void battle_scale_add(struct battle *b, int amount)
{
    b->scale += amount;
    if (b->scale < SCALE_LIMIT && b->scale > -SCALE_LIMIT)
        return;
    b->phase = PHASE_OVER;
    b->winner = b->scale > 0 ? WINNER_PLAYER : WINNER_HOST;
    battle_log_add(&b->log, "The scale tipped to %d: the %s wins!",
        b->scale, b->winner == WINNER_PLAYER ? "player" : "host");
}

static void hit_scale(struct battle *b, int side, int lane)
{
    const struct unit *attacker = &row_of(b, side)[lane];
    int amount = side == PLAYER_SIDE ?
        attacker->card.attack : -attacker->card.attack;

    battle_log_add(&b->log, "Lane %d %s (%s) attacked the %s for %d "
        "damage! Scale: %d", lane + 1, attacker->card.name, side_name(side),
        side_name(!side), attacker->card.attack, b->scale + amount);
    battle_scale_add(b, amount);
}

static void hit_card(struct battle *b, int side, int lane, int target)
{
    const struct unit *attacker = &row_of(b, side)[lane];
    struct unit *defender = &row_of(b, !side)[target];

    battle_log_add(&b->log, "Lane %d %s (%s) attacked Lane %d %s (%s) for "
        "%d damage!", lane + 1, attacker->card.name, side_name(side),
        target + 1, defender->card.name, side_name(!side),
        attacker->card.attack);
    defender->health -= attacker->card.attack;
    if (defender->health <= 0
        || (attacker->card.sigils & SIGIL_TOUCH_OF_DEATH))
        unit_die(b, !side, target);
}

static void strike(struct battle *b, int side, int lane, int target)
{
    const struct unit *attacker = &row_of(b, side)[lane];
    const struct unit *defender = &row_of(b, !side)[target];
    int blocked = defender->present
        && (defender->card.sigils & SIGIL_MIGHTY_LEAP);

    if ((attacker->card.sigils & SIGIL_AIRBORNE) && !blocked)
        hit_scale(b, side, lane);
    else if (defender->present)
        hit_card(b, side, lane, target);
    else
        hit_scale(b, side, lane);
}

void battle_attack(struct battle *b, int side)
{
    const struct unit *attacker;

    for (int lane = 0; lane < LANE_COUNT; lane++) {
        attacker = &row_of(b, side)[lane];
        if (!attacker->present || attacker->card.attack <= 0)
            continue;
        if (!(attacker->card.sigils & SIGIL_BIFURCATED_STRIKE)) {
            strike(b, side, lane, lane);
        } else {
            if (lane_ok(lane - 1))
                strike(b, side, lane, lane - 1);
            if (lane_ok(lane + 1) && b->phase != PHASE_OVER)
                strike(b, side, lane, lane + 1);
        }
        if (b->phase == PHASE_OVER)
            return;
    }
}
