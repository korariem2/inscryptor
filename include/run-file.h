/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** saving and loading runs, and the save folder
*/

#ifndef RUN_FILE_H_
    #define RUN_FILE_H_

    #include <stddef.h>
    #include "run.h"

    #define SAVE_DIR "saves"
    #define SAVE_VERSION 1
    #define SAVE_NAME_MAX 32
    #define SAVE_NAME_SIZE (SAVE_NAME_MAX + 1)
    #define SAVE_PATH_SIZE 256

/*
** Writes the run as JSON:
** {"version": 1, "lives": 1, "teeth": 0, "items": [...], "deck": [...]}
** (deck cards in the format of data/cards.json). Returns 0, or -1 with a
** message for the host in err.
*/
int run_file_save(const char *path, const struct run *run, char *err,
    size_t err_size);
/*
** Reads a run saved by run_file_save. Every card id must exist in db.
** Returns 0, or -1 with a message in err (run left unchanged).
*/
int run_file_load(const char *path, const struct card_db *db,
    struct run *run, char *err, size_t err_size);

/* 1 if name is 1 to 32 letters, digits, '-' or '_'. */
int save_name_ok(const char *name);
/* "<dir>/<name>.json" into out. Returns 0, or -1 if it does not fit. */
int save_path(const char *dir, const char *name, char *out, size_t size);
/* 1 if a save with this name exists in dir. */
int save_exists(const char *dir, const char *name);
/* Creates dir if missing. Returns 0, or -1 with a message in err. */
int save_dir_create(const char *dir, char *err, size_t err_size);
/*
** Names (without ".json") of the saves in dir, sorted, at most max.
** Returns how many (0 if dir does not exist yet), or -1 with a message
** in err if dir cannot be read.
*/
int save_list(const char *dir, char names[][SAVE_NAME_SIZE], size_t max,
    char *err, size_t err_size);

#endif /* !RUN_FILE_H_ */
