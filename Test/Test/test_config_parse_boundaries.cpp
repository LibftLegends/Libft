#include "test_config_fixture.hpp"

// CPE-O02
FT_TEST(test_config_parse_duplicate_keys)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("[group]\nkey=first\nkey=second\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(2U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, "group", "key", "first"));
    FT_ASSERT(config_test_row(data, 1U, "group", "key", "second"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPE-O04
FT_TEST(test_config_parse_empty_assignment)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("=\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(1U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, ft_nullptr, ft_nullptr));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPE-O05
FT_TEST(test_config_parse_equals_in_value)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("key=left=right\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(1U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "key", "left=right"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-P02
FT_TEST(test_config_parse_final_short_line)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("[group]\nkey=value"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(1U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, "group", "key", "value"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-P03
FT_TEST(test_config_parse_comments_only)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("   \n\t \n; comment\n  # comment\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(0U, data->entry_count);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-P04
FT_TEST(test_config_parse_crlf_fields)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("[group]\r\none=1\r\ntwo=2\r\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(2U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, "group", "one", "1"));
    FT_ASSERT(config_test_row(data, 1U, "group", "two", "2"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-P05
FT_TEST(test_config_parse_clear_section)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("[group]\none=1\n[]\ntwo=2\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->mutex);
    FT_ASSERT_EQ(2U, data->entry_count);
    FT_ASSERT(config_test_row(data, 0U, "group", "one", "1"));
    FT_ASSERT(config_test_row(data, 1U, ft_nullptr, "two", "2"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPE-O01
FT_TEST(test_config_parse_reserve_exact_retry)
{
    config_test_file file;
    config_probe probe;
    const ft_size_t limit = 9U * sizeof(config_entry);

    FT_ASSERT(file.create("a=1\nb=2\nc=3\nd=4\ne=5\nf=6\ng=7\nh=8\ni=9\n"));
    FT_ASSERT(probe.begin());
    cma_set_alloc_limit(limit);
    g_cma_malloc_failure_for_test = {};
    config_data *data = config_parse(file.path);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT(config_test_limit(failure, 16U * sizeof(config_entry), limit));
    FT_ASSERT(data && data->entry_count == 9U);
    ft_size_t index = 0U;
    while (index < 9U)
    {
        char key[] = {"abcdefghi"[index], '\0'};
        char value[] = {"123456789"[index], '\0'};
        FT_ASSERT(config_test_row(data, index, ft_nullptr, key, value));
        index++;
    }
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-P01
FT_TEST(test_config_parse_unclosed_header_rollback)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("a=1\n[bad\n"));
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_parse(file.path));
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    FT_ASSERT(file.write("a=1\n[good]\nb=2\n"));
    config_data *data = config_parse(file.path);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "a", "1"));
    FT_ASSERT(config_test_row(data, 1U, "good", "b", "2"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPS-O01
FT_TEST(test_config_parse_absent_leaf)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create(""));
    FT_ASSERT_EQ(0, std::remove(file.path));
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(ft_nullptr, config_parse(file.path));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

static int32_t config_test_read_error(const char *text, int32_t read_number, int32_t lines)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create(text));
    FT_ASSERT(probe.begin());
    config_test_hooks::fail_read = read_number;
    FT_ASSERT_EQ(ft_nullptr, config_parse(file.path));
    FT_ASSERT(config_test_hooks::read_error);
    FT_ASSERT_EQ(read_number, config_test_hooks::reads);
    FT_ASSERT_EQ(1, config_test_hooks::closes);
    FT_ASSERT_EQ(lines, config_test_hooks::lines);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    config_test_hooks::fail_read = 0;
    config_test_hooks::read_error = FT_FALSE;
    config_data *data = config_parse(file.path);
    FT_ASSERT(data && data->entry_count > 0U);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPS-O02
FT_TEST(test_config_parse_first_read_failed)
{
    return (config_test_read_error("key=value\n", 1, 0));
}

// CPS-O03
FT_TEST(test_config_parse_read_after_entry_failed)
{
    return (config_test_read_error("a=1\nb=2\n", 2, 1));
}

// CPS-O04
FT_TEST(test_config_parse_read_inside_long_line_failed)
{
    char text[640];

    std::memset(text, 'x', sizeof(text));
    text[0] = 'a';
    text[1] = '=';
    text[638] = '\n';
    text[639] = '\0';
    return (config_test_read_error(text, 2, 0));
}

static int32_t config_test_value_limit(ft_bool later)
{
    config_test_file file;
    config_probe probe;
    char value[402];
    char input[432];
    const char *prefix = "";

    if (later)
        prefix = "first=one\n";
    std::memset(value, 'v', sizeof(value) - 1U);
    value[401] = '\0';
    std::snprintf(input, sizeof(input), "%skey=%s\n", prefix, value);
    FT_ASSERT(file.create(input));
    FT_ASSERT(probe.begin());
    cma_set_alloc_limit(401U);
    g_cma_malloc_failure_for_test = {};
    config_data *failed = config_parse(file.path);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(ft_nullptr, failed);
    FT_ASSERT(config_test_limit(failure, 402U, 401U));
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    config_data *data = config_parse(file.path);
    ft_size_t index = 0U;
    if (later)
    {
        FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "first", "one"));
        index++;
    }
    FT_ASSERT(config_test_row(data, index, ft_nullptr, "key", value));
    FT_ASSERT_EQ(index + 1U, data->entry_count);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFG-L-01
FT_TEST(test_config_first_value_limit)
{
    return (config_test_value_limit(FT_FALSE));
}

// CFG-L-02
FT_TEST(test_config_later_value_limit)
{
    return (config_test_value_limit(FT_TRUE));
}

static int32_t config_test_parse_mutex_failure(ft_bool native)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("a=1\nb=2\n"));
    FT_ASSERT(probe.begin());
    probe.fail_entry(2U, native);
    FT_ASSERT_EQ(ft_nullptr, config_parse(file.path));
    FT_ASSERT_EQ(2U, probe.entries);
    FT_ASSERT(probe.armed && probe.fields_ready);
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    if (!native)
        FT_ASSERT_EQ(sizeof(pt_mutex), probe.memory.denied_size);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    config_data *data = config_parse(file.path);
    FT_ASSERT(config_test_row(data, 0U, ft_nullptr, "a", "1"));
    FT_ASSERT(config_test_row(data, 1U, ft_nullptr, "b", "2"));
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CPS-L03
FT_TEST(test_config_later_entry_outer_failure)
{
    return (config_test_parse_mutex_failure(FT_FALSE));
}

// CPS-L04
FT_TEST(test_config_later_entry_native_failure)
{
    return (config_test_parse_mutex_failure(FT_TRUE));
}
