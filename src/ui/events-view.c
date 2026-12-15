/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Events tab: the five events, the deck to pick from, the choices
*/

#include <ncurses.h>
#include "views.h"

#define MENU_Y 2
#define EVENTS_LIST_Y 11
#define CHOICE_Y (LIST_Y + CARD_RENDER_LINES + 2)

static const char *const EVENT_LINES[] = {
    "1 Sacrifice: a card gives all its sigils to another, then leaves the "
        "deck.",
    "2 Campfire (once between battles): +1 ATK or HP; again: 1 in 2 the "
        "card is destroyed.",
    "3 Items: the player takes 1 of up to 3 items (the offer stays until "
        "then).",
    "4 Duplicate: a copy of a deck card; none in stock: 3 teeth instead.",
    "5 Merge: two copies of the same card become one (ATK, HP and sigils "
        "added)."
};

static const char *const ITEM_LINES[] = {
    "", "Pliers: 1 damage to the scale, against the host.",
    "Hourglass: the host skips their next turn.",
    "Squirrel Bottle: a Squirrel joins the hand.",
    "Scissors: destroy one host card in the front row."
};

static const char *const FIRST_LABELS[] = {"", "DONOR", "", "", "", "STAYS"};
static const char *const SECOND_LABELS[] = {"", "RECEIVER", "", "", "",
    "LEAVES"};

static void draw_menu(const struct app *app)
{
    attron(A_BOLD);
    mvaddstr(MENU_Y - 1, 0, "EVENTS (between battles only)");
    attroff(A_BOLD);
    for (int i = 0; i < 5; i++)
        mvaddstr(MENU_Y + i, 0, EVENT_LINES[i]);
    if (app_battle_in_progress(app))
        mvaddstr(MENU_Y + 6, 0, "A battle is in progress: events wait "
            "until it ends.");
}

/* The picked card (first) and the one under the cursor, as boxes. */
static void draw_picks(const struct events_ui *ui, const struct run *run)
{
    int second = ui->mode == EVENTS_MODE_PICK_SECOND
        || ui->mode == EVENTS_MODE_CONFIRM;
    size_t left = second ? ui->first : ui->cursor;

    if (run->deck_count == 0)
        return;
    attron(A_BOLD);
    mvaddstr(LIST_Y - 1, PANEL_COL, second ? FIRST_LABELS[ui->event]
        : "CARD");
    if (second)
        mvaddstr(LIST_Y - 1, BASE_COL, SECOND_LABELS[ui->event]);
    attroff(A_BOLD);
    draw_card_box(LIST_Y, PANEL_COL, &run->deck[left],
        run->deck[left].health, 0);
    if (second)
        draw_card_box(LIST_Y, BASE_COL, &run->deck[ui->cursor],
            run->deck[ui->cursor].health, 0);
}

static void draw_campfire(const struct events_ui *ui)
{
    attron(A_BOLD);
    mvaddstr(CHOICE_Y, PANEL_COL, "CAMPFIRE");
    attroff(A_BOLD);
    mvprintw(CHOICE_Y + 1, PANEL_COL, "Upgrades this visit: %d",
        ui->visit.upgrades);
    mvaddstr(CHOICE_Y + 2, PANEL_COL, ui->visit.upgrades == 0 ?
        "Next upgrade: safe." : "Next upgrade: 1 in 2 the card is "
        "destroyed.");
    mvaddstr(CHOICE_Y + 3, PANEL_COL, "a +1 ATK   h +1 HP   Enter leave");
}

static void draw_offers(const struct events_ui *ui)
{
    attron(A_BOLD);
    mvaddstr(LIST_Y - 1, PANEL_COL, "ITEMS OFFERED (the player takes one)");
    attroff(A_BOLD);
    for (size_t i = 0; i < ui->offer_count; i++)
        mvprintw(LIST_Y + (int)i, PANEL_COL, "%zu %s", i + 1,
            ITEM_LINES[ui->offer[i]]);
}

void draw_events(const struct app *app)
{
    const struct events_ui *ui = &app->events_ui;
    int picking = ui->mode != EVENTS_MODE_MENU
        && ui->mode != EVENTS_MODE_ITEMS;

    draw_menu(app);
    attron(A_BOLD);
    mvprintw(EVENTS_LIST_Y - 1, 0, "DECK: %zu card(s)%s",
        app->run.deck_count, picking ? "   (Up/Down + Enter picks)" : "");
    attroff(A_BOLD);
    draw_deck_list(app, EVENTS_LIST_Y, STATUS_LINE - EVENTS_LIST_Y - 1,
        picking ? (int)ui->cursor : -1);
    if (picking)
        draw_picks(ui, &app->run);
    if (ui->mode == EVENTS_MODE_CAMPFIRE)
        draw_campfire(ui);
    if (ui->mode == EVENTS_MODE_ITEMS)
        draw_offers(ui);
}
