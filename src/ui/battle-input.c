/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab input: prompts that build a move, then call the engine
*/

#include <stdio.h>
#include <string.h>
#include "battle-input.h"

typedef void (*key_handler_t)(struct battle_ui *ui, struct battle *b,
    int key);

void battle_ui_init(struct battle_ui *ui)
{
    memset(ui, 0, sizeof(*ui));
}

static void to_normal(struct battle_ui *ui, const char *status)
{
    ui->mode = MODE_NORMAL;
    snprintf(ui->status, sizeof(ui->status), "%s", status);
}

/* 0 to 3 for the keys '1' to '4', -1 for any other key. */
static int lane_of_key(int key)
{
    if (key < '1' || key > '4')
        return -1;
    return key - '1';
}

static void clamp_cursor(struct battle_ui *ui, const struct battle *b)
{
    if (b->hand_count == 0)
        ui->hand_cursor = 0;
    else if (ui->hand_cursor >= b->hand_count)
        ui->hand_cursor = b->hand_count - 1;
}

static struct move_result run_move(struct battle_ui *ui, struct battle *b,
    int force)
{
    struct ui_move *move = &ui->move;
    struct move_result none = {MOVE_ERROR, "Nothing to do."};

    if (move->action == ACTION_DRAW)
        return battle_draw(b, move->deck, force);
    if (move->action == ACTION_PLAY)
        return battle_play(b, move->hand_index, move->lane,
            move->sacrifices, force);
    if (move->action == ACTION_ITEM)
        return battle_use_item(b, move->item, move->lane, force);
    if (move->action == ACTION_BELL)
        return battle_ring_bell(b, force);
    if (move->action == ACTION_HOST_PLACE)
        return battle_host_place(b, b->db->cards[move->catalog_index].id,
            move->lane, move->to_queue, force);
    return none;
}

/* Runs the built move; a warning opens the popup, an error the status. */
static void execute(struct battle_ui *ui, struct battle *b, int force)
{
    struct move_result result = run_move(ui, b, force);

    clamp_cursor(ui, b);
    if (result.status == MOVE_WARNING) {
        ui->mode = MODE_WARNING;
        snprintf(ui->warning, sizeof(ui->warning), "%s", result.message);
        return;
    }
    to_normal(ui, result.status == MOVE_ERROR ? result.message : "");
}

static void start_move(struct battle_ui *ui, enum ui_action action,
    enum ui_mode mode)
{
    memset(&ui->move, 0, sizeof(ui->move));
    ui->move.action = action;
    ui->move.hand_index = ui->hand_cursor;
    ui->mode = mode;
    ui->status[0] = '\0';
}

static int move_cursor(struct battle_ui *ui, const struct battle *b, int key)
{
    if (key == UI_KEY_LEFT) {
        if (ui->hand_cursor > 0)
            ui->hand_cursor--;
        return 1;
    }
    if (key == UI_KEY_RIGHT) {
        if (ui->hand_cursor + 1 < b->hand_count)
            ui->hand_cursor++;
        return 1;
    }
    return 0;
}

static void end_host_turn(struct battle_ui *ui, struct battle *b)
{
    struct move_result result = battle_host_end_turn(b);

    clamp_cursor(ui, b);
    to_normal(ui, result.status == MOVE_ERROR ? result.message : "");
}

static void action_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key == 'd')
        start_move(ui, ACTION_DRAW, MODE_DRAW);
    if (key == 'p' && b->hand_count == 0)
        to_normal(ui, "The hand is empty.");
    else if (key == 'p')
        start_move(ui, ACTION_PLAY, MODE_PLAY_LANE);
    if (key == 'i' && b->item_count == 0)
        to_normal(ui, "No items left.");
    else if (key == 'i')
        start_move(ui, ACTION_ITEM, MODE_ITEM);
    if (key == 'h')
        start_move(ui, ACTION_HOST_PLACE, MODE_HOST_CARD);
    if (key == 'q')
        ui->mode = MODE_QUIT;
    if (key == 'e')
        end_host_turn(ui, b);
    if (key == 'b') {
        start_move(ui, ACTION_BELL, MODE_NORMAL);
        execute(ui, b, 0);
    }
}

static void normal_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (b->phase == PHASE_OVER && key == 'n') {
        ui->new_battle = 1;
        return;
    }
    if (!move_cursor(ui, b, key))
        action_key(ui, b, key);
}

