#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/System_utils/system_utils_copy_test_hooks.hpp"
#include "../../Modules/File/open_dir.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include <filesystem>
#include <cstdio>
#include <cstring>
#include <sys/stat.h>
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
# include <io.h>
#else
# include <unistd.h>
#endif

namespace
{
struct copy_fixture
{
    char root[64] = {};
    char source[96] = {};
    char target[96] = {};
    char child[192] = {};
    char copied[192] = {};
    char events[64] = {};
    ft_size_t count = 0;
    int32_t input = -1;
    int32_t output = -1;
    file_dir *opened = ft_nullptr;
    int32_t scenario = 0;
    int32_t reads = 0;
    ft_bool valid = FT_TRUE;
    ft_bool owned = FT_FALSE;
    inline static thread_local copy_fixture *current = ft_nullptr;

    // S/D open source/destination, R/W transfer, s/d close the matching descriptor.
    // V validates the source, P/Q build prefixes, O opens the directory.
    // N is a child, E a read error, T end of enumeration, C the directory close.
    void event(char value)
    {
        if (count < sizeof(events) - 1U)
            events[count++] = value;
        else
            valid = FT_FALSE;
    }

    ft_bool prepare(int32_t number)
    {
        scenario = number;
#if defined(_WIN32) || defined(_WIN64)
        const int32_t pid = _getpid();
#else
        const int32_t pid = getpid();
#endif
        // A Windows-mounted checkout may not preserve POSIX permission bits.
        const char *base = "";
#if !defined(_WIN32) && !defined(_WIN64)
        if (number == 18)
            base = "/tmp/";
#endif
        std::snprintf(root, sizeof(root), "%slibft_copy_%d_%d", base, pid, number);
        std::error_code error;
        if (!std::filesystem::create_directory(root, error))
            return (FT_FALSE);
        owned = FT_TRUE;
        std::snprintf(source, sizeof(source), "%s/source", root);
        std::snprintf(target, sizeof(target), "%s/destination", root);
        const char *name = "long_child_name_requiring_path_growth_0123456789_abcdefghijklmnopqrstuvwxyz";
        std::snprintf(child, sizeof(child), "%s/%s", source, name);
        std::snprintf(copied, sizeof(copied), "%s/%s", target, name);
        current = this;
        return (FT_TRUE);
    }

    ~copy_fixture()
    {
        g_su_copy_hooks = {};
        current = ft_nullptr;
        if (!owned)
            return ;
        std::error_code error;
        std::filesystem::remove(child, error);
        std::filesystem::remove(copied, error);
        std::filesystem::remove(source, error);
        std::filesystem::remove(target, error);
        std::filesystem::remove(root, error);
    }

    static ft_bool seed(const char *path, const char *text)
    {
        FILE *file = std::fopen(path, "wb");
        if (!file)
            return (FT_FALSE);
        const ft_size_t size = std::strlen(text);
        const ft_size_t written = std::fwrite(text, 1U, size, file);
        return (std::fclose(file) == 0 && written == size);
    }

    static ft_bool matches(const char *path, const char *expected)
    {
        FILE *file = std::fopen(path, "rb");
        if (!file)
            return (FT_FALSE);
        char bytes[64] = {};
        const ft_size_t size = std::fread(bytes, 1U, sizeof(bytes), file);
        const ft_bool complete = std::feof(file) && !std::ferror(file);
        return (std::fclose(file) == 0 && complete && size == std::strlen(expected)
            && std::memcmp(bytes, expected, size) == 0);
    }

    static int32_t open_input(const char *path, int32_t flags)
    {
        current->event('S');
        current->input = su_open(path, flags);
        if (current->input < 0)
            current->valid = FT_FALSE;
        return (current->input);
    }

    static int32_t open_output(const char *path, int32_t flags, mode_t mode)
    {
        current->event('D');
        current->output = su_open(path, flags, mode);
        if ((current->output < 0) != (current->scenario == 2))
            current->valid = FT_FALSE;
        return (current->output);
    }

    static int64_t read_chunk(int32_t descriptor, void *buffer, ft_size_t size)
    {
        current->event('R');
        if (descriptor != current->input)
            current->valid = FT_FALSE;
        ++current->reads;
        if (current->scenario == 4)
        {
            if (current->reads == 2)
                return (-1);
            size = 3U;
        }
        return (su_read(descriptor, buffer, size));
    }

    static int64_t write_chunk(int32_t descriptor, const void *buffer, ft_size_t size)
    {
        current->event('W');
        ft_size_t expected = 6U;
        if (current->scenario == 4)
            expected = 3U;
        if (descriptor != current->output || size != expected
            || std::memcmp(buffer, "abcdef", expected) != 0)
            current->valid = FT_FALSE;
        if (current->scenario == 5)
            return (-1);
        return (su_write(descriptor, buffer, size));
    }

