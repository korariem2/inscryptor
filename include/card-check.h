/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** checks on one card: stat ranges, name, evolution
*/

#ifndef CARD_CHECK_H_
    #define CARD_CHECK_H_

    #include <stddef.h>
    #include "card.h"
    #include "card-db.h"

    #define STAT_MAX 99
    #define STAT_MAX_TEXT "99"

/* 1 if every character is printable ASCII (space to '~'). */
int text_is_printable(const char *text);
/*
** Name (not empty, printable), ATK 0-99, HP 1-99, cost 0 if free else
** 1-99. Returns 0, or -1 with a message in err.
*/
int card_check_stats(const struct card *card, char *err, size_t err_size);
/*
** An evolved form, if any, must be another card of db (a Fledgling
** without one becomes an Elder). Returns 0, or -1 with a message in err.
*/
int card_check_evolution(const struct card *card, const struct card_db *db,
    char *err, size_t err_size);

#endif /* !CARD_CHECK_H_ */
