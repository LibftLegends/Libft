#include "test_config_fixture.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include <functional>

static config_data *config_merge_input(const char *text)
{
    config_test_file file;

    if (!file.create(text))
        return (ft_nullptr);
    return (config_parse(file.path));
}

static config_data *config_numbered_input(ft_size_t count)
{
    char input[256]{};
    ft_size_t index = 0U;

    while (index < count)
    {
        const std::size_t offset = std::strlen(input);
        std::snprintf(input + offset, sizeof(input) - offset,
            "k%u=old\n", static_cast<uint32_t>(index));
        index++;
    }
    return (config_merge_input(input));
}

static ft_bool config_numbered_rows(const config_data *data, ft_size_t count, ft_bool changed)
{
    ft_size_t index = 0U;

    while (index < count)
    {
        char key[24];
        const char *value = "old";
        if (changed && index == 6U)
            value = "new";
        std::snprintf(key, sizeof(key), "k%u", static_cast<uint32_t>(index));
        if (!config_test_row(data, index, ft_nullptr, key, value))
            return (FT_FALSE);
        index++;
    }
    return (FT_TRUE);
}

static int32_t config_test_index_boundary(ft_size_t count, ft_size_t expected)
{
    config_data *base = config_numbered_input(count);
    config_data *other = config_merge_input("k6=new\n");
    FT_ASSERT(base && other);
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        FT_ASSERT(probe.watch(32U * sizeof(ft_size_t)));
        config_data *result = config_merge(base, other);
        FT_ASSERT_EQ(expected, probe.hits);
        FT_ASSERT(result && result->entry_count == count);
        FT_ASSERT(config_numbered_rows(result, count, FT_TRUE));
        config_data_free(result);
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    }
    FT_ASSERT(config_numbered_rows(base, count, FT_FALSE));
    config_data_free(base);
    config_data_free(other);
    return (1);
}

// CFM-I02
FT_TEST(test_config_merge_below_index_threshold)
{
    return (config_test_index_boundary(14U, 0U));
}

// CFM-I03
FT_TEST(test_config_merge_at_index_threshold)
{
    return (config_test_index_boundary(15U, 1U));
}

static int32_t config_test_merge_growth(ft_bool deny_both)
{
    config_data *base = config_numbered_input(8U);
    config_data *other = config_merge_input("added=value\n");
    FT_ASSERT(base && other);
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        FT_ASSERT(probe.watch(8U * sizeof(config_entry)));
        probe.deny_growth = deny_both;
        if (!deny_both)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
                probe.memory, TEST_CMA_FAILURE_REALLOCATE));
        config_data *result = config_merge(base, other);
        FT_ASSERT_EQ(1U, probe.hits);
        FT_ASSERT_EQ(2U, probe.resize_count);
        FT_ASSERT_EQ(16U * sizeof(config_entry), probe.resize_requests[0]);
        FT_ASSERT_EQ(9U * sizeof(config_entry), probe.resize_requests[1]);
        if (deny_both)
        {
            FT_ASSERT_EQ(ft_nullptr, result);
            FT_ASSERT_EQ(9U * sizeof(config_entry), probe.memory.denied_size);
        }
        else
        {
            FT_ASSERT_EQ(16U * sizeof(config_entry), probe.memory.denied_size);
            FT_ASSERT(result && result->entry_count == 9U);
            FT_ASSERT(config_numbered_rows(result, 8U, FT_FALSE));
            FT_ASSERT(config_test_row(result, 8U, ft_nullptr, "added", "value"));
            config_data_free(result);
        }
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    }
    FT_ASSERT(config_numbered_rows(base, 8U, FT_FALSE));
    FT_ASSERT(config_test_row(other, 0U, ft_nullptr, "added", "value"));
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-L08
FT_TEST(test_config_merge_both_growth_requests_fail)
{
    return (config_test_merge_growth(FT_TRUE));
}

// CFM-I04
FT_TEST(test_config_merge_exact_capacity_fallback)
{
    return (config_test_merge_growth(FT_FALSE));
}

static int32_t config_test_merge_mutex_failure(ft_bool appended)
{
    config_data *base = config_merge_input("a=1\nb=2\n");
    config_data *other = ft_nullptr;
    if (appended)
        other = config_merge_input("c=3\n");
    FT_ASSERT(base && (!appended || other));
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        if (appended)
            probe.fail_entry(3U, FT_TRUE);
        else
            probe.fail_entry(2U, FT_FALSE);
        FT_ASSERT_EQ(ft_nullptr, config_merge(base, other));
        FT_ASSERT(probe.armed && probe.fields_ready);
        FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
        if (!appended)
            FT_ASSERT_EQ(sizeof(pt_mutex), probe.memory.denied_size);
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    }
    FT_ASSERT(!base->mutex->_lock.load());
    FT_ASSERT(config_test_row(base, 0U, ft_nullptr, "a", "1"));
    FT_ASSERT(config_test_row(base, 1U, ft_nullptr, "b", "2"));
    if (appended)
    {
        FT_ASSERT(!other->mutex->_lock.load() && !other->entries[0].mutex->_lock.load());
        FT_ASSERT(config_test_row(other, 0U, ft_nullptr, "c", "3"));
    }
    config_data_free(other);
    config_data_free(base);
    return (1);
}

