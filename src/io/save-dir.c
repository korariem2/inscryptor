/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** the save folder: names, paths, listing
*/

#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "run-file.h"

#define SAVE_EXTENSION ".json"
#define DIR_MODE 0755

int save_name_ok(const char *name)
{
    size_t length = strlen(name);

    if (length == 0 || length > SAVE_NAME_MAX)
        return 0;
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)name[i]) && name[i] != '-'
            && name[i] != '_')
            return 0;
    }
    return 1;
}

int save_path(const char *dir, const char *name, char *out, size_t size)
{
    int length = snprintf(out, size, "%s/%s%s", dir, name, SAVE_EXTENSION);

    if (length < 0 || (size_t)length >= size)
        return -1;
    return 0;
}

int save_exists(const char *dir, const char *name)
{
    char path[SAVE_PATH_SIZE];

    if (save_path(dir, name, path, sizeof(path)) != 0)
        return 0;
    return access(path, F_OK) == 0;
}

int save_dir_create(const char *dir, char *err, size_t err_size)
{
    struct stat info;

    if (stat(dir, &info) == 0 && S_ISDIR(info.st_mode))
        return 0;
    if (mkdir(dir, DIR_MODE) == 0)
        return 0;
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "Cannot create the folder %s: %s", dir,
            strerror(errno));
    return -1;
}

/* The save name of a file name ("demo.json" -> "demo"), or 0 if none. */
static int name_of_file(const char *file, char *name)
{
    size_t length = strlen(file);
    size_t extension = strlen(SAVE_EXTENSION);

    if (length <= extension || length - extension > SAVE_NAME_MAX
        || strcmp(file + length - extension, SAVE_EXTENSION) != 0)
        return 0;
    memcpy(name, file, length - extension);
    name[length - extension] = '\0';
    return save_name_ok(name);
}

/* Inserts name in the sorted list, keeping at most max names. */
static size_t insert_sorted(char names[][SAVE_NAME_SIZE], size_t count,
    size_t max, const char *name)
{
    size_t at = 0;

    while (at < count && strcmp(names[at], name) < 0)
        at++;
    if (at >= max)
        return count;
    if (count == max)
        count--;
    memmove(names[at + 1], names[at], (count - at) * SAVE_NAME_SIZE);
    strcpy(names[at], name);
    return count + 1;
}

/* 0 if the folder does not exist yet, else -1 with the reason. */
static int list_error(const char *dir, char *err, size_t err_size)
{
    if (errno == ENOENT)
        return 0;
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "Cannot read the folder %s: %s", dir,
            strerror(errno));
    return -1;
}

int save_list(const char *dir, char names[][SAVE_NAME_SIZE], size_t max,
    char *err, size_t err_size)
{
    DIR *folder = opendir(dir);
    struct dirent *entry;
    char name[SAVE_NAME_SIZE];
    size_t count = 0;

    if (folder == NULL)
        return list_error(dir, err, err_size);
    entry = readdir(folder);
    while (entry != NULL && max > 0) {
        if (name_of_file(entry->d_name, name))
            count = insert_sorted(names, count, max, name);
        entry = readdir(folder);
    }
    closedir(folder);
    return (int)count;
}
