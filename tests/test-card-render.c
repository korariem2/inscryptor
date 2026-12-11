/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for the card text renderer
*/

#include <criterion/criterion.h>
#include <string.h>
#include "card-render.h"

static const char STOAT_BOX[] =
    "+-----------------------+\n"
    "| STOAT          [1 BLD]|\n"
    "+-----------------------+\n"
    "|                       |\n"
    "|                       |\n"
    "|                       |\n"
    "|                       |\n"
    "|                       |\n"
    "+-----------------------+\n"
    "|   [ No Sigils ]       |\n"
    "|                       |\n"
    "|  1                 3  |\n"
    "| ATK               HP  |\n"
    "+-----------------------+\n";

static struct card make_card(const char *name, enum cost_type type,
    int cost, unsigned int sigils)
{
    struct card card = {0};

    strncpy(card.id, "test", CARD_ID_SIZE - 1);
    strncpy(card.name, name, CARD_NAME_SIZE - 1);
    card.cost_type = type;
    card.cost = cost;
    card.attack = 1;
    card.health = 3;
    card.sigils = sigils;
    return card;
}

/* Copies line number index (0-based) of the rendered box into line. */
static void get_line(const char *box, int index, char *line)
{
    const char *start = box + index * (CARD_RENDER_WIDTH + 1);

    memcpy(line, start, CARD_RENDER_WIDTH);
    line[CARD_RENDER_WIDTH] = '\0';
}

static void render_line(const struct card *card, int index, char *line)
{
    char buf[CARD_RENDER_SIZE];

    cr_assert_gt(card_render(card, buf, sizeof(buf)), 0);
    get_line(buf, index, line);
}

Test(card_render, stoat_matches_the_box_of_claude_md)
{
    struct card stoat = make_card("Stoat", COST_BLOOD, 1, 0);
    char buf[CARD_RENDER_SIZE];
    int written = card_render(&stoat, buf, sizeof(buf));

    cr_assert_eq(written, (int)strlen(STOAT_BOX));
    cr_assert_str_eq(buf, STOAT_BOX);
}

Test(card_render, name_of_14_chars_is_kept)
{
    struct card card = make_card("Abcdefghijklmn", COST_BLOOD, 1, 0);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 1, line);
    cr_assert_str_eq(line, "| ABCDEFGHIJKLMN [1 BLD]|");
}

Test(card_render, long_name_is_cut_with_two_dots)
{
    struct card card = make_card("Great Kraken Prince", COST_BLOOD, 1, 0);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 1, line);
    cr_assert_str_eq(line, "| GREAT KRAKEN.. [1 BLD]|");
}

Test(card_render, free_cost_tag)
{
    struct card card = make_card("Squirrel", COST_FREE, 0, 0);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 1, line);
    cr_assert_str_eq(line, "| SQUIRREL        [FREE]|");
}

Test(card_render, bones_cost_tag)
{
    struct card card = make_card("Coyote", COST_BONES, 3, 0);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 1, line);
    cr_assert_str_eq(line, "| COYOTE         [3 BNS]|");
}

Test(card_render, one_sigil)
{
    struct card card = make_card("Sparrow", COST_BLOOD, 1, SIGIL_AIRBORNE);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 9, line);
    cr_assert_str_eq(line, "| Airborne              |");
    render_line(&card, 10, line);
    cr_assert_str_eq(line, "|                       |");
}

Test(card_render, sigils_wrap_onto_second_line)
{
    struct card card = make_card("Test", COST_BLOOD, 1,
        SIGIL_AIRBORNE | SIGIL_MIGHTY_LEAP | SIGIL_TOUCH_OF_DEATH);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 9, line);
    cr_assert_str_eq(line, "| Airborne, Mighty Leap |");
    render_line(&card, 10, line);
    cr_assert_str_eq(line, "| Touch of Death        |");
}

Test(card_render, too_many_sigils_are_cut_with_two_dots)
{
    struct card card = make_card("Test", COST_BLOOD, 1, 0xFF);
    char line[CARD_RENDER_WIDTH + 1];

    render_line(&card, 9, line);
    cr_assert_str_eq(line, "| Airborne, Mighty Leap |");
    render_line(&card, 10, line);
    cr_assert_str_eq(line, "| Touch of Death..      |");
}

Test(card_render, two_digit_stats)
{
    struct card card = make_card("Test", COST_BLOOD, 1, 0);
    char line[CARD_RENDER_WIDTH + 1];

    card.attack = 10;
    card.health = 12;
    render_line(&card, 11, line);
    cr_assert_str_eq(line, "| 10                12  |");
}

Test(card_render, every_line_is_25_chars)
{
    struct card card = make_card("Great Kraken Prince", COST_BONES, 8, 0xFF);
    char buf[CARD_RENDER_SIZE];
    const char *line = buf;

    cr_assert_gt(card_render(&card, buf, sizeof(buf)), 0);
    for (int i = 0; i < CARD_RENDER_LINES; i++) {
        cr_assert_eq(strchr(line, '\n') - line, CARD_RENDER_WIDTH,
            "line %d has the wrong width", i);
        line = strchr(line, '\n') + 1;
    }
    cr_assert_eq(*line, '\0');
}

Test(card_render, buffer_too_small_or_null_returns_error)
{
    struct card card = make_card("Stoat", COST_BLOOD, 1, 0);
    char buf[CARD_RENDER_SIZE];

    cr_assert_eq(card_render(&card, buf, CARD_RENDER_SIZE - 1), -1);
    cr_assert_eq(card_render(NULL, buf, sizeof(buf)), -1);
    cr_assert_eq(card_render(&card, NULL, sizeof(buf)), -1);
}

Test(card, sigil_names_round_trip)
{
    for (int i = 0; i < SIGIL_COUNT; i++) {
        unsigned int sigil = sigil_at(i);

        cr_assert_neq(sigil, 0u);
        cr_assert_not_null(sigil_name(sigil));
        cr_assert_eq(sigil_from_name(sigil_name(sigil)), sigil);
    }
    cr_assert_str_eq(sigil_name(SIGIL_MIGHTY_LEAP), "Mighty Leap");
    cr_assert_eq(sigil_from_name("Unknown Sigil"), 0u);
    cr_assert_null(sigil_name(0));
}

Test(card_render, stats_or_cost_out_of_range_return_error)
{
    struct card card = make_card("Test", COST_BLOOD, 1, 0);
    char buf[CARD_RENDER_SIZE];

    card.attack = 100;
    cr_assert_eq(card_render(&card, buf, sizeof(buf)), -1);
    card.attack = -1;
    cr_assert_eq(card_render(&card, buf, sizeof(buf)), -1);
    card.attack = 1;
    card.health = 100;
    cr_assert_eq(card_render(&card, buf, sizeof(buf)), -1);
    card.health = 3;
    card.cost = 100;
    cr_assert_eq(card_render(&card, buf, sizeof(buf)), -1);
}
