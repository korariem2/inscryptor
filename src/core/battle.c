/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** battle engine (stub)
*/

#include "battle.h"

static struct move_result not_done(void)
{
    struct move_result result = {MOVE_ERROR, "not implemented"};

    return result;
}

int battle_start(struct battle *b, const struct card_db *db,
    const struct battle_setup *setup)
{
    (void)b;
    (void)db;
    (void)setup;
    return -1;
}

struct move_result battle_host_place(struct battle *b, const char *card_id,
    int lane, int to_queue, int force)
{
    (void)b;
    (void)card_id;
    (void)lane;
    (void)to_queue;
    (void)force;
    return not_done();
}

struct move_result battle_host_end_turn(struct battle *b)
{
    (void)b;
    return not_done();
}

struct move_result battle_draw(struct battle *b, enum deck_choice deck,
    int force)
{
    (void)b;
    (void)deck;
    (void)force;
    return not_done();
}

struct move_result battle_play(struct battle *b, size_t hand_index,
    int lane, unsigned int sacrifices, int force)
{
    (void)b;
    (void)hand_index;
    (void)lane;
    (void)sacrifices;
    (void)force;
    return not_done();
}

struct move_result battle_use_item(struct battle *b, enum item item,
    int lane, int force)
{
    (void)b;
    (void)item;
    (void)lane;
    (void)force;
    return not_done();
}

struct move_result battle_ring_bell(struct battle *b, int force)
{
    (void)b;
    (void)force;
    return not_done();
}

int battle_is_playable(const struct card *card)
{
    (void)card;
    return 0;
}
