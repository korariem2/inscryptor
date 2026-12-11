/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** card model: sigil names
*/

#include <stddef.h>
#include <string.h>
#include "card.h"

/* Display order: index i is the sigil 1 << i. */
static const char *const SIGIL_NAMES[SIGIL_COUNT] = {
    "Airborne",
    "Mighty Leap",
    "Touch of Death",
    "Fledgling",
    "Bifurcated Strike",
    "Worthy Sacrifice",
    "Many Lives",
    "Bone King"
};

unsigned int sigil_at(int index)
{
    if (index < 0 || index >= SIGIL_COUNT)
        return 0;
    return 1u << index;
}

const char *sigil_name(unsigned int sigil)
{
    for (int i = 0; i < SIGIL_COUNT; i++) {
        if (sigil == sigil_at(i))
            return SIGIL_NAMES[i];
    }
    return NULL;
}

unsigned int sigil_from_name(const char *name)
{
    if (name == NULL)
        return 0;
    for (int i = 0; i < SIGIL_COUNT; i++) {
        if (strcmp(name, SIGIL_NAMES[i]) == 0)
            return sigil_at(i);
    }
    return 0;
}
