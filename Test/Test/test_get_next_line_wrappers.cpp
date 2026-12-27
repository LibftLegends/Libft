#include "test_gnl_operations.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <filesystem>

namespace
{
struct wrapper_case
{
    cache_file file;
    line_operations ops;
    ft_vector<ft_string> lines;
    ft_size_t baseline = 0;

    int32_t prepare(ft_bool by_path, const char *input = "one\nfinal")
    {
        if (!file.prepare(input))
            return (0);
        if (by_path)
        {
            const auto closed = close(file.fd);
            file.fd = -1;
            if (closed != 0)
                return (0);
        }
        if (!ops.begin() || lines.initialize() != FT_ERR_SUCCESS)
            return (0);
        ft_string seed;
        if (seed.initialize("seed") != FT_ERR_SUCCESS
            || lines.push_back(ft_move(seed)) != FT_ERR_SUCCESS)
            return (0);
        baseline = ops.control.allocation_slots;
        return (1);
    }

    int32_t verify(ft_size_t expected)
    {
        if (lines.size() != expected || std::strcmp(lines[0].c_str(), "seed") != 0)
            return (0);
        if (expected > 1 && std::strcmp(lines[1].c_str(), "one\n") != 0)
            return (0);
        if (expected > 2 && std::strcmp(lines[2].c_str(), "final") != 0)
            return (0);
        if (expected == 1 && baseline != ops.control.allocation_slots)
            return (0);
        if (lines.destroy() != FT_ERR_SUCCESS)
            return (0);
        return (ops.finish());
    }

    int32_t closed_once() const
    {
        return (ops.count("opened") == 1 && ops.opened >= 0
            && ops.close_count == 1 && ops.closed == ops.opened
            && ops.close_status == FT_ERR_SUCCESS && ops.close_errno == EBADF);
    }
};

struct absent_path
{
    std::filesystem::path folder;
    ~absent_path()
    {
        std::error_code error;
        if (!folder.empty())
            std::filesystem::remove(folder, error);
    }
};
}

