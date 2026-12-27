#ifndef TEST_COMPRESSION_STREAM_PROBE_HPP
# define TEST_COMPRESSION_STREAM_PROBE_HPP
#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Compression/compression_stream_test_hooks.hpp"
#include "../../Modules/Compression/compression_options_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include <cerrno>
#include <cstdio>
#include <limits>
#include <unistd.h>

enum class write_stage { normal, partial, interrupt, zero, hard };
enum class callback_stage { none, start, read, written };

struct stream_fixture
{
    inline static thread_local stream_fixture *current = ft_nullptr;
    inline static constexpr uint8_t sample[] = "stream payload 0123456789";
    FILE *source = std::tmpfile();
    FILE *destination = std::tmpfile();
    t_compress_stream_options options;
    uint8_t encoded[128] = {};
    uint8_t output[128] = {};
    uLongf encoded_size = sizeof(encoded);
    ft_size_t source_size = 0U;
    ft_size_t committed = 0U;
    ft_size_t requested = 0U;
    const uint8_t *first = ft_nullptr;
    ft_bool retry_correct = FT_FALSE;
    ft_bool decoding = FT_FALSE;
    uint32_t starts = 0U;
    uint32_t reads = 0U;
    uint32_t writes = 0U;
    uint32_t processes = 0U;
    int32_t inject = Z_OK;
    write_stage stage = write_stage::normal;
    callback_stage stop = callback_stage::none;
    uint32_t callbacks = 0U;
    ft_bool at_start = FT_FALSE;
    ft_bool after_read = FT_FALSE;
    ft_bool after_write = FT_FALSE;
    ft_bool stopped = FT_FALSE;
    t_compress_stream_progress last{};
    test_cma_failure_controller memory{};
    ft_size_t live = 0U;
    ft_size_t attempts = 0U;

    static int32_t start_encode(z_stream *stream, int32_t level)
    {
        ++current->starts;
        return (deflateInit(stream, level));
    }

    static int32_t start_decode(z_stream *stream)
    {
        ++current->starts;
        return (inflateInit(stream));
    }

    static int32_t process(z_stream *stream, int32_t flush)
    {
        ++current->processes;
        if (current->inject != Z_OK)
            return (current->inject);
        if (current->decoding)
            return (inflate(stream, flush));
        return (deflate(stream, flush));
    }

    static int64_t reject_read(int32_t, void *, ft_size_t)
    {
        ++current->reads;
        errno = EIO;
        return (-1);
    }

    static int64_t record_write(int32_t descriptor, const void *data, ft_size_t length)
    {
        stream_fixture &probe = *current;
        const uint8_t *bytes = static_cast<const uint8_t *>(data);
        if (descriptor != fileno(probe.destination) || length == 0U
            || length > sizeof(probe.output) - probe.committed)
        {
            errno = EIO;
            return (-1);
        }
        ++probe.writes;
        if (probe.writes == 1U)
        {
            probe.first = bytes;
            probe.requested = length;
            if (probe.stage == write_stage::zero)
                return (0);
            if (probe.stage == write_stage::interrupt)
            {
                errno = EINTR;
                return (-1);
            }
            if (probe.stage == write_stage::partial || probe.stage == write_stage::hard)
                length = 1U;
        }
        else if (probe.writes == 2U && probe.stage != write_stage::normal)
        {
            probe.retry_correct = bytes == probe.first + probe.committed
                && length == probe.requested - probe.committed;
            if (probe.stage == write_stage::hard)
            {
                errno = EIO;
                return (-1);
            }
        }
        std::memcpy(probe.output + probe.committed, bytes, length);
        probe.committed += length;
        return (static_cast<int64_t>(length));
    }

    static int32_t observe(const t_compress_stream_progress *event, void *context)
    {
        if (event == ft_nullptr || context != current)
            return (1);
        stream_fixture &probe = *current;
        ++probe.callbacks;
        probe.last = *event;
        callback_stage point = callback_stage::start;
        if (event->total_bytes_written > 0U)
        {
            probe.after_write = FT_TRUE;
            point = callback_stage::written;
        }
        else if (event->total_bytes_read > 0U)
        {
            probe.after_read = FT_TRUE;
            point = callback_stage::read;
        }
        else
            probe.at_start = FT_TRUE;
        if (probe.stop == point)
        {
            probe.stopped = FT_TRUE;
            return (1);
        }
        return (0);
    }

    ft_bool prepare(ft_bool decode)
    {
        if (!source || !destination || options.initialize() != FT_ERR_SUCCESS
            || options.set_input_buffer_size(64U) != FT_ERR_SUCCESS
            || options.set_output_buffer_size(64U) != FT_ERR_SUCCESS
            || compress2(encoded, &encoded_size, sample, sizeof(sample), Z_BEST_COMPRESSION) != Z_OK)
            return (FT_FALSE);
        decoding = decode;
        const uint8_t *data = sample;
        source_size = sizeof(sample);
        if (decode)
        {
            data = encoded;
            source_size = encoded_size;
        }
        if (std::fwrite(data, 1U, source_size, source) != source_size
            || std::fflush(source) != 0 || std::fseek(source, 0, SEEK_SET) != 0)
            return (FT_FALSE);
        current = this;
        return (FT_TRUE);
    }

    int32_t run(ft_bool invalid_output = FT_FALSE, ft_bool track = FT_TRUE)
    {
        int32_t out = fileno(destination);
        if (invalid_output)
            out = -1;
        if (track && (test_cma_failure_controller_initialize(memory) != FT_ERR_SUCCESS
            || test_cma_failure_controller_begin(memory) != FT_ERR_SUCCESS))
            return (-1);
        su_set_write_syscall_hook(record_write);
        ft_compress_stream_set_deflate_init_hook(start_encode);
        ft_compress_stream_set_deflate_hook(process);
        ft_decompress_stream_set_inflate_init_hook(start_decode);
        ft_decompress_stream_set_inflate_hook(process);
        int32_t result;
        if (decoding)
            result = ft_decompress_stream_with_options(fileno(source), out, &options);
        else
            result = ft_compress_stream_with_options(fileno(source), out, &options);
        ft_compress_stream_set_read_hook(ft_nullptr);
        ft_compress_stream_set_deflate_init_hook(ft_nullptr);
        ft_compress_stream_set_deflate_hook(ft_nullptr);
        ft_decompress_stream_set_inflate_init_hook(ft_nullptr);
        ft_decompress_stream_set_inflate_hook(ft_nullptr);
        su_set_write_syscall_hook(ft_nullptr);
        if (track)
        {
            live = memory.allocation_slots;
            attempts = memory.allocation_attempts;
            if (test_cma_failure_controller_end(memory) != FT_ERR_SUCCESS)
                return (-1);
        }
        return (result);
    }

    ft_bool exact() const
    {
        if (decoding)
            return (committed == sizeof(sample) && std::memcmp(output, sample, committed) == 0);
        uint8_t actual[64] = {};
        uLongf size = sizeof(actual);
        return (uncompress(actual, &size, output, FT_ZLIB_ULONG_CAST(committed)) == Z_OK
            && size == sizeof(sample) && std::memcmp(actual, sample, size) == 0);
    }

    ~stream_fixture()
    {
        if (source)
            std::fclose(source);
        if (destination)
            std::fclose(destination);
        current = ft_nullptr;
    }
};

#endif
