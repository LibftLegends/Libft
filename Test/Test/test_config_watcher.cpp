#include "test_config_fixture.hpp"
#include "../../Modules/File/file_watch_test_hooks.hpp"
#include "../../Modules/File/open_dir.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <atomic>
#include <chrono>
#include <thread>

struct config_watch_directory
{
    config_test_file directory;
    char target[640]{};
    char sibling[640]{};
    ft_bool created = FT_FALSE;

    ft_bool prepare(ft_bool make_parent)
    {
        if (!directory.create("", "_watch_test_directory"))
            return (FT_FALSE);
        if (std::remove(directory.path) != 0)
            return (FT_FALSE);
        std::snprintf(target, sizeof(target), "%s/absent.ini", directory.path);
        std::snprintf(sibling, sizeof(sibling), "%s/sibling.ini", directory.path);
        if (!make_parent)
            return (FT_TRUE);
        created = file_create_directory(directory.path, 0700) == FT_ERR_SUCCESS;
        return (created);
    }

    ~config_watch_directory()
    {
        if (created)
        {
            (void)std::remove(sibling);
            (void)cmp_file_remove_directory(directory.path);
        }
    }
};

static void config_watch_ignore(const char *, file_watch_event_type, void *)
{
    return ;
}

// CFV-O01
FT_TEST(test_config_watch_null_filename)
{
    config_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_watch_file(ft_nullptr, config_watch_ignore, ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

// CFV-O02
FT_TEST(test_config_watch_null_callback)
{
    config_test_file file;
    config_probe probe;
    FT_ASSERT(file.create("a=1\n"));
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_watch_file(file.path, ft_nullptr, ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

// CFV-O03
FT_TEST(test_config_watch_absent_leaf)
{
    config_watch_directory directory;
    FT_ASSERT(directory.prepare(FT_TRUE));
    FT_ASSERT_EQ(0, file_exists(directory.target));
    ft_file_watch *watch = config_watch_file(directory.target, config_watch_ignore, ft_nullptr);
    FT_ASSERT(watch != ft_nullptr);
    const ft_bool started = watch->_thread.joinable() && watch->_running.load();
    watch->stop();
    const int32_t result = watch->destroy();
    delete watch;
    FT_ASSERT(started);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    return (1);
}

enum config_watch_failure
{
    CONFIG_MISSING_PARENT,
    CONFIG_DIRECTORY_NAME,
    CONFIG_WATCH_OBJECT,
    CONFIG_WATCH_CONTEXT,
    CONFIG_WATCH_PATH,
    CONFIG_WATCH_START,
    CONFIG_WATCH_WORKER
};

struct config_watch_probe
{
    inline static thread_local config_watch_probe *active = ft_nullptr;
    config_probe probe;
    file_watch_test_hooks hooks{};
    config_watch_failure target;
    ft_size_t context_size = 0U;
    ft_size_t path_attempt = 0U;
    ft_size_t launches = 0U;
    ft_bool armed = FT_FALSE;

    static void before_context(ft_size_t size)
    {
        active->context_size = size;
        if (active->target == CONFIG_WATCH_CONTEXT)
            active->armed = test_cma_failure_controller_fail_next(
                active->probe.memory, TEST_CMA_FAILURE_ALLOCATE) == FT_ERR_SUCCESS;
        return ;
    }

    static void before_path()
    {
        if (active->target == CONFIG_WATCH_PATH)
        {
            // cma_realloc on a fresh string has null storage and uses the allocation hook.
            active->path_attempt = active->probe.memory.allocation_attempts + 1U;
            active->armed = test_cma_failure_controller_fail_next(
                active->probe.memory, TEST_CMA_FAILURE_ALLOCATE) == FT_ERR_SUCCESS;
        }
        return ;
    }

    static void before_launch()
    {
        active->launches++;
        if (active->target == CONFIG_WATCH_WORKER)
            active->armed = test_cma_failure_controller_fail_next(
                active->probe.memory, TEST_CMA_FAILURE_ALLOCATE) == FT_ERR_SUCCESS;
        return ;
    }

    explicit config_watch_probe(config_watch_failure stage) : target(stage)
    {
        active = this;
        hooks.before_context = before_context;
        hooks.before_path = before_path;
        hooks.before_launch = before_launch;
        hooks.fail_start = stage == CONFIG_WATCH_START;
        g_watch_test_hooks = &hooks;
    }

    ~config_watch_probe()
    {
        g_watch_test_hooks = ft_nullptr;
        active = ft_nullptr;
    }
};

static int32_t config_test_watch_failure(config_watch_failure stage)
{
    config_watch_directory directory;
    FT_ASSERT(directory.prepare(stage != CONFIG_MISSING_PARENT));
    char *parent = file_path_dirname(directory.target);
    FT_ASSERT(parent != ft_nullptr);
    const ft_size_t path_bytes = 2U * ft_strlen_size_t(parent) + 1U;
    cma_free(parent);
    config_watch_probe fixture(stage);
    config_probe &probe = fixture.probe;
    FT_ASSERT(probe.begin());
    if (stage == CONFIG_DIRECTORY_NAME)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            probe.memory, TEST_CMA_FAILURE_ALLOCATE));
    if (stage == CONFIG_WATCH_OBJECT)
        FT_ASSERT(probe.watch(sizeof(ft_file_watch), 1U));
    ft_file_watch *watch = config_watch_file(directory.target, config_watch_ignore, ft_nullptr);
    if (watch)
    {
        watch->stop();
        (void)watch->destroy();
        delete watch;
        return (0);
    }
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    if (stage == CONFIG_DIRECTORY_NAME)
    {
        FT_ASSERT_EQ(1U, probe.memory.allocation_attempts);
        FT_ASSERT(probe.memory.denied_size > 0U);
        FT_ASSERT_EQ(0U, fixture.context_size);
    }
    if (stage == CONFIG_WATCH_OBJECT)
    {
        FT_ASSERT_EQ(sizeof(ft_file_watch), probe.memory.denied_size);
        FT_ASSERT(probe.matched_attempt > 1U);
        FT_ASSERT_EQ(0U, fixture.context_size);
    }
    if (stage == CONFIG_WATCH_CONTEXT)
    {
        FT_ASSERT(fixture.armed && fixture.context_size > 0U);
        FT_ASSERT_EQ(fixture.context_size, probe.memory.denied_size);
        FT_ASSERT_EQ(0, fixture.hooks.destroys);
    }
    if (stage == CONFIG_WATCH_PATH)
    {
        FT_ASSERT(fixture.armed);
        FT_ASSERT(probe.memory.allocation_attempts >= fixture.path_attempt);
        FT_ASSERT_EQ(path_bytes, probe.memory.denied_size);
        FT_ASSERT_EQ(1, fixture.hooks.destroys);
    }
    if (stage == CONFIG_WATCH_START || stage == CONFIG_MISSING_PARENT
        || stage == CONFIG_WATCH_WORKER)
    {
        FT_ASSERT_EQ(1, fixture.hooks.starts);
        FT_ASSERT(!fixture.hooks.fail_start);
        FT_ASSERT_EQ(1, fixture.hooks.destroys);
    }
    else
        FT_ASSERT_EQ(0, fixture.hooks.starts);
    if (stage == CONFIG_WATCH_WORKER)
    {
        FT_ASSERT(fixture.armed);
        FT_ASSERT_EQ(1U, fixture.launches);
        FT_ASSERT_EQ(sizeof(ft_thread::start_payload), probe.memory.denied_size);
        FT_ASSERT_EQ(1, fixture.hooks.stops);
    }
    else
        FT_ASSERT_EQ(0U, fixture.launches);
    return (1);
}

// CFV-O04
FT_TEST(test_config_missing_parent_failure)
{
    return (config_test_watch_failure(CONFIG_MISSING_PARENT));
}

// CFV-L01
FT_TEST(test_config_directory_name_failure)
{
    return (config_test_watch_failure(CONFIG_DIRECTORY_NAME));
}

// CFV-L02
FT_TEST(test_config_watch_object_failure)
{
    return (config_test_watch_failure(CONFIG_WATCH_OBJECT));
}

// CFV-L03
FT_TEST(test_config_watch_context_failure)
{
    return (config_test_watch_failure(CONFIG_WATCH_CONTEXT));
}

// CFWR-01
FT_TEST(test_config_watch_path_failure)
{
    return (config_test_watch_failure(CONFIG_WATCH_PATH));
}

// CFWR-02
FT_TEST(test_config_watch_start_failure)
{
    return (config_test_watch_failure(CONFIG_WATCH_START));
}

// CFWR-03
FT_TEST(test_config_watch_worker_failure)
{
    return (config_test_watch_failure(CONFIG_WATCH_WORKER));
}

static std::atomic<void *> g_config_notification{ft_nullptr};

static void config_watch_record(const char *path, file_watch_event_type type, void *user_data)
{
    const char *expected = static_cast<const char *>(user_data);
    if (path && expected && ft_strcmp(path, expected) == 0
        && (type == FILE_WATCH_EVENT_CREATE || type == FILE_WATCH_EVENT_MODIFY))
        g_config_notification.store(user_data);
    return ;
}

// CFWR-04
FT_TEST(test_config_watch_sibling_forwards_user_data)
{
    config_watch_directory directory;
    FT_ASSERT(directory.prepare(FT_TRUE));
#if defined(__APPLE__) || defined(__FreeBSD__)
    // kqueue reports the watched directory when no leaf name is available.
    char *expected = directory.directory.path;
#else
    char expected[] = "sibling.ini";
#endif
    g_config_notification.store(ft_nullptr);
    ft_file_watch *watch = config_watch_file(directory.target, config_watch_record, expected);
    FT_ASSERT(watch != ft_nullptr);
    const int32_t written = file_write_all(directory.sibling, "a=1\n", 4U);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(4);
    while (!g_config_notification.load() && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    watch->stop();
    const int32_t destroyed = watch->destroy();
    delete watch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, written);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT(g_config_notification.exchange(ft_nullptr) == expected);
    return (1);
}
