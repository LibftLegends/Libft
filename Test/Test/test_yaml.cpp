#include "../test_internal.hpp"
#include "test_yaml_failure_fixture.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/YAML/yaml_dom_bridge.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <cerrno>
#include <memory>
#include <new>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/pair.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_yaml_reader_slices_keep_embedded_nuls_and_clamp_ranges)
{
    const char bytes[] = {'a', '\0', 'b', '\n', '\n', 'c', '\r', '\n'};
    ft_string input;
    ft_string prefix;
    ft_vector<ft_string> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(1U, yaml_find_char(input, '\0'));
    FT_ASSERT_EQ(3U, yaml_find_char(input, '\n'));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, yaml_find_char(input, 'z'));

    const std::unique_ptr<ft_string> slice(yaml_substr(input, 1, FT_SYSTEM_SIZE_MAX));
    const std::unique_ptr<ft_string> empty(yaml_substr(input, FT_SYSTEM_SIZE_MAX, 1));
    const std::unique_ptr<ft_string> at_end(yaml_substr_from(input, sizeof(bytes)));
    FT_ASSERT(slice.get() != ft_nullptr);
    FT_ASSERT_EQ(sizeof(bytes) - 1, slice->size());
    FT_ASSERT_EQ(0, ft_memcmp(bytes + 1, slice->c_str(), slice->size()));
    FT_ASSERT(empty.get() != ft_nullptr);
    FT_ASSERT_EQ(0U, empty->size());
    FT_ASSERT(at_end.get() != ft_nullptr);
    FT_ASSERT_EQ(0U, at_end->size());
    FT_ASSERT(yaml_substr_from(input, sizeof(bytes) + 1) == ft_nullptr);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prefix.initialize("prefix"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.push_back(prefix));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_split_lines(input, lines));
    FT_ASSERT_EQ(4U, lines.size());
    FT_ASSERT_EQ(0, ft_strcmp(lines[0].c_str(), "prefix"));
    FT_ASSERT_EQ(3U, lines[1].size());
    FT_ASSERT_EQ(0, ft_memcmp(lines[1].c_str(), bytes, 3));
    FT_ASSERT_EQ(0U, lines[2].size());
    FT_ASSERT_EQ(0, ft_strcmp(lines[3].c_str(), "c\r"));
    return (1);
}

FT_TEST(test_yaml_reader_trims_without_allocating)
{
    const char bytes[] = {' ', '\t', 'a', '\0', 'b', '\r', ' '};
    ft_string input;
    ft_string whitespace;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, whitespace.initialize(" \t\r\n"));

    cma_set_alloc_limit(1);
    yaml_trim(input);
    yaml_trim(whitespace);
    cma_set_alloc_limit(0);

    FT_ASSERT_EQ(3U, input.size());
    FT_ASSERT_EQ(0, ft_memcmp(bytes + 2, input.c_str(), input.size()));
    FT_ASSERT_EQ(0U, whitespace.size());
    FT_ASSERT_EQ('\0', whitespace.c_str()[0]);
    return (1);
}

FT_TEST(test_yaml_scalar_initializes_without_cma_storage)
{
    yaml_value scalar;
    ft_size_t allocations_before = 0;
    ft_size_t allocations_after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations_before, ft_nullptr));
    cma_set_alloc_limit(1);
    const int32_t initialize_status = scalar.initialize();
    int32_t assign_status = initialize_status;
    if (initialize_status == FT_ERR_SUCCESS)
        assign_status = scalar.assign_scalar("", 0);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations_after, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, assign_status);
    FT_ASSERT_EQ(allocations_before, allocations_after);
    FT_ASSERT_EQ(0U, scalar.get_scalar().size());
    FT_ASSERT_EQ(0U, scalar.get_map().size());
    FT_ASSERT_EQ(0U, scalar.get_list().size());
    return (1);
}

FT_TEST(test_yaml_scalar_setter_preserves_the_previous_value_on_allocation_failure)
{
    yaml_value scalar;
    ft_string large;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scalar.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scalar.assign_scalar("previous", 8));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, large.initialize(512, 'x'));
    cma_set_alloc_limit(128);
    scalar.set_scalar(large);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(0, ft_strcmp(scalar.get_scalar().c_str(), "previous"));
    scalar.set_scalar(large);
    FT_ASSERT_EQ(large.size(), scalar.get_scalar().size());
    return (1);
}

