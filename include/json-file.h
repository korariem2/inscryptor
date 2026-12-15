/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** reading and parsing a JSON file, with a message for the host on error
*/

#ifndef JSON_FILE_H_
    #define JSON_FILE_H_

    #include <stddef.h>
    #include "cJSON.h"

/*
** Reads and parses the JSON file at path. Returns the root (free it with
** cJSON_Delete), or NULL with a message in err (file missing, unreadable,
** or invalid JSON with the line where it breaks).
*/
cJSON *json_file_load(const char *path, char *err, size_t err_size);

#endif /* !JSON_FILE_H_ */
