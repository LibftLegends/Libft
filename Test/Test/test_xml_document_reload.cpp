#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/File/file_utils.hpp"

static int32_t check_old_root(xml_document &document, const xml_node *previous)
{
    const xml_node *root = document.get_root();

    FT_ASSERT(root != ft_nullptr && root == previous);
    FT_ASSERT(root->name && root->text);
    FT_ASSERT_EQ(0, std::strcmp(root->name, "old"));
    FT_ASSERT_EQ(0, std::strcmp(root->text, "saved"));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_null)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_empty)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string("");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_unclosed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string("<item>");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_bad_child)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string("<item><bad></item>");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_trailing)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string("<item/>extra");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_second_root)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    const int32_t status = document.load_from_string("<item/><extra/>");
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_preserves_root_after_allocation)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    cma_set_alloc_limit(1);
    const int32_t status = document.load_from_string("<item/>");
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_reload_replaces_root)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<new>ok</new>"));
    const xml_node *root = document.get_root();
    FT_ASSERT(root && root->name && root->text);
    FT_ASSERT_EQ(0, std::strcmp(root->name, "new"));
    FT_ASSERT_EQ(0, std::strcmp(root->text, "ok"));
    return (1);
}

FT_TEST(test_xml_backend_load_success)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    ft_memory_document_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<new>ok</new>", sizeof("<new>ok</new>") - 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_backend(source));
    const xml_node *root = document.get_root();
    FT_ASSERT(root && root->name && root->text);
    FT_ASSERT_EQ(0, std::strcmp(root->name, "new"));
    FT_ASSERT_EQ(0, std::strcmp(root->text, "ok"));
    return (1);
}

FT_TEST(test_xml_backend_load_read_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    ft_memory_document_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data(ft_nullptr, 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.load_from_backend(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_backend_load_malformed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    ft_memory_document_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<new>", sizeof("<new>") - 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.load_from_backend(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, document.get_error());
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_file_load_preserves_root_missing)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_load_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    const int32_t status = document.load_from_file(path);
    const int32_t diagnostic = document.get_error();
    FT_ASSERT_NEQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_file_load_preserves_root_buffer_denial)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_load_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    const char contents[] = "<new/>";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, contents, sizeof(contents) - 1));
    cma_set_alloc_limit(1);
    const int32_t status = document.load_from_file(path);
    cma_set_alloc_limit(0);
    const int32_t diagnostic = document.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_file_load_preserves_root_malformed)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old>saved</old>"));
    const xml_node *previous = document.get_root();
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_load_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    const char contents[] = "<bad>";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, contents, sizeof(contents) - 1));
    const int32_t status = document.load_from_file(path);
    const int32_t diagnostic = document.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(1, check_old_root(document, previous));
    return (1);
}

FT_TEST(test_xml_backend_sink_rejection_recorded)
{
    xml_document document;
    ft_memory_document_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<item/>"));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, document.write_to_backend(sink));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, document.get_error());
    return (1);
}

FT_TEST(test_xml_attribute_separators_allow_whitespace)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<root data \t= 'value'/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->name);
    FT_ASSERT_EQ(0, std::strcmp(root->name, "root"));
    auto attribute = root->attributes.begin();
    FT_ASSERT(attribute != root->attributes.end());
    FT_ASSERT(attribute->first && attribute->second);
    FT_ASSERT_EQ(0, std::strcmp(attribute->first, "data"));
    FT_ASSERT_EQ(0, std::strcmp(attribute->second, "value"));
    return (1);
}

FT_TEST(test_xml_empty_element_canonical_output)
{
    xml_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<root/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "<root></root>\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append('!'));
    return (1);
}

FT_TEST(test_xml_writer_revives_destroyed_output)
{
    xml_document document;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<root/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "<root></root>\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append('!'));
    return (1);
}
