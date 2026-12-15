/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** internal helpers shared by the battle engine files (not for the UI)
*/

#ifndef BATTLE_RULES_H_
    #define BATTLE_RULES_H_

    #include "battle.h"

    #define ELDER_PREFIX "Elder "
    #define ELDER_ATTACK_BONUS 1
    #define ELDER_HEALTH_BONUS 2

    #define SQUIRREL_ID "squirrel"
    #define PLAYER_SIDE 1
    #define HOST_SIDE 0

struct move_result move_done(void);
struct move_result move_error(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
/* Starts a move: resets the override mark; 0 (error set) if it is over. */
int move_begin(struct battle *b, struct move_result *result);
/*
** Called when a move breaks a rule. Returns 1 if the move must stop
** (warning written to result); 0 if it goes on (forced: the move's log
** line gets " [override]"; warnings off: nothing).
*/
int rule_broken(struct battle *b, int force, struct move_result *result,
    const char *fmt, ...) __attribute__((format(printf, 4, 5)));
/* Log line of the move itself, with the override mark if any. */
void battle_note(struct battle *b, const char *fmt, ...)
    __attribute__((format(printf, 2, 3)));

int lane_ok(int lane);
/* "player" or "host", for log lines. */
const char *side_name(int side);
void unit_set(struct unit *unit, const struct card *card, int turn);
const struct card *battle_squirrel(const struct battle *b);

/* Kills the front-row card of a side in a lane (bones for the player). */
void unit_die(struct battle *b, int side, int lane);
/* Moves the scale (positive: against the host) and ends the battle at 5. */
void battle_scale_add(struct battle *b, int amount);
/* All cards of a side attack, lane 1 to 4. Stops if the battle ends. */
void battle_attack(struct battle *b, int side);

void battle_start_player_turn(struct battle *b);
void battle_start_host_turn(struct battle *b);

#endif /* !BATTLE_RULES_H_ */
