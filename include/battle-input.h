/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Battle tab input: a key-driven state machine (no ncurses here)
*/

#ifndef BATTLE_INPUT_H_
    #define BATTLE_INPUT_H_

    #include <stddef.h>
    #include "battle.h"

/* Special keys; plain characters are passed as themselves. */
enum ui_key {
    UI_KEY_LEFT = 1000,
    UI_KEY_RIGHT,
    UI_KEY_UP,
    UI_KEY_DOWN,
    UI_KEY_ENTER,
    UI_KEY_ESC,
    UI_KEY_TAB
};

enum ui_tab {
    TAB_BATTLE,
    TAB_SETTINGS
};

enum ui_mode {
    MODE_NORMAL,
    MODE_DRAW,
    MODE_PLAY_LANE,
    MODE_PLAY_SACRIFICE,
    MODE_ITEM,
    MODE_ITEM_LANE,
    MODE_HOST_CARD,
    MODE_HOST_ROW,
    MODE_HOST_LANE,
    MODE_WARNING,
    MODE_QUIT,
    MODE_COUNT
};

enum ui_action {
    ACTION_NONE,
    ACTION_DRAW,
    ACTION_PLAY,
    ACTION_ITEM,
    ACTION_HOST_PLACE,
    ACTION_BELL
};

/* A move being built by the prompts, kept while a warning is shown. */
struct ui_move {
    enum ui_action action;
    enum deck_choice deck;
    size_t hand_index;
    int lane;
    unsigned int sacrifices;
    enum item item;
    size_t catalog_index;
    int to_queue;
};

struct battle_ui {
    enum ui_tab tab;
    enum ui_mode mode;
    size_t hand_cursor;
    size_t catalog_cursor;
    struct ui_move move;
    char status[MOVE_MESSAGE_SIZE];
    char warning[MOVE_MESSAGE_SIZE];
    int quit;
    int new_battle;
};

void battle_ui_init(struct battle_ui *ui);
/* Handles one key: moves prompts forward and calls the battle engine. */
void battle_ui_key(struct battle_ui *ui, struct battle *b, int key);

#endif /* !BATTLE_INPUT_H_ */
