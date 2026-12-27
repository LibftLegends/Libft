#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/JSon/json_dom_bridge.hpp"
#include "../../Modules/Parser/document_backend.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

namespace
{
constexpr char BRIDGE_INPUT[] = "{\"g\":{\"k\":\"value\"}}";

struct callbacks
{
    int32_t calls = 0;
    int32_t status = FT_ERR_IO;
    ft_bool exact = FT_FALSE;

    static int32_t read(const json_document &doc, void *data) noexcept
    {
        auto &f = *static_cast<callbacks *>(data);
        ++f.calls;
        auto *text = doc.get_value_by_pointer("/g/k");
        f.exact = text && std::strcmp(text, "value") == 0;
        return (f.status);
    }

    static int32_t write(json_document &doc, void *data) noexcept
    {
        auto &f = *static_cast<callbacks *>(data);
        ++f.calls;
        auto *group = doc.create_group("g");
        if (!group)
            return (FT_ERR_NO_MEMORY);
        doc.append_group(group);
        f.exact = doc.get_groups() == group;
        return (f.status);
    }
};

struct failing_source : ft_document_source
{
    int32_t calls = 0;
    int32_t read_all(ft_string &) override
    {
        ++calls;
        return (FT_ERR_IO);
    }
};

struct failing_sink : ft_document_sink
{
    int32_t calls = 0;
    int32_t write_all(const char *, ft_size_t) override
    {
        ++calls;
        return (FT_ERR_IO);
    }
};
}

// JBS-01a
FT_TEST(test_json_bridge_empty_export)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_DOM_NODE_OBJECT, root->get_type());
    FT_ASSERT_STR_EQ("json", root->get_name().c_str());
    FT_ASSERT_EQ(0U, root->get_children().size());
    return (1);
}

// JBS-01b
FT_TEST(test_json_bridge_empty_import)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_from_dom(dom, doc));
    FT_ASSERT(!doc.get_groups());
    return (1);
}

// JBS-02a
FT_TEST(test_json_bridge_export_independent)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    auto *group = root->find_child("g", 1U);
    FT_ASSERT(group);
    auto *item = group->find_child("k", 1U);
    FT_ASSERT(item);
    doc.update_item(doc.get_groups(), "k", "changed");
    FT_ASSERT_STR_EQ("changed", doc.get_value_by_pointer("/g/k"));
    FT_ASSERT_STR_EQ("value", item->get_value().c_str());
    return (1);
}

// JBS-02b
FT_TEST(test_json_bridge_import_independent)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    auto *group = root->find_child("g", 1U);
    FT_ASSERT(group);
    auto *item = group->find_child("k", 1U);
    FT_ASSERT(item);
    doc.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_from_dom(dom, doc));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->set_value("changed"));
    FT_ASSERT_STR_EQ("value", doc.get_value_by_pointer("/g/k"));
    return (1);
}

// JBS-03
FT_TEST(test_json_bridge_array_root)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    root->set_type(FT_DOM_NODE_ARRAY);
    auto *prior = doc.get_groups();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, json_document_from_dom(dom, doc));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, doc.get_error());
    FT_ASSERT(doc.get_groups() == prior);
    FT_ASSERT_STR_EQ("value", doc.get_value_by_pointer("/g/k"));
    return (1);
}

// JBS-04a
FT_TEST(test_json_bridge_marked_integer)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    auto *group = root->find_child("g", 1U);
    FT_ASSERT(group);
    auto *item = group->find_child("k", 1U);
    FT_ASSERT(item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->set_value("0009223372036854775808"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->add_attribute("json:type", "big_number"));
    doc.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_from_dom(dom, doc));
    auto *result = doc.find_item_by_pointer("/g/k");
    FT_ASSERT(result);
    FT_ASSERT_STR_EQ("9223372036854775808", result->value);
    FT_ASSERT(result->is_big_number && result->big_number);
    return (1);
}

// JBS-04b
FT_TEST(test_json_bridge_unmarked_text)
{
    json_document doc;
    ft_dom_document dom;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, doc.read_from_string(BRIDGE_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_to_dom(doc, dom));
    auto *root = dom.get_root();
    FT_ASSERT(root);
    auto *group = root->find_child("g", 1U);
    FT_ASSERT(group);
    auto *item = group->find_child("k", 1U);
    FT_ASSERT(item);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->set_value("007"));
    doc.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_document_from_dom(dom, doc));
    auto *result = doc.find_item_by_pointer("/g/k");
    FT_ASSERT(result);
    FT_ASSERT_STR_EQ("007", result->value);
    FT_ASSERT(!result->is_big_number && !result->big_number);
    return (1);
}

// JBS-05
FT_TEST(test_json_bridge_serialize_error_string)
{
    callbacks f;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    FT_ASSERT_EQ(FT_ERR_IO, json_serialize_to_string(callbacks::write, &f, output));
    FT_ASSERT(f.calls == 1 && f.exact);
    FT_ASSERT_STR_EQ("sentinel", output.c_str());
    return (1);
}

// JBS-06
FT_TEST(test_json_bridge_serialize_error_backend)
{
    callbacks f;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_IO, json_serialize_to_backend(callbacks::write, &f, sink));
    FT_ASSERT(f.calls == 1 && f.exact);
    FT_ASSERT_STR_EQ("sentinel", output.c_str());
    return (1);
}

// JBS-07a
FT_TEST(test_json_bridge_deserialize_denied)
{
    callbacks f;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 1U);
    const auto result = json_deserialize_from_string(BRIDGE_INPUT, callbacks::read, &f);
    const auto live = control.allocation_slots;
    const auto denied = control.denied_size;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(control));
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(2U, denied);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!f.calls);
    return (1);
}

// JBS-07b
FT_TEST(test_json_bridge_deserialize_callback_error)
{
    callbacks f;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto result = json_deserialize_from_string(BRIDGE_INPUT, callbacks::read, &f);
    const auto live = control.allocation_slots;
    const auto denied = control.denied_size;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(control));
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(0U, denied);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT(f.calls == 1 && f.exact);
    return (1);
}

// JBS-08a
FT_TEST(test_json_bridge_backend_success)
{
    ft_memory_document_source input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    input.set_data(BRIDGE_INPUT, sizeof(BRIDGE_INPUT) - 1U);
    callbacks f;
    f.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, json_deserialize_from_backend(input, callbacks::read, &f));
    FT_ASSERT(f.calls == 1 && f.exact);
    return (1);
}

// JBS-08b
FT_TEST(test_json_bridge_source_error)
{
    failing_source input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    callbacks f;
    f.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_IO, json_deserialize_from_backend(input, callbacks::read, &f));
    FT_ASSERT(input.calls == 1 && !f.calls);
    return (1);
}

// JBS-09
FT_TEST(test_json_bridge_null_string)
{
    callbacks f;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_deserialize_from_string(ft_nullptr, callbacks::read, &f));
    FT_ASSERT(!f.calls);
    return (1);
}

// JBS-10
FT_TEST(test_json_bridge_null_writer)
{
    failing_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_serialize_to_backend(ft_nullptr, ft_nullptr, sink));
    FT_ASSERT(!sink.calls);
    return (1);
}

// JBS-11
FT_TEST(test_json_bridge_null_reader)
{
    failing_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, json_deserialize_from_backend(source, ft_nullptr, ft_nullptr));
    FT_ASSERT(!source.calls);
    return (1);
}
