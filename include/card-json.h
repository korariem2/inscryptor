/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** one card to and from its JSON object (the format of data/cards.json)
*/

#ifndef CARD_JSON_H_
    #define CARD_JSON_H_

    #include <stddef.h>
    #include "cJSON.h"
    #include "card.h"

/*
** Reads one card object and checks its stats (card_check_stats).
** card->id is filled first, so a caller can name the card in an error.
** Returns 0, or -1 with a message in err.
*/
int card_from_json(const cJSON *item, struct card *card, char *err,
    size_t err_size);
/* New JSON object for card (free it with cJSON_Delete), NULL if no memory. */
cJSON *card_to_json(const struct card *card);

#endif /* !CARD_JSON_H_ */
