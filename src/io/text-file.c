/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** writing a whole text file safely (temporary file, then rename)
*/

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "text-file.h"

#define TEMP_PATH_SIZE 512

/* Writes text into a new file at path; 0, or -1 (file may be partial). */
static int write_file(const char *path, const char *text)
{
    FILE *file = fopen(path, "w");
    int status = 0;

    if (file == NULL)
        return -1;
    if (fputs(text, file) < 0 || fputc('\n', file) == EOF)
        status = -1;
    if (fclose(file) != 0)
        status = -1;
    return status;
}

int text_file_write(const char *path, const char *text, char *err,
    size_t err_size)
{
    char temp[TEMP_PATH_SIZE];

    snprintf(temp, sizeof(temp), "%s.tmp", path);
    errno = 0;
    if (write_file(temp, text) == 0 && rename(temp, path) == 0)
        return 0;
    snprintf(err, err_size, "Cannot save to %s: %s", path,
        errno != 0 ? strerror(errno) : "write error");
    remove(temp);
    return -1;
}
