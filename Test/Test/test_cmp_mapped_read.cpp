#include "test_cmp_mapped_fixture.hpp"

namespace
{
struct mapped_exception {};

static int32_t consume_view(const char *data, ft_size_t size, void *context)
{
    mapped_probe &p = *mapped_probe::active;
    mapped_probe::note('b');
    ++p.callbacks;
    p.valid = p.valid && context == &p && data == p.view && size == p.length
        && size == sizeof(MAPPED_BYTES) && std::memcmp(data, MAPPED_BYTES, size) == 0;
    if (p.raise)
        throw mapped_exception{};
    return (p.result);
}
}

// CMR-01
FT_TEST(test_cmp_mapped_read_null_path)
{
    mapped_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_storage_read_memory_mapped_file(ft_nullptr, consume_view, &p));
    FT_ASSERT(p.trace(""));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-02
FT_TEST(test_cmp_mapped_read_null_callback)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        cmp_storage_read_memory_mapped_file(p.leaf, ft_nullptr, &p));
    FT_ASSERT(p.trace(""));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-03
FT_TEST(test_cmp_mapped_read_missing_leaf)
{
    mapped_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
    FT_ASSERT(p.trace("o"));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-04
FT_TEST(test_cmp_mapped_read_missing_parent)
{
    mapped_probe p;
    FT_ASSERT(p.create());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        cmp_storage_read_memory_mapped_file(p.nested, consume_view, &p));
    FT_ASSERT(p.trace("o"));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-05
FT_TEST(test_cmp_mapped_read_empty)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file(0U));
    FT_ASSERT_EQ(FT_ERR_EMPTY,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
    FT_ASSERT(p.trace("osc"));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-06
FT_TEST(test_cmp_mapped_read_binary)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("osmcvhbu"));
#else
    FT_ASSERT(p.trace("osvcbu"));
#endif
    FT_ASSERT_EQ(1, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-07
FT_TEST(test_cmp_mapped_read_callback_error)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    p.result = FT_ERR_OUT_OF_RANGE;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("osmcvhbu"));
#else
    FT_ASSERT(p.trace("osvcbu"));
#endif
    FT_ASSERT_EQ(1, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-08
FT_TEST(test_cmp_mapped_read_callback_exception)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    p.raise = FT_TRUE;
    ft_bool caught = FT_FALSE;
    try
    {
        (void)cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p);
    }
    catch (const mapped_exception &)
    {
        caught = FT_TRUE;
    }
    FT_ASSERT(caught);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("osmcvhbu"));
#else
    FT_ASSERT(p.trace("osvcbu"));
#endif
    FT_ASSERT_EQ(1, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}

// CMR-09
FT_TEST(test_cmp_mapped_read_size_failed)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    p.fail = 's';
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
    FT_ASSERT(p.trace("osc"));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMR-10
FT_TEST(test_cmp_mapped_read_mapping_failed)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    p.fail = 'm';
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
    FT_ASSERT(p.trace("osmc"));
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}
#endif

// CMR-11
FT_TEST(test_cmp_mapped_read_view_failed)
{
    mapped_probe p;
    FT_ASSERT(p.binary_file());
    p.fail = 'v';
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
        cmp_storage_read_memory_mapped_file(p.leaf, consume_view, &p));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT(p.trace("osmcvh"));
#else
    FT_ASSERT(p.trace("osvc"));
#endif
    FT_ASSERT_EQ(0, p.callbacks);
    FT_ASSERT(!p.view);
    return (1);
}
