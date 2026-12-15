/*
** EPITECH PROJECT, 2026
** inscryptor
** File description:
** tests for loading and saving the stock
*/

#include <criterion/criterion.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "battle-helpers.h"
#include "run-helpers.h"
#include "stock-file.h"

static char dir[128];
static char path[256];

static void filled_stock(struct stock *stock)
{
    struct card stoat = test_card("stoat");

    stock_init(stock);
    stock_add_category(stock, "Cards");
    stock_add_category(stock, "Gear");
    stock_add_card(stock, 0, &stoat, 2);
    stock_add_item(stock, 1, ITEM_SCISSORS, 1);
    stock_add_other(stock, 1, "Bell", 1);
}

static void expect_error(const char *text, const char *word)
{
    struct stock stock;
    char err[256] = {0};

    write_file(dir, "stock.json", text);
    cr_assert_eq(stock_file_load(path, test_db(), &stock, err, sizeof(err)),
        -1, "should not load: %s", text);
    cr_assert_not_null(strstr(err, word), "%s: \"%s\"", word, err);
    cr_assert_not_null(strstr(err, "stock.json"), "%s", err);
}

/* Each test has its own folder: Criterion runs tests in parallel. */
static void use_dir(const char *tag)
{
    fresh_dir(tag, dir, sizeof(dir));
    snprintf(path, sizeof(path), "%s/stock.json", dir);
}

Test(stock_file, save_then_load_is_identical)
{
    struct stock saved;
    struct stock loaded;
    char err[256] = {0};

    use_dir("stock-same");
    filled_stock(&saved);
    write_file(dir, "keep", "");
    cr_assert_eq(stock_file_save(path, &saved, err, sizeof(err)), 0, "%s",
        err);
    cr_assert_eq(stock_file_load(path, test_db(), &loaded, err,
        sizeof(err)), 0, "%s", err);
    cr_assert_eq(loaded.category_count, 2);
    cr_assert_str_eq(loaded.categories[1], "Gear");
    cr_assert_eq(loaded.entry_count, 3);
    for (size_t i = 0; i < 3; i++)
        cr_assert(memcmp(&loaded.entries[i], &saved.entries[i],
            sizeof(saved.entries[i])) == 0, "entry %zu differs", i);
    remove_dir(dir);
}

Test(stock_file, missing_file_is_an_empty_stock)
{
    struct stock stock;
    char err[256] = {0};

    use_dir("stock-missing");
    filled_stock(&stock);
    cr_assert_eq(stock_file_load(path, test_db(), &stock, err, sizeof(err)),
        0, "%s", err);
    cr_assert_eq(stock.entry_count, 0);
    cr_assert_eq(stock.category_count, 0);
}

Test(stock_file, an_unreadable_file_is_an_error)
{
    struct stock stock;
    char err[256] = {0};

    use_dir("stock-locked");
    write_file(dir, "stock.json", "{}");
    chmod(dir, 0);
    cr_assert_eq(stock_file_load(path, test_db(), &stock, err, sizeof(err)),
        -1);
    chmod(dir, 0700);
    cr_assert_not_null(strstr(err, "stock.json"), "%s", err);
    remove_dir(dir);
}

Test(stock_file, broken_files_are_refused)
{
    use_dir("stock-broken");
    expect_error("{ nope", "invalid JSON");
    expect_error("{\"version\": 2, \"categories\": [], \"entries\": []}",
        "version");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"B\", \"kind\": \"other\", \"name\": \"Bell\", "
        "\"quantity\": 1}]}", "No category");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"A\", \"kind\": \"card\", \"card\": \"ghost\", "
        "\"quantity\": 1}]}", "ghost");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"A\", \"kind\": \"item\", \"item\": \"Magnet\", "
        "\"quantity\": 1}]}", "Magnet");
    remove_dir(dir);
}

Test(stock_file, bad_values_are_refused)
{
    use_dir("stock-values");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"A\", \"kind\": \"other\", \"name\": \"Bell\", "
        "\"quantity\": 1000}]}", "999");
    expect_error("{\"version\": 1, \"categories\": [\"A\", \"A\"], "
        "\"entries\": []}", "already");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"A\", \"kind\": \"thing\", \"quantity\": 1}]}",
        "kind");
    remove_dir(dir);
}

Test(stock_file, numbers_must_be_exact)
{
    use_dir("stock-numbers");
    expect_error("{\"version\": 1.7, \"categories\": [], \"entries\": []}",
        "version");
    expect_error("{\"version\": 1, \"categories\": [\"A\"], \"entries\": "
        "[{\"category\": \"A\", \"kind\": \"other\", \"name\": \"Bell\", "
        "\"quantity\": 1e12}]}", "999");
    remove_dir(dir);
}