FT_TEST(test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order)
{
    ft_string content;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize(
        "outer:\n  - one\n  -\n    nested: first\n    nested: last\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("outer"));
    const std::unique_ptr<yaml_value> source(yaml_read_from_string(content));
    FT_ASSERT(source.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->enable_thread_safety());
    const yaml_value *source_list = source->get_map().at(key);
    FT_ASSERT(source_list != ft_nullptr);

    yaml_value copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(*source));
    const yaml_value *copied_list = copy.get_map().at(key);
    FT_ASSERT(copied_list != ft_nullptr);
    FT_ASSERT(copied_list != source_list);
    FT_ASSERT(copied_list->get_list()[0] != source_list->get_list()[0]);
    FT_ASSERT_EQ(2U, copied_list->get_list()[1]->get_map_keys().size());
    ft_string expected;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expected.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(source.get(), expected));

    yaml_value moved;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.assign_scalar("previous", 8));
    cma_set_alloc_limit(1);
    const int32_t move_status = moved.initialize(ft_move(*source));
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, move_status);
    FT_ASSERT_EQ(FT_TRUE, source->is_thread_safe());
    FT_ASSERT_EQ(FT_FALSE, moved.is_thread_safe());
    FT_ASSERT_EQ(YAML_SCALAR, source->get_type());
    FT_ASSERT_EQ(0U, source->get_map().size());
    FT_ASSERT_EQ(0U, source->get_map_keys().size());
    FT_ASSERT_EQ(0U, source->get_scalar().size());
    FT_ASSERT(moved.get_map().at(key) == source_list);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source->assign_scalar("reused", 6));
    FT_ASSERT_EQ(0, ft_strcmp(source->get_scalar().c_str(), "reused"));

    ft_string actual;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actual.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&moved, actual));
    FT_ASSERT_EQ(0, ft_strcmp(expected.c_str(), actual.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&copy, actual));
    FT_ASSERT_EQ(0, ft_strcmp(expected.c_str(), actual.c_str()));
    return (1);
}

FT_TEST(test_yaml_value_copy_failure_cleans_destination_and_keeps_source)
{
    ft_string content;
    ft_string payload;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("entry: "));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize(384, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.append(payload));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("entry"));
    const std::unique_ptr<yaml_value> source(yaml_read_from_string(content));
    FT_ASSERT(source.get() != ft_nullptr);
    const yaml_value *source_child = source->get_map().at(key);
    FT_ASSERT(source_child != ft_nullptr);
    yaml_value destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.assign_scalar("previous", 8));

    // Ordered key, insertion key and child object must all succeed first.
    FT_ASSERT_EQ(1, check_yaml_denial(4, payload.size() * 2 + 1, [&]()
    {
        return (destination.initialize(*source) == FT_ERR_NO_MEMORY);
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(source->get_map().at(key) == source_child);
    FT_ASSERT_EQ(payload.size(), source_child->get_scalar().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(*source));
    const yaml_value *copy_child = destination.get_map().at(key);
    FT_ASSERT(copy_child != ft_nullptr);
    FT_ASSERT(copy_child != source_child);
    FT_ASSERT_EQ(0, ft_strcmp(payload.c_str(), copy_child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_dom_preserves_empty_types_and_repeated_key_order)
{
    ft_string content;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("same: first\nmiddle: item\nsame: last\n"));
    const std::unique_ptr<yaml_value> input(yaml_read_from_string(content));
    FT_ASSERT(input.get() != ft_nullptr);
    ft_dom_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_value_to_dom(input.get(), document));
    const auto &children = document.get_root()->get_children();
    FT_ASSERT_EQ(3U, children.size());
    FT_ASSERT_EQ(0, ft_strcmp(children[0]->get_name().c_str(), "same"));
    FT_ASSERT_EQ(0, ft_strcmp(children[1]->get_name().c_str(), "middle"));
    FT_ASSERT_EQ(0, ft_strcmp(children[2]->get_name().c_str(), "same"));
    FT_ASSERT_EQ(0, ft_strcmp(children[0]->get_value().c_str(), "last"));
    FT_ASSERT_EQ(0, ft_strcmp(children[2]->get_value().c_str(), "last"));

    yaml_value empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    empty.set_type(YAML_LIST);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_value_to_dom(&empty, document));
    const std::unique_ptr<yaml_value> list(yaml_value_from_dom(document));
    FT_ASSERT(list.get() != ft_nullptr);
    FT_ASSERT_EQ(YAML_LIST, list->get_type());
    FT_ASSERT_EQ(0U, list->get_list().size());

    empty.set_type(YAML_MAP);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_value_to_dom(&empty, document));
    const std::unique_ptr<yaml_value> map(yaml_value_from_dom(document));
    FT_ASSERT(map.get() != ft_nullptr);
    FT_ASSERT_EQ(YAML_MAP, map->get_type());
    FT_ASSERT_EQ(0U, map->get_map().size());
    return (1);
}

