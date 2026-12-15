/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for saving and loading runs, and the save folder
*/

#include <criterion/criterion.h>
#include <stdio.h>
#include <string.h>
#include "battle-helpers.h"
#include "run-file.h"
#include "run-helpers.h"

static struct starter_deck starter;
static struct run run;
static char dir[128];

static void assert_runs_equal(const struct run *a, const struct run *b)
{
    cr_assert_eq(a->deck_count, b->deck_count);
    for (size_t i = 0; i < a->deck_count; i++)
        cr_assert(memcmp(&a->deck[i], &b->deck[i], sizeof(a->deck[i])) == 0,
            "card %zu differs (%s / %s)", i, a->deck[i].name,
            b->deck[i].name);
    cr_assert_eq(a->item_count, b->item_count);
    for (size_t i = 0; i < a->item_count; i++)
        cr_assert_eq(a->items[i], b->items[i]);
    cr_assert_eq(a->teeth, b->teeth);
    cr_assert_eq(a->lives, b->lives);
}

static void assert_done(struct move_result result)
{
    cr_assert_eq(result.status, MOVE_DONE, "refused: %s", result.message);
}

static void edited_run(void)
{
    test_starter(&starter);
    run_new(&run, &starter);
    assert_done(run_card_rename(&run, 0, "Sir Stoat"));
    assert_done(run_card_set_health(&run, 0, 9));
    assert_done(run_card_toggle_sigil(&run, 0, SIGIL_AIRBORNE));
    assert_done(run_card_toggle_sigil(&run, 0, SIGIL_BONE_KING));
    assert_done(run_card_toggle_sigil(&run, 2, SIGIL_FLEDGLING));
    assert_done(run_card_set_cost(&run, 3, COST_FREE, 0));
    run.teeth = 3;
    run.lives = 1;
}

static void expect_load_error(const char *file, const char *text,
    const char *word)
{
    char path[SAVE_PATH_SIZE];
    char err[256] = {0};
    struct run loaded = run;
    int status;

    write_file(dir, file, text);
    snprintf(path, sizeof(path), "%s/%s", dir, file);
    status = run_file_load(path, test_db(), &loaded, err, sizeof(err));
    cr_assert_eq(status, -1, "%s should not load", file);
    cr_assert_not_null(strstr(err, word), "%s: \"%s\"", word, err);
    assert_runs_equal(&loaded, &run);
}

Test(run_file, save_then_load_gives_the_same_run)
{
    char path[SAVE_PATH_SIZE];
    char err[256] = {0};
    struct run loaded;

    fresh_dir("save-load", dir, sizeof(dir));
    edited_run();
    cr_assert_eq(save_dir_create(dir, err, sizeof(err)), 0, "%s", err);
    cr_assert_eq(save_path(dir, "demo", path, sizeof(path)), 0);
    cr_assert_eq(run_file_save(path, &run, err, sizeof(err)), 0, "%s", err);
    memset(&loaded, 0, sizeof(loaded));
    cr_assert_eq(run_file_load(path, test_db(), &loaded, err, sizeof(err)),
        0, "%s", err);
    assert_runs_equal(&loaded, &run);
    remove_dir(dir);
}

Test(run_file, broken_saves_are_refused_with_a_message)
{
    static const char card[] = "{\"id\": \"stoat\", \"name\": \"Stoat\", "
        "\"cost_type\": \"blood\", \"cost\": 1, \"attack\": 1, \"health\": 3, "
        "\"sigils\": [], \"evolves_into\": null}";
    char text[1024];

    fresh_dir("broken", dir, sizeof(dir));
    edited_run();
    expect_load_error("json.json", "{ \"lives\": ", "invalid JSON");
    snprintf(text, sizeof(text), "{\"version\": 1, \"lives\": 0, \"teeth\": 0,"
        " \"items\": [], \"deck\": [%s]}", card);
    expect_load_error("lives.json", text, "lives");
    snprintf(text, sizeof(text), "{\"version\": 1, \"lives\": 1, \"teeth\": "
        "-2, \"items\": [], \"deck\": [%s]}", card);
    expect_load_error("teeth.json", text, "teeth");
    snprintf(text, sizeof(text), "{\"version\": 1, \"lives\": 1, \"teeth\": 0,"
        " \"items\": [\"Pliers\", \"Pliers\", \"Pliers\", \"Pliers\"], "
        "\"deck\": [%s]}", card);
    expect_load_error("items.json", text, "items");
    remove_dir(dir);
}

Test(run_file, bad_deck_or_version_is_refused)
{
    static const char card[] = "{\"id\": \"stoat\", \"name\": \"Stoat\", "
        "\"cost_type\": \"blood\", \"cost\": 1, \"attack\": 1, \"health\": 3, "
        "\"sigils\": [], \"evolves_into\": null}";
    char text[1024];

    fresh_dir("broken-deck", dir, sizeof(dir));
    edited_run();
    expect_load_error("empty.json", "{\"version\": 1, \"lives\": 1, "
        "\"teeth\": 0, \"items\": [], \"deck\": []}", "empty");
    snprintf(text, sizeof(text), "{\"version\": 2, \"lives\": 1, \"teeth\": 0,"
        " \"items\": [], \"deck\": [%s]}", card);
    expect_load_error("version.json", text, "version");
    remove_dir(dir);
}

