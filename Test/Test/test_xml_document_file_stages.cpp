#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/XML/xml_file_operations.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "test_cma_failure_injection.hpp"
#include <cerrno>

#ifdef LIBFT_TEST_BUILD

enum xml_file_stage
{
    XML_METADATA_FALLBACK,
    XML_SEEK_END,
    XML_TELL,
    XML_REWIND,
    XML_SHORT_READ,
    XML_SHORT_WRITE,
    XML_CLOSE
};

struct xml_file_trace
{
    xml_file_stage stage;
    ft_size_t metadata;
    ft_size_t seeks;
    ft_size_t tells;
    ft_size_t reads;
    ft_size_t writes;
    ft_size_t closes;
    int32_t close_result;
};

static thread_local xml_file_trace g_xml_trace;

static int32_t xml_metadata(FILE *stream, ft_size_t *size) noexcept
{
    ++g_xml_trace.metadata;
    if (g_xml_trace.stage == XML_SHORT_READ)
        return (cmp_file_stream_size(stream, size));
    return (FT_ERR_IO);
}

static int32_t xml_seek(FILE *stream, decltype(std::ftell(stream)) offset,
    int32_t origin) noexcept
{
    ++g_xml_trace.seeks;
    if ((g_xml_trace.stage == XML_SEEK_END && origin == SEEK_END)
        || (g_xml_trace.stage == XML_REWIND && origin == SEEK_SET))
    {
        errno = EIO;
        return (-1);
    }
    return (std::fseek(stream, offset, origin));
}

static auto xml_tell(FILE *stream) noexcept -> decltype(std::ftell(stream))
{
    ++g_xml_trace.tells;
    if (g_xml_trace.stage == XML_TELL)
    {
        errno = EIO;
        return (-1);
    }
    return (std::ftell(stream));
}

static size_t xml_read(void *bytes, size_t width, size_t count, FILE *stream) noexcept
{
    ++g_xml_trace.reads;
    if (g_xml_trace.stage == XML_SHORT_READ && count > 0)
    {
        const size_t actual = std::fread(bytes, width, count - 1, stream);

        errno = EIO;
        return (actual);
    }
    return (std::fread(bytes, width, count, stream));
}

static size_t xml_write(const void *bytes, size_t width, size_t count, FILE *stream) noexcept
{
    ++g_xml_trace.writes;
    if (g_xml_trace.stage == XML_SHORT_WRITE && count > 0)
    {
        const size_t actual = std::fwrite(bytes, width, count - 1, stream);

        errno = EIO;
        return (actual);
    }
    return (std::fwrite(bytes, width, count, stream));
}

static int32_t xml_close(FILE *stream) noexcept
{
    ++g_xml_trace.closes;
    g_xml_trace.close_result = std::fclose(stream);
    if (g_xml_trace.stage == XML_CLOSE)
    {
        errno = EIO;
        return (EOF);
    }
    return (g_xml_trace.close_result);
}

static int32_t check_xml_io(xml_file_stage stage, ft_size_t seeks,
    ft_size_t tells, ft_size_t reads)
{
    char path[512];
    xml_document document;
    test_cma_failure_controller controller;
    const ft_bool writing = stage == XML_SHORT_WRITE || stage == XML_CLOSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    const xml_node *original = document.get_root();
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_file_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "<new/>", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (stage != XML_METADATA_FALLBACK)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const xml_file_operations previous = g_xml_file_operations;
    g_xml_trace = {};
    g_xml_trace.stage = stage;
    g_xml_file_operations = {xml_metadata, xml_seek, xml_tell, xml_read,
        xml_write, xml_close};
    int32_t status;
    if (writing)
        status = document.write_to_file(path);
    else
        status = document.load_from_file(path);
    const int32_t diagnostic = document.get_error();
    g_xml_file_operations = previous;
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t allocations = controller.allocation_attempts;
    int32_t cleanup = FT_ERR_SUCCESS;
    if (stage != XML_METADATA_FALLBACK)
        cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(1U, g_xml_trace.closes);
    FT_ASSERT_EQ(0, g_xml_trace.close_result);
    FT_ASSERT_EQ(seeks, g_xml_trace.seeks);
    FT_ASSERT_EQ(tells, g_xml_trace.tells);
    FT_ASSERT_EQ(reads, g_xml_trace.reads);
    FT_ASSERT_EQ(writing, g_xml_trace.writes);
    FT_ASSERT_EQ(!writing, g_xml_trace.metadata);
    FT_ASSERT_EQ(status, diagnostic);
    if (stage == XML_METADATA_FALLBACK)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT(document.get_root() && document.get_root()->name);
        FT_ASSERT_EQ(0, std::strcmp(document.get_root()->name, "new"));
    }
    else
    {
        FT_ASSERT_EQ(cmp_map_system_error_to_ft(EIO), status);
        FT_ASSERT(document.get_root() == original);
        if (stage == XML_SHORT_READ || writing)
            FT_ASSERT(allocations > 0);
        else
            FT_ASSERT_EQ(0U, allocations);
    }
    return (1);
}

FT_TEST(test_xml_file_stage_metadata_fallback)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_METADATA_FALLBACK, 2, 1, 1));
    return (1);
}

FT_TEST(test_xml_file_stage_seek_end)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_SEEK_END, 1, 0, 0));
    return (1);
}

FT_TEST(test_xml_file_stage_tell)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_TELL, 1, 1, 0));
    return (1);
}

FT_TEST(test_xml_file_stage_rewind)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_REWIND, 2, 1, 0));
    return (1);
}

FT_TEST(test_xml_file_stage_short_read)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_SHORT_READ, 0, 0, 1));
    return (1);
}

FT_TEST(test_xml_file_stage_short_write)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_SHORT_WRITE, 0, 0, 0));
    return (1);
}

FT_TEST(test_xml_file_stage_close)
{
    FT_ASSERT_EQ(1, check_xml_io(XML_CLOSE, 0, 0, 0));
    return (1);
}
#endif
