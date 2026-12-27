#include "test_filesystem_requests.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/Filesystem/filesystem_test_hooks.hpp"

namespace
{
struct walk_probe
{
    inline static thread_local walk_probe *current = ft_nullptr;
    filesystem_fixture fixture;
    path_requests trace;
    file_dir *streams[2] = {};
    int32_t scenario = 0;
    ft_size_t opens = 0U;
    ft_size_t closes = 0U;
    ft_size_t depth = 0U;
    ft_size_t callbacks = 0U;
    ft_size_t entries = 0U;
    ft_size_t completed = 0U;
    ft_bool injected = FT_FALSE;
    ft_bool valid = FT_TRUE;

    static file_dir *open_directory(const char *path)
    {
        walk_probe &probe = *current;
        ++probe.opens;
        if (probe.depth == 1U && probe.scenario == 5)
        {
            probe.injected = FT_TRUE;
            return (ft_nullptr);
        }
        if (probe.depth >= 2U)
        {
            probe.valid = FT_FALSE;
            return (ft_nullptr);
        }
        file_dir *stream = file_opendir(path);
        if (!stream)
            return (ft_nullptr);
        probe.streams[probe.depth++] = stream;
        if (probe.scenario == 0 && !probe.trace.begin(1U))
            probe.valid = FT_FALSE;
        if (probe.scenario == 1 && !probe.trace.begin())
            probe.valid = FT_FALSE;
        return (stream);
    }

    static int32_t read_entry(file_dir *stream, const file_dirent **entry)
    {
        walk_probe &probe = *current;
        if (!probe.depth || stream != probe.streams[probe.depth - 1U])
            probe.valid = FT_FALSE;
        if (probe.scenario == 2 && probe.callbacks == 1U)
        {
            probe.injected = FT_TRUE;
            *entry = ft_nullptr;
            return (FT_ERR_IO);
        }
        const int32_t status = file_directory_read_entry(stream, entry);
        if (status == FT_ERR_END_OF_FILE)
            ++probe.completed;
        if (status == FT_ERR_SUCCESS && !file_directory_is_dot_entry((*entry)->d_name))
        {
            ++probe.entries;
            if (probe.scenario == 1)
                probe.trace.deny = probe.trace.count + 1U;
        }
        return (status);
    }

    static int32_t close_directory(file_dir *stream)
    {
        walk_probe &probe = *current;
        if (!probe.depth || stream != probe.streams[--probe.depth])
            probe.valid = FT_FALSE;
        if (probe.scenario == 0 || probe.scenario == 1)
        {
            path_requests &requests = probe.trace;
            if (!requests.memory.active || requests.memory.allocation_slots != 0U
                || requests.count != requests.deny || requests.sizes[0] != sizeof(ft_string))
                probe.valid = FT_FALSE;
            if (probe.scenario == 1 && (requests.count == 0U || requests.live_at_failure != 2U
                || requests.sizes[requests.count - 1U] != 2U * (std::strlen(probe.fixture.root) + 1U) + 1U))
                probe.valid = FT_FALSE;
            if (test_cma_failure_controller_end(requests.memory) != FT_ERR_SUCCESS)
                probe.valid = FT_FALSE;
        }
        ++probe.closes;
        if (file_closedir(stream) != FT_ERR_SUCCESS)
            probe.valid = FT_FALSE;
        if (probe.scenario == 3 || probe.scenario == 4)
        {
            probe.injected = FT_TRUE;
            return (FT_ERR_IO);
        }
        return (FT_ERR_SUCCESS);
    }

    static int32_t visit(const char *path, ft_bool directory, void *context)
    {
        walk_probe &probe = *current;
        ++probe.callbacks;
        if (!path || context != current)
            probe.valid = FT_FALSE;
        if (probe.scenario == 5 || probe.scenario == 7)
        {
            if (probe.callbacks == 1U && !directory)
                probe.valid = FT_FALSE;
            if (probe.callbacks == 2U)
            {
                if (directory || probe.depth != 2U || !std::strstr(path, "inside"))
                    probe.valid = FT_FALSE;
                return (FT_ERR_INVALID_ARGUMENT);
            }
        }
        else if (directory)
            probe.valid = FT_FALSE;
        if (probe.scenario == 4 || probe.scenario == 10)
            return (FT_ERR_INVALID_ARGUMENT);
        return (FT_ERR_SUCCESS);
    }

