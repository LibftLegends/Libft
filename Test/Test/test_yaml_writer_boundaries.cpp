#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include <new>
#include <string>

static int32_t check_yaml_indent(ft_size_t spaces)
{
    yaml_value root;
    ft_string output;
    std::string expected;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_LIST);
    yaml_value *parent = &root;
    ft_size_t indent = 0;
    while (indent <= spaces)
    {
        std::unique_ptr<yaml_value> child(new (std::nothrow) yaml_value());

        FT_ASSERT(child.get() != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, child->initialize());
        expected.append(indent, ' ');
        if (indent < spaces)
        {
            child->set_type(YAML_LIST);
            expected.append("-\n");
        }
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, child->assign_scalar("value", 5));
            expected.append("- value\n");
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, parent->try_add_list_item(child.get()));
        parent = child.release();
        indent += 2;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    FT_ASSERT_EQ(expected.size(), output.size());
    FT_ASSERT_EQ(0, std::memcmp(expected.c_str(), output.c_str(), expected.size() + 1));
    return (1);
}

FT_TEST(test_yaml_writer_indent_64)
{
    FT_ASSERT_EQ(1, check_yaml_indent(64));
    return (1);
}

FT_TEST(test_yaml_writer_indent_66)
{
    FT_ASSERT_EQ(1, check_yaml_indent(66));
    return (1);
}

FT_TEST(test_yaml_writer_heap_null_root)
{
    const std::unique_ptr<ft_string> output(yaml_write_to_string(ft_nullptr));

    FT_ASSERT(output.get() != ft_nullptr);
    FT_ASSERT(output->is_initialised());
    FT_ASSERT_EQ(0U, output->size());
    FT_ASSERT_EQ('\0', output->c_str()[0]);
    return (1);
}

FT_TEST(test_yaml_writer_null_root_replaces_previous)
{
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(ft_nullptr, output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT_EQ(0U, output.size());
    FT_ASSERT_EQ('\0', output.c_str()[0]);
    return (1);
}

FT_TEST(test_yaml_writer_rejected_by_memory_sink)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("hello", 5));
    ft_memory_document_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, yaml_write_to_backend(sink, &root));
    return (1);
}

FT_TEST(test_yaml_writer_replaces_file_exact_bytes)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("hello", 5));
    char path[512];
    ft_string contents;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, contents.initialize());
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "yaml_write_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "old contents", 12));
    const int32_t status = yaml_write_to_file(path, &root);
    const int32_t read_status = file_read_all(path, contents);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(6U, contents.size());
    FT_ASSERT_EQ(0, std::memcmp("hello\n", contents.c_str(), 6));
    return (1);
}

FT_TEST(test_yaml_reader_absent_file)
{
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "yaml_missing_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    const std::unique_ptr<yaml_value> result(yaml_read_from_file(path));
    FT_ASSERT(result.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_writer_missing_parent)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("hello", 5));
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "yaml_missing_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    const std::string destination = std::string(path) + "/output.yaml";
    FT_ASSERT_EQ(FT_ERR_IO, yaml_write_to_file(destination.c_str(), &root));
    return (1);
}

FT_TEST(test_yaml_reader_final_line_without_newline)
{
    ft_string input;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("key : value "));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));
    FT_ASSERT(root && root->get_type() == YAML_MAP);
    FT_ASSERT_EQ(1U, root->get_map_keys().size());
    const yaml_value *value = root->get_map().at(key);
    FT_ASSERT(value && value->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("value", value->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_split_empty_initializes_destination)
{
    ft_string input;
    ft_vector<ft_string> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_split_lines(input, lines));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, lines.is_initialised());
    FT_ASSERT_EQ(0U, lines.size());
    return (1);
}

FT_TEST(test_yaml_roundtrip_negative_decimal)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("-12.5", 5));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("-12.5", parsed->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_leading_hyphen)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("-word", 5));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("-word", parsed->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_negative_integer)
{
    yaml_value root;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.assign_scalar("-1", 2));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("-1", parsed->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_list_colon)
{
    yaml_value root;
    std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_LIST);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->assign_scalar("one:two", 7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_list_item(item.get()));
    (void)item.release();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_LIST);
    FT_ASSERT_EQ(1U, parsed->get_list().size());
    const yaml_value *child = parsed->get_list()[0];
    FT_ASSERT(child && child->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("one:two", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_list_time)
{
    yaml_value root;
    std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_LIST);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->assign_scalar("10:30", 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_list_item(item.get()));
    (void)item.release();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_LIST);
    FT_ASSERT_EQ(1U, parsed->get_list().size());
    const yaml_value *child = parsed->get_list()[0];
    FT_ASSERT(child && child->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("10:30", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_list_url)
{
    yaml_value root;
    std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_LIST);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->assign_scalar("https://example.test", 20));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_list_item(item.get()));
    (void)item.release();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_LIST);
    FT_ASSERT_EQ(1U, parsed->get_list().size());
    const yaml_value *child = parsed->get_list()[0];
    FT_ASSERT(child && child->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, std::strcmp("https://example.test", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_roundtrip_map_empty_scalar)
{
    yaml_value root;
    ft_string key;
    std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    root.set_type(YAML_MAP);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->assign_scalar("", 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("empty"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_map_item(key, item.get()));
    (void)item.release();
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&root, output));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(output));
    FT_ASSERT(parsed && parsed->get_type() == YAML_MAP);
    FT_ASSERT_EQ(1U, parsed->get_map_keys().size());
    const yaml_value *value = parsed->get_map().at(key);
    FT_ASSERT(value && value->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0U, value->get_scalar().size());
    return (1);
}
