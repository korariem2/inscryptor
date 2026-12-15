/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab: the three rows of the board and the hand
*/

#include <ncurses.h>
#include <string.h>
#include "views.h"

#define HAND_VISIBLE 4
#define ITEMS_COL 40

static void draw_empty_box(int y, int x)
{
    mvaddstr(y, x, ".........................");
    for (int i = 1; i < CARD_RENDER_LINES - 1; i++)
        mvaddstr(y + i, x, ".                       .");
    mvaddstr(y + CARD_RENDER_LINES / 2 - 1, x + 10, "empty");
    mvaddstr(y + CARD_RENDER_LINES - 1, x, ".........................");
}

void draw_card_box(int y, int x, const struct card *card, int health,
    int highlight)
{
    struct card shown = *card;
    char box[CARD_RENDER_SIZE];

    shown.health = health;
    if (card_render(&shown, box, sizeof(box)) < 0) {
        mvprintw(y, x, "(%s cannot be drawn)", card->name);
        return;
    }
    if (highlight)
        attron(A_REVERSE);
    for (int i = 0; i < CARD_RENDER_LINES; i++)
        mvaddnstr(y + i, x, box + i * (CARD_RENDER_WIDTH + 1),
            CARD_RENDER_WIDTH);
    if (highlight)
        attroff(A_REVERSE);
}

static void draw_label(int y, const char *title)
{
    attron(A_BOLD);
    mvaddstr(y, 0, title);
    for (int lane = 0; lane < LANE_COUNT; lane++)
        mvprintw(y, lane * LANE_STEP + CARD_RENDER_WIDTH - 6, "lane %d",
            lane + 1);
    attroff(A_BOLD);
}

static void draw_row(const struct unit *row, int y, unsigned int marked)
{
    for (int lane = 0; lane < LANE_COUNT; lane++) {
        if (row[lane].present)
            draw_card_box(y, lane * LANE_STEP, &row[lane].card,
                row[lane].health, (marked & (1u << lane)) != 0);
        else
            draw_empty_box(y, lane * LANE_STEP);
    }
}

/* The battle's items, numbered for the i key. */
static void draw_items(const struct battle *b)
{
    mvaddstr(HAND_Y, ITEMS_COL, "ITEMS:");
    if (b->item_count == 0)
        addstr(" none");
    for (size_t i = 0; i < b->item_count; i++)
        printw("  %zu. %s", i + 1, item_name(b->items[i]));
}

static void draw_hand(const struct app *app)
{
    const struct battle *b = &app->battle;
    size_t cursor = app->battle_ui.hand_cursor;
    size_t first = cursor < HAND_VISIBLE ? 0 : cursor - HAND_VISIBLE + 1;

    attron(A_BOLD);
    mvprintw(HAND_Y, 0, "HAND: %zu card(s), selected %zu", b->hand_count,
        b->hand_count == 0 ? 0 : cursor + 1);
    draw_items(b);
    attroff(A_BOLD);
    for (size_t i = 0; i < HAND_VISIBLE && first + i < b->hand_count; i++)
        draw_card_box(HAND_Y + 1, (int)i * LANE_STEP, &b->hand[first + i],
            b->hand[first + i].health, first + i == cursor);
}

void draw_board(const struct app *app)
{
    const struct battle *b = &app->battle;
    unsigned int marked = 0;

    if (app->battle_ui.mode == MODE_PLAY_SACRIFICE)
        marked = app->battle_ui.move.sacrifices;
    draw_label(QUEUE_Y, "HOST QUEUE");
    draw_row(b->host_queue, QUEUE_Y + 1, 0);
    draw_label(HOST_Y, "HOST");
    draw_row(b->host_row, HOST_Y + 1, 0);
    draw_label(PLAYER_Y, "PLAYER");
    draw_row(b->player_row, PLAYER_Y + 1, marked);
    draw_hand(app);
}
