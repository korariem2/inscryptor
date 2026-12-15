/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Events tab input: pick an event, then its cards and choices
*/

#include <stdio.h>
#include <string.h>
#include "events-input.h"

void events_ui_init(struct events_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

void events_ui_new_battle(struct events_ui *ui)
{
    ui->campfire_used = 0;
    ui->offer_count = 0;
}

static void to_menu(struct events_ui *ui, const char *status)
{
    ui->mode = EVENTS_MODE_MENU;
    ui->event = EVENT_NONE;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

static void start_pick(struct events_ui *ui, enum event_kind event,
    const char *status)
{
    ui->event = event;
    ui->mode = EVENTS_MODE_PICK;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

static void start_items(struct events_ui *ui, const struct events_context *ctx)
{
    if (ctx->run->item_count >= ITEM_MAX) {
        snprintf(ui->status, sizeof(ui->status), "The player already holds "
            "%d items.", ITEM_MAX);
        return;
    }
    if (ui->offer_count == 0)
        ui->offer_count = event_items_offer(ctx->stock, ctx->run, ctx->rng,
            ui->offer);
    if (ui->offer_count == 0) {
        to_menu(ui, "No item has a copy available in the stock.");
        return;
    }
    ui->event = EVENT_ITEMS;
    ui->mode = EVENTS_MODE_ITEMS;
    snprintf(ui->status, sizeof(ui->status), "Items: the player takes one "
        "(1-%zu).", ui->offer_count);
}

static void menu_key(struct events_ui *ui, const struct events_context *ctx,
    int key)
{
    if (key < '1' || key > '5')
        return;
    if (ctx->battle_in_progress) {
        to_menu(ui, "Events happen between battles: finish the battle "
            "first.");
        return;
    }
    ui->cursor = 0;
    if (key == '1')
        start_pick(ui, EVENT_SACRIFICE, "Sacrifice: pick the donor.");
    if (key == '2' && ui->campfire_used)
        to_menu(ui, "The campfire is visited once between two battles.");
    else if (key == '2')
        start_pick(ui, EVENT_CAMPFIRE, "Campfire: pick a card.");
    if (key == '3')
        start_items(ui, ctx);
    if (key == '4')
        start_pick(ui, EVENT_DUPLICATE, "Duplicate: pick a card.");
    if (key == '5')
        start_pick(ui, EVENT_MERGE, "Merge: pick the copy that stays.");
}

static void cursor_key(struct events_ui *ui, const struct run *run, int key)
{
    if (key == UI_KEY_UP && ui->cursor > 0)
        ui->cursor--;
    if (key == UI_KEY_DOWN && ui->cursor + 1 < run->deck_count)
        ui->cursor++;
}

static void picked(struct events_ui *ui, const struct events_context *ctx)
{
    ui->first = ui->cursor;
    if (ui->event == EVENT_DUPLICATE) {
        to_menu(ui, event_duplicate(ctx->run, ctx->stock, ui->cursor)
            .message);
    } else if (ui->event == EVENT_CAMPFIRE) {
        campfire_start(&ui->visit, ui->cursor);
        ui->mode = EVENTS_MODE_CAMPFIRE;
        snprintf(ui->status, sizeof(ui->status), "Campfire: a +1 ATK, "
            "h +1 HP, Enter to leave.");
    } else {
        ui->mode = EVENTS_MODE_PICK_SECOND;
        snprintf(ui->status, sizeof(ui->status), "%s",
            ui->event == EVENT_SACRIFICE ? "Sacrifice: pick the receiver."
            : "Merge: pick the copy that leaves.");
    }
}

static void pick_key(struct events_ui *ui, const struct events_context *ctx,
    int key)
{
    cursor_key(ui, ctx->run, key);
    if (key != UI_KEY_ENTER)
        return;
    if (ui->mode == EVENTS_MODE_PICK) {
        picked(ui, ctx);
        return;
    }
    ui->mode = EVENTS_MODE_CONFIRM;
    snprintf(ui->status, sizeof(ui->status), "%s: y confirms, any other "
        "key cancels.", ui->event == EVENT_SACRIFICE ? "Sacrifice" : "Merge");
}

static void confirm_key(struct events_ui *ui,
    const struct events_context *ctx, int key)
{
    struct move_result result;

    if (key != 'y') {
        to_menu(ui, "Event cancelled.");
        return;
    }
    if (ui->event == EVENT_SACRIFICE)
        result = event_sacrifice(ctx->run, ui->first, ui->cursor);
    else
        result = event_merge(ctx->run, ui->first, ui->cursor);
    to_menu(ui, result.message);
}

static void campfire_key(struct events_ui *ui,
    const struct events_context *ctx, int key)
{
    struct move_result result;

    if (key == UI_KEY_ENTER) {
        to_menu(ui, "Campfire: the player leaves.");
        return;
    }
    if (key != 'a' && key != 'h')
        return;
    result = event_campfire(ctx->run, &ui->visit, key == 'a' ?
        CAMPFIRE_ATTACK : CAMPFIRE_HEALTH, ctx->rng);
    if (result.status == MOVE_DONE)
        ui->campfire_used = 1;
    if (ui->visit.destroyed)
        to_menu(ui, result.message);
    else
        snprintf(ui->status, sizeof(ui->status), "%s", result.message);
}

static void items_key(struct events_ui *ui, const struct events_context *ctx,
    int key)
{
    size_t choice = (size_t)(key - '1');
    struct move_result result;

    if (key < '1' || choice >= ui->offer_count)
        return;
    result = event_items_take(ctx->run, ctx->stock, ui->offer[choice]);
    if (result.status == MOVE_DONE)
        ui->offer_count = 0;
    to_menu(ui, result.message);
}

void events_ui_key(struct events_ui *ui, const struct events_context *ctx,
    int key)
{
    if (key == UI_KEY_ESC && ui->mode != EVENTS_MODE_MENU) {
        to_menu(ui, "Event cancelled.");
        return;
    }
    if (ui->mode == EVENTS_MODE_MENU)
        menu_key(ui, ctx, key);
    else if (ui->mode == EVENTS_MODE_PICK
        || ui->mode == EVENTS_MODE_PICK_SECOND)
        pick_key(ui, ctx, key);
    else if (ui->mode == EVENTS_MODE_CONFIRM)
        confirm_key(ui, ctx, key);
    else if (ui->mode == EVENTS_MODE_CAMPFIRE)
        campfire_key(ui, ctx, key);
    else if (ui->mode == EVENTS_MODE_ITEMS)
        items_key(ui, ctx, key);
}
