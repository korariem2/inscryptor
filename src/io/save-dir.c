/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the save folder: names, paths, listing
*/

#include "run-file.h"

int save_name_ok(const char *name)
{
    (void)name;
    return 0;
}

int save_path(const char *dir, const char *name, char *out, size_t size)
{
    (void)dir;
    (void)name;
    (void)out;
    (void)size;
    return -1;
}

int save_exists(const char *dir, const char *name)
{
    (void)dir;
    (void)name;
    return 0;
}

int save_dir_create(const char *dir, char *err, size_t err_size)
{
    (void)dir;
    (void)err;
    (void)err_size;
    return -1;
}

size_t save_list(const char *dir, char names[][SAVE_NAME_SIZE], size_t max)
{
    (void)dir;
    (void)names;
    (void)max;
    return 0;
}
