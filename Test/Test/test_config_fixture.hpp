#ifndef TEST_CONFIG_FIXTURE_HPP
# define TEST_CONFIG_FIXTURE_HPP

# include "../test_internal.hpp"
# include "../../Modules/Config/config_test_hooks.hpp"
# include "../../Modules/File/file_utils.hpp"
# include "../../Modules/PThread/pthread_internal.hpp"
# include "../../Modules/CMA/cma_internal.hpp"
# include "../../Modules/System_utils/test_system_utils_runner.hpp"
# include "test_cma_failure_injection.hpp"
# include <cstdio>
# include <cstring>

struct config_test_file
{
    char path[544]{};

    ft_bool create(const char *contents, const char *suffix = ".ini")
    {
        char base[512]{};
        const int32_t descriptor = test_create_temp_file_from_template(
            base, sizeof(base), "config_case_XXXXXX");
        if (descriptor < 0)
            return (FT_FALSE);
        if (file_close_descriptor(descriptor) != FT_ERR_SUCCESS)
        {
            std::remove(base);
            return (FT_FALSE);
        }
        std::snprintf(path, sizeof(path), "%s%s", base, suffix);
        if (std::rename(base, path) != 0)
        {
            std::remove(base);
            path[0] = '\0';
            return (FT_FALSE);
        }
        return (write(contents));
    }

    ft_bool write(const char *contents)
    {
        FILE *file = std::fopen(path, "wb");
        if (!file)
            return (FT_FALSE);
        const std::size_t length = std::strlen(contents);
        const std::size_t written = std::fwrite(contents, 1U, length, file);
        return (std::fclose(file) == 0 && written == length);
    }

    ~config_test_file()
    {
        if (path[0])
            std::remove(path);
    }
};

struct config_probe
{
    test_cma_failure_controller memory{};
    inline static thread_local config_probe *active = ft_nullptr;
    ft_size_t target_entry = 0U;
    ft_size_t entries = 0U;
    ft_bool native = FT_FALSE;
    ft_bool fields_ready = FT_FALSE;
    ft_bool armed = FT_FALSE;

    decltype(memory.hooks.allocate) allocate = ft_nullptr;
    decltype(memory.hooks.reallocate) resize = ft_nullptr;
    ft_size_t target_size = 0U;
    ft_size_t occurrence = 0U;
    ft_size_t hits = 0U;
    ft_size_t matched_attempt = 0U;
    ft_size_t resize_requests[4]{};
    ft_size_t resize_count = 0U;
    ft_bool deny_growth = FT_FALSE;

    static void *observe(ft_size_t size, void *context)
    {
        if (size == active->target_size)
        {
            active->hits++;
            active->matched_attempt = active->memory.allocation_attempts + 1U;
            if (active->hits == active->occurrence)
                (void)test_cma_failure_controller_fail_next(active->memory,
                    TEST_CMA_FAILURE_ALLOCATE);
        }
        return (active->allocate(size, context));
    }

    static void *observe_resize(void *memory_pointer, ft_size_t size, void *context)
    {
        if (active->resize_count < 4U)
            active->resize_requests[active->resize_count] = size;
        active->resize_count++;
        if (active->deny_growth)
            (void)test_cma_failure_controller_fail_next(active->memory,
                TEST_CMA_FAILURE_REALLOCATE);
        return (active->resize(memory_pointer, size, context));
    }

    ft_bool watch(ft_size_t size, ft_size_t ordinal = 0U)
    {
        allocate = memory.hooks.allocate;
        resize = memory.hooks.reallocate;
        memory.hooks.allocate = observe;
        memory.hooks.reallocate = observe_resize;
        target_size = size;
        occurrence = ordinal;
        return (cma_set_backend(&memory.hooks) == FT_ERR_SUCCESS);
    }

    static void before_entry(config_entry *entry)
    {
        active->entries++;
        if (active->entries != active->target_entry)
            return ;
        active->fields_ready = entry->key && entry->value && !entry->mutex;
        if (!active->native)
            active->armed = test_cma_failure_controller_fail_next(
                active->memory, TEST_CMA_FAILURE_ALLOCATE) == FT_ERR_SUCCESS;
        return ;
    }

    static void before_native()
    {
        if (active->native && active->entries == active->target_entry)
        {
            active->armed = FT_TRUE;
            pt_mutex_fail_native_allocation_for_test = true;
        }
        return ;
    }

    void fail_entry(ft_size_t index, ft_bool deny_native)
    {
        target_entry = index;
        native = deny_native;
        config_test_hooks::before_entry_mutex = before_entry;
        config_test_hooks::before_entry_initialize = before_native;
        return ;
    }

    ft_bool begin(ft_size_t attempt = 0U)
    {
        active = this;
        g_cma_malloc_failure_for_test = {};
        if (test_cma_failure_controller_initialize(memory) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (attempt != 0U && test_cma_failure_controller_fail_on_call(
                memory, TEST_CMA_FAILURE_ALLOCATE, attempt) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        return (test_cma_failure_controller_begin(memory) == FT_ERR_SUCCESS);
    }

    ~config_probe()
    {
        config_test_hooks::before_entry_mutex = ft_nullptr;
        config_test_hooks::before_entry_initialize = ft_nullptr;
        config_test_hooks::environment = ft_nullptr;
        config_test_hooks::reads = 0;
        config_test_hooks::closes = 0;
        config_test_hooks::lines = 0;
        config_test_hooks::fail_read = 0;
        config_test_hooks::read_error = FT_FALSE;
        pt_mutex_fail_native_allocation_for_test = false;
        pt_mutex_fail_lock_for_test = ft_nullptr;
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
        g_cma_malloc_failure_for_test = {};
        active = ft_nullptr;
    }
};

static inline ft_bool config_test_field(const char *actual, const char *expected)
{
    if (!expected)
        return (!actual);
    return (actual && ft_strcmp(actual, expected) == 0);
}

static inline ft_bool config_test_row(const config_data *data, ft_size_t index,
    const char *section, const char *key, const char *value)
{
    if (!data || !data->entries || index >= data->entry_count)
        return (FT_FALSE);
    const config_entry &entry = data->entries[index];
    return (entry.mutex && entry.mutex->_native_mutex
        && config_test_field(entry.section, section) && config_test_field(entry.key, key)
        && config_test_field(entry.value, value));
}

static inline ft_bool config_test_limit(const cma_malloc_failure &failure,
    ft_size_t size, ft_size_t cap)
{
    return (failure.size == size && failure.allocation_limit == cap
        && failure.error == FT_ERR_NO_MEMORY && failure.phase
        && ft_strcmp(failure.phase, "allocation limit") == 0);
}

#endif
