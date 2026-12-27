#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <memory>
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/Compression/compression_buffer_test_hooks.hpp"
#include "test_cma_failure_injection.hpp"

using compression_bytes = std::unique_ptr<uint8_t, decltype(&cma_free)>;

static constexpr uint8_t sample[] = "abcdefabcdefabcdefabcdefabcdefabcdef";

struct codec_probe
{
    test_cma_failure_controller memory{};
    inline static thread_local codec_probe *current = ft_nullptr;
    uint32_t calls = 0U;
    ft_bool mismatch = FT_FALSE;
    ft_bool saw_destination = FT_FALSE;
    int32_t native_status = Z_STREAM_ERROR;

    static int32_t ZEXPORT reject_encode(Bytef *data, uLongf *, const Bytef *, uLong, int32_t)
    {
        ++current->calls;
        const auto &memory = current->memory;
        current->saw_destination = memory.allocation_slots == 1U
            && data == static_cast<uint8_t *>(memory.allocations[0].memory_pointer)
                + sizeof(uint32_t);
        return (Z_STREAM_ERROR);
    }

    static int32_t ZEXPORT decode(Bytef *data, uLongf *size, const Bytef *input, uLong bytes)
    {
        ++current->calls;
        const auto &memory = current->memory;
        current->saw_destination = memory.allocation_slots == 1U
            && data == memory.allocations[0].memory_pointer;
        if (!current->mismatch)
            return (Z_DATA_ERROR);
        current->native_status = uncompress(data, size, input, bytes);
        if (current->native_status == Z_OK && *size == sizeof(sample))
            --*size;
        return (current->native_status);
    }

    ft_bool begin()
    {
        current = this;
        return (test_cma_failure_controller_initialize(memory) == FT_ERR_SUCCESS
            && test_cma_failure_controller_begin(memory) == FT_ERR_SUCCESS);
    }

    ~codec_probe()
    {
        g_compression_encode_for_test = compress2;
        g_compression_decode_for_test = uncompress;
        current = ft_nullptr;
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
    }
};

// CMP-MM01
FT_TEST(test_compression_buffer_null_source)
{
    std::size_t size = 89U;
    FT_ASSERT_EQ(ft_nullptr, compress_buffer(ft_nullptr, 1U, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMP-MM05
FT_TEST(test_compression_buffer_null_frame)
{
    std::size_t size = 89U;
    FT_ASSERT_EQ(ft_nullptr, decompress_buffer(ft_nullptr, 4U, &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMP-MM06
FT_TEST(test_compression_buffer_short_header)
{
    const uint8_t header[3] = {};
    std::size_t size = 89U;
    FT_ASSERT_EQ(ft_nullptr, decompress_buffer(header, sizeof(header), &size));
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMP-MM02
FT_TEST(test_compression_buffer_encode_denied)
{
    std::size_t size = 61U;
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1U);
    compression_bytes output(compress_buffer(sample, sizeof(sample), &size), cma_free);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT(output.get() == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(compressBound(sizeof(sample)) + sizeof(uint32_t), failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    return (1);
}

// CMP-MM07
FT_TEST(test_compression_buffer_decode_denied)
{
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, sizeof(sample), &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    std::size_t size = 61U;
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(1U);
    compression_bytes output(decompress_buffer(frame.get(), extent, &size), cma_free);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT(output.get() == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(sizeof(sample), failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    return (1);
}

// CMP-MM03
FT_TEST(test_compression_buffer_empty_roundtrip)
{
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, 0U, &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    std::size_t size = 71U;
    compression_bytes output(decompress_buffer(frame.get(), extent, &size), cma_free);
    FT_ASSERT(output.get() != ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    return (1);
}

// CMP-MM04
FT_TEST(test_compression_buffer_null_size)
{
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, sizeof(sample), &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    FT_ASSERT_EQ(ft_nullptr, decompress_buffer(frame.get(), extent, ft_nullptr));
    return (1);
}

// CMP-MM08
FT_TEST(test_compression_buffer_native_error)
{
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, sizeof(sample), &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    codec_probe probe;
    FT_ASSERT(probe.begin());
    g_compression_decode_for_test = codec_probe::decode;
    std::size_t size = 91U;
    compression_bytes output(decompress_buffer(frame.get(), extent, &size), cma_free);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.saw_destination);
    FT_ASSERT(output.get() == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CMP-MM09
FT_TEST(test_compression_buffer_size_mismatch)
{
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, sizeof(sample), &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    codec_probe probe;
    FT_ASSERT(probe.begin());
    g_compression_decode_for_test = codec_probe::decode;
    probe.mismatch = FT_TRUE;
    std::size_t size = 91U;
    compression_bytes output(decompress_buffer(frame.get(), extent, &size), cma_free);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.saw_destination);
    FT_ASSERT(output.get() == ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    FT_ASSERT_EQ(Z_OK, probe.native_status);
    return (1);
}

// CBM-01
FT_TEST(test_compression_buffer_encoder_recovery)
{
    codec_probe probe;
    FT_ASSERT(probe.begin());
    g_compression_encode_for_test = codec_probe::reject_encode;
    std::size_t size = 99U;
    FT_ASSERT_EQ(ft_nullptr, compress_buffer(sample, sizeof(sample), &size));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(probe.saw_destination);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    g_compression_encode_for_test = compress2;
    compression_bytes retry(compress_buffer(sample, sizeof(sample), &size), cma_free);
    FT_ASSERT(retry.get() != ft_nullptr && size > sizeof(uint32_t));
    retry.reset();
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CBM-02
FT_TEST(test_compression_buffer_shrink_denial)
{
    codec_probe probe;
    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        probe.memory, TEST_CMA_FAILURE_REALLOCATE));
    std::size_t extent = 0U;
    compression_bytes frame(compress_buffer(sample, sizeof(sample), &extent), cma_free);
    FT_ASSERT(frame.get() != ft_nullptr);
    FT_ASSERT_EQ(1U, probe.memory.allocation_attempts);
    FT_ASSERT_EQ(1U, probe.memory.reallocation_attempts);
    FT_ASSERT_EQ(extent, probe.memory.denied_size);
    FT_ASSERT_EQ(1U, probe.memory.allocation_slots);
    FT_ASSERT(probe.memory.allocations[0].memory_pointer == frame.get());
    FT_ASSERT(probe.memory.allocations[0].size > extent);
    std::size_t size = 0U;
    compression_bytes output(decompress_buffer(frame.get(), extent, &size), cma_free);
    FT_ASSERT(output.get() != ft_nullptr);
    FT_ASSERT_EQ(sizeof(sample), size);
    FT_ASSERT_EQ(0, std::memcmp(output.get(), sample, size));
    output.reset();
    frame.reset();
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}
