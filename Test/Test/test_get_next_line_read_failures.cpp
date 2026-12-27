#include "test_gnl_operations.hpp"
#include "../../Modules/Template/unordered_map.hpp"

// GNR-01
FT_TEST(test_get_next_line_fault_stream_insertion)
{
    cache_file files[6];
    int32_t index = 0;
    while (index < 6)
    {
        FT_ASSERT_EQ(1, files[index].prepare("data"));
        ++index;
    }
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    index = 0;
    while (index < 5)
    {
        FT_ASSERT_EQ(1, files[index].expect("data"));
        ++index;
    }
    FT_ASSERT_EQ(10U, ops.request("insert stream"));
    const auto live = ops.control.allocation_slots;
    const auto reads = ops.reads;
    ops.target = "insert stream";
    char *result = get_next_line(files[5].fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(6, ops.count("stream"));
    FT_ASSERT_EQ(6, ops.count("insert stream"));
    const ft_size_t target_size = 20U * sizeof(ft_pair<int32_t, gnl_stream *>);
    FT_ASSERT_EQ(target_size, ops.control.denied_size);
    FT_ASSERT_EQ(reads, ops.reads);
    FT_ASSERT_EQ(live, ops.control.allocation_slots);
    FT_ASSERT_EQ(0, lseek(files[5].fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, files[5].expect("data"));
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNR-02
FT_TEST(test_get_next_line_fault_chunk)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefgh"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.target = "chunk";
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(8U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, ops.count("leftover"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNR-03
FT_TEST(test_get_next_line_fault_initial_combination)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefgh"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.target = "combine";
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(9U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(1, ops.reads);
    FT_ASSERT_EQ(8, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, ops.count("leftover"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNR-04
FT_TEST(test_get_next_line_fault_growth_fallback)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefghijklmno\n"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.target = "combine";
    ops.occurrence = 2;
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_STR_EQ("abcdefghijklmno\n", result);
    cma_free(result);
    FT_ASSERT_EQ(9U, ops.request("combine"));
    FT_ASSERT_EQ(18U, ops.request("combine", 2));
    FT_ASSERT_EQ(17U, ops.request("fallback"));
    FT_ASSERT_EQ(2U, ops.control.reallocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(18U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(2, ops.reads);
    FT_ASSERT_EQ(16, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNR-05
FT_TEST(test_get_next_line_fault_terminated_output)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abc\nrest"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.target = "output";
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(5U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(1, ops.reads);
    FT_ASSERT_EQ(8, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, ops.count("insert leftover"));
    FT_ASSERT_EQ(baseline + 2U, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, file.expect("rest"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNR-06
FT_TEST(test_get_next_line_fault_final_output)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefgh"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.target = "output";
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(9U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(2, ops.reads);
    FT_ASSERT_EQ(8, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, ops.count("leftover"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// FND-10d1
FT_TEST(test_get_next_line_fault_after_partial_read)
{
    cache_file file;
    FT_ASSERT_EQ(1, file.prepare("abcdefghremaining"));
    line_operations ops;
    FT_ASSERT_EQ(1, ops.begin());
    const auto baseline = ops.control.allocation_slots;
    ops.reject_read = 2;
    char *result = get_next_line(file.fd, 8);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(1, ops.count("insert stream"));
    FT_ASSERT_EQ(8U, ops.request("chunk"));
    FT_ASSERT_EQ(2, ops.reads);
    FT_ASSERT_EQ(8, lseek(file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, ops.count("leftover"));
    FT_ASSERT_EQ(baseline + 1U, ops.control.allocation_slots);
    FT_ASSERT_EQ(9U, ops.request("combine"));
    FT_ASSERT_EQ(0, ops.count("output"));
    FT_ASSERT_EQ(1, file.expect("remaining"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(file.fd));
    FT_ASSERT_EQ(baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}
