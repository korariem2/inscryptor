/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** text rendering of a card (25 x 14 box)
*/

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "card-check.h"
#include "card-render.h"

#define LINE_SIZE 64
#define TEXT_WIDTH 21

static const char BORDER[] = "+-----------------------+";
static const char EMPTY[] = "|                       |";
static const char LABELS[] = "| ATK               HP  |";
static const char NO_SIGILS[] = "  [ No Sigils ]";

static int is_renderable(const struct card *card)
{
    if (card->attack < 0 || card->attack > STAT_MAX)
        return 0;
    if (card->health < 0 || card->health > STAT_MAX)
        return 0;
    return card->cost >= 0 && card->cost <= STAT_MAX;
}

int card_cost_tag(const struct card *card, char *tag, size_t size)
{
    if (card->cost_type == COST_FREE)
        return snprintf(tag, size, "[FREE]");
    if (card->cost_type == COST_BONES)
        return snprintf(tag, size, "[%d BNS]", card->cost);
    return snprintf(tag, size, "[%d BLD]", card->cost);
}

/* Uppercased name, cut to max characters with ".." if longer. */
static void fit_name(const char *name, size_t max, char *out)
{
    size_t len = strlen(name);
    size_t keep = len > max ? max - 2 : len;

    for (size_t i = 0; i < keep; i++)
        out[i] = (char)toupper((unsigned char)name[i]);
    out[keep] = '\0';
    if (len > max)
        strcat(out, "..");
}

static void header_line(const struct card *card, char *line)
{
    char tag[16];
    char name[CARD_NAME_SIZE];
    int tag_len = card_cost_tag(card, tag, sizeof(tag));

    fit_name(card->name, (size_t)(TEXT_WIDTH - tag_len), name);
    snprintf(line, LINE_SIZE, "| %-*s%s|", 22 - tag_len, name, tag);
}

/*
** Appends one sigil name to lines[*row]. Returns 0 if there was no room
** left on the last line.
*/
static int append_sigil(const char *name, char lines[2][LINE_SIZE], int *row)
{
    size_t len = strlen(lines[*row]);

    if (len == 0) {
        strcpy(lines[*row], name);
        return 1;
    }
    if (len + 2 + strlen(name) <= TEXT_WIDTH) {
        strcat(lines[*row], ", ");
        strcat(lines[*row], name);
        return 1;
    }
    if (*row == 1)
        return 0;
    *row = 1;
    strcpy(lines[1], name);
    return 1;
}

static void cut_with_dots(char *line)
{
    if (strlen(line) > TEXT_WIDTH - 2)
        line[TEXT_WIDTH - 2] = '\0';
    strcat(line, "..");
}

static void sigil_text(unsigned int sigils, char lines[2][LINE_SIZE])
{
    int row = 0;

    lines[0][0] = '\0';
    lines[1][0] = '\0';
    if (sigils == 0) {
        strcpy(lines[0], NO_SIGILS);
        return;
    }
    for (int i = 0; i < SIGIL_COUNT; i++) {
        if (!(sigils & sigil_at(i)))
            continue;
        if (!append_sigil(sigil_name(sigil_at(i)), lines, &row)) {
            cut_with_dots(lines[1]);
            return;
        }
    }
}

static void build_lines(const struct card *card,
    char lines[CARD_RENDER_LINES][LINE_SIZE])
{
    char sigils[2][LINE_SIZE];

    for (int i = 0; i < CARD_RENDER_LINES; i++)
        strcpy(lines[i], EMPTY);
    strcpy(lines[0], BORDER);
    header_line(card, lines[1]);
    strcpy(lines[2], BORDER);
    strcpy(lines[8], BORDER);
    sigil_text(card->sigils, sigils);
    snprintf(lines[9], LINE_SIZE, "| %-*.*s |", TEXT_WIDTH, TEXT_WIDTH,
        sigils[0]);
    snprintf(lines[10], LINE_SIZE, "| %-*.*s |", TEXT_WIDTH, TEXT_WIDTH,
        sigils[1]);
    snprintf(lines[11], LINE_SIZE, "| %2d                %2d  |",
        card->attack, card->health);
    strcpy(lines[12], LABELS);
    strcpy(lines[13], BORDER);
}

int card_render(const struct card *card, char *buf, size_t size)
{
    char lines[CARD_RENDER_LINES][LINE_SIZE];
    size_t pos = 0;

    if (card == NULL || buf == NULL || size < CARD_RENDER_SIZE)
        return -1;
    if (!is_renderable(card))
        return -1;
    build_lines(card, lines);
    for (int i = 0; i < CARD_RENDER_LINES; i++) {
        memcpy(buf + pos, lines[i], CARD_RENDER_WIDTH);
        pos += CARD_RENDER_WIDTH;
        buf[pos] = '\n';
        pos++;
    }
    buf[pos] = '\0';
    return (int)pos;
}
