/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** Events tab input: pick an event, then its cards and choices
*/

#ifndef EVENTS_INPUT_H_
    #define EVENTS_INPUT_H_

    #include "battle-input.h"
    #include "events.h"

enum events_mode {
    EVENTS_MODE_MENU,
    EVENTS_MODE_PICK,
    EVENTS_MODE_PICK_SECOND,
    EVENTS_MODE_CONFIRM,
    EVENTS_MODE_CAMPFIRE,
    EVENTS_MODE_ITEMS,
    EVENTS_MODE_COUNT
};

enum event_kind {
    EVENT_NONE,
    EVENT_SACRIFICE,
    EVENT_CAMPFIRE,
    EVENT_ITEMS,
    EVENT_DUPLICATE,
    EVENT_MERGE
};

/* What an event works on; battle_in_progress refuses every event. */
struct events_context {
    struct run *run;
    const struct stock *stock;
    struct rng *rng;
    int battle_in_progress;
};

struct events_ui {
    enum events_mode mode;
    enum event_kind event;
    size_t cursor;
    size_t first;
    struct campfire_visit visit;
    enum item offer[ITEM_OFFER_COUNT];
    size_t offer_count;
    int campfire_used;
    char status[MOVE_MESSAGE_SIZE];
};

void events_ui_init(struct events_ui *ui);
/*
** A battle starts: the campfire can be visited again and the next Items
** event draws a new offer.
*/
void events_ui_new_battle(struct events_ui *ui);
void events_ui_key(struct events_ui *ui, const struct events_context *ctx,
    int key);

#endif /* !EVENTS_INPUT_H_ */
