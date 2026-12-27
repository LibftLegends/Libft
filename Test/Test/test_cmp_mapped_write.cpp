#include "test_cmp_mapped_fixture.hpp"

// CMW-01
FT_TEST(test_cmp_mapped_write_negative)
{
    mapped_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_storage_write_memory_mapped_descriptor(-1, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
    FT_ASSERT(p.trace(""));
    return (1);
}

// CMW-02
FT_TEST(test_cmp_mapped_write_null)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, ft_nullptr, 1U));
    FT_ASSERT(p.trace(""));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CMW-03
FT_TEST(test_cmp_mapped_write_oversized)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    const ft_size_t huge = std::numeric_limits<ft_size_t>::max();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, huge));
    FT_ASSERT(p.trace(""));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMW-04
FT_TEST(test_cmp_mapped_write_untracked)
{
    mapped_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    const int32_t raw = _open(p.leaf, _O_RDWR | _O_BINARY);
    FT_ASSERT(raw >= 0);
    const HANDLE handle = cmp_retrieve_handle(raw);
    const int32_t status = cmp_storage_write_memory_mapped_descriptor(raw, MAPPED_BYTES, sizeof(MAPPED_BYTES));
    const int32_t closed = _close(raw);
    FT_ASSERT(handle == INVALID_HANDLE_VALUE);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, status);
    FT_ASSERT_EQ(0, closed);
    FT_ASSERT(p.trace(""));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CMW-05
FT_TEST(test_cmp_mapped_write_seek_failed)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    p.fail = 'k';
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
    FT_ASSERT(p.trace("k"));
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}
#endif

// CMW-06
FT_TEST(test_cmp_mapped_write_readonly)
{
    mapped_probe p;
    FT_ASSERT(p.writer(O_RDONLY));
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("kt"));
#else
    FT_ASSERT(p.trace("t"));
#endif
    FT_ASSERT(p.exact("old data with a longer tail"));
    return (1);
}

// CMW-07
FT_TEST(test_cmp_mapped_write_truncate_empty)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, ft_nullptr, 0U));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("kt"));
#else
    FT_ASSERT(p.trace("t"));
#endif
    FT_ASSERT(p.close_writer(0U));
    FT_ASSERT(p.exact(""));
    return (1);
}

// CMW-08
FT_TEST(test_cmp_mapped_write_binary)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("ktmvfuh"));
#else
    FT_ASSERT(p.trace("tvfu"));
#endif
    FT_ASSERT(p.close_writer(sizeof(MAPPED_BYTES)));
    FT_ASSERT(p.transferred && !p.view);
    FILE *file = std::fopen(p.leaf, "rb");
    FT_ASSERT(file != ft_nullptr);
    char bytes[sizeof(MAPPED_BYTES) + 1U] = {};
    const ft_size_t count = std::fread(bytes, 1U, sizeof(bytes), file);
    const ft_bool eof = std::feof(file) && !std::ferror(file);
    FT_ASSERT_EQ(0, std::fclose(file));
    FT_ASSERT(eof);
    FT_ASSERT_EQ(sizeof(MAPPED_BYTES), count);
    FT_ASSERT(std::memcmp(bytes, MAPPED_BYTES, count) == 0);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMW-09
FT_TEST(test_cmp_mapped_write_mapping_failed)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    p.fail = 'm';
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
    FT_ASSERT(p.trace("ktm"));
    FT_ASSERT(p.close_writer(sizeof(MAPPED_BYTES)));
    return (1);
}
#endif

// CMW-10
FT_TEST(test_cmp_mapped_write_view_failed)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    p.fail = 'v';
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("ktmvh"));
#else
    FT_ASSERT(p.trace("tv"));
#endif
    FT_ASSERT(p.close_writer(sizeof(MAPPED_BYTES)));
    return (1);
}

// CMW-11
FT_TEST(test_cmp_mapped_write_flush_failed)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    p.fail = 'f';
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("ktmvfuh"));
#else
    FT_ASSERT(p.trace("tvfu"));
#endif
    FT_ASSERT(p.transferred && !p.view);
    FT_ASSERT(p.close_writer(sizeof(MAPPED_BYTES)));
    return (1);
}

// CMW-12
FT_TEST(test_cmp_mapped_write_unmap_failed)
{
    mapped_probe p;
    FT_ASSERT(p.writer());
    p.fail = 'u';
    FT_ASSERT_EQ(FT_ERR_IO,
        cmp_storage_write_memory_mapped_descriptor(p.descriptor, MAPPED_BYTES, sizeof(MAPPED_BYTES)));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("ktmvfuh"));
#else
    FT_ASSERT(p.trace("tvfu"));
#endif
    FT_ASSERT(p.transferred);
    FT_ASSERT(p.release_remaining());
    FT_ASSERT(p.close_writer(sizeof(MAPPED_BYTES)));
    return (1);
}
