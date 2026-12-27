#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "../../Modules/System_utils/system_utils.hpp"
#include "test_filesystem_requests.hpp"
#include <cerrno>
#include <fcntl.h>
#if defined(_WIN32) || defined(_WIN64)
# include <io.h>
#endif

namespace
{
constexpr char payload[] = {'a', 0, 'c', 'd'};

static void *copy_allocate(ft_size_t size, void *data)
{
    path_requests &trace = *path_requests::active;
    if (size == 379U && trace.deny == 0U)
        trace.deny = trace.count + 1U;
    return (path_requests::allocate(size, data));
}

struct copy_probe : filesystem_fixture
{
    inline static thread_local copy_probe *active = ft_nullptr;
    int32_t input = -1;
    int32_t output = -1;
    int32_t reads = 0;
    int32_t writes = 0;
    int32_t fail_read = 0;
    int32_t fail_write = 0;
    ft_size_t chunk = 4U;
    ft_size_t persisted = 0U;
    const char *first = ft_nullptr;
    ft_bool partial = FT_FALSE;
    ft_bool stall = FT_FALSE;
    ft_bool valid = FT_TRUE;

    static int32_t read_step(int32_t fd, void *data, ft_size_t count,
        int64_t *bytes, int32_t *system_error)
    {
        copy_probe &p = *active;
        if (p.reads == 0)
            p.input = fd;
        if (fd < 0 || p.input != fd || count != p.chunk)
            p.valid = FT_FALSE;
        ++p.reads;
        if (p.reads == p.fail_read)
        {
            *bytes = 0;
            *system_error = EIO;
            return (FT_ERR_IO);
        }
        return (cmp_read(fd, data, count, bytes, system_error));
    }

    static int64_t write_step(int32_t fd, const void *data, ft_size_t count)
    {
        int64_t written = 0;
        if (!active)
        {
            if (cmp_write(fd, data, count, &written) != FT_ERR_SUCCESS)
                return (-1);
            return (written);
        }
        copy_probe &p = *active;
        if (p.writes == 0)
        {
            p.output = fd;
            p.first = static_cast<const char *>(data);
        }
        ++p.writes;
        if (p.reads != 1 || fd < 0 || p.input == fd || p.output != fd
            || p.persisted >= p.chunk || count != p.chunk - p.persisted
            || data != p.first + p.persisted
            || std::memcmp(data, payload + p.persisted, count) != 0)
        {
            p.valid = FT_FALSE;
            errno = EIO;
            return (-1);
        }
        if (p.writes == p.fail_write)
        {
            errno = EIO;
            return (-1);
        }
        if (p.stall)
            return (0);
        if (p.partial && p.writes == 1)
            count = 1U;
        if (cmp_write(fd, data, count, &written) != FT_ERR_SUCCESS
            || written != static_cast<int64_t>(count))
        {
            p.valid = FT_FALSE;
            errno = EIO;
            return (-1);
        }
        p.persisted += count;
        return (written);
    }

    ft_bool run(int32_t expected, int32_t read_count, int32_t write_count,
        ft_size_t prefix)
    {
        if (!create() || !seed(leaf)
            || file_write_all(peer, payload, sizeof(payload)) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        active = this;
        g_su_read_for_test = read_step;
        su_set_write_syscall_hook(write_step);
        const int32_t result = file_copy_with_buffer(peer, leaf, chunk);
        su_reset_write_syscall_hook();
        g_su_read_for_test = ft_nullptr;
        active = ft_nullptr;
        ft_string bytes;
        if (bytes.initialize() != FT_ERR_SUCCESS || file_read_all(leaf, bytes) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        return (valid && result == expected && reads == read_count
            && writes == write_count && persisted == prefix && bytes.size() == prefix
            && (prefix == 0U || std::memcmp(bytes.c_str(), payload, prefix) == 0));
    }
};

struct copy_pair : filesystem_fixture
{
    int32_t source = -1;
    int32_t destination = -1;
    int32_t ends[2] = {-1, -1};

    ft_bool prepare()
    {
        if (!create() || !seed(leaf) || !seed(peer))
            return (FT_FALSE);
        source = cmp_open(peer, O_RDONLY);
        return (source >= 0);
    }

    ft_bool connect_pipe()
    {
#if defined(_WIN32) || defined(_WIN64)
        return (_pipe(ends, 4096, _O_BINARY) == 0);
#else
        return (pipe(ends) == 0);
#endif
    }

    ~copy_pair()
    {
        if (source >= 0)
            (void)cmp_close(source);
        if (destination >= 0)
            (void)cmp_close(destination);
        if (ends[0] >= 0)
            (void)cmp_close(ends[0]);
        if (ends[1] >= 0)
            (void)cmp_close(ends[1]);
    }
};
}

// FCP-01
FT_TEST(test_file_copy_contract_missing_source)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT(!std::filesystem::exists(f.peer));
    FT_ASSERT_EQ(FT_ERR_IO, file_copy(f.peer, f.leaf));
    FT_ASSERT(f.exact("old data with a longer tail"));
    return (1);
}

// FCP-02
FT_TEST(test_file_copy_contract_missing_parent)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.peer));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    FT_ASSERT_EQ(FT_ERR_IO, file_copy(f.peer, f.nested));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.peer, value));
    FT_ASSERT(value == "old data with a longer tail");
    return (1);
}

// FCP-03
FT_TEST(test_file_copy_contract_empty_source)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.leaf));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.peer, "", 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_copy(f.peer, f.leaf));
    FT_ASSERT(f.exact(""));
    return (1);
}