    static int32_t close_descriptor(int32_t descriptor)
    {
        const ft_bool source_close = descriptor == current->input;
        if (source_close)
            current->event('s');
        else if (descriptor == current->output)
            current->event('d');
        else
            current->valid = FT_FALSE;
        if (su_close(descriptor) != 0)
            current->valid = FT_FALSE;
        if ((source_close && current->scenario == 6)
            || (!source_close && current->scenario == 7))
            return (-1);
        return (0);
    }

    ft_bool copy_file(int32_t number, const char *order, const char *expected)
    {
        if (!prepare(number) || !seed(source, "abcdef"))
            return (FT_FALSE);
        if (number == 2)
        {
            std::error_code error;
            if (!std::filesystem::create_directory(target, error))
                return (FT_FALSE);
        }
        else if (!seed(target, "previous destination"))
            return (FT_FALSE);
        g_su_copy_hooks.open_source = open_input;
        g_su_copy_hooks.open_target = open_output;
        g_su_copy_hooks.read_source = read_chunk;
        g_su_copy_hooks.write_target = write_chunk;
        g_su_copy_hooks.close_file = close_descriptor;
        const char *destination = target;
        if (number == 1)
            destination = ft_nullptr;
        const int32_t result = su_copy_file(source, destination);
        g_su_copy_hooks = {};
        int32_t wanted = -1;
        if (number == 3)
            wanted = 0;
        return (valid && result == wanted && ft_strcmp(events, order) == 0
            && matches(source, "abcdef") && (!expected || matches(target, expected)));
    }

    test_cma_failure_controller memory = {};

    static int32_t inspect(const char *path, int32_t *exists, int32_t *error)
    {
        current->event('V');
        const int32_t result = cmp_directory_exists(path, exists, error);
        if (current->scenario != 9 && (result != FT_ERR_SUCCESS || *exists != 1))
            current->valid = FT_FALSE;
        return (result);
    }

    static void prefix(const char *path)
    {
        if (ft_strcmp(path, current->source) == 0)
        {
            current->event('P');
            if (current->scenario == 11 || current->scenario == 13)
            {
                if (test_cma_failure_controller_initialize(current->memory) != FT_ERR_SUCCESS
                    || test_cma_failure_controller_begin(current->memory) != FT_ERR_SUCCESS)
                    current->valid = FT_FALSE;
            }
            return ;
        }
        current->event('Q');
        if (ft_strcmp(path, current->target) != 0)
            current->valid = FT_FALSE;
        if (current->scenario == 11 && (current->memory.allocation_slots == 0U
            || test_cma_failure_controller_fail_next(current->memory,
                TEST_CMA_FAILURE_ALLOCATE) != FT_ERR_SUCCESS))
            current->valid = FT_FALSE;
    }

    static file_dir *open_tree(const char *path, int32_t *error)
    {
        current->event('O');
        if (current->scenario == 12)
        {
            *error = FT_ERR_IO;
            return (ft_nullptr);
        }
        current->opened = cmp_dir_open(path, error);
        if (!current->opened)
            current->valid = FT_FALSE;
        return (current->opened);
    }

    static file_dirent *next_entry(file_dir *stream, int32_t *error)
    {
        if (stream != current->opened)
            current->valid = FT_FALSE;
        if (current->scenario == 14)
        {
            current->event('E');
            *error = FT_ERR_IO;
            return (ft_nullptr);
        }
        file_dirent *entry = cmp_dir_read(stream, error);
        if (!entry)
        {
            current->event('T');
            if (*error != FT_ERR_SUCCESS)
                current->valid = FT_FALSE;
        }
        else if (ft_strcmp(entry->d_name, ".") != 0 && ft_strcmp(entry->d_name, "..") != 0)
        {
            current->event('N');
            if (current->scenario == 13 && test_cma_failure_controller_fail_next(
                    current->memory, TEST_CMA_FAILURE_REALLOCATE) != FT_ERR_SUCCESS)
                current->valid = FT_FALSE;
        }
        return (entry);
    }

    static int32_t close_tree(file_dir *stream, int32_t *error)
    {
        current->event('C');
        if (stream != current->opened)
            current->valid = FT_FALSE;
        if (cmp_dir_close(stream, error) != 0)
            current->valid = FT_FALSE;
        current->opened = ft_nullptr;
        if (current->scenario == 16)
        {
            *error = FT_ERR_IO;
            return (-1);
        }
        return (0);
    }

