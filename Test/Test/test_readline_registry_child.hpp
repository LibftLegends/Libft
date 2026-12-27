#pragma once
#include "../../Modules/ReadLine/readline_internal.hpp"
#include "../../Modules/ReadLine/readline.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/ReadLine/readline_sqlite_test_hooks.hpp"
#include <cstring>
#include <filesystem>
#include <cstdio>

namespace readline_child
{
struct calls
{
    int32_t count = 0;
    int32_t status = FT_ERR_SUCCESS;
};

static int32_t dispatch(readline_state_t *, const char *, void *data)
{
    auto &record = *static_cast<calls *>(data);
    ++record.count;
    return (record.status);
}

static int32_t replacement(readline_state_t *, const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}

static int32_t first_binding()
{
    calls record;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = rl_bind_key(31, dispatch, &record);
    const auto pending = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    if (pending || status != FT_ERR_INTERNAL)
        return (11);
    readline_state_t state;
    ft_bool handled = FT_TRUE;
    if (rl_dispatch_custom_key(&state, "", 31, &handled) != FT_ERR_SUCCESS
        || handled || record.count)
        return (12);
    if (rl_bind_key(31, dispatch, &record) != FT_ERR_SUCCESS
        || rl_dispatch_custom_key(&state, "", 31, &handled) != FT_ERR_SUCCESS
        || !handled || record.count != 1)
        return (13);
    return (rl_unbind_key(31));
}

static int32_t full_registry(ft_bool replace)
{
    calls records[64]{};
    int32_t index = 0;
    while (index < 64)
    {
        if (rl_bind_key(100 + index, dispatch, &records[index]) != FT_ERR_SUCCESS)
            return (21);
        ++index;
    }
    int32_t replaced = 0;
    if (replace && rl_bind_key(122, replacement, &replaced) != FT_ERR_SUCCESS)
        return (22);
    if (rl_bind_key(164, replacement, &replaced) != FT_ERR_INTERNAL)
        return (23);
    readline_state_t state;
    ft_bool handled = FT_TRUE;
    if (rl_dispatch_custom_key(&state, "", 164, &handled) != FT_ERR_SUCCESS || handled)
        return (24);
    index = 0;
    while (index < 64)
    {
        handled = FT_FALSE;
        if (rl_dispatch_custom_key(&state, "", 100 + index, &handled) != FT_ERR_SUCCESS || !handled)
            return (25);
        int32_t expected = 1;
        if (replace && index == 22)
            expected = 0;
        if (records[index].count != expected)
            return (26);
        ++index;
    }
    if ((replace && replaced != 1) || (!replace && replaced != 0))
        return (27);
    index = 0;
    while (index < 64)
    {
        if (rl_unbind_key(100 + index) != FT_ERR_SUCCESS)
            return (28);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int32_t binding(int32_t id)
{
    calls record;
    readline_state_t state;
    ft_bool handled = FT_TRUE;
    if (rl_bind_key(73, dispatch, &record) != FT_ERR_SUCCESS)
        return (31);
    int32_t other = 0;
    int32_t result = FT_ERR_SUCCESS;
    int32_t expected = FT_ERR_INTERNAL;
    const auto *prior = pt_recursive_mutex_fail_lock_for_test;
    if (id >= 26 && id <= 28)
        pt_recursive_mutex_fail_lock_for_test = rl_customization_mutex_for_test();
    if (id == 26)
        result = rl_bind_key(73, replacement, &other);
    else if (id == 27)
        result = rl_unbind_key(73);
    else if (id == 28)
        result = rl_dispatch_custom_key(&state, "", 73, &handled);
    else if (id == 14)
        result = rl_bind_key(73, ft_nullptr, &other);
    else if (id == 16)
    {
        expected = FT_ERR_INVALID_ARGUMENT;
        result = rl_dispatch_custom_key(&state, "", 73, ft_nullptr);
    }
    else if (id == 17)
    {
        record.status = FT_ERR_IO;
        expected = FT_ERR_IO;
        result = rl_dispatch_custom_key(&state, "", 73, &handled);
    }
    pt_recursive_mutex_fail_lock_for_test = prior;
    if (result != expected || other != 0)
        return (32);
    if (id == 17)
    {
        if (handled || record.count != 1)
            return (33);
    }
    else
    {
        if (record.count != 0 || (id == 28 && handled))
            return (34);
        handled = FT_FALSE;
        if (rl_dispatch_custom_key(&state, "", 73, &handled) != FT_ERR_SUCCESS
            || !handled || record.count != 1 || other)
            return (35);
    }
    return (rl_unbind_key(73));
}

static int32_t provider(const char *, int32_t, const char *, void *data)
{
    auto &record = *static_cast<calls *>(data);
    ++record.count;
    if (rl_completion_add_candidate("fresh") != FT_ERR_SUCCESS)
        return (FT_ERR_NO_MEMORY);
    return (record.status);
}

struct candidate_scope
{
    test_cma_failure_controller control{};
    calls original;
    calls other;

    int32_t begin()
    {
        if (rl_set_completion_callback(provider, &original) != FT_ERR_SUCCESS)
            return (0);
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
            return (0);
        return (rl_completion_add_candidate("seed") == FT_ERR_SUCCESS);
    }

    ~candidate_scope()
    {
        (void)rl_set_completion_callback(ft_nullptr, ft_nullptr);
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};

static int32_t registry_lock(int32_t id)
{
    candidate_scope scope;
    if (!scope.begin())
        return (41);
    auto &control = scope.control;
    char *seed = rl_completion_get_dynamic_match(0);
    if (!seed || control.allocation_slots != 1U)
        return (42);
    const auto attempts = control.allocation_attempts;
    int32_t result = FT_ERR_SUCCESS;
    int32_t count = -42;
    char *observed = seed;
    const auto *prior = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = rl_customization_mutex_for_test();
    if (id == 29)
        result = rl_set_completion_callback(provider, &scope.other);
    else if (id == 30)
        result = rl_completion_add_candidate("denied");
    else if (id == 31)
        rl_completion_reset_dynamic_matches();
    else if (id == 32)
        result = rl_completion_prepare_candidates("a", 1, "a", 1);
    else if (id == 33)
        result = rl_completion_get_dynamic_count(&count);
    else if (id == 34)
        observed = rl_completion_get_dynamic_match(0);
    pt_recursive_mutex_fail_lock_for_test = prior;
    if (id != 31 && id != 34 && result != FT_ERR_INTERNAL)
        return (43);
    if (count != -42 || (id == 34 && observed != ft_nullptr)
        || scope.original.count || scope.other.count)
        return (44);
    if (control.allocation_attempts != attempts || control.allocation_slots != 1U
        || control.allocations[0].memory_pointer != seed
        || rl_completion_get_dynamic_match(0) != seed || std::strcmp(seed, "seed"))
        return (45);
    if (rl_completion_get_dynamic_count(&count) != FT_ERR_SUCCESS || count != 1)
        return (46);
    if (id == 29 || id == 32)
    {
        if (rl_completion_prepare_candidates("a", 1, "a", 1) != FT_ERR_SUCCESS
            || scope.original.count != 1 || scope.other.count)
            return (47);
    }
    rl_completion_reset_dynamic_matches();
    if (control.allocation_slots != 0U)
        return (48);
    return (0);
}

static int32_t candidate(int32_t id)
{
    candidate_scope scope;
    if (!scope.begin())
        return (51);
    char *seed = rl_completion_get_dynamic_match(0);
    if (!seed)
        return (52);
    int32_t count = -1;
    auto &control = scope.control;
    if (id == 18 && rl_completion_add_candidate(ft_nullptr) != FT_ERR_INTERNAL)
        return (53);
    if (id == 19)
    {
        if (test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE) != FT_ERR_SUCCESS
            || rl_completion_add_candidate("next") != FT_ERR_INTERNAL
            || control.denied_size != 5U)
            return (54);
    }
    if (id == 20 && rl_completion_get_dynamic_count(ft_nullptr) != FT_ERR_INVALID_ARGUMENT)
        return (55);
    if (id == 211 && rl_completion_get_dynamic_match(-1))
        return (56);
    if (id == 212 && rl_completion_get_dynamic_match(1))
        return (57);
    if (id == 221 && rl_completion_prepare_candidates(ft_nullptr, 1, "a", 1) != FT_ERR_INTERNAL)
        return (58);
    if (id == 222 && rl_completion_prepare_candidates("a", 1, ft_nullptr, 1) != FT_ERR_INTERNAL)
        return (59);
    if (id == 23)
    {
        scope.original.status = FT_ERR_IO;
        if (rl_completion_prepare_candidates("a", 1, "a", 1) != FT_ERR_INTERNAL
            || scope.original.count != 1 || control.allocation_attempts != 2U)
            return (60);
        if (rl_completion_get_dynamic_count(&count) != FT_ERR_SUCCESS || count || control.allocation_slots)
            return (61);
        return (0);
    }
    if (scope.original.count || control.allocation_slots != 1U
        || rl_completion_get_dynamic_count(&count) != FT_ERR_SUCCESS || count != 1
        || rl_completion_get_dynamic_match(0) != seed || std::strcmp(seed, "seed"))
        return (62);
    if (id == 19)
    {
        if (rl_completion_add_candidate("next") != FT_ERR_SUCCESS
            || rl_completion_get_dynamic_count(&count) != FT_ERR_SUCCESS || count != 2
            || !rl_completion_get_dynamic_match(1)
            || std::strcmp(rl_completion_get_dynamic_match(1), "next"))
            return (63);
    }
    return (0);
}

struct temporary_history
{
    char folder[96]{};
    char first[128]{};
    char second[128]{};
    ft_bool owned = FT_FALSE;

    ft_bool begin()
    {
        std::snprintf(folder, sizeof(folder), "readline_child_%ld", static_cast<long>(getpid()));
        std::error_code error;
        owned = std::filesystem::create_directory(folder, error);
        if (!owned)
            return (FT_FALSE);
        std::snprintf(first, sizeof(first), "%s/first.txt", folder);
        std::snprintf(second, sizeof(second), "%s/second.txt", folder);
        return (FT_TRUE);
    }

    static ft_bool write_file(const char *path, const char *content)
    {
        FILE *file = std::fopen(path, "wb");
        if (!file)
            return (FT_FALSE);
        const auto size = std::strlen(content);
        const auto written = std::fwrite(content, 1, size, file);
        return (std::fclose(file) == 0 && written == size);
    }

    ft_bool matches(const char *expected)
    {
        FILE *file = std::fopen(first, "rb");
        if (!file)
            return (FT_FALSE);
        char bytes[128]{};
        const auto count = std::fread(bytes, 1, sizeof(bytes), file);
        std::fclose(file);
        return (count == std::strlen(expected) && std::memcmp(bytes, expected, count) == 0);
    }

    ~temporary_history()
    {
        rl_clear_history();
        if (owned)
        {
            std::error_code error;
            std::filesystem::remove(first, error);
            std::filesystem::remove(second, error);
            std::filesystem::remove(folder, error);
        }
    }
};

static ft_bool plain_selected()
{
    const char *backend = rl_history_get_backend();
    return (backend && !std::strcmp(backend, "plain-text"));
}

static ft_bool loaded(const char *text)
{
    return (rl_history_load() == FT_ERR_SUCCESS && history_count == 1
        && history[0] && std::strcmp(history[0], text) == 0);
}

static int32_t first_backend(int32_t id)
{
    if (id == 101 || id == 102 || id == 103)
    {
        if (id == 103)
        {
            if (rl_history_get_backend())
                return (70);
            return (0);
        }
        rl_update_history("prior");
        if (history_count != 1)
            return (71);
        auto *entry = history[0];
        int32_t status;
        if (id == 101)
            status = rl_history_load();
        else
            status = rl_history_save();
        const ft_bool retained = history_count == 1 && history[0] == entry;
        rl_clear_history();
        if (status != FT_ERR_INTERNAL || !retained || g_rl_backend_calls != 0)
            return (72);
        return (0);
    }
    const char path[] = "new-history.txt";
    if (id != 104 && rl_history_get_backend())
        return (73);
    test_cma_failure_controller control{};
    if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
        return (74);
    ft_size_t size = 0;
    ft_size_t attempts = 0;
    if (id == 104)
        pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    else
    {
        size = sizeof(char *);
        attempts = 1;
        if (id == 106)
        {
            size = sizeof(path);
            attempts = 2;
        }
        (void)test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, attempts);
    }
    const auto status = rl_history_set_storage_path(path);
    const auto pending = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    const auto live = control.allocation_slots;
    const auto denied = control.denied_size;
    const auto seen = control.allocation_attempts;
    (void)test_cma_failure_controller_end(control);
    if (status != FT_ERR_INTERNAL || pending || seen != attempts || denied != size || live)
        return (75);
    if (rl_history_get_backend() || rl_history_set_storage_path(path) != FT_ERR_SUCCESS
        || !plain_selected())
        return (76);
    return (0);
}

static int32_t backend(int32_t id)
{
    temporary_history files;
    if (!files.begin() || rl_history_enable_auto_save(FT_FALSE) != FT_ERR_SUCCESS
        || rl_history_set_storage_path(files.first) != FT_ERR_SUCCESS || !plain_selected())
        return (80);
    rl_update_history("draft");
    if (history_count != 1)
        return (81);
    char *prior = history[0];
    if (id == 130)
    {
        if (rl_history_load() != FT_ERR_INTERNAL || history_count != 1 || history[0] != prior
            || std::strcmp(history[0], "draft") || !files.write_file(files.first, "first\n")
            || !loaded("first"))
            return (82);
        return (0);
    }
    if (!files.write_file(files.first, "first\n") || !files.write_file(files.second, "second\n"))
        return (83);
    if (id == 124)
    {
        if (!loaded("first"))
            return (84);
        return (0);
    }
    if (id == 114 && rl_history_enable_auto_save(FT_TRUE) != FT_ERR_SUCCESS)
        return (85);
    int32_t status = FT_ERR_INTERNAL;
    const char *name = ft_nullptr;
    auto *old = pt_recursive_mutex_fail_lock_for_test;
    g_rl_backend_calls = 0;
    if (id <= 114)
        pt_recursive_mutex_fail_lock_for_test = rl_customization_mutex_for_test();
    if (id == 108)
        status = rl_history_set_backend("json", files.second);
    else if (id == 109)
        name = rl_history_get_backend();
    else if (id == 110)
        status = rl_history_set_storage_path(files.second);
    else if (id == 111)
        status = rl_history_enable_auto_save(FT_TRUE);
    else if (id == 112)
        status = rl_history_load();
    else if (id == 113)
        status = rl_history_save();
    else if (id == 114)
        rl_history_notify_updated();
    else if (id == 125)
        status = rl_history_set_backend(ft_nullptr, files.second);
    else if (id == 126)
        status = rl_history_set_backend("unknown", files.second);
    else if (id == 127)
        status = rl_history_set_backend("json", ft_nullptr);
    else if (id == 128)
    {
        test_cma_failure_controller control{};
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
            return (86);
        (void)test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
        status = rl_history_set_storage_path(files.second);
        const ft_bool exact = control.denied_size == std::strlen(files.second) + 1U
            && control.allocation_attempts == 1U && !control.allocation_slots;
        (void)test_cma_failure_controller_end(control);
        if (!exact)
            return (87);
    }
    else if (id == 129)
        status = rl_history_set_storage_path(ft_nullptr);
    else
        return (88);
    pt_recursive_mutex_fail_lock_for_test = old;
    if (id == 111)
        rl_update_history("added");
    if (status != FT_ERR_INTERNAL || name || !plain_selected()
        || !files.matches("first\n") || (id <= 114 && g_rl_backend_calls != 0))
        return (89);
    if (history[0] != prior || std::strcmp(history[0], "draft"))
        return (90);
    if (id == 114)
    {
        rl_history_notify_updated();
        if (g_rl_backend_calls != 1 || !files.matches("draft\n"))
            return (91);
        return (0);
    }
    if (!loaded("first"))
        return (92);
    if (id == 128 && (rl_history_set_storage_path(files.second) != FT_ERR_SUCCESS || !loaded("second")))
        return (93);
    return (0);
}

#if SQLITE3_AVAILABLE
struct sqlite_probe
{
    inline static thread_local sqlite_probe *current = ft_nullptr;
    test_cma_failure_controller control{};
    sqlite3 *opened = ft_nullptr;
    int32_t opens = 0;
    int32_t statements = 0;
    int32_t closes = 0;
    ft_bool fail_schema = FT_FALSE;
    ft_bool valid = FT_TRUE;
    int32_t schema_result = SQLITE_ERROR;

    static int open(const char *path, sqlite3 **database)
    {
        const auto status = sqlite3_open(path, database);
        ++current->opens;
        current->valid = current->valid && status == SQLITE_OK && *database;
        current->opened = *database;
        return (status);
    }

    static int execute(sqlite3 *database, const char *sql, sqlite3_callback callback,
        void *context, char **error)
    {
        auto &probe = *current;
        ++probe.statements;
        probe.valid = probe.valid && database == probe.opened && database
            && std::strstr(sql, "CREATE TABLE IF NOT EXISTS readline_history") == sql;
        if (probe.fail_schema)
            probe.schema_result = SQLITE_READONLY;
        else
            probe.schema_result = sqlite3_exec(database, sql, callback, context, error);
        if (probe.schema_result == SQLITE_OK)
            probe.valid = probe.valid && test_cma_failure_controller_fail_next(
                    probe.control, TEST_CMA_FAILURE_ALLOCATE) == FT_ERR_SUCCESS;
        return (probe.schema_result);
    }

    static int close(sqlite3 *database)
    {
        ++current->closes;
        current->valid = current->valid && current->opened == database;
        const auto status = sqlite3_close(database);
        current->valid = current->valid && status == SQLITE_OK;
        current->opened = ft_nullptr;
        return (status);
    }
};

static int32_t sqlite_failure(ft_bool schema)
{
    temporary_history files;
    if (!files.begin() || !files.write_file(files.first, "first\n")
        || rl_history_set_storage_path(files.first) != FT_ERR_SUCCESS)
        return (101);
    sqlite_probe probe;
    probe.fail_schema = schema;
    auto &control = probe.control;
    if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS
        || test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
        return (102);
    const auto saved = g_rl_sqlite_setup;
    sqlite_probe::current = &probe;
    g_rl_sqlite_setup = {sqlite_probe::open, sqlite_probe::execute, sqlite_probe::close};
    const auto status = rl_history_set_backend("sqlite", files.second);
    g_rl_sqlite_setup = saved;
    sqlite_probe::current = ft_nullptr;
    const auto live = control.allocation_slots;
    const auto attempts = control.allocation_attempts;
    const auto denied = control.denied_size;
    (void)test_cma_failure_controller_end(control);
    if (!probe.valid || probe.opens != 1 || probe.statements != 1 || probe.closes != 1
        || live || status != FT_ERR_INTERNAL || !plain_selected() || !loaded("first"))
        return (103);
    if (schema)
    {
        if (probe.schema_result != SQLITE_READONLY || attempts != 0U)
            return (104);
    }
    else if (probe.schema_result != SQLITE_OK || attempts != 1U || denied != sizeof(sqlite3 *))
        return (105);
    if (rl_history_set_backend("sqlite", files.second) != FT_ERR_SUCCESS
        || !rl_history_get_backend() || std::strcmp(rl_history_get_backend(), "sqlite")
        || rl_history_save() != FT_ERR_SUCCESS || !loaded("first"))
        return (106);
    return (rl_history_set_storage_path(files.first));
}
#endif

static int32_t run(int32_t id)
{
#if SQLITE3_AVAILABLE
    if (id == 506 || id == 507)
        return (sqlite_failure(id == 506));
#endif
    if (id >= 101 && id <= 106)
        return (first_backend(id));
    if ((id >= 108 && id <= 114) || (id >= 124 && id <= 130))
        return (backend(id));
    if (id == 25)
        return (first_binding());
    if (id == 15 || id == 9)
        return (full_registry(id == 9));
    if ((id >= 26 && id <= 28) || id == 14 || id == 16 || id == 17)
        return (binding(id));
    if (id >= 29 && id <= 34)
        return (registry_lock(id));
    if ((id >= 18 && id <= 20) || id == 211 || id == 212 || id == 221 || id == 222 || id == 23)
        return (candidate(id));
    return (99);
}
}
