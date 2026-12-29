#include "test_parser_backend_fixture.hpp"
#include "../../Modules/Networking/http_client.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/Printf/printf.hpp"

namespace parser_fixture
{
thread_local io_trace io;
#if NETWORKING_HAS_OPENSSL
thread_local transport request;
#endif
}

namespace
{
using parser_fixture::io;

int32_t probe_su_open(const char *path)
{
    ++io.opens;
    if (io.bad_open)
        return (-1);
    return (su_open(path));
}

int32_t probe_su_open(const char *path, int32_t flags, mode_t mode)
{
    ++io.opens;
    if (io.bad_open)
        return (-1);
    return (su_open(path, flags, mode));
}

int32_t probe_su_close(int32_t fd)
{
    const auto status = su_close(fd);
    if (status == 0)
        ++io.closes;
    if (io.bad_close)
        return (-1);
    return (status);
}

int32_t probe_cmp_file_descriptor_size(int32_t fd, ft_size_t *size)
{
    ++io.sizes;
    if (io.bad_size)
        return (FT_ERR_IO);
    return (cmp_file_descriptor_size(fd, size));
}

int64_t probe_cmp_file_seek(int32_t fd, int64_t offset, int32_t origin)
{
    if (origin == SEEK_END)
    {
        ++io.end_seeks;
        if (io.bad_end)
            return (-1);
    }
    if (origin == SEEK_SET)
    {
        ++io.rewinds;
        if (io.bad_rewind)
            return (-1);
    }
    return (cmp_file_seek(fd, offset, origin));
}

int64_t probe_su_read(int32_t fd, char *target, ft_size_t length)
{
    if (!io.reads)
        io.start = target;
    if (io.reads >= 8)
        return (-1);
    if (target != io.start + io.progress)
        io.offsets_ok = FT_FALSE;
    io.lengths[io.reads++] = length;
    if (io.fail_read == io.reads)
    {
        if (io.zero)
            return (0);
        return (-1);
    }
    if (io.chunk && length > io.chunk)
        length = io.chunk;
    const auto count = su_read(fd, target, length);
    if (count > 0)
        io.progress += static_cast<ft_size_t>(count);
    return (count);
}

int64_t probe_su_write(int32_t fd, const void *data, ft_size_t length)
{
    ++io.writes;
    return (su_write(fd, data, length));
}

#if NETWORKING_HAS_OPENSSL
using parser_fixture::request;
void observe_endpoint(const char *host, const char *path, ft_bool ssl, const char *port)
{
    ++request.calls;
    request.matched = host && path && port && ssl
        && std::strcmp(host, "example.test") == 0
        && std::strcmp(path, request.path) == 0 && std::strcmp(port, "443") == 0;
    if (!request.control)
        return ;
    request.attempts = request.control->allocation_attempts;
    ft_size_t index = 0;
    while (index < request.control->allocation_slots)
    {
        const auto &entry = request.control->allocations[index];
        if (entry.memory_pointer == host)
            request.storage = entry.size;
        ++index;
    }
}

int32_t probe_http_get_body(const char *host, const char *path, ft_string &response,
    ft_bool ssl, const char *port)
{
    observe_endpoint(host, path, ssl, port);
    if (request.status != FT_ERR_SUCCESS)
    {
        (void)response.assign("partial", 7U);
        return (request.status);
    }
    if (request.prepared)
        return (response.move(*request.prepared));
    return (response.assign("done", 4U));
}

int32_t probe_http_post_body(const char *host, const char *path, const char *data,
    ft_size_t length, ft_bool ssl, const char *port)
{
    observe_endpoint(host, path, ssl, port);
    request.matched = request.matched && data && length == 3U
        && std::memcmp(data, "a\0b", 3U) == 0;
    return (request.status);
}
#endif
}
#define ft_document_source probe_ft_document_source
#define ft_document_sink probe_ft_document_sink
#define ft_file_document_source probe_ft_file_document_source
#define ft_file_document_sink probe_ft_file_document_sink
#define ft_memory_document_source probe_ft_memory_document_source
#define ft_memory_document_sink probe_ft_memory_document_sink
#define ft_http_document_source probe_ft_http_document_source
#define ft_http_document_sink probe_ft_http_document_sink
#define su_open probe_su_open
#define su_close probe_su_close
#define su_read probe_su_read
#define su_write probe_su_write
#define cmp_file_seek probe_cmp_file_seek
#define cmp_file_descriptor_size probe_cmp_file_descriptor_size
#define http_get_body probe_http_get_body
#define http_post_body probe_http_post_body
#include "../../Modules/Text/Parser/text_parser_document_backend.cpp"
#undef ft_document_source
#undef ft_document_sink
#undef ft_file_document_source
#undef ft_file_document_sink
#undef ft_memory_document_source
#undef ft_memory_document_sink
#undef ft_http_document_source
#undef ft_http_document_sink
#undef su_open
#undef su_close
#undef su_read
#undef su_write
#undef cmp_file_seek
#undef cmp_file_descriptor_size
#undef http_get_body
#undef http_post_body
