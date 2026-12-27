#pragma once
#define ft_document_source probe_ft_document_source
#define ft_document_sink probe_ft_document_sink
#define ft_file_document_source probe_ft_file_document_source
#define ft_file_document_sink probe_ft_file_document_sink
#define ft_memory_document_source probe_ft_memory_document_source
#define ft_memory_document_sink probe_ft_memory_document_sink
#define ft_http_document_source probe_ft_http_document_source
#define ft_http_document_sink probe_ft_http_document_sink
#include "../../Modules/Parser/document_backend.hpp"
#undef ft_document_source
#undef ft_document_sink
#undef ft_file_document_source
#undef ft_file_document_sink
#undef ft_memory_document_source
#undef ft_memory_document_sink
#undef ft_http_document_source
#undef ft_http_document_sink

#include "test_parser_guard_fixture.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include <string>
#include <fcntl.h>

namespace parser_fixture
{
struct io_trace
{
    int32_t opens{};
    int32_t closes{};
    int32_t sizes{};
    int32_t end_seeks{};
    int32_t rewinds{};
    int32_t reads{};
    int32_t writes{};
    int32_t fail_read{};
    ft_size_t chunk{};
    ft_size_t lengths[8]{};
    char *start{};
    ft_size_t progress{};
    ft_bool offsets_ok = FT_TRUE;
    ft_bool zero{};
    ft_bool bad_open{};
    ft_bool bad_close{};
    ft_bool bad_size{};
    ft_bool bad_end{};
    ft_bool bad_rewind{};
};

extern thread_local io_trace io;

struct private_file
{
    char path[512]{};
    ft_bool created{};

    int32_t prepare()
    {
        io = {};
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), ft_nullptr);
        if (fd < 0)
            return (0);
        created = FT_TRUE;
        const auto count = su_write(fd, "abcdefg", 7U);
        const auto status = su_close(fd);
        return (count == 7 && status == 0);
    }

    std::string contents() const
    {
        const auto fd = su_open(path);
        if (fd < 0)
            return ("<missing>");
        char buffer[64]{};
        const auto count = su_read(fd, buffer, sizeof(buffer));
        (void)su_close(fd);
        if (count < 0)
            return ("<error>");
        return (std::string(buffer, static_cast<ft_size_t>(count)));
    }

    ~private_file()
    {
        if (created)
            (void)unlink(path);
        io = {};
    }
};

#if NETWORKING_HAS_OPENSSL
struct transport
{
    const char *path = "/probe";
    int32_t calls{};
    int32_t status = FT_ERR_SUCCESS;
    ft_bool matched{};
    test_cma_failure_controller *control{};
    ft_size_t attempts{};
    ft_size_t storage{};
    ft_string *prepared{};
};
extern thread_local transport request;

struct scoped_request
{
    scoped_request()
    {
        request = {};
    }
    ~scoped_request()
    {
        request = {};
    }
};
#endif
}
