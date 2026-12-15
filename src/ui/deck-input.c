/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Deck tab input: select, add, remove, edit and reset deck copies
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "deck-input.h"

#define NUMBER_DIGITS 2

typedef void (*deck_handler_t)(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key);

void deck_ui_init(struct deck_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

static void to_list(struct deck_ui *ui, const char *status)
{
    ui->mode = DECK_MODE_LIST;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

static void show_result(struct deck_ui *ui, struct move_result result)
{
    to_list(ui, result.message);
}

static void start_number(struct deck_ui *ui, enum deck_mode mode, int value)
{
    char text[8];

    snprintf(text, sizeof(text), "%d", value);
    text_entry_start(&ui->entry, text, NUMBER_DIGITS, 1);
    ui->mode = mode;
    ui->status[0] = '\0';
}

static void list_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    if (key == UI_KEY_UP && ui->cursor > 0)
        ui->cursor--;
    if (key == UI_KEY_DOWN && ui->cursor + 1 < run->deck_count)
        ui->cursor++;
    if (key == 'a' && catalog_settle(&ui->filter, db->count,
        &ui->catalog_cursor))
        ui->mode = DECK_MODE_ADD;
    else if (key == 'a')
        to_list(ui, "No card has a copy available in the stock.");
    if (key == 'e')
        ui->mode = DECK_MODE_EDIT;
    if (key == 'x')
        ui->mode = DECK_MODE_REMOVE;
    if (key == 'r')
        ui->mode = DECK_MODE_RESET;
}

static void add_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    struct move_result result;

    catalog_key(&ui->filter, db->count, &ui->catalog_cursor, key);
    if (key != UI_KEY_ENTER || db->count == 0)
        return;
    if (catalog_hidden(&ui->filter, ui->catalog_cursor)) {
        to_list(ui, "No copy of that card left in the stock.");
        return;
    }
    result = run_deck_add(run, &db->cards[ui->catalog_cursor]);
    if (result.status == MOVE_DONE)
        ui->cursor = run->deck_count - 1;
    show_result(ui, result);
}

static void edit_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    const struct card *card = &run->deck[ui->cursor];

    (void)db;
    if (key == 'n') {
        text_entry_start(&ui->entry, card->name, CARD_NAME_SIZE - 1, 0);
        ui->mode = DECK_MODE_NAME;
    }
    if (key == 'a')
        start_number(ui, DECK_MODE_ATTACK, card->attack);
    if (key == 'h')
        start_number(ui, DECK_MODE_HEALTH, card->health);
    if (key == 'c')
        ui->mode = DECK_MODE_COST_TYPE;
    if (key == 's')
        ui->mode = DECK_MODE_SIGILS;
}

static void name_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    (void)db;
    if (text_entry_key(&ui->entry, key) == ENTRY_DONE)
        show_result(ui, run_card_rename(run, ui->cursor, ui->entry.text));
}

static struct move_result set_number(struct deck_ui *ui, struct run *run,
    int value)
{
    if (ui->mode == DECK_MODE_ATTACK)
        return run_card_set_attack(run, ui->cursor, value);
    if (ui->mode == DECK_MODE_HEALTH)
        return run_card_set_health(run, ui->cursor, value);
    return run_card_set_cost(run, ui->cursor, ui->cost_type, value);
}

static void number_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    (void)db;
    if (text_entry_key(&ui->entry, key) != ENTRY_DONE)
        return;
    if (ui->entry.length == 0)
        to_list(ui, "Type a number, nothing was changed.");
    else
        show_result(ui, set_number(ui, run, atoi(ui->entry.text)));
}

static void cost_type_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    const struct card *card = &run->deck[ui->cursor];

    (void)db;
    if (key == 'f') {
        show_result(ui, run_card_set_cost(run, ui->cursor, COST_FREE, 0));
        return;
    }
    if (key != 'b' && key != 'o')
        return;
    ui->cost_type = key == 'b' ? COST_BLOOD : COST_BONES;
    start_number(ui, DECK_MODE_COST, card->cost > 0 ? card->cost : 1);
}

static void sigils_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    struct move_result result;

    (void)db;
    if (key == UI_KEY_ENTER) {
        to_list(ui, "");
        return;
    }
    if (key < '1' || key >= '1' + SIGIL_COUNT)
        return;
    result = run_card_toggle_sigil(run, ui->cursor, sigil_at(key - '1'));
    snprintf(ui->status, sizeof(ui->status), "%s", result.message);
}

static void remove_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    (void)db;
    if (key != 'y') {
        to_list(ui, "Nothing removed.");
        return;
    }
    show_result(ui, run_deck_remove(run, ui->cursor));
    if (ui->cursor >= run->deck_count)
        ui->cursor = run->deck_count - 1;
}

static void reset_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    if (key == 'y')
        show_result(ui, run_card_reset(run, ui->cursor, db));
    else
        to_list(ui, "Nothing reset.");
}

static const deck_handler_t HANDLERS[DECK_MODE_COUNT] = {
    [DECK_MODE_LIST] = list_key,
    [DECK_MODE_ADD] = add_key,
    [DECK_MODE_EDIT] = edit_key,
    [DECK_MODE_NAME] = name_key,
    [DECK_MODE_ATTACK] = number_key,
    [DECK_MODE_HEALTH] = number_key,
    [DECK_MODE_COST_TYPE] = cost_type_key,
    [DECK_MODE_COST] = number_key,
    [DECK_MODE_SIGILS] = sigils_key,
    [DECK_MODE_REMOVE] = remove_key,
    [DECK_MODE_RESET] = reset_key
};

void deck_ui_key(struct deck_ui *ui, struct run *run,
    const struct card_db *db, int key)
{
    if (run->deck_count == 0)
        return;
    if (ui->cursor >= run->deck_count)
        ui->cursor = run->deck_count - 1;
    if (key == UI_KEY_ESC && ui->mode != DECK_MODE_LIST)
        to_list(ui, "Cancelled.");
    else
        HANDLERS[ui->mode](ui, run, db, key);
}
