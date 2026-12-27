#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Template/vector.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"

using byte_vector = ft_vector<uint8_t>;

static int32_t make_input(byte_vector &bytes, ft_string &text, byte_vector &frame)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    uint32_t index = 0U;
    while (index < 96U)
    {
        const uint8_t value = static_cast<uint8_t>(index + 1U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.push_back(value));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, text.append(static_cast<char>(value)));
        ++index;
    }
    FT_ASSERT_EQ(0, ft_compress_vector_to_vector(bytes, frame));
    return (1);
}

// CMP-AM01
FT_TEST(test_compression_uninitialized_source)
{
    byte_vector destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.push_back(81U));
    ft_string source;
    FT_ASSERT_EQ(1, ft_compress_string_to_vector(source, destination));
    FT_ASSERT_EQ(1U, destination.size());
    FT_ASSERT_EQ(81U, destination[0]);
    return (1);
}

// CMP-AM02
FT_TEST(test_compression_uninitialized_destination)
{
    byte_vector bytes;
    byte_vector frame;
    ft_string text;
    FT_ASSERT(make_input(bytes, text, frame));
    ft_string destination;
    FT_ASSERT_EQ(1, ft_decompress_vector_to_string(frame, destination));
    FT_ASSERT(!destination.is_initialised());
    return (1);
}

// CMP-AM03
FT_TEST(test_compression_empty_vector_frame)
{
    byte_vector empty;
    byte_vector frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(0, ft_compress_vector_to_vector(empty, frame));
    FT_ASSERT(frame.size() > sizeof(uint32_t));
    std::size_t length = 61U;
    uint8_t *decoded = ft_decompress(frame.begin(), frame.size(), &length);
    FT_ASSERT(decoded != ft_nullptr);
    cma_free(decoded);
    FT_ASSERT_EQ(0U, length);
    return (1);
}

// CMP-CB01
FT_TEST(test_compression_empty_string_clear)
{
    byte_vector empty;
    byte_vector frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(0, ft_compress_vector_to_vector(empty, frame));
    FT_ASSERT(frame.size() > sizeof(uint32_t));
    ft_string destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("prior"));
    FT_ASSERT_EQ(0, ft_decompress_vector_to_string(frame, destination));
    FT_ASSERT_EQ(0U, destination.size());
    FT_ASSERT_EQ(0, ft_strcmp("", destination.c_str()));
    return (1);
}

// CMP-CB02
FT_TEST(test_compression_empty_vector_clear)
{
    byte_vector empty;
    byte_vector frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(0, ft_compress_vector_to_vector(empty, frame));
    FT_ASSERT(frame.size() > sizeof(uint32_t));
    byte_vector destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.push_back(81U));
    FT_ASSERT_EQ(0, ft_decompress_vector_to_vector(frame, destination));
    FT_ASSERT_EQ(0U, destination.size());
    return (1);
}

// CMP-CB03
FT_TEST(test_compression_resize_string_frame)
{
    byte_vector bytes;
    byte_vector frame;
    ft_string text;
    FT_ASSERT(make_input(bytes, text, frame));
    byte_vector destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.push_back(81U));
    FT_ASSERT(destination.capacity() < frame.size());
    test_cma_failure_controller memory{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        memory, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    const int32_t status = ft_compress_string_to_vector(text, destination);
    const ft_size_t attempts = memory.allocation_attempts;
    const ft_size_t denied = memory.denied_size;
    const ft_size_t remaining = memory.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(memory);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(2U, attempts);
    FT_ASSERT(denied >= frame.size());
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(1U, destination.size());
    FT_ASSERT_EQ(81U, destination[0]);
    FT_ASSERT_EQ(0, ft_compress_string_to_vector(text, destination));
    FT_ASSERT_EQ(frame.size(), destination.size());
    FT_ASSERT_EQ(0, std::memcmp(destination.begin(), frame.begin(), destination.size()));
    return (1);
}

// CMP-CB04
FT_TEST(test_compression_resize_vector_frame)
{
    byte_vector bytes;
    byte_vector frame;
    ft_string text;
    FT_ASSERT(make_input(bytes, text, frame));
    byte_vector destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.push_back(81U));
    FT_ASSERT(destination.capacity() < frame.size());
    test_cma_failure_controller memory{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        memory, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    const int32_t status = ft_compress_vector_to_vector(bytes, destination);
    const ft_size_t attempts = memory.allocation_attempts;
    const ft_size_t denied = memory.denied_size;
    const ft_size_t remaining = memory.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(memory);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(2U, attempts);
    FT_ASSERT(denied >= frame.size());
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(1U, destination.size());
    FT_ASSERT_EQ(81U, destination[0]);
    FT_ASSERT_EQ(0, ft_compress_vector_to_vector(bytes, destination));
    FT_ASSERT_EQ(frame.size(), destination.size());
    FT_ASSERT_EQ(0, std::memcmp(destination.begin(), frame.begin(), destination.size()));
    return (1);
}

// CMP-CB05
FT_TEST(test_compression_resize_decoded)
{
    byte_vector bytes;
    byte_vector frame;
    ft_string text;
    FT_ASSERT(make_input(bytes, text, frame));
    byte_vector destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.push_back(81U));
    FT_ASSERT(destination.capacity() < bytes.size());
    test_cma_failure_controller memory{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        memory, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    const int32_t status = ft_decompress_vector_to_vector(frame, destination);
    const ft_size_t attempts = memory.allocation_attempts;
    const ft_size_t denied = memory.denied_size;
    const ft_size_t remaining = memory.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(memory);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(2U, attempts);
    FT_ASSERT(denied >= bytes.size());
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(1U, destination.size());
    FT_ASSERT_EQ(81U, destination[0]);
    FT_ASSERT_EQ(0, ft_decompress_vector_to_vector(frame, destination));
    FT_ASSERT_EQ(bytes.size(), destination.size());
    FT_ASSERT_EQ(0, std::memcmp(destination.begin(), bytes.begin(), destination.size()));
    return (1);
}

// CMP-OP03
FT_TEST(test_compression_destination_string_denial)
{
    byte_vector bytes;
    byte_vector frame;
    ft_string text;
    FT_ASSERT(make_input(bytes, text, frame));
    ft_string destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize("old"));
    const ft_size_t length = bytes.size();
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(length);
    const int32_t status = ft_decompress_vector_to_string(frame, destination);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(length * 2U + 1U, failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(3U, destination.size());
    FT_ASSERT_EQ(0, ft_strcmp("old", destination.c_str()));
    FT_ASSERT_EQ(0, ft_decompress_vector_to_string(frame, destination));
    FT_ASSERT_EQ(length, destination.size());
    FT_ASSERT_EQ(0, std::memcmp(destination.c_str(), bytes.begin(), length));
    return (1);
}