// CFM-I05
FT_TEST(test_config_merge_second_copy_mutex_denial)
{
    return (config_test_merge_mutex_failure(FT_FALSE));
}

// CFM-I06
FT_TEST(test_config_merge_append_native_mutex_denial)
{
    return (config_test_merge_mutex_failure(FT_TRUE));
}

static int32_t config_test_merge_owner_denial(ft_size_t count, ft_size_t size)
{
    config_data *base = config_numbered_input(count);
    FT_ASSERT(base != ft_nullptr);
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        if (size == 0U)
            pt_mutex_fail_native_allocation_for_test = true;
        else
            cma_set_alloc_limit(size - 1U);
        config_data *failed = config_merge(base, ft_nullptr);
        const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
        cma_set_alloc_limit(0U);
        FT_ASSERT_EQ(ft_nullptr, failed);
        FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
        if (size != 0U)
            FT_ASSERT(config_test_limit(failure, size, size - 1U));
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
        FT_ASSERT(config_numbered_rows(base, count, FT_FALSE));
        config_data *retry = config_merge(base, ft_nullptr);
        FT_ASSERT(config_numbered_rows(retry, count, FT_FALSE));
        config_data_free(retry);
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    }
    config_data_free(base);
    return (1);
}

// CFM-L01
FT_TEST(test_config_merge_owner_denied)
{
    return (config_test_merge_owner_denial(1U, sizeof(config_data)));
}

// CFM-L02
FT_TEST(test_config_merge_native_denied)
{
    return (config_test_merge_owner_denial(1U, 0U));
}

// CFM-L03
FT_TEST(test_config_merge_table_denied)
{
    return (config_test_merge_owner_denial(9U, 9U * sizeof(config_entry)));
}

static int32_t config_test_merge_field_denial(const char *format, ft_bool replace)
{
    char text[460];
    char field[402];
    std::memset(field, 'x', sizeof(field) - 1U);
    field[401] = '\0';
    const char *marker = std::strchr(format, '*');
    FT_ASSERT(marker != ft_nullptr);
    std::snprintf(text, sizeof(text), "%.*s%s%s", static_cast<int32_t>(marker - format),
        format, field, marker + 1);
    config_data *base = config_merge_input(text);
    config_data *other = ft_nullptr;
    if (replace)
    {
        other = base;
        base = config_merge_input("key=old\n");
    }
    FT_ASSERT(base && (!replace || other));
    {
        config_probe probe;
        FT_ASSERT(probe.begin());
        cma_set_alloc_limit(401U);
        config_data *result = config_merge(base, other);
        const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
        cma_set_alloc_limit(0U);
        FT_ASSERT_EQ(ft_nullptr, result);
        FT_ASSERT(config_test_limit(failure, 402U, 401U));
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
        if (replace)
        {
            FT_ASSERT(config_test_row(base, 0U, ft_nullptr, "key", "old"));
            FT_ASSERT(config_test_row(other, 0U, ft_nullptr, "key", field));
        }
        config_data *retry = config_merge(base, other);
        FT_ASSERT(retry && retry->entry_count == base->entry_count);
        const config_entry &last = retry->entries[retry->entry_count - 1U];
        FT_ASSERT(config_test_field(last.section, field) || config_test_field(last.key, field)
            || config_test_field(last.value, field));
        config_data_free(retry);
        FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    }
    config_data_free(base);
    config_data_free(other);
    return (1);
}

// CFM-L04
FT_TEST(test_config_merge_denied_section)
{
    return (config_test_merge_field_denial("[*]\nk=v\n", FT_FALSE));
}

// CFM-L05
FT_TEST(test_config_merge_denied_later_key)
{
    return (config_test_merge_field_denial("a=1\n*=two\n", FT_FALSE));
}

// CFM-L06
FT_TEST(test_config_merge_denied_value)
{
    return (config_test_merge_field_denial("key=*\n", FT_FALSE));
}

// CFM-L07
FT_TEST(test_config_merge_denied_replacement)
{
    return (config_test_merge_field_denial("key=*\n", FT_TRUE));
}
