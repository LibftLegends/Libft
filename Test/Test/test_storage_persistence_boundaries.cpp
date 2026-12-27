#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Parser/document_backend.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <string>

namespace
{
constexpr char empty_json[] = "{\"kv_store\":{}}";
struct storage_file
{
    const char *path;
    ~storage_file()
    {
        (void)file_delete(path);
    }
};
}

// STO-I1
FT_TEST(test_storage_initialize_missing)
{
    kv_store owner;
    const char *path = "storage_bad_input_1.json";
    storage_file cleanup{path};
    (void)file_delete(path);
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(path));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-I2
FT_TEST(test_storage_initialize_malformed)
{
    kv_store owner;
    const char *path = "storage_bad_input_2.json";
    storage_file cleanup{path};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "{", 1));
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(path));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-P1
FT_TEST(test_storage_flush_reserve_retry)
{
    const char *path = "storage_nine.json";
    storage_file cleanup{path};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, empty_json, sizeof(empty_json) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path));
    int32_t index = 0;
    while (index < 9)
    {
        const auto key = std::to_string(index);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set(key.c_str(), "old"));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("4", "new"));
    cma_set_alloc_limit(1U);
    const auto result = owner.kv_flush();
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    kv_store prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("old", prior.kv_get("4")));
    FT_ASSERT_EQ(9U, prior._data.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    kv_store current;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, current.initialize(path));
    FT_ASSERT_EQ(9U, current._data.size());
    index = 0;
    while (index < 9)
    {
        const auto key = std::to_string(index);
        const char *expected = "old";
        if (index == 4)
            expected = "new";
        FT_ASSERT_EQ(0, ft_strcmp(expected, current.kv_get(key.c_str())));
        ++index;
    }
    return (1);
}

// STO-IO04
FT_TEST(test_storage_mapped_sync_after_publication)
{
    const char *path = "test_storage_publish.bin";
    storage_file cleanup{path};
    (void)file_delete(path);
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_backend(KV_STORE_BACKEND_MEMORY_MAPPED, path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("item", "old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("item", "new"));
    cmp_test_set_directory_sync_failure(FT_ERR_IO);
    const auto result = owner.kv_flush();
    cmp_test_clear_sync_failures();
    FT_ASSERT_EQ(FT_ERR_IO, result);
    kv_store reader;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.set_backend(KV_STORE_BACKEND_MEMORY_MAPPED, path));
    FT_ASSERT_EQ(0, ft_strcmp("new", reader.kv_get("item")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    return (1);
}

// STO-IO05
FT_TEST(test_storage_snapshot_sink_io)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    struct failing_sink : ft_document_sink
    {
        int32_t calls = 0;
        int32_t write_all(const char *, ft_size_t) override
        {
            ++calls;
            return (FT_ERR_IO);
        }
    } endpoint;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, endpoint.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.write_snapshot(endpoint));
    FT_ASSERT_EQ(1, endpoint.calls);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-IO06
FT_TEST(test_storage_snapshot_source_io)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    struct failing_source : ft_document_source
    {
        int32_t calls = 0;
        int32_t read_all(ft_string &) override
        {
            ++calls;
            return (FT_ERR_IO);
        }
    } endpoint;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, endpoint.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.read_snapshot(endpoint));
    FT_ASSERT_EQ(1, endpoint.calls);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-IO07
FT_TEST(test_storage_flush_reject_17)
{
    // Keep the path copy under the 16-byte cap so the scratch allocation fails first.
    const char *path = "s7.json";
    storage_file cleanup{path};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, empty_json, sizeof(empty_json) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("k", "a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("k", "b"));
    cma_set_alloc_limit(16U);
    const auto result = owner.kv_flush();
    const auto rejected = g_cma_malloc_failure_for_test.size;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(17U, rejected);
    kv_store prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(0, ft_strcmp("a", prior.kv_get("k")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    kv_store current;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, current.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(0, ft_strcmp("b", current.kv_get("k")));
    return (1);
}

// STO-IO08
FT_TEST(test_storage_flush_reject_25)
{
    const char *path = "stio8.json";
    storage_file cleanup{path};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, empty_json, sizeof(empty_json) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("k", "a"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("k", ""));
    cma_set_alloc_limit(24U);
    const auto result = owner.kv_flush();
    const auto rejected = g_cma_malloc_failure_for_test.size;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(25U, rejected);
    kv_store prior;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prior.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(0, ft_strcmp("a", prior.kv_get("k")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    kv_store current;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, current.initialize(path, "0123456789abcdef", FT_TRUE, "x"));
    FT_ASSERT_EQ(0, ft_strcmp("", current.kv_get("k")));
    return (1);
}
