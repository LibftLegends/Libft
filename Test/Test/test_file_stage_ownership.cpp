#include "../test_internal.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>
#include "../../Modules/PThread/recursive_mutex.hpp"

namespace
{
struct staging_error {};

struct stage_fixture : filesystem_fixture
{
    inline static thread_local stage_fixture *active = ft_nullptr;
    char collider[96] = {};
    char retry[96] = {};
    char candidate[192] = {};
    int32_t descriptor = -1;
    ft_size_t requests = 0U;
    ft_size_t attempts = 0U;
    ft_size_t providers = 0U;
    ft_size_t writes = 0U;
    ft_bool fail_entropy = FT_FALSE;
    ft_bool retry_once = FT_FALSE;
    ft_bool throw_error = FT_FALSE;
    ft_bool valid = FT_TRUE;
    ft_bool staged = FT_FALSE;

    static int32_t entropy(unsigned char *bytes, ft_size_t size)
    {
        ++active->requests;
        if (!bytes || size != 3U)
        {
            active->valid = FT_FALSE;
            return (FT_ERR_INVALID_ARGUMENT);
        }
        if (active->fail_entropy)
            return (FT_ERR_TERMINATED);
        bytes[0] = 0x11;
        bytes[1] = 0x22;
        bytes[2] = 0x33;
        if (active->retry_once && active->requests == 2U)
        {
            bytes[0] = 0x44;
            bytes[1] = 0x55;
            bytes[2] = 0x66;
        }
        return (FT_ERR_SUCCESS);
    }

    static int32_t temp_provider(char **path)
    {
        ++active->providers;
        return (cmp_translate_path_to_native(active->root, path));
    }

    static void opened(const char *path, int32_t descriptor)
    {
        ++active->attempts;
        active->descriptor = descriptor;
        std::snprintf(active->candidate, sizeof(active->candidate), "%s", path);
    }

    static int32_t writer(int32_t descriptor, void *context)
    {
        ++active->writes;
        if (context != active || descriptor != active->descriptor)
            active->valid = FT_FALSE;
        active->staged = file_write_all_to_descriptor(descriptor, "next", 4U) == FT_ERR_SUCCESS;
        if (active->throw_error)
            throw staging_error();
        return (FT_ERR_TERMINATED);
    }

    ft_bool begin()
    {
        if (!create())
            return (FT_FALSE);
        std::snprintf(collider, sizeof(collider), "%s/atomic112233", root);
        std::snprintf(retry, sizeof(retry), "%s/atomic445566", root);
        active = this;
        file_temp_entropy_for_test = entropy;
        file_replace_test_hooks::candidate_opened = opened;
        file_replace_test_hooks::temp_directory = temp_provider;
        return (FT_TRUE);
    }

    void reset()
    {
        file_temp_entropy_for_test = ft_nullptr;
        file_replace_test_hooks::candidate_opened = ft_nullptr;
        file_replace_test_hooks::temp_directory = ft_nullptr;
        active = ft_nullptr;
    }

    ~stage_fixture()
    {
        reset();
        if (owned)
        {
            (void)std::remove(collider);
            (void)std::remove(retry);
        }
    }

    ft_bool closed_and_removed()
    {
        if (descriptor < 0 || !candidate[0])
            return (FT_FALSE);
        int64_t count = 0;
        char value = 0;
        const int32_t read_error = cmp_read(descriptor, &value, 1U, &count);
        if (read_error != FT_ERR_INVALID_HANDLE)
        {
            (void)cmp_close(descriptor);
            return (FT_FALSE);
        }
        std::error_code error;
        return (!std::filesystem::exists(candidate, error) && !error);
    }

    ft_bool adopted(ft_bool use_default, ft_string &output)
    {
        int32_t published = -1;
        const char *directory = root;
        if (use_default)
            directory = "";
        const int32_t result = file_secure_temp_file(directory, "atomic", &output, &published);
        reset();
        if (result != FT_ERR_SUCCESS || published < 0)
            return (FT_FALSE);
        const int32_t written = file_write_all_to_descriptor(published, "user", 4U);
        const int32_t closed = cmp_close(published);
        std::error_code error;
        ft_bool ok = valid && output.is_initialised() && published == descriptor
            && attempts == 1U && requests == 1U && providers == static_cast<ft_size_t>(use_default)
            && written == FT_ERR_SUCCESS && closed == FT_ERR_SUCCESS
            && std::filesystem::equivalent(output.c_str(), collider, error) && !error;
        FILE *input = std::fopen(collider, "rb");
        if (!input)
            return (FT_FALSE);
        char bytes[5] = {};
        const ft_size_t count = std::fread(bytes, 1U, sizeof(bytes), input);
        return (std::fclose(input) == 0 && ok && count == 4U
            && std::memcmp(bytes, "user", 4U) == 0 && std::remove(collider) == 0);
    }

