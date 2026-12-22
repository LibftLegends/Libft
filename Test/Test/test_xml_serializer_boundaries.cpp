#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/XML/xml_dom_bridge.hpp"

struct xml_callback_state
{
    ft_size_t calls;
    ft_bool observed;
    int32_t result;
};

static int32_t build_xml(xml_document &document, void *data) noexcept
{
    xml_callback_state &state = *static_cast<xml_callback_state *>(data);

    ++state.calls;
    const int32_t status = document.load_from_string("<item>abc</item>");
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (state.result);
}

static int32_t consume_xml(const xml_document &document, void *data) noexcept
{
    xml_callback_state &state = *static_cast<xml_callback_state *>(data);

    ++state.calls;
    const xml_node *root = document.get_root();
    state.observed = root && root->name && root->text
        && std::strcmp(root->name, "item") == 0
        && std::strcmp(root->text, "abc") == 0;
    return (state.result);
}

class xml_counting_source : public ft_memory_document_source
{
    public:
        ft_size_t calls = 0;
        int32_t read_all(ft_string &output) override;
};

int32_t xml_counting_source::read_all(ft_string &output)
{
    ++this->calls;
    return (ft_memory_document_source::read_all(output));
}

class xml_counting_sink : public ft_memory_document_sink
{
    public:
        ft_size_t calls = 0;
        int32_t write_all(const char *data, ft_size_t length) override;
};

int32_t xml_counting_sink::write_all(const char *data, ft_size_t length)
{
    ++this->calls;
    return (ft_memory_document_sink::write_all(data, length));
}

FT_TEST(test_xml_empty_export_preserves_dom)
{
    xml_document empty;
    xml_document seed;
    ft_dom_document dom;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.load_from_string("<previous/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_document_to_dom(seed, dom));
    const ft_dom_node *previous = dom.get_root();
    FT_ASSERT(previous != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, xml_document_to_dom(empty, dom));
    FT_ASSERT(dom.get_root() == previous);
    return (1);
}

FT_TEST(test_xml_empty_import_preserves_root)
{
    xml_document document;
    ft_dom_document dom;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<previous/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    const xml_node *previous = document.get_root();
    FT_ASSERT(previous != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, xml_document_from_dom(dom, document));
    FT_ASSERT(document.get_root() == previous);
    return (1);
}

FT_TEST(test_xml_serialize_callback_failure)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_NOT_FOUND};
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        xml_serialize_to_string(build_xml, &state, output));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    return (1);
}

FT_TEST(test_xml_serialize_sink_callback_failure)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_NOT_FOUND};
    ft_string output;
    xml_counting_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND,
        xml_serialize_to_backend(build_xml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(0U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    return (1);
}

FT_TEST(test_xml_serialize_sink_null_callback)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    ft_string output;
    xml_counting_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        xml_serialize_to_backend(ft_nullptr, &state, sink));
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(0U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    return (1);
}

FT_TEST(test_xml_serialize_sink_success)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    ft_string output;
    xml_counting_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        xml_serialize_to_backend(build_xml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(1U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "<item>abc</item>\n"));
    return (1);
}

FT_TEST(test_xml_serialize_sink_rejection)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    ft_string output;
    xml_counting_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE,
        xml_serialize_to_backend(build_xml, &state, sink));
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(1U, sink.calls);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    return (1);
}

FT_TEST(test_xml_deserialize_null_content)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};

    const int32_t status = xml_deserialize_from_string(
        ft_nullptr, consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_allocation_failure)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};

    cma_set_alloc_limit(1);
    const int32_t status = xml_deserialize_from_string(
        "<item>abc</item>", consume_xml, &state);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_callback_error)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_NOT_FOUND};

    const int32_t status = xml_deserialize_from_string(
        "<item>abc</item>", consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_source_failure)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    xml_counting_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data(ft_nullptr, 1);
    const int32_t status = xml_deserialize_from_backend(
        source, consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_null_callback)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    xml_counting_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<item>abc</item>", sizeof("<item>abc</item>") - 1);
    const int32_t status = xml_deserialize_from_backend(
        source, ft_nullptr, &state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0U, source.calls);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_source_success)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    xml_counting_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<item>abc</item>", sizeof("<item>abc</item>") - 1);
    const int32_t status = xml_deserialize_from_backend(
        source, consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_source_callback_error)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_NOT_FOUND};
    xml_counting_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<item>abc</item>", sizeof("<item>abc</item>") - 1);
    const int32_t status = xml_deserialize_from_backend(
        source, consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(1U, state.calls);
    FT_ASSERT_EQ(FT_TRUE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_malformed_source)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};
    xml_counting_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<item>", sizeof("<item>") - 1);
    const int32_t status = xml_deserialize_from_backend(
        source, consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(1U, source.calls);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}

FT_TEST(test_xml_deserialize_malformed_string)
{
    xml_callback_state state = {0, FT_FALSE, FT_ERR_SUCCESS};

    const int32_t status = xml_deserialize_from_string(
        "<item>", consume_xml, &state);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0U, state.calls);
    FT_ASSERT_EQ(FT_FALSE, state.observed);
    return (1);
}
