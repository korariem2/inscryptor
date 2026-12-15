/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** text rendering of a card (25 x 14 box)
*/

#ifndef CARD_RENDER_H_
    #define CARD_RENDER_H_

    #include <stddef.h>
    #include "card.h"

    #define CARD_RENDER_WIDTH 25
    #define CARD_RENDER_LINES 14
    #define CARD_RENDER_SIZE (CARD_RENDER_LINES * (CARD_RENDER_WIDTH + 1) + 1)

/*
** Writes the card box into buf: 14 lines of 25 characters, each ending
** with '\n', then '\0'. Returns the number of characters written, or -1
** if card or buf is NULL or size is below CARD_RENDER_SIZE.
*/
int card_render(const struct card *card, char *buf, size_t size);
/* "[1 BLD]", "[3 BNS]" or "[FREE]" into tag; returns its length. */
int card_cost_tag(const struct card *card, char *tag, size_t size);

#endif /* !CARD_RENDER_H_ */
