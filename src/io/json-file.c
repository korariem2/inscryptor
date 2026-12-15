/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** reading and parsing a JSON file, with a message for the host on error
*/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "json-file.h"

static void set_error(char *err, size_t err_size, const char *message,
    const char *path)
{
    if (err != NULL && err_size > 0)
        snprintf(err, err_size, "%s: %s", path, message);
}

static char *read_text(FILE *file)
{
    char *text = NULL;
    long size = -1;

    if (fseek(file, 0, SEEK_END) == 0)
        size = ftell(file);
    if (size < 0 || fseek(file, 0, SEEK_SET) != 0)
        return NULL;
    text = malloc((size_t)size + 1);
    if (text == NULL)
        return NULL;
    if (fread(text, 1, (size_t)size, file) != (size_t)size) {
        free(text);
        return NULL;
    }
    text[size] = '\0';
    return text;
}

static char *read_file(const char *path, char *err, size_t err_size)
{
    FILE *file = fopen(path, "rb");
    char *text;

    if (file == NULL) {
        set_error(err, err_size, strerror(errno), path);
        return NULL;
    }
    text = read_text(file);
    fclose(file);
    if (text == NULL)
        set_error(err, err_size, "cannot read the file", path);
    return text;
}

static int error_line(const char *text)
{
    const char *where = cJSON_GetErrorPtr();
    int line = 1;

    for (const char *c = text; where != NULL && c < where && *c; c++)
        line += *c == '\n';
    return line;
}

cJSON *json_file_load(const char *path, char *err, size_t err_size)
{
    char message[64];
    char *text = read_file(path, err, err_size);
    cJSON *root;

    if (text == NULL)
        return NULL;
    root = cJSON_Parse(text);
    if (root == NULL) {
        snprintf(message, sizeof(message), "invalid JSON near line %d",
            error_line(text));
        set_error(err, err_size, message, path);
    }
    free(text);
    return root;
}