FT_TEST(test_yaml_dom_reports_failure_without_discarding_the_output)
{
    ft_string payload;
    yaml_value input;
    ft_dom_document document;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize(512, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.assign_scalar(payload.c_str(), payload.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_value_to_dom(&input, document));
    const ft_dom_node *original_root = document.get_root();
    FT_ASSERT(original_root != ft_nullptr);

    cma_set_alloc_limit(128);
    const int32_t write_status = yaml_value_to_dom(&input, document);
    const std::unique_ptr<yaml_value> restored(yaml_value_from_dom(document));
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, write_status);
    FT_ASSERT(document.get_root() == original_root);
    FT_ASSERT_EQ(0, ft_strcmp(original_root->get_value().c_str(), payload.c_str()));
    FT_ASSERT(restored.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_dom_node_retains_counted_fields_after_failed_update)
{
    ft_dom_node node;
    ft_string initial;
    ft_string oversized;
    const char bytes[] = {'n', '\0', 'm'};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initial.assign(bytes, sizeof(bytes)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, oversized.initialize(512, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_name(initial));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, node.set_value(initial));
    cma_set_alloc_limit(128);
    const int32_t name_status = node.set_name(oversized);
    const int32_t value_status = node.set_value(oversized);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, name_status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value_status);
    FT_ASSERT_EQ(sizeof(bytes), node.get_name().size());
    FT_ASSERT_EQ(sizeof(bytes), node.get_value().size());
    FT_ASSERT_EQ(0, ft_memcmp(bytes, node.get_name().c_str(), sizeof(bytes)));
    FT_ASSERT_EQ(0, ft_memcmp(bytes, node.get_value().c_str(), sizeof(bytes)));
    return (1);
}

FT_TEST(test_yaml_round_trip)
{
    yaml_value root;
    std::unique_ptr<yaml_value> name_value_guard;
    std::unique_ptr<yaml_value> role_value_guard;
    ft_string *yaml_string;
    ft_string *round_trip_string;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_MAP);
    name_value_guard.reset(new (std::nothrow) yaml_value());
    FT_ASSERT(name_value_guard.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_value_guard->initialize());
    ft_string name_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_key.initialize("name"));
    ft_string alice_value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, alice_value.initialize("Alice"));
    name_value_guard->set_scalar(alice_value);
    root.add_map_item(name_key, name_value_guard.get());
    name_value_guard.release();

    role_value_guard.reset(new (std::nothrow) yaml_value());
    FT_ASSERT(role_value_guard.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, role_value_guard->initialize());
    ft_string role_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, role_key.initialize("role"));
    ft_string role_value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, role_value.initialize("ranger"));
    role_value_guard->set_scalar(role_value);
    root.add_map_item(role_key, role_value_guard.get());
    role_value_guard.release();

    yaml_string = yaml_write_to_string(&root);
    FT_ASSERT(yaml_string != ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, yaml_string->is_initialised());

    round_trip_string = yaml_write_to_string(&root);
    FT_ASSERT(round_trip_string != ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, round_trip_string->is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp(yaml_string->c_str(), round_trip_string->c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_string->destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, round_trip_string->destroy());
    delete yaml_string;
    delete round_trip_string;
    return (1);
}

FT_TEST(test_yaml_write_to_file_reports_write_failure)
{
    yaml_value scalar;

    if (scalar.initialize() != FT_ERR_SUCCESS)
        return (0);
    ft_string content_value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content_value.initialize("content"));
    scalar.set_scalar(content_value);
    FT_ASSERT_EQ(FT_ERR_IO, yaml_write_to_file("/dev/full", &scalar));
    return (1);
}

FT_TEST(test_yaml_value_thread_safety_guard)
{
    yaml_value value;

    if (value.initialize() != FT_ERR_SUCCESS)
        return (0);
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_writers_preserve_order_and_previous_output_on_failure)
{
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("name: value\nitems:\n  - one\n  - two\n"));
    const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));
    FT_ASSERT(root.get() != ft_nullptr);
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("duplicate"));
    root->add_map_item(key, ft_nullptr);
    root->add_map_item(key, ft_nullptr);
    constexpr char EXPECTED[] = "name: value\nitems:\n  - one\n  - two\nduplicate:\nduplicate:\n";

    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    cma_set_alloc_limit(1);
    const int32_t string_error = yaml_write_to_string(root.get(), output);
    const int32_t backend_error = yaml_write_to_backend(sink, root.get());
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, string_error);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, backend_error);
    FT_ASSERT_STR_EQ("previous", output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(root.get(), output));
    FT_ASSERT_STR_EQ(EXPECTED, output.c_str());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_backend(sink, root.get()));
    FT_ASSERT_STR_EQ(EXPECTED, output.c_str());
    return (1);
}