    ft_bool run(int32_t number, int32_t expected, ft_size_t visits,
        ft_size_t open_count, ft_size_t close_count)
    {
        scenario = number;
        if (!fixture.create())
            return (FT_FALSE);
        if (number == 7 || number == 5)
        {
            std::error_code error;
            if (!std::filesystem::create_directory(fixture.leaf, error)
                || !fixture.seed(fixture.nested))
                return (FT_FALSE);
        }
        else if (number != 6 && !fixture.seed(fixture.leaf))
            return (FT_FALSE);
        if ((number == 2 || number == 3 || number == 4 || number == 10)
            && !fixture.seed(fixture.peer))
            return (FT_FALSE);
        const char *path = fixture.root;
        if (number == 8)
            path = ft_nullptr;
        if (number == 9)
            path = fixture.leaf;
        current = this;
        g_filesystem_hooks.open = open_directory;
        g_filesystem_hooks.read = read_entry;
        g_filesystem_hooks.close = close_directory;
        const int32_t status = filesystem_walk_recursive(path, visit, this);
        g_filesystem_hooks = {};
        current = ft_nullptr;
        if (number >= 2 && number <= 5 && !injected)
            return (FT_FALSE);
        if ((number == 3 || number == 6) && completed != 1U)
            return (FT_FALSE);
        if (number == 1 && entries != 1U)
            return (FT_FALSE);
        return (valid && depth == 0U && opens == open_count && closes == close_count
            && callbacks == visits && status == expected);
    }
};
}

// FSAPI-P02
FT_TEST(test_filesystem_walk_prefix_denied)
{
    walk_probe probe;
    FT_ASSERT(probe.run(0, FT_ERR_NO_MEMORY, 0U, 1U, 1U));
    return (1);
}

// FST-01
FT_TEST(test_filesystem_walk_child_denied)
{
    walk_probe probe;
    FT_ASSERT(probe.run(1, FT_ERR_NO_MEMORY, 0U, 1U, 1U));
    return (1);
}

// FST-02
FT_TEST(test_filesystem_walk_late_error)
{
    walk_probe probe;
    FT_ASSERT(probe.run(2, FT_ERR_IO, 1U, 1U, 1U));
    return (1);
}

// FST-03
FT_TEST(test_filesystem_walk_close_error)
{
    walk_probe probe;
    FT_ASSERT(probe.run(3, FT_ERR_IO, 2U, 1U, 1U));
    return (1);
}

// FST-04
FT_TEST(test_filesystem_walk_callback_precedes_close)
{
    walk_probe probe;
    FT_ASSERT(probe.run(4, FT_ERR_INVALID_ARGUMENT, 1U, 1U, 1U));
    return (1);
}

// FST-05
FT_TEST(test_filesystem_walk_child_open_error)
{
    walk_probe probe;
    FT_ASSERT(probe.run(5, FT_ERR_FILE_OPEN_FAILED, 1U, 2U, 1U));
    return (1);
}

// FST-06
FT_TEST(test_filesystem_walk_empty_directory)
{
    walk_probe probe;
    FT_ASSERT(probe.run(6, FT_ERR_SUCCESS, 0U, 1U, 1U));
    return (1);
}

// FSAPI-M07
FT_TEST(test_filesystem_walk_nested_error)
{
    walk_probe probe;
    FT_ASSERT(probe.run(7, FT_ERR_INVALID_ARGUMENT, 2U, 2U, 2U));
    return (1);
}

// FSAPI-M05
FT_TEST(test_filesystem_walk_null_root)
{
    walk_probe probe;
    FT_ASSERT(probe.run(8, FT_ERR_INVALID_POINTER, 0U, 0U, 0U));
    return (1);
}

// FSAPI-M06
FT_TEST(test_filesystem_walk_regular_file)
{
    walk_probe probe;
    FT_ASSERT(probe.run(9, FT_ERR_FILE_OPEN_FAILED, 0U, 1U, 0U));
    return (1);
}

// FSAPI-M10
FT_TEST(test_filesystem_walk_stop_first_error)
{
    walk_probe probe;
    FT_ASSERT(probe.run(10, FT_ERR_INVALID_ARGUMENT, 1U, 1U, 1U));
    return (1);
}