Test(run_file, card_errors_name_the_card)
{
    fresh_dir("cards", dir, sizeof(dir));
    edited_run();
    expect_load_error("ghost.json", "{\"version\": 1, \"lives\": 1, "
        "\"teeth\": 0, \"items\": [], \"deck\": [{\"id\": \"ghost\", "
        "\"name\": \"Ghost\", \"cost_type\": \"free\", \"cost\": 0, "
        "\"attack\": 1, \"health\": 1, \"sigils\": [], \"evolves_into\": "
        "null}]}", "ghost");
    expect_load_error("hp.json", "{\"version\": 1, \"lives\": 1, "
        "\"teeth\": 0, \"items\": [], \"deck\": [{\"id\": \"stoat\", "
        "\"name\": \"Stoat\", \"cost_type\": \"blood\", \"cost\": 1, "
        "\"attack\": 1, \"health\": 0, \"sigils\": [], \"evolves_into\": "
        "null}]}", "health");
    expect_load_error("evolution.json", "{\"version\": 1, \"lives\": 1, "
        "\"teeth\": 0, \"items\": [], \"deck\": [{\"id\": \"stoat\", "
        "\"name\": \"Stoat\", \"cost_type\": \"blood\", \"cost\": 1, "
        "\"attack\": 1, \"health\": 3, \"sigils\": [\"Fledgling\"], "
        "\"evolves_into\": \"ghost\"}]}", "ghost");
    remove_dir(dir);
}

Test(run_file, missing_file_names_the_file)
{
    char err[256] = {0};

    cr_assert_eq(run_file_load("tests/tmp-none/nothing.json", test_db(),
        &run, err, sizeof(err)), -1);
    cr_assert_not_null(strstr(err, "nothing.json"), "message: %s", err);
}

Test(run_file, save_names)
{
    char path[SAVE_PATH_SIZE];

    cr_assert(save_name_ok("demo"));
    cr_assert(save_name_ok("Run_2-b"));
    cr_assert(save_name_ok("abcdefghijklmnopqrstuvwxyz012345"));
    cr_assert_not(save_name_ok("abcdefghijklmnopqrstuvwxyz0123456"));
    cr_assert_not(save_name_ok(""));
    cr_assert_not(save_name_ok("../x"));
    cr_assert_not(save_name_ok("a b"));
    cr_assert_not(save_name_ok("x.json"));
    cr_assert_eq(save_path("saves", "demo", path, sizeof(path)), 0);
    cr_assert_str_eq(path, "saves/demo.json");
    cr_assert_eq(save_path("saves", "demo", path, 8), -1);
}

Test(run_file, list_is_sorted_and_only_holds_saves)
{
    char names[8][SAVE_NAME_SIZE];
    char err[256] = {0};

    fresh_dir("list", dir, sizeof(dir));
    cr_assert_eq(save_list(dir, names, 8, err, sizeof(err)), 0);
    cr_assert_eq(save_dir_create(dir, err, sizeof(err)), 0, "%s", err);
    cr_assert_eq(save_dir_create(dir, err, sizeof(err)), 0, "%s", err);
    write_file(dir, "zed.json", "{}");
    write_file(dir, "alpha.json", "{}");
    write_file(dir, "notes.txt", "x");
    write_file(dir, "bad name.json", "{}");
    cr_assert_eq(save_list(dir, names, 8, err, sizeof(err)), 2);
    cr_assert_str_eq(names[0], "alpha");
    cr_assert_str_eq(names[1], "zed");
    cr_assert_eq(save_list(dir, names, 1, err, sizeof(err)), 1);
    cr_assert_str_eq(names[0], "alpha");
    cr_assert(save_exists(dir, "zed"));
    cr_assert_not(save_exists(dir, "beta"));
    remove_dir(dir);
}

Test(run_file, failed_write_keeps_the_old_save)
{
    char path[SAVE_PATH_SIZE];
    char text[64] = {0};
    char err[256] = {0};
    FILE *file;

    fresh_dir("write", dir, sizeof(dir));
    edited_run();
    write_file(dir, "keep.json.tmp/inside", "x");
    write_file(dir, "keep.json", "old save");
    snprintf(path, sizeof(path), "%s/keep.json", dir);
    cr_assert_eq(run_file_save(path, &run, err, sizeof(err)), -1);
    cr_assert_not_null(strstr(err, "keep.json"), "%s", err);
    file = fopen(path, "r");
    cr_assert_not_null(file);
    cr_assert_not_null(fgets(text, sizeof(text), file));
    fclose(file);
    cr_assert_str_eq(text, "old save");
    remove_dir(dir);
}

Test(run_file, unreadable_folder_is_an_error)
{
    char names[8][SAVE_NAME_SIZE];
    char err[256] = {0};

    fresh_dir("not-dir", dir, sizeof(dir));
    write_file(dir, "plain", "x");
    strcat(dir, "/plain");
    cr_assert_eq(save_list(dir, names, 8, err, sizeof(err)), -1);
    cr_assert_not_null(strstr(err, "plain"), "%s", err);
    dir[strlen(dir) - strlen("/plain")] = '\0';
    remove_dir(dir);
}
