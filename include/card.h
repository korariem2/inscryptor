/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** card model: costs, stats and sigils of a base card
*/

#ifndef CARD_H_
    #define CARD_H_

    #define CARD_ID_SIZE 32
    #define CARD_NAME_SIZE 32
    #define SIGIL_COUNT 8

enum cost_type {
    COST_FREE,
    COST_BLOOD,
    COST_BONES
};

enum sigil {
    SIGIL_AIRBORNE = 1 << 0,
    SIGIL_MIGHTY_LEAP = 1 << 1,
    SIGIL_TOUCH_OF_DEATH = 1 << 2,
    SIGIL_FLEDGLING = 1 << 3,
    SIGIL_BIFURCATED_STRIKE = 1 << 4,
    SIGIL_WORTHY_SACRIFICE = 1 << 5,
    SIGIL_MANY_LIVES = 1 << 6,
    SIGIL_BONE_KING = 1 << 7
};

struct card {
    char id[CARD_ID_SIZE];
    char name[CARD_NAME_SIZE];
    enum cost_type cost_type;
    int cost;
    int attack;
    int health;
    unsigned int sigils;
    char evolves_into[CARD_ID_SIZE];
};

/* Display name of one sigil flag ("Mighty Leap"), NULL if not a sigil. */
const char *sigil_name(unsigned int sigil);
/* Sigil flag from its display name, 0 if unknown. */
unsigned int sigil_from_name(const char *name);
/* Sigil flag at position index (0 to SIGIL_COUNT - 1), in display order. */
unsigned int sigil_at(int index);

#endif /* !CARD_H_ */
