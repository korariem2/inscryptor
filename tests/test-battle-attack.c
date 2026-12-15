/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for attacks, sigils, deaths and the scale
*/

#include <criterion/criterion.h>
#include <string.h>
#include "battle-helpers.h"

/* Player turn 1, drawn, empty board. */
static void ready(struct battle *b)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat", "stoat"};

    start_battle(b, ids, 4, 1);
    cr_assert_eq(battle_draw(b, DECK_SIDE, 0).status, MOVE_DONE);
}

static size_t line_index(const struct battle *b, const char *line)
{
    for (size_t i = 0; i < b->log.count; i++) {
        if (strcmp(b->log.lines[i], line) == 0)
            return i;
    }
    cr_assert_fail("missing log line \"%s\"", line);
    return 0;
}

Test(attack, card_hits_the_opposing_card)
{
    struct battle b;

    ready(&b);
    put_player(&b, "stoat", 0);
    put_host(&b, "grizzly", 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.host_row[0].health, 5);
    cr_assert_eq(b.scale, 0);
    cr_assert(log_has(&b, "Lane 1 Stoat (player) attacked Lane 1 Grizzly (host) for 1 damage!"));
}

Test(attack, empty_lane_damages_the_scale)
{
    struct battle b;

    ready(&b);
    put_player(&b, "wolf", 3);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.scale, 3);
    cr_assert(log_has(&b, "Lane 4 Wolf (player) attacked the host for 3 damage! Scale: 3"));
}

Test(attack, extra_damage_is_lost_and_host_deaths_give_no_bones)
{
    struct battle b;

    ready(&b);
    put_player(&b, "grizzly", 1);
    put_host(&b, "squirrel", 1);
    battle_ring_bell(&b, 0);
    cr_assert_not(b.host_row[1].present);
    cr_assert_eq(b.scale, 0);
    cr_assert_eq(b.bones, 0);
    cr_assert(log_has(&b, "Lane 2 Squirrel (host) died."));
}

Test(attack, host_attacks_and_player_deaths_give_bones)
{
    struct battle b;

    ready(&b);
    put_player(&b, "stoat", 0);
    put_host(&b, "grizzly", 0);
    put_host(&b, "wolf", 2);
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_not(b.player_row[0].present);
    cr_assert_eq(b.bones, 1);
    cr_assert_eq(b.scale, -3);
    cr_assert(log_has(&b, "Lane 1 Stoat (player) died. Bones: 1"));
    cr_assert(log_has(&b, "Lane 3 Wolf (host) attacked the player for 3 damage! Scale: -3"));
}

Test(attack, lanes_attack_from_one_to_four)
{
    struct battle b;

    ready(&b);
    for (int lane = 3; lane >= 0; lane--)
        put_player(&b, "stoat", lane);
    battle_ring_bell(&b, 0);
    cr_assert_lt(line_index(&b, "Lane 1 Stoat (player) attacked the host for 1 damage! Scale: 1"),
        line_index(&b, "Lane 2 Stoat (player) attacked the host for 1 damage! Scale: 2"));
    cr_assert_lt(line_index(&b, "Lane 3 Stoat (player) attacked the host for 1 damage! Scale: 3"),
        line_index(&b, "Lane 4 Stoat (player) attacked the host for 1 damage! Scale: 4"));
}

Test(attack, zero_attack_card_does_not_attack)
{
    struct battle b;

    ready(&b);
    put_player(&b, "squirrel", 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.scale, 0);
    for (size_t i = 0; i < b.log.count; i++)
        cr_assert_null(strstr(b.log.lines[i], "Squirrel (player) attacked"));
}

Test(sigil, airborne_flies_over_cards)
{
    struct battle b;

    ready(&b);
    put_player(&b, "sparrow", 0);
    put_host(&b, "grizzly", 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.host_row[0].health, 6);
    cr_assert_eq(b.scale, 1);
}

Test(sigil, mighty_leap_blocks_airborne)
{
    struct battle b;

    ready(&b);
    put_player(&b, "sparrow", 0);
    put_host(&b, "bullfrog", 0);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.host_row[0].health, 1);
    cr_assert_eq(b.scale, 0);
}

Test(sigil, touch_of_death_kills_what_it_damages)
{
    struct battle b;

    ready(&b);
    put_player(&b, "adder", 2);
    put_host(&b, "moose", 2);
    battle_ring_bell(&b, 0);
    cr_assert_not(b.host_row[2].present);
    cr_assert(log_has(&b, "Lane 3 Moose (host) died."));
}

Test(sigil, bifurcated_strike_hits_both_diagonals)
{
    struct battle b;

    ready(&b);
    put_player(&b, "mantis", 1);
    for (int lane = 0; lane < 3; lane++)
        put_host(&b, "grizzly", lane);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.host_row[0].health, 5);
    cr_assert_eq(b.host_row[1].health, 6);
    cr_assert_eq(b.host_row[2].health, 5);
    cr_assert(log_has(&b, "Lane 2 Mantis (player) attacked Lane 3 Grizzly (host) for 1 damage!"));
}

static void edge_strike(int lane, int diagonal)
{
    struct battle b;

    ready(&b);
    put_player(&b, "mantis", lane);
    put_host(&b, "grizzly", lane);
    put_host(&b, "grizzly", diagonal);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.host_row[lane].health, 6, "lane in front was hit");
    cr_assert_eq(b.host_row[diagonal].health, 5);
    cr_assert_eq(b.scale, 0);
}