// GNL-CA-RFL-M01
FT_TEST(test_get_next_line_wrapper_negative_fd)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file_lines(-1, sample.lines, 4));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(0, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-RFL-M02
FT_TEST(test_get_next_line_wrapper_zero_fd_buffer)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file_lines(sample.file.fd, sample.lines, 0));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(0, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GFW-01
FT_TEST(test_get_next_line_wrapper_max_fd_buffer)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_read_file_lines(sample.file.fd, sample.lines, SIZE_MAX));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(0, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-M01
FT_TEST(test_get_next_line_wrapper_null_path)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_open_and_read_file(ft_nullptr, sample.lines, 4));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-M02
FT_TEST(test_get_next_line_wrapper_zero_path_buffer)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_open_and_read_file(sample.file.path, sample.lines, 0));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GFW-02
FT_TEST(test_get_next_line_wrapper_max_path_buffer)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_open_and_read_file(sample.file.path, sample.lines, SIZE_MAX));
    FT_ASSERT_EQ(0, ops.count("open"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-P05
FT_TEST(test_get_next_line_wrapper_missing_path)
{
    cache_file unique;
    FT_ASSERT_EQ(1, unique.prepare(""));
    absent_path absent;
    const auto folder = std::string(unique.path) + ".dir";
    FT_ASSERT_EQ(true, std::filesystem::create_directory(folder));
    absent.folder = folder;
    const auto path = (absent.folder / "missing").string();
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    errno = EACCES;
    const auto result = ft_open_and_read_file(path.c_str(), sample.lines, 4);
    const auto native_error = cmp_map_system_error_to_ft(cmp_get_last_open_error());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, native_error);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, result);
    FT_ASSERT_EQ(sample.baseline, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.count("open"));
    FT_ASSERT_EQ(0, ops.count("opened"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GFW-03
FT_TEST(test_get_next_line_wrapper_denied_path)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    su_test_inject_next_open_error(EACCES);
    const auto result = ft_open_and_read_file(sample.file.path, sample.lines, 4);
    su_test_clear_open_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(1, ops.count("open"));
    FT_ASSERT_EQ(0, ops.count("opened"));
    FT_ASSERT_EQ(0, ops.reads);
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-RFL-P02
FT_TEST(test_get_next_line_wrapper_vector_growth)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    const auto capacity = sample.lines.capacity();
    while (sample.lines.size() < capacity)
    {
        ft_string entry;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize("previous"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.lines.push_back(ft_move(entry)));
    }
    const auto live = ops.control.allocation_slots;
    ops.target = "push";
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ft_read_file_lines(sample.file.fd, sample.lines, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(2U * capacity * sizeof(ft_string), ops.control.denied_size);
    FT_ASSERT_EQ(live, ops.control.allocation_slots);
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(4, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(capacity, sample.lines.size());
    FT_ASSERT_EQ(0, std::strcmp(sample.lines[0].c_str(), "seed"));
    ft_size_t index = 1;
    while (index < capacity)
    {
        FT_ASSERT_EQ(0, std::strcmp(sample.lines[index].c_str(), "previous"));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sample.lines.destroy());
    FT_ASSERT_EQ(1, ops.finish());
    return (1);
}

// GNL-CA-RFL-P01
FT_TEST(test_get_next_line_wrapper_conversion)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    ops.target = "convert";
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ft_read_file_lines(sample.file.fd, sample.lines, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(0, ops.count("push"));
    FT_ASSERT(ops.control.denied_size > 0U);
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(4, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GFW-04
FT_TEST(test_get_next_line_wrapper_read_error)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    ops.reject_read = 2;
    FT_ASSERT_EQ(FT_ERR_IO, ft_read_file_lines(sample.file.fd, sample.lines, 4));
    FT_ASSERT_EQ(2, ops.reads);
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(4, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(2U));
    return (1);
}

// GFW-05
FT_TEST(test_get_next_line_wrapper_second_chunk)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE));
    auto &ops = sample.ops;
    ops.target = "chunk";
    ops.occurrence = 2;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ft_read_file_lines(sample.file.fd, sample.lines, 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT_EQ(4U, ops.control.denied_size);
    FT_ASSERT_EQ(1, ops.reads);
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(4, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(2U));
    return (1);
}

// GFW-06
FT_TEST(test_get_next_line_wrapper_empty_fd)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_FALSE, ""));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_read_file_lines(sample.file.fd, sample.lines, 4));
    FT_ASSERT_EQ(1, ops.reads);
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(0, ops.close_count);
    FT_ASSERT_EQ(0, lseek(sample.file.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-M04
FT_TEST(test_get_next_line_wrapper_ordered_path)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_open_and_read_file(sample.file.path, sample.lines, 4));
    FT_ASSERT_EQ(1, sample.closed_once());
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(1, sample.verify(3U));
    return (1);
}

// GFW-07
FT_TEST(test_get_next_line_wrapper_empty_path)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE, ""));
    auto &ops = sample.ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_open_and_read_file(sample.file.path, sample.lines, 4));
    FT_ASSERT_EQ(1, sample.closed_once());
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-P01
FT_TEST(test_get_next_line_wrapper_close_error)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    ops.close_error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, ft_open_and_read_file(sample.file.path, sample.lines, 4));
    FT_ASSERT_EQ(1, sample.closed_once());
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(1, sample.verify(3U));
    return (1);
}

// GNL-CA-OFR-P02
FT_TEST(test_get_next_line_wrapper_conversion_before_close)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    ops.target = "convert";
    ops.close_error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ft_open_and_read_file(sample.file.path, sample.lines, 4));
    FT_ASSERT_EQ(1, sample.closed_once());
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT(ops.control.denied_size > 0U);
    FT_ASSERT_EQ(1, sample.verify(1U));
    return (1);
}

// GNL-CA-OFR-P06
FT_TEST(test_get_next_line_wrapper_close_after_prefix)
{
    wrapper_case sample;
    FT_ASSERT_EQ(1, sample.prepare(FT_TRUE));
    auto &ops = sample.ops;
    ops.target = "convert";
    ops.occurrence = 2;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ft_open_and_read_file(sample.file.path, sample.lines, 4));
    FT_ASSERT_EQ(1, sample.closed_once());
    FT_ASSERT_EQ(1, ops.count("clear lookup"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.armed);
    FT_ASSERT(ops.control.denied_size > 0U);
    FT_ASSERT_EQ(1, sample.verify(2U));
    return (1);
}