    ft_bool preserved()
    {
        return (exact("old data with a longer tail"));
    }

    ft_bool collision_preserved()
    {
        FILE *input = std::fopen(collider, "rb");
        if (!input)
            return (FT_FALSE);
        char data[64] = {};
        const ft_size_t size = std::fread(data, 1U, sizeof(data), input);
        const char expected[] = "old data with a longer tail";
        return (std::fclose(input) == 0 && size == sizeof(expected) - 1U
            && std::memcmp(data, expected, size) == 0);
    }
};
}

// FMR-01
FT_TEST(test_file_candidate_entropy)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("unchanged"));
    int32_t published = 71;
    fixture.fail_entropy = FT_TRUE;
    const int32_t result = file_secure_temp_file(fixture.root, "atomic", &output, &published);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_TERMINATED, result);
    FT_ASSERT_EQ(71, published);
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "unchanged"));
    FT_ASSERT(fixture.valid);
    FT_ASSERT_EQ(1U, fixture.requests);
    FT_ASSERT_EQ(0U, fixture.attempts);
    FT_ASSERT(std::filesystem::is_empty(fixture.root));
    return (1);
}

// FMR-03
FT_TEST(test_file_candidate_collision_exhausted)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("unchanged"));
    int32_t published = 71;
    FT_ASSERT(fixture.seed(fixture.collider));
    const int32_t result = file_secure_temp_file(fixture.root, "atomic", &output, &published);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, result);
    FT_ASSERT_EQ(71, published);
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "unchanged"));
    FT_ASSERT(fixture.valid);
    FT_ASSERT_EQ(64U, fixture.requests);
    FT_ASSERT_EQ(64U, fixture.attempts);
    FT_ASSERT(fixture.collision_preserved());
    return (1);
}

// FMR-05
FT_TEST(test_file_candidate_output_lock)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("unchanged"));
    int32_t published = 71;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = output._mutex;
    const int32_t result = file_secure_temp_file(fixture.root, "atomic", &output, &published);
    pt_recursive_mutex_fail_lock_for_test = previous;
    fixture.reset();
    FT_ASSERT(fixture.closed_and_removed());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(71, published);
    FT_ASSERT_EQ(0, ft_strcmp(output.c_str(), "unchanged"));
    FT_ASSERT(fixture.valid);
    FT_ASSERT_EQ(1U, fixture.requests);
    FT_ASSERT_EQ(1U, fixture.attempts);
    return (1);
}

// FMR-04
FT_TEST(test_file_candidate_default_directory)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT(fixture.adopted(FT_TRUE, output));
    return (1);
}

// FMR-L01
FT_TEST(test_file_candidate_fresh_output)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT(fixture.adopted(FT_FALSE, output));
    return (1);
}

// FMR-L02
FT_TEST(test_file_candidate_destroyed_output)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(fixture.adopted(FT_FALSE, output));
    return (1);
}

// FMR-02
FT_TEST(test_file_stage_entropy_error)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    fixture.fail_entropy = FT_TRUE;
    const int32_t result = file_write_all_atomic_stream(fixture.leaf, 4U,
        stage_fixture::writer, &fixture);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_TERMINATED, result);
    FT_ASSERT(fixture.valid && fixture.preserved());
    FT_ASSERT_EQ(1U, fixture.requests);
    FT_ASSERT_EQ(0U, fixture.attempts);
    FT_ASSERT_EQ(0U, fixture.writes);
    return (1);
}

// FAS-01
FT_TEST(test_file_stage_null_path)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_write_all_atomic_stream(ft_nullptr, 4U,
        stage_fixture::writer, &fixture);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, result);
    FT_ASSERT_EQ(0U, fixture.writes);
    FT_ASSERT_EQ(0U, fixture.requests);
    FT_ASSERT_EQ(0U, fixture.attempts);
    FT_ASSERT(fixture.preserved());
    return (1);
}

// FAS-02
FT_TEST(test_file_stage_null_writer)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_write_all_atomic_stream(fixture.leaf, 4U,
        ft_nullptr, &fixture);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, result);
    FT_ASSERT_EQ(0U, fixture.writes);
    FT_ASSERT_EQ(0U, fixture.requests);
    FT_ASSERT_EQ(0U, fixture.attempts);
    FT_ASSERT(fixture.preserved());
    return (1);
}

