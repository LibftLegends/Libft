#pragma once
#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/json.hpp"
#include "../../Modules/JSon/json_stream_reader.hpp"
#include "../../Modules/JSon/json_stream_writer.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>

namespace
{
struct stream_case
{
    json_stream_reader reader{};
    json_stream_writer writer{};
    test_cma_failure_controller control{};
    std::string input = "{\"g\":{\"a\":1,\"b\":2}}";
    std::string output;
    std::string decoded;
    ft_size_t offset = 0;
    ft_size_t reads = 0;
    ft_size_t eof = 0;
    ft_size_t writes = 0;
    ft_size_t events = 0;
    ft_size_t ends = 0;
    ft_size_t scalars = 0;
    ft_size_t fail_read = 0;
    ft_size_t fail_scalar = 0;
    ft_size_t budget = std::numeric_limits<ft_size_t>::max();
    json_stream_event_type types[32]{};
    FILE *file = ft_nullptr;

    int32_t track()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    int32_t open_file()
    {
        file = std::tmpfile();
        if (!file || std::fwrite(input.data(), 1, input.size(), file) != input.size())
            return (0);
        return (std::fseek(file, 0, SEEK_SET) == 0);
    }

    static ft_size_t read(void *data, char *out, ft_size_t capacity)
    {
        auto &f = *static_cast<stream_case *>(data);
        ++f.reads;
        if (f.reads == f.fail_read)
            return (std::numeric_limits<ft_size_t>::max());
        if (f.offset == f.input.size())
        {
            ++f.eof;
            return (0U);
        }
        ft_size_t size = f.input.size() - f.offset;
        if (size > 2U)
            size = 2U;
        if (size > capacity)
            size = capacity;
        std::memcpy(out, f.input.data() + f.offset, size);
        f.offset += size;
        return (size);
    }

    static ft_size_t replacement(void *data, char *out, ft_size_t capacity)
    {
        return (read(data, out, capacity));
    }

    static int32_t capture(void *data, const json_stream_event *event)
    {
        auto &f = *static_cast<stream_case *>(data);
        if (f.events >= 32U)
            return (FT_ERR_OUT_OF_RANGE);
        f.types[f.events++] = event->type;
        if (event->type == JSON_STREAM_EVENT_END_DOCUMENT)
            ++f.ends;
        if (event->type == JSON_STREAM_EVENT_STRING || event->type == JSON_STREAM_EVENT_NUMBER)
        {
            f.decoded.assign(event->value.data, event->value.length);
            if (++f.scalars == f.fail_scalar)
                return (FT_ERR_INVALID_OPERATION);
        }
        return (FT_ERR_SUCCESS);
    }

    static ft_size_t write(void *data, const char *bytes, ft_size_t length)
    {
        auto &f = *static_cast<stream_case *>(data);
        ++f.writes;
        if (length > f.budget)
            length = f.budget;
        f.output.append(bytes, length);
        f.budget -= length;
        return (length);
    }

    int32_t send(json_stream_event_type type, const std::string &text = {})
    {
        const json_stream_event event{type, {text.data(), text.size()}, FT_FALSE};
        return (json_stream_writer_process(&writer, &event));
    }

    int32_t start()
    {
        return (json_stream_reader_init_callback(&reader, read, this, 17U));
    }

    int32_t traverse()
    {
        return (json_stream_reader_traverse(&reader, capture, this));
    }

    ~stream_case()
    {
        if (writer.write_callback)
            json_stream_writer_destroy(&writer);
        if (reader._mutex || reader.buffer)
            json_stream_reader_destroy(&reader);
        if (file)
            (void)std::fclose(file);
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};
}
