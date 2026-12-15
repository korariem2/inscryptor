/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** deck edits: the run's copies of cards
*/

#include <stdio.h>
#include <string.h>
#include "card-check.h"
#include "run.h"

static struct move_result edit_result(enum move_status status,
    const char *name, const char *text)
{
    struct move_result result = {status, ""};

    if (name == NULL)
        snprintf(result.message, sizeof(result.message), "%s", text);
    else
        snprintf(result.message, sizeof(result.message), "%s: %s.", name,
            text);
    return result;
}

static struct move_result deck_full(void)
{
    char text[MOVE_MESSAGE_SIZE];

    snprintf(text, sizeof(text), "The deck is full (%d cards).", DECK_MAX);
    return edit_result(MOVE_ERROR, NULL, text);
}

static struct move_result name_too_long(const char *name)
{
    char text[MOVE_MESSAGE_SIZE];

    snprintf(text, sizeof(text), "a name has at most %d characters",
        CARD_NAME_SIZE - 1);
    return edit_result(MOVE_ERROR, name, text);
}

static struct move_result no_card(void)
{
    return edit_result(MOVE_ERROR, NULL, "No card at that position.");
}

/* Checks the edited copy; it replaces the deck's copy only if valid. */
static struct move_result apply(struct run *run, size_t index,
    const struct card *edited, const char *what)
{
    char reason[MOVE_MESSAGE_SIZE];

    if (card_check_stats(edited, reason, sizeof(reason)) != 0)
        return edit_result(MOVE_ERROR, run->deck[index].name, reason);
    run->deck[index] = *edited;
    return edit_result(MOVE_DONE, edited->name, what);
}

struct move_result run_deck_add(struct run *run, const struct card *base)
{
    if (run->deck_count >= DECK_MAX)
        return deck_full();
    run->deck[run->deck_count++] = *base;
    return edit_result(MOVE_DONE, base->name, "added to the deck");
}

struct move_result run_deck_remove(struct run *run, size_t index)
{
    char name[CARD_NAME_SIZE];

    if (index >= run->deck_count)
        return no_card();
    if (run->deck_count == 1)
        return edit_result(MOVE_ERROR, NULL, "The deck must keep at least "
            "one card.");
    snprintf(name, sizeof(name), "%s", run->deck[index].name);
    memmove(&run->deck[index], &run->deck[index + 1],
        (run->deck_count - index - 1) * sizeof(run->deck[0]));
    run->deck_count--;
    memset(&run->deck[run->deck_count], 0, sizeof(run->deck[0]));
    return edit_result(MOVE_DONE, name, "removed from the deck");
}

struct move_result run_card_rename(struct run *run, size_t index,
    const char *name)
{
    struct card edited;

    if (index >= run->deck_count)
        return no_card();
    if (strlen(name) >= CARD_NAME_SIZE)
        return name_too_long(run->deck[index].name);
    edited = run->deck[index];
    memset(edited.name, 0, sizeof(edited.name));
    strcpy(edited.name, name);
    return apply(run, index, &edited, "renamed");
}

struct move_result run_card_set_attack(struct run *run, size_t index,
    int attack)
{
    struct card edited;

    if (index >= run->deck_count)
        return no_card();
    edited = run->deck[index];
    edited.attack = attack;
    return apply(run, index, &edited, "ATK changed");
}

struct move_result run_card_set_health(struct run *run, size_t index,
    int health)
{
    struct card edited;

    if (index >= run->deck_count)
        return no_card();
    edited = run->deck[index];
    edited.health = health;
    return apply(run, index, &edited, "HP changed");
}

struct move_result run_card_set_cost(struct run *run, size_t index,
    enum cost_type type, int cost)
{
    struct card edited;

    if (index >= run->deck_count)
        return no_card();
    edited = run->deck[index];
    edited.cost_type = type;
    edited.cost = type == COST_FREE ? 0 : cost;
    return apply(run, index, &edited, "cost changed");
}

struct move_result run_card_toggle_sigil(struct run *run, size_t index,
    unsigned int sigil)
{
    struct card edited;

    if (index >= run->deck_count)
        return no_card();
    edited = run->deck[index];
    if (sigil == SIGIL_FLEDGLING && !(edited.sigils & sigil)
        && edited.evolves_into[0] == '\0')
        return edit_result(MOVE_ERROR, edited.name, "it has no evolved "
            "form, so it cannot get Fledgling");
    edited.sigils ^= sigil;
    return apply(run, index, &edited, (edited.sigils & sigil) ?
        "sigil added" : "sigil removed");
}

struct move_result run_card_reset(struct run *run, size_t index,
    const struct card_db *db)
{
    const struct card *base;
    char reason[MOVE_MESSAGE_SIZE];

    if (index >= run->deck_count)
        return no_card();
    base = card_db_find(db, run->deck[index].id);
    if (base == NULL) {
        snprintf(reason, sizeof(reason), "no base card \"%s\" to reset to",
            run->deck[index].id);
        return edit_result(MOVE_ERROR, run->deck[index].name, reason);
    }
    run->deck[index] = *base;
    return edit_result(MOVE_DONE, base->name, "back to the base card");
}