// FAS-03
FT_TEST(test_file_stage_empty_path)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_write_all_atomic_stream("", 4U,
        stage_fixture::writer, &fixture);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, result);
    FT_ASSERT_EQ(0U, fixture.writes);
    FT_ASSERT_EQ(0U, fixture.requests);
    FT_ASSERT_EQ(0U, fixture.attempts);
    FT_ASSERT(fixture.preserved());
    return (1);
}

// FAR-12a
FT_TEST(test_file_stage_collision_retry)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    FT_ASSERT(fixture.seed(fixture.collider));
    fixture.retry_once = FT_TRUE;
    const int32_t result = file_write_all_atomic(fixture.leaf, "new", 3U);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(fixture.valid && fixture.collision_preserved());
    FT_ASSERT_EQ(2U, fixture.requests);
    FT_ASSERT_EQ(fixture.requests, fixture.attempts);
    FT_ASSERT(!std::filesystem::exists(fixture.retry));
    FT_ASSERT(fixture.exact("new"));
    return (1);
}

// FAR-12b
FT_TEST(test_file_stage_collision_exhaustion)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    FT_ASSERT(fixture.seed(fixture.collider));
    fixture.retry_once = FT_FALSE;
    const int32_t result = file_write_all_atomic(fixture.leaf, "new", 3U);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, result);
    FT_ASSERT(fixture.valid && fixture.collision_preserved());
    FT_ASSERT_EQ(64U, fixture.requests);
    FT_ASSERT_EQ(fixture.requests, fixture.attempts);
    FT_ASSERT(!std::filesystem::exists(fixture.retry));
    FT_ASSERT(fixture.preserved());
    return (1);
}

// FAR-13
FT_TEST(test_file_stage_writer_rejects)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_write_all_atomic_stream(fixture.leaf, 4U,
        stage_fixture::writer, &fixture);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_TERMINATED, result);
    FT_ASSERT(fixture.closed_and_removed());
    FT_ASSERT_EQ(1U, fixture.writes);
    FT_ASSERT_EQ(1U, fixture.attempts);
    FT_ASSERT(fixture.staged && fixture.valid && fixture.preserved());
    return (1);
}

// FAR-14
FT_TEST(test_file_stage_writer_throws)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    fixture.throw_error = FT_TRUE;
    ft_bool propagated = FT_FALSE;
    try
    {
        (void)file_write_all_atomic_stream(fixture.leaf, 4U, stage_fixture::writer, &fixture);
    }
    catch (const staging_error &)
    {
        propagated = FT_TRUE;
    }
    fixture.reset();
    FT_ASSERT(propagated);
    FT_ASSERT(fixture.closed_and_removed());
    FT_ASSERT_EQ(1U, fixture.writes);
    FT_ASSERT_EQ(1U, fixture.attempts);
    FT_ASSERT(fixture.staged && fixture.valid && fixture.preserved());
    return (1);
}

// FAR-04
FT_TEST(test_file_stage_null_path_guard)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, file_write_all_atomic(ft_nullptr, "a", 1U));
    return (1);
}

// FAR-06
FT_TEST(test_file_stage_empty_path_guard)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, file_write_all_atomic("", "a", 1U));
    return (1);
}

// FAR-07
FT_TEST(test_file_stage_empty_safe_path_guard)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_PATH, file_replace_safe("", "a", 1U));
    return (1);
}

// FAR-08
FT_TEST(test_file_stage_empty_file_write_all_atomic)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_write_all_atomic(fixture.leaf, ft_nullptr, 0U);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(fixture.exact(""));
    return (1);
}

// FAR-09
FT_TEST(test_file_stage_empty_file_replace_safe)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    const int32_t result = file_replace_safe(fixture.leaf, ft_nullptr, 0U);
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(fixture.exact(""));
    return (1);
}

// FAR-18
FT_TEST(test_file_stage_skips_sync)
{
    stage_fixture fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT(fixture.seed(fixture.leaf));
    cmp_test_set_file_sync_failure(FT_ERR_IO);
    cmp_test_set_directory_sync_failure(FT_ERR_IO);
    const int32_t result = file_write_all_atomic(fixture.leaf, "new", 3U);
    cmp_test_clear_sync_failures();
    fixture.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT(fixture.exact("new"));
    return (1);
}