    ft_bool copy_tree(int32_t number, const char *order)
    {
        std::error_code error;
        if (!prepare(number))
            return (FT_FALSE);
        if (number == 9)
        {
            if (!seed(source, "file"))
                return (FT_FALSE);
        }
        else if (!std::filesystem::create_directory(source, error))
            return (FT_FALSE);
        if (number == 10 && !seed(target, "blocked"))
            return (FT_FALSE);
        if ((number == 13 || number == 14) && !seed(child, "child"))
            return (FT_FALSE);
        if (number == 15 && (!std::filesystem::create_directory(child, error)
            || !std::filesystem::create_directory(target, error) || !seed(copied, "blocked")))
            return (FT_FALSE);
        g_su_copy_hooks.inspect_source = inspect;
        g_su_copy_hooks.before_prefix = prefix;
        g_su_copy_hooks.open_directory = open_tree;
        g_su_copy_hooks.read_entry = next_entry;
        g_su_copy_hooks.close_directory = close_tree;
        g_su_copy_hooks.open_source = open_input;
        const char *destination = target;
        if (number == 8)
            destination = ft_nullptr;
        const int32_t result = su_copy_directory_recursive(source, destination);
        g_su_copy_hooks = {};
        if (number == 11 || number == 13)
        {
            const ft_size_t live = memory.allocation_slots;
            const ft_size_t denied = memory.denied_size;
            if (!memory.active || test_cma_failure_controller_end(memory) != FT_ERR_SUCCESS
                || live != 0U || (number == 11 && denied <= std::strlen(target))
                || (number == 13 && denied <= std::strlen(child)))
                valid = FT_FALSE;
        }
        if (!valid || result != -1 || ft_strcmp(order, events) != 0)
            return (FT_FALSE);
        if (number == 8 || number == 9)
            return (!std::filesystem::exists(target, error) && !error);
        if (number == 10)
            return (matches(target, "blocked"));
        if (number == 15)
            return (matches(copied, "blocked"));
        return (std::filesystem::is_directory(target, error) && !error
            && !std::filesystem::exists(copied, error) && !error);
    }
};
}

// SUF-01
FT_TEST(test_system_utils_copy_null_target)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(1, "", "previous destination"));
    return (1);
}

// SUF-02
FT_TEST(test_system_utils_copy_target_open_denied)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(2, "SDs", ft_nullptr));
    return (1);
}

// SUF-03
FT_TEST(test_system_utils_copy_truncate)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(3, "SDRWRsd", "abcdef"));
    return (1);
}

// SUF-04
FT_TEST(test_system_utils_copy_late_read_failure)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(4, "SDRWRsd", "abc"));
    return (1);
}

// SUF-05
FT_TEST(test_system_utils_copy_write_failure)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(5, "SDRWsd", ""));
    return (1);
}

// SUF-06
FT_TEST(test_system_utils_copy_source_close_failure)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(6, "SDRWRsd", "abcdef"));
    return (1);
}

// SUF-07
FT_TEST(test_system_utils_copy_target_close_failure)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_file(7, "SDRWRsd", "abcdef"));
    return (1);
}

// SUF-08
FT_TEST(test_system_utils_copy_tree_null_target)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(8, ""));
    return (1);
}

// SUF-09
FT_TEST(test_system_utils_copy_tree_regular_source)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(9, "V"));
    return (1);
}

// SUF-10
FT_TEST(test_system_utils_copy_tree_blocked_root)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(10, "V"));
    return (1);
}

// SUF-11
FT_TEST(test_system_utils_copy_tree_prefix_denied)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(11, "VPQ"));
    return (1);
}

// SUF-12
FT_TEST(test_system_utils_copy_tree_open_denied)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(12, "VPQO"));
    return (1);
}

// SUF-13
FT_TEST(test_system_utils_copy_tree_child_denied)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(13, "VPQONC"));
    return (1);
}

// SUF-14
FT_TEST(test_system_utils_copy_tree_read_error)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(14, "VPQOEC"));
    return (1);
}

// SUF-15
FT_TEST(test_system_utils_copy_tree_blocked_child)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(15, "VPQONC"));
    return (1);
}

// SUF-16
FT_TEST(test_system_utils_copy_tree_close_error)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.copy_tree(16, "VPQOTC"));
    return (1);
}

// SUF-17
FT_TEST(test_system_utils_copy_permissions_missing)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.prepare(17));
    mode_t permissions = 0641;
    FT_ASSERT_EQ(-1, su_inspect_permissions(fixture.source, &permissions));
    FT_ASSERT_EQ(0641, permissions);
    return (1);
}

// SUF-18
FT_TEST(test_system_utils_copy_permissions_change)
{
    copy_fixture fixture;
    FT_ASSERT(fixture.prepare(18));
    FT_ASSERT(fixture.seed(fixture.source, "test"));
    const int32_t result = su_chmod(fixture.source, 4, 0, 0);
#if defined(_WIN32) || defined(_WIN64)
    struct _stat info = {};
    const int32_t observed = _stat(fixture.source, &info);
    const int32_t restored = _chmod(fixture.source, _S_IREAD | _S_IWRITE);
    FT_ASSERT_EQ(0, restored);
    FT_ASSERT_EQ(_S_IREAD, info.st_mode & (_S_IREAD | _S_IWRITE));
#else
    struct stat info = {};
    const int32_t observed = stat(fixture.source, &info);
    FT_ASSERT_EQ(0400, info.st_mode & 0777);
#endif
    FT_ASSERT_EQ(0, result);
    FT_ASSERT_EQ(0, observed);
    return (1);
}