static void draw_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key != 'm' && key != 's')
        return;
    ui->move.deck = key == 'm' ? DECK_MAIN : DECK_SIDE;
    execute(ui, b, 0);
}

static void play_lane_key(struct battle_ui *ui, struct battle *b, int key)
{
    (void)b;
    if (lane_of_key(key) < 0)
        return;
    ui->move.lane = lane_of_key(key);
    ui->move.sacrifices = 0;
    ui->mode = MODE_PLAY_SACRIFICE;
}

static void sacrifice_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key == UI_KEY_ENTER)
        execute(ui, b, 0);
    else if (lane_of_key(key) >= 0)
        ui->move.sacrifices ^= 1u << lane_of_key(key);
}

static void item_key(struct battle_ui *ui, struct battle *b, int key)
{
    char message[MOVE_MESSAGE_SIZE];
    int slot = lane_of_key(key);

    if (slot < 0 || slot >= ITEM_MAX)
        return;
    if ((size_t)slot >= b->item_count) {
        snprintf(message, sizeof(message), "No item in slot %d.", slot + 1);
        to_normal(ui, message);
        return;
    }
    ui->move.item = b->items[slot];
    if (ui->move.item == ITEM_SCISSORS)
        ui->mode = MODE_ITEM_LANE;
    else
        execute(ui, b, 0);
}

static void item_lane_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (lane_of_key(key) < 0)
        return;
    ui->move.lane = lane_of_key(key);
    execute(ui, b, 0);
}

static void host_card_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key == UI_KEY_UP && ui->catalog_cursor > 0)
        ui->catalog_cursor--;
    if (key == UI_KEY_DOWN && ui->catalog_cursor + 1 < b->db->count)
        ui->catalog_cursor++;
    if (key == UI_KEY_ENTER && b->db->count > 0) {
        ui->move.catalog_index = ui->catalog_cursor;
        ui->mode = MODE_HOST_ROW;
    }
}

static void host_row_key(struct battle_ui *ui, struct battle *b, int key)
{
    (void)b;
    if (key != 'f' && key != 'u')
        return;
    ui->move.to_queue = key == 'u';
    ui->mode = MODE_HOST_LANE;
}

static void host_lane_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (lane_of_key(key) < 0)
        return;
    ui->move.lane = lane_of_key(key);
    execute(ui, b, 0);
}

static void warning_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key == 'o')
        execute(ui, b, 1);
    else
        to_normal(ui, "Move cancelled.");
}

static void quit_key(struct battle_ui *ui, struct battle *b, int key)
{
    (void)b;
    if (key == 'y')
        ui->quit = 1;
    else
        to_normal(ui, "");
}

static const key_handler_t HANDLERS[MODE_COUNT] = {
    [MODE_NORMAL] = normal_key,
    [MODE_DRAW] = draw_key,
    [MODE_PLAY_LANE] = play_lane_key,
    [MODE_PLAY_SACRIFICE] = sacrifice_key,
    [MODE_ITEM] = item_key,
    [MODE_ITEM_LANE] = item_lane_key,
    [MODE_HOST_CARD] = host_card_key,
    [MODE_HOST_ROW] = host_row_key,
    [MODE_HOST_LANE] = host_lane_key,
    [MODE_WARNING] = warning_key,
    [MODE_QUIT] = quit_key
};

static void settings_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (key == 'w') {
        b->warnings_on = !b->warnings_on;
        to_normal(ui, b->warnings_on ? "Rule warnings: on." :
            "Rule warnings: off.");
    }
    if (key == 'q')
        ui->mode = MODE_QUIT;
}

void battle_ui_key(struct battle_ui *ui, struct battle *b, int key)
{
    if (ui->mode == MODE_QUIT) {
        quit_key(ui, b, key);
        return;
    }
    if (key == UI_KEY_TAB && ui->mode == MODE_NORMAL) {
        ui->tab = ui->tab == TAB_BATTLE ? TAB_SETTINGS : TAB_BATTLE;
        ui->status[0] = '\0';
        return;
    }
    if (ui->tab == TAB_SETTINGS)
        settings_key(ui, b, key);
    else if (key == UI_KEY_ESC && ui->mode != MODE_NORMAL)
        to_normal(ui, "Cancelled.");
    else
        HANDLERS[ui->mode](ui, b, key);
}
