/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for playing cards: costs and sacrifices
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

/* Player turn 1, drawn, hand = {id} only. */
static void ready(struct battle *b, const char *id)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat", "stoat"};

    start_battle(b, ids, 4, 1);
    cr_assert_eq(battle_draw(b, DECK_SIDE, 0).status, MOVE_DONE);
    b->hand[0] = test_card(id);
    b->hand_count = 1;
}

Test(play, free_card_needs_no_sacrifice)
{
    struct battle b;

    ready(&b, "squirrel");
    cr_assert_eq(battle_play(&b, 0, 2, 0, 0).status, MOVE_DONE);
    cr_assert_str_eq(b.player_row[2].card.id, "squirrel");
    cr_assert_eq(b.player_row[2].health, 1);
    cr_assert_eq(b.player_row[2].placed_turn, 1);
    cr_assert_eq(b.hand_count, 0);
    cr_assert(log_has(&b, "Player played Squirrel in lane 3."));
}

Test(play, one_blood_from_one_sacrifice_in_the_same_lane)
{
    struct battle b;

    ready(&b, "stoat");
    put_player(&b, "squirrel", 0);
    cr_assert_eq(battle_play(&b, 0, 0, 1u << 0, 0).status, MOVE_DONE);
    cr_assert_str_eq(b.player_row[0].card.id, "stoat");
    cr_assert_eq(b.bones, 1);
    cr_assert(log_has(&b, "Player sacrificed Lane 1 Squirrel (player)."));
    cr_assert(log_has(&b, "Lane 1 Squirrel (player) died. Bones: 1"));
    cr_assert(log_has(&b, "Player played Stoat in lane 1."));
}

Test(play, not_enough_blood_warns)
{
    struct battle b;
    struct move_result result;

    ready(&b, "wolf");
    put_player(&b, "squirrel", 0);
    result = battle_play(&b, 0, 0, 1u << 0, 0);
    cr_assert_eq(result.status, MOVE_WARNING);
    cr_assert_not_null(strstr(result.message, "blood"));
    cr_assert_str_eq(b.player_row[0].card.id, "squirrel");
    cr_assert_eq(b.hand_count, 1);
}

Test(play, worthy_sacrifice_is_three_blood)
{
    struct battle b;

    ready(&b, "grizzly");
    put_player(&b, "black_goat", 1);
    cr_assert_eq(battle_play(&b, 0, 1, 1u << 1, 0).status, MOVE_DONE);
    cr_assert_str_eq(b.player_row[1].card.id, "grizzly");
}

Test(play, more_sacrifices_than_needed_warns)
{
    struct battle b;

    ready(&b, "stoat");
    put_player(&b, "squirrel", 0);
    put_player(&b, "squirrel", 1);
    cr_assert_eq(battle_play(&b, 0, 0, 3u, 0).status, MOVE_WARNING);
    cr_assert(b.player_row[1].present);
    ready(&b, "squirrel");
    put_player(&b, "squirrel", 0);
    cr_assert_eq(battle_play(&b, 0, 1, 1u << 0, 0).status, MOVE_WARNING);
}

Test(play, many_lives_survives_and_keeps_its_lane)
{
    struct battle b;

    ready(&b, "stoat");
    put_player(&b, "cat", 2);
    cr_assert_eq(battle_play(&b, 0, 2, 1u << 2, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 0, 0, 1u << 2, 0).status, MOVE_DONE);
    cr_assert_str_eq(b.player_row[2].card.id, "cat");
    cr_assert_eq(b.bones, 0);
    cr_assert(log_has(&b, "Lane 3 Cat (player) survives the sacrifice (Many Lives)."));
}

Test(play, sacrificing_an_empty_lane_is_an_error)
{
    struct battle b;

    ready(&b, "stoat");
    cr_assert_eq(battle_play(&b, 0, 0, 1u << 3, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 0, 0, 1u << 5, 1).status, MOVE_ERROR);
    cr_assert_eq(b.hand_count, 1);
}

Test(play, bones_are_paid)
{
    struct battle b;
    struct move_result result;

    ready(&b, "coyote");
    b.bones = 2;
    result = battle_play(&b, 0, 0, 0, 0);
    cr_assert_eq(result.status, MOVE_WARNING);
    cr_assert_not_null(strstr(result.message, "bones"));
    b.bones = 5;
    cr_assert_eq(battle_play(&b, 0, 0, 0, 0).status, MOVE_DONE);
    cr_assert_eq(b.bones, 1);
}

Test(play, overridden_bone_cost_does_not_go_negative)
{
    struct battle b;

    ready(&b, "coyote");
    b.bones = 1;
    cr_assert_eq(battle_play(&b, 0, 0, 0, 1).status, MOVE_DONE);
    cr_assert_eq(b.bones, 0);
}

Test(play, bone_king_gives_four_bones)
{
    struct battle b;

    ready(&b, "stoat");
    put_player(&b, "bone_hound", 0);
    cr_assert_eq(battle_play(&b, 0, 0, 1u << 0, 0).status, MOVE_DONE);
    cr_assert_eq(b.bones, 4);
    cr_assert(log_has(&b, "Lane 1 Bone Hound (player) died. Bones: 4"));
}
