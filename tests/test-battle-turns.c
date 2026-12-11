/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for turns, draws, warnings and errors
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

static const char *const STOATS[] = {"stoat", "stoat", "stoat", "stoat"};

static const char *last_line(const struct battle *b)
{
    return b->log.count == 0 ? "" : b->log.lines[b->log.count - 1];
}

Test(turns, host_setup_then_player_turn_one)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 0);
    cr_assert_eq(battle_host_place(&b, "grizzly", 0, 0, 0).status, MOVE_DONE);
    cr_assert_eq(battle_host_place(&b, "wolf", 1, 1, 0).status, MOVE_DONE);
    cr_assert(b.host_row[0].present);
    cr_assert(b.host_queue[1].present);
    cr_assert(log_has(&b, "Host placed Grizzly in lane 1."));
    cr_assert(log_has(&b, "Host placed Wolf in the queue of lane 2."));
    cr_assert_eq(battle_host_end_turn(&b).status, MOVE_DONE);
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    cr_assert_eq(b.turn, 1);
    cr_assert(log_has(&b, "Host setup done."));
    cr_assert_str_eq(last_line(&b), "Turn 1: the player's turn.");
}

Test(turns, draw_on_turn_one_from_either_deck)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    cr_assert_eq(battle_draw(&b, DECK_MAIN, 0).status, MOVE_DONE);
    cr_assert_eq(b.hand_count, 5);
    cr_assert_eq(b.main_count, 0);
    cr_assert_str_eq(last_line(&b), "Player drew Stoat from the main deck.");
    start_battle(&b, STOATS, 4, 1);
    cr_assert_eq(battle_draw(&b, DECK_SIDE, 0).status, MOVE_DONE);
    cr_assert_eq(b.side_count, SIDE_DECK_SIZE - 2);
    cr_assert_str_eq(b.hand[4].id, "squirrel");
    cr_assert_str_eq(last_line(&b),
        "Player drew Squirrel from the side deck.");
}

Test(turns, second_draw_warns_and_override_is_logged)
{
    struct battle b;
    struct move_result result;

    start_battle(&b, STOATS, 4, 1);
    battle_draw(&b, DECK_SIDE, 0);
    result = battle_draw(&b, DECK_SIDE, 0);
    cr_assert_eq(result.status, MOVE_WARNING);
    cr_assert_neq(result.message[0], '\0');
    cr_assert_eq(b.hand_count, 5);
    cr_assert_eq(battle_draw(&b, DECK_SIDE, 1).status, MOVE_DONE);
    cr_assert_eq(b.hand_count, 6);
    cr_assert_str_eq(last_line(&b),
        "Player drew Squirrel from the side deck. [override]");
}

Test(turns, playing_or_ringing_before_drawing_warns)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    cr_assert_eq(battle_play(&b, 0, 0, 0, 0).status, MOVE_WARNING);
    cr_assert_not(b.player_row[0].present);
    cr_assert_eq(battle_ring_bell(&b, 0).status, MOVE_WARNING);
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
}

Test(turns, warnings_off_apply_without_override_mark)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    b.warnings_on = 0;
    cr_assert_eq(battle_play(&b, 0, 0, 0, 0).status, MOVE_DONE);
    cr_assert(b.player_row[0].present);
    cr_assert_str_eq(last_line(&b), "Player played Squirrel in lane 1.");
}

Test(turns, errors_are_never_applied_even_with_force)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    battle_draw(&b, DECK_MAIN, 0);
    cr_assert_eq(battle_draw(&b, DECK_MAIN, 1).status, MOVE_ERROR);
    put_player(&b, "stoat", 0);
    cr_assert_eq(battle_play(&b, 0, 0, 0, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 99, 1, 0, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 0, 4, 0, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 0, -1, 0, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_host_place(&b, "nothing", 0, 0, 1).status,
        MOVE_ERROR);
    cr_assert_eq(b.hand_count, 5);
}

Test(turns, host_acting_out_of_turn)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    cr_assert_eq(battle_host_place(&b, "wolf", 0, 0, 0).status,
        MOVE_WARNING);
    cr_assert_not(b.host_row[0].present);
    cr_assert_eq(battle_host_place(&b, "wolf", 0, 0, 1).status, MOVE_DONE);
    cr_assert_str_eq(last_line(&b), "Host placed Wolf in lane 1. [override]");
    cr_assert_eq(battle_host_end_turn(&b).status, MOVE_ERROR);
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
}

Test(turns, host_cannot_place_on_occupied_slot)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 0);
    battle_host_place(&b, "wolf", 0, 1, 0);
    cr_assert_eq(battle_host_place(&b, "stoat", 0, 1, 1).status, MOVE_ERROR);
    cr_assert_str_eq(b.host_queue[0].card.id, "wolf");
}

Test(turns, queue_moves_up_only_into_empty_lanes)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 0);
    battle_host_place(&b, "stoat", 0, 1, 0);
    battle_host_place(&b, "wolf", 1, 1, 0);
    battle_host_place(&b, "grizzly", 1, 0, 0);
    battle_host_end_turn(&b);
    battle_draw(&b, DECK_SIDE, 0);
    cr_assert_eq(battle_ring_bell(&b, 0).status, MOVE_DONE);
    cr_assert_eq(b.phase, PHASE_HOST_TURN);
    cr_assert(log_has(&b, "Lane 1 Stoat (host) moved up from the queue."));
    cr_assert_str_eq(b.host_row[0].card.id, "stoat");
    cr_assert_not(b.host_queue[0].present);
    cr_assert_str_eq(b.host_row[1].card.id, "grizzly");
    cr_assert_str_eq(b.host_queue[1].card.id, "wolf");
}

Test(turns, host_turn_ends_into_next_player_turn)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert(log_has(&b, "Host's turn."));
    cr_assert_eq(battle_host_end_turn(&b).status, MOVE_DONE);
    cr_assert(log_has(&b, "Host's cards attack."));
    cr_assert_eq(b.phase, PHASE_PLAYER_TURN);
    cr_assert_eq(b.turn, 2);
    cr_assert_eq(b.has_drawn, 0);
    cr_assert_str_eq(last_line(&b), "Turn 2: the player's turn.");
}

Test(turns, no_move_after_the_battle_ended)
{
    struct battle b;

    start_battle(&b, STOATS, 4, 1);
    b.phase = PHASE_OVER;
    cr_assert_eq(battle_draw(&b, DECK_SIDE, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_play(&b, 0, 0, 0, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_ring_bell(&b, 1).status, MOVE_ERROR);
    cr_assert_eq(battle_host_end_turn(&b).status, MOVE_ERROR);
    cr_assert_eq(battle_host_place(&b, "wolf", 0, 0, 1).status, MOVE_ERROR);
}
