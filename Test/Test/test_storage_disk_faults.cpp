#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Storage/storage_backend_test_hooks.hpp"
#include "../../Modules/File/file_internal.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"

namespace
{
struct io_selector
{
    inline static thread_local io_selector *active{};
    const char *path;
    int32_t id;
    int32_t descriptor = -1;
    int32_t calls = 0;
    int32_t hits = 0;
    int64_t prefix = 0;

    io_selector(const char *target, int32_t number) : path(target), id(number)
    {
        active = this;
        file_replace_test_hooks::writing_target = [](const char *name, int32_t fd)
        {
            if (ft_strcmp(name, active->path) == 0)
                active->descriptor = fd;
            return ;
        };
        file_replace_test_hooks::write = [](int32_t fd, const char *data,
            ft_size_t size, int64_t *written) -> int32_t
        {
            if (fd == active->descriptor && active->id <= 10)
            {
                ++active->calls;
                if (active->prefix > 0 && active->id == 10 && !active->hits)
                {
                    ++active->hits;
                    return (FT_ERR_IO);
                }
                if (!active->prefix && size > 1)
                {
                    const auto status = cmp_write(fd, data, 1, written);
                    active->prefix = *written;
                    if (active->id == 9)
                        ++active->hits;
                    return (status);
                }
            }
            return (cmp_write(fd, data, size, written));
        };
        file_replace_test_hooks::close_stage = [](int32_t fd, const char *, int32_t status) -> int32_t
        {
            const auto closed = cmp_close(fd);
            if (closed == FT_ERR_SUCCESS && status == FT_ERR_SUCCESS
                && active->id == 11 && fd == active->descriptor)
            {
                ++active->hits;
                return (FT_ERR_IO);
            }
            return (closed);
        };
        storage_backend_test::reject = [](const char *name, ft_bool opening) -> ft_bool
        {
            if (ft_strcmp(name, active->path) != 0 || active->hits)
                return (FT_FALSE);
            if ((opening && active->id == 13) || (!opening && active->id == 12))
            {
                ++active->hits;
                return (FT_TRUE);
            }
            return (FT_FALSE);
        };
    }

    ~io_selector()
    {
        storage_backend_test::reject = ft_nullptr;
        file_replace_test_hooks::writing_target = ft_nullptr;
        file_replace_test_hooks::write = ft_nullptr;
        file_replace_test_hooks::close_stage = ft_nullptr;
        active = ft_nullptr;
    }
};

struct disk_target
{
    const char *path;
    ~disk_target()
    {
        (void)file_delete(path);
    }
};
}

// STO-IO09
FT_TEST(test_storage_disk_short_write)
{
    const char *path = "test_storage_short_write.json";
    disk_target cleanup{path};
    constexpr char prior[] = "{\"kv_store\":{\"item\":\"old\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, prior, sizeof(prior) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("item", "replacement"));
    {
        io_selector probe(path, 9);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
        FT_ASSERT_EQ(1, probe.hits);
        FT_ASSERT_EQ(1, probe.prefix);
        FT_ASSERT(probe.calls >= 2);
    }
    kv_store reader;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("replacement", reader.kv_get("item")));
    return (1);
}

// STO-IO10
FT_TEST(test_storage_disk_write_error)
{
    const char *path = "test_storage_write_error.json";
    disk_target cleanup{path};
    constexpr char prior[] = "{\"kv_store\":{\"item\":\"old\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, prior, sizeof(prior) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("item", "replacement"));
    {
        io_selector probe(path, 10);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_flush());
        FT_ASSERT_EQ(1, probe.hits);
        FT_ASSERT_EQ(1, probe.prefix);
        FT_ASSERT(probe.calls >= 2);
    }
    kv_store old;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("old", old.kv_get("item")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    kv_store reader;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("replacement", reader.kv_get("item")));
    return (1);
}

// STO-IO11
FT_TEST(test_storage_disk_close_error)
{
    const char *path = "test_storage_close_error.json";
    disk_target cleanup{path};
    constexpr char prior[] = "{\"kv_store\":{\"item\":\"old\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, prior, sizeof(prior) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("item", "replacement"));
    {
        io_selector probe(path, 11);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_flush());
        FT_ASSERT_EQ(1, probe.hits);
    }
    kv_store old;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("old", old.kv_get("item")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_flush());
    kv_store reader;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(path));
    FT_ASSERT_EQ(0, ft_strcmp("replacement", reader.kv_get("item")));
    return (1);
}

// STO-IO12
FT_TEST(test_storage_disk_metadata_error)
{
    const char *path = "test_storage_metadata_error.json";
    disk_target cleanup{path};
    constexpr char line[] = "{\"entry\":{\"key\":\"item\",\"value\":\"replacement\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, line, sizeof(line) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        io_selector probe(path, 12);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_backend(KV_STORE_BACKEND_JSON_LINES, path));
        FT_ASSERT_EQ(1, probe.hits);
    }
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(KV_STORE_BACKEND_JSON, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_backend(KV_STORE_BACKEND_JSON_LINES, path));
    FT_ASSERT_EQ(KV_STORE_BACKEND_JSON_LINES, owner.get_backend());
    FT_ASSERT(owner._file_path == path);
    FT_ASSERT_EQ(0, ft_strcmp("replacement", owner.kv_get("item")));
    return (1);
}

// STO-IO13
FT_TEST(test_storage_disk_open_error)
{
    const char *path = "test_storage_open_error.json";
    disk_target cleanup{path};
    constexpr char line[] = "{\"entry\":{\"key\":\"item\",\"value\":\"replacement\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, line, sizeof(line) - 1));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        io_selector probe(path, 13);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_backend(KV_STORE_BACKEND_JSON_LINES, path));
        FT_ASSERT_EQ(1, probe.hits);
    }
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(KV_STORE_BACKEND_JSON, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_backend(KV_STORE_BACKEND_JSON_LINES, path));
    FT_ASSERT_EQ(KV_STORE_BACKEND_JSON_LINES, owner.get_backend());
    FT_ASSERT(owner._file_path == path);
    FT_ASSERT_EQ(0, ft_strcmp("replacement", owner.kv_get("item")));
    return (1);
}