Test(sigil, bifurcated_strike_on_the_edge_hits_once)
{
    edge_strike(0, 1);
    edge_strike(3, 2);
}

Test(sigil, bifurcated_strike_stops_when_the_first_hit_wins)
{
    struct battle b;

    ready(&b);
    b.scale = 4;
    put_player(&b, "mantis", 1);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.scale, 5);
    cr_assert_eq(b.winner, WINNER_PLAYER);
    cr_assert_not(log_has(&b,
        "Lane 2 Mantis (player) attacked the host for 1 damage! Scale: 6"));
}

Test(sigil, player_fledgling_evolves_on_next_player_turn)
{
    struct battle b;

    ready(&b);
    put_player(&b, "wolf_cub", 2);
    battle_ring_bell(&b, 0);
    cr_assert_str_eq(b.player_row[2].card.id, "wolf_cub");
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.player_row[2].card.id, "wolf");
    cr_assert_eq(b.player_row[2].health, 2);
    cr_assert_eq(b.player_row[2].card.attack, 3);
    cr_assert(log_has(&b, "Lane 3 Wolf Cub (player) evolved into Wolf."));
}

Test(sigil, host_fledgling_evolves_on_next_host_turn)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat", "stoat"};
    struct battle b;

    start_battle(&b, ids, 4, 0);
    battle_host_place(&b, "wolf_cub", 0, 0, 0);
    battle_host_place(&b, "wolf_cub", 1, 1, 0);
    battle_host_end_turn(&b);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert_str_eq(b.host_row[0].card.id, "wolf");
    cr_assert_str_eq(b.host_row[1].card.id, "wolf_cub");
    battle_host_end_turn(&b);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert_str_eq(b.host_row[1].card.id, "wolf");
    cr_assert_eq(b.host_row[1].health, 2);
}

Test(sigil, fledgling_without_evolution_becomes_an_elder)
{
    struct battle b;

    ready(&b);
    put_player(&b, "wolf_cub", 1);
    b.player_row[1].card.evolves_into[0] = '\0';
    b.player_row[1].card.sigils |= SIGIL_AIRBORNE;
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.player_row[1].card.name, "Elder Wolf Cub");
    cr_assert_eq(b.player_row[1].card.attack, 2);
    cr_assert_eq(b.player_row[1].card.health, 3);
    cr_assert_eq(b.player_row[1].health, 3);
    cr_assert_eq(b.player_row[1].card.sigils, (unsigned int)SIGIL_AIRBORNE);
    cr_assert(log_has(&b, "Lane 2 Wolf Cub (player) evolved into Elder Wolf "
        "Cub."));
}

Test(sigil, elder_name_is_cut_to_fit)
{
    struct battle b;

    ready(&b);
    put_player(&b, "wolf_cub", 0);
    b.player_row[0].card.evolves_into[0] = '\0';
    strcpy(b.player_row[0].card.name, "Abcdefghijklmnopqrstuvwxyz01234");
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.player_row[0].card.name,
        "Elder Abcdefghijklmnopqrstuvwxy");
}

static int nothing_available(const void *context, const char *card_id)
{
    (void)context;
    (void)card_id;
    return 0;
}

Test(sigil, host_fledgling_without_a_copy_becomes_an_elder)
{
    static const char *const ids[] = {"stoat", "stoat", "stoat", "stoat"};
    struct battle b;

    start_battle(&b, ids, 4, 0);
    b.host_evolve = (struct evolve_check){nothing_available, NULL};
    battle_host_place(&b, "wolf_cub", 0, 0, 0);
    battle_host_end_turn(&b);
    battle_draw(&b, DECK_SIDE, 0);
    battle_ring_bell(&b, 0);
    cr_assert_str_eq(b.host_row[0].card.name, "Elder Wolf Cub");
    cr_assert_eq(b.host_row[0].card.health, 3);
    cr_assert(log_has(&b, "Lane 1 Wolf Cub (host) evolved into Elder Wolf "
        "Cub (no Wolf in stock)."));
}

Test(sigil, missing_evolution_is_logged)
{
    struct battle b;

    ready(&b);
    put_player(&b, "wolf_cub", 0);
    strcpy(b.player_row[0].card.evolves_into, "ghost");
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_str_eq(b.player_row[0].card.id, "wolf_cub");
    cr_assert(log_has(&b, "Lane 1 Wolf Cub (player) cannot evolve: unknown card "
        "\"ghost\"."));
}

Test(scale, player_wins_at_five_at_once)
{
    struct battle b;

    ready(&b);
    b.scale = 4;
    put_player(&b, "stoat", 0);
    put_player(&b, "stoat", 1);
    battle_ring_bell(&b, 0);
    cr_assert_eq(b.phase, PHASE_OVER);
    cr_assert_eq(b.winner, WINNER_PLAYER);
    cr_assert_eq(b.scale, 5);
    cr_assert(log_has(&b, "The scale tipped to 5: the player wins!"));
    cr_assert_not(log_has(&b, "Host's turn."));
}

Test(scale, host_wins_at_minus_five)
{
    struct battle b;

    ready(&b);
    b.scale = -4;
    put_host(&b, "grizzly", 0);
    battle_ring_bell(&b, 0);
    battle_host_end_turn(&b);
    cr_assert_eq(b.phase, PHASE_OVER);
    cr_assert_eq(b.winner, WINNER_HOST);
    cr_assert(log_has(&b, "The scale tipped to -8: the host wins!"));
}
