#include "test_config_fixture.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <cstdlib>

static thread_local char **g_config_source;
static thread_local ft_size_t g_config_source_calls;

static char **config_test_environment()
{
    g_config_source_calls++;
    return (g_config_source);
}

static void config_use_environment(char **entries)
{
    g_config_source = entries;
    g_config_source_calls = 0U;
    config_test_hooks::environment = config_test_environment;
    return ;
}

// CFE-O01
FT_TEST(test_config_native_environment_copy)
{
    // Runner executes tests serially. Only install a previously absent fixture name.
    const char name[] = "LIBFT_CONFIG_COPY_FIXTURE_726DA";
    FT_ASSERT_EQ(ft_nullptr, std::getenv(name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_setenv(name, "initial", 0));
    config_data *data = config_load_env();
    const int32_t changed = cmp_setenv(name, "changed", 1);
    const int32_t restored = cmp_unsetenv(name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, changed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(ft_nullptr, std::getenv(name));
    FT_ASSERT(data != ft_nullptr);
    ft_size_t index = 0U;
    while (index < data->entry_count && !config_test_field(data->entries[index].key, name))
        index++;
    const ft_bool copied = config_test_row(data, index, ft_nullptr, name, "initial");
    config_data_free(data);
    FT_ASSERT(copied);
    return (1);
}

static int32_t config_test_import(char *pair, const char *expected)
{
    char *entries[] = {pair, ft_nullptr};
    config_probe probe;

    FT_ASSERT(probe.begin());
    config_use_environment(entries);
    config_data *data = config_load_env();
    FT_ASSERT_EQ(1U, g_config_source_calls);
    FT_ASSERT(data && data->entry_count == 1U);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "NAME", expected));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFE-O02
FT_TEST(test_config_environment_equals)
{
    char pair[] = "NAME=left=right";
    return (config_test_import(pair, "left=right"));
}

// CFE-O03
FT_TEST(test_config_environment_empty_value)
{
    char pair[] = "NAME=";
    return (config_test_import(pair, ft_nullptr));
}

// CFE-O04
FT_TEST(test_config_environment_bare_key)
{
    char pair[] = "NAME";
    return (config_test_import(pair, ft_nullptr));
}

static int32_t config_test_empty_environment(char **source)
{
    config_probe probe;

    FT_ASSERT(probe.begin());
    config_use_environment(source);
    config_data *data = config_load_env();
    FT_ASSERT_EQ(1U, g_config_source_calls);
    FT_ASSERT(data && data->mutex && data->mutex->_native_mutex);
    FT_ASSERT_EQ(0U, data->entry_count);
    FT_ASSERT_EQ(ft_nullptr, data->entries);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFE-O05
FT_TEST(test_config_environment_terminated_empty)
{
    char *entries[] = {ft_nullptr};
    return (config_test_empty_environment(entries));
}

// CFER-01
FT_TEST(test_config_environment_source_unavailable)
{
    return (config_test_empty_environment(ft_nullptr));
}

// CFER-02
FT_TEST(test_config_environment_order)
{
    char first[] = "Z=one";
    char second[] = "A=two";
    char *entries[] = {first, second, ft_nullptr};
    config_probe probe;

    FT_ASSERT(probe.begin());
    config_use_environment(entries);
    config_data *data = config_load_env();
    first[0] = 'B';
    first[2] = 'x';
    second[0] = 'C';
    second[2] = 'y';
    FT_ASSERT(data && data->entry_count == 2U);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "Z", "one"));
    FT_ASSERT(config_test_row(data, 1U, ft_nullptr, "A", "two"));
    FT_ASSERT(data->entries[0].mutex != data->entries[1].mutex);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

static int32_t config_test_env_denial(char **entries, ft_size_t bytes)
{
    config_probe probe;

    FT_ASSERT(probe.begin());
    config_use_environment(entries);
    cma_set_alloc_limit(bytes - 1U);
    config_data *data = config_load_env();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(ft_nullptr, data);
    FT_ASSERT_EQ(1U, g_config_source_calls);
    FT_ASSERT(config_test_limit(failure, bytes, bytes - 1U));
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    data = config_load_env();
    FT_ASSERT(data && data->entry_count > 0U);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFE-L01
FT_TEST(test_config_environment_array_failure)
{
    char pair[] = "A=b";
    char *entries[] = {pair, pair, pair, pair, pair, pair, pair, pair, ft_nullptr};
    return (config_test_env_denial(entries, 8U * sizeof(config_entry)));
}

// CFE-L02
FT_TEST(test_config_environment_first_key_denied)
{
    char pair[404];
    std::memset(pair, 'x', sizeof(pair));
    pair[401] = '=';
    pair[402] = 'v';
    pair[403] = '\0';
    char *entries[] = {pair, ft_nullptr};
    return (config_test_env_denial(entries, 402U));
}

// CFE-L03
FT_TEST(test_config_environment_later_value_denied)
{
    char pair[404];
    std::memset(pair, 'x', sizeof(pair));
    char first[] = "A=b";
    pair[0] = 'B';
    pair[1] = '=';
    pair[403] = '\0';
    char *entries[] = {first, pair, ft_nullptr};
    return (config_test_env_denial(entries, 402U));
}

// CFE-L04
FT_TEST(test_config_environment_bare_name_denied)
{
    char pair[404];
    std::memset(pair, 'x', sizeof(pair));
    pair[401] = '\0';
    char *entries[] = {pair, ft_nullptr};
    return (config_test_env_denial(entries, 402U));
}

static int32_t config_test_environment_failure(ft_size_t owner_call, ft_size_t entry, ft_bool native)
{
    config_probe probe;
    char first[] = "A=1";
    char second[] = "B=2";
    char *entries[] = {first, second, ft_nullptr};
    if (entry == 1U)
        entries[1] = ft_nullptr;
    FT_ASSERT(probe.begin(owner_call));
    config_use_environment(entries);
    if (entry != 0U)
        probe.fail_entry(entry, native);
    else if (native)
        pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(ft_nullptr, config_load_env());
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    if (entry == 0U)
        FT_ASSERT_EQ(0U, g_config_source_calls);
    else
    {
        FT_ASSERT_EQ(1U, g_config_source_calls);
        FT_ASSERT_EQ(entry, probe.entries);
        FT_ASSERT(probe.fields_ready && probe.armed);
    }
    if (owner_call == 1U)
        FT_ASSERT_EQ(sizeof(config_data), probe.memory.denied_size);
    else if (!native)
        FT_ASSERT_EQ(sizeof(pt_mutex), probe.memory.denied_size);
    config_data *data = config_load_env();
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "A", "1"));
    if (entry != 1U)
        FT_ASSERT(config_test_row(data, 1U, ft_nullptr, "B", "2"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFER-03
FT_TEST(test_config_environment_owner_record)
{
    return (config_test_environment_failure(1U, 0U, FT_FALSE));
}

// CFER-04
FT_TEST(test_config_environment_owner_mutex)
{
    return (config_test_environment_failure(2U, 0U, FT_FALSE));
}

// CFER-05
FT_TEST(test_config_environment_owner_native)
{
    return (config_test_environment_failure(0U, 0U, FT_TRUE));
}

// CFER-06
FT_TEST(test_config_environment_first_mutex)
{
    return (config_test_environment_failure(0U, 1U, FT_FALSE));
}

// CFER-07
FT_TEST(test_config_environment_second_mutex)
{
    return (config_test_environment_failure(0U, 2U, FT_FALSE));
}

// CFER-08
FT_TEST(test_config_environment_second_native)
{
    return (config_test_environment_failure(0U, 2U, FT_TRUE));
}
