/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Deck and Inventory tabs: deck lists shared by both
*/

#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "views.h"

#define LINE_WIDTH 102

static void fill_sigils(unsigned int sigils, char *out, size_t size)
{
    snprintf(out, size, "%s", sigils == 0 ? "-" : "");
    for (int i = 0; i < SIGIL_COUNT; i++) {
        if (!(sigils & sigil_at(i)))
            continue;
        if (out[0] != '\0')
            strncat(out, ", ", size - strlen(out) - 1);
        strncat(out, sigil_name(sigil_at(i)), size - strlen(out) - 1);
    }
}

void format_card_line(const struct card *card, char *out, size_t size)
{
    char tag[16];
    char sigils[128];

    card_cost_tag(card, tag, sizeof(tag));
    fill_sigils(card->sigils, sigils, sizeof(sigils));
    snprintf(out, size, "%-31s %-8s %2d ATK %2d HP  %s", card->name, tag,
        card->attack, card->health, sigils);
}

/* 1 if the copy differs from its base card. */
static int is_changed(const struct app *app, const struct card *card)
{
    const struct card *base = card_db_find(app->db, card->id);

    return base == NULL || memcmp(base, card, sizeof(*card)) != 0;
}

void draw_deck_list(const struct app *app, int y, int rows, int cursor)
{
    const struct run *run = &app->run;
    int first = cursor < rows ? 0 : cursor - rows + 1;
    char line[160];

    for (int i = 0; i < rows && first + i < (int)run->deck_count; i++) {
        format_card_line(&run->deck[first + i], line, sizeof(line));
        if (first + i == cursor)
            attron(A_REVERSE);
        mvprintw(y + i, 0, "%2d %c %-*.*s", first + i + 1,
            is_changed(app, &run->deck[first + i]) ? '*' : ' ', LINE_WIDTH,
            LINE_WIDTH, line);
        if (first + i == cursor)
            attroff(A_REVERSE);
    }
}

const char *entry_text(const struct text_entry *entry)
{
    static char text[TEXT_ENTRY_SIZE + 1];

    snprintf(text, sizeof(text), "%s_", entry->text);
    return text;
}