// FCP-04
FT_TEST(test_file_copy_contract_caller_scratch)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    char buffer[3] = {0, 0, '!'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(f.peer, payload, sizeof(payload)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_copy_using_buffer(f.peer, f.leaf, buffer, 2U));
    FT_ASSERT_EQ('!', buffer[2]);
    FT_ASSERT_EQ(0, std::memcmp(buffer, payload + 2, 2U));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.leaf, value));
    FT_ASSERT_EQ(sizeof(payload), value.size());
    FT_ASSERT_EQ(0, std::memcmp(payload, value.c_str(), sizeof(payload)));
    return (1);
}

// FCP-05
FT_TEST(test_file_copy_contract_first_read)
{
    copy_probe p;
    p.fail_read = 1;
    FT_ASSERT(p.run(FT_ERR_IO, 1, 0, 0U));
    return (1);
}

// FCP-06
FT_TEST(test_file_copy_contract_second_read)
{
    copy_probe p;
    p.chunk = 2U;
    p.fail_read = 2;
    FT_ASSERT(p.run(FT_ERR_IO, 2, 1, 2U));
    return (1);
}

// FCP-07
FT_TEST(test_file_copy_contract_first_write)
{
    copy_probe p;
    p.fail_write = 1;
    FT_ASSERT(p.run(FT_ERR_IO, 1, 1, 0U));
    return (1);
}

// FCP-08
FT_TEST(test_file_copy_contract_after_short_write)
{
    copy_probe p;
    p.partial = FT_TRUE;
    p.fail_write = 2;
    FT_ASSERT(p.run(FT_ERR_IO, 1, 2, 1U));
    return (1);
}

// FCP-09
FT_TEST(test_file_copy_contract_zero_write)
{
    copy_probe p;
    p.stall = FT_TRUE;
    FT_ASSERT(p.run(FT_ERR_IO, 1, 1, 0U));
    return (1);
}

// FCP-10
FT_TEST(test_file_copy_contract_short_recovery)
{
    copy_probe p;
    p.partial = FT_TRUE;
    FT_ASSERT(p.run(FT_ERR_SUCCESS, 2, 2, 4U));
    return (1);
}

// FCP-11
FT_TEST(test_file_copy_contract_scratch_denied)
{
    filesystem_fixture f;
    FT_ASSERT(f.create());
    FT_ASSERT(f.seed(f.peer));
    FT_ASSERT(!std::filesystem::exists(f.leaf));
    path_requests trace;
    FT_ASSERT(trace.begin());
    cma_backend_hooks hooks = trace.memory.hooks;
    hooks.allocate = copy_allocate;
    hooks.reallocate = path_requests::resize;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&hooks));
    const int32_t result = file_copy_with_buffer(f.peer, f.leaf, 379U);
    const ft_size_t outstanding = trace.memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(trace.memory));
    FT_ASSERT(trace.deny > 0U && trace.deny <= 16U);
    FT_ASSERT_EQ(379U, trace.sizes[trace.deny - 1U]);
    FT_ASSERT_EQ(0U, outstanding);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT(f.exact(""));
    return (1);
}

// FCP-C01
FT_TEST(test_file_copy_contract_prepare_regular)
{
    copy_pair f;
    FT_ASSERT(f.prepare());
    f.destination = cmp_open(f.leaf, O_RDWR);
    FT_ASSERT(f.destination >= 0);
    ft_bool regular = FT_FALSE;
    FT_ASSERT_EQ(0, cmp_prepare_file_copy_destination(f.source, f.destination, regular));
    FT_ASSERT_EQ(FT_TRUE, regular);
    FT_ASSERT(f.exact(""));
    return (1);
}

// FCP-C02
FT_TEST(test_file_copy_contract_prepare_identity)
{
    copy_pair f;
    FT_ASSERT(f.prepare());
    f.destination = cmp_open(f.peer, O_RDWR);
    FT_ASSERT(f.destination >= 0);
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_prepare_file_copy_destination(f.source, f.destination, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    ft_string data;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, data.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_read_all(f.peer, data));
    FT_ASSERT(data == "old data with a longer tail");
    return (1);
}

// FCP-C03
FT_TEST(test_file_copy_contract_prepare_pipe_output)
{
    copy_pair f;
    FT_ASSERT(f.prepare());
    FT_ASSERT(f.connect_pipe());
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(0, cmp_prepare_file_copy_destination(f.source, f.ends[1], regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    char value = 0;
    FT_ASSERT_EQ(1, su_write(f.ends[1], "z", 1U));
    FT_ASSERT_EQ(1, su_read(f.ends[0], &value, 1U));
    FT_ASSERT_EQ('z', value);
    return (1);
}

// FCP-C04
FT_TEST(test_file_copy_contract_prepare_pipe_input)
{
    copy_pair f;
    FT_ASSERT(f.prepare());
    f.destination = cmp_open(f.leaf, O_RDWR);
    FT_ASSERT(f.destination >= 0);
    FT_ASSERT(f.connect_pipe());
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(0, cmp_prepare_file_copy_destination(f.ends[0], f.destination, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    FT_ASSERT(f.exact(""));
    return (1);
}

// FCP-C05
FT_TEST(test_file_copy_contract_prepare_readonly)
{
    copy_pair f;
    FT_ASSERT(f.prepare());
    f.destination = cmp_open(f.leaf, O_RDONLY);
    FT_ASSERT(f.destination >= 0);
    ft_bool regular = FT_TRUE;
    FT_ASSERT_EQ(-1, cmp_prepare_file_copy_destination(f.source, f.destination, regular));
    FT_ASSERT_EQ(FT_FALSE, regular);
    FT_ASSERT(f.exact("old data with a longer tail"));
    return (1);
}
