/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** writing a whole text file safely (temporary file, then rename)
*/

#ifndef TEXT_FILE_H_
    #define TEXT_FILE_H_

    #include <stddef.h>

/*
** Writes text and a newline to "<path>.tmp", then renames it over path:
** if anything fails, the old file at path is left as it was. Returns 0,
** or -1 with a message naming path in err.
*/
int text_file_write(const char *path, const char *text, char *err,
    size_t err_size);

#endif /* !TEXT_FILE_H_ */
