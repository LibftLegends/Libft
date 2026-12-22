#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <fcntl.h>
#include <cstdio>
#include <memory>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/pair.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_yaml_reader_malformed_structure_sets_errno)
{
    ft_string malformed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, malformed.initialize("root:\nvalue"));

    yaml_value *result = yaml_read_from_string(malformed);
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_list_with_premature_eof_sets_errno)
{
    ft_string premature;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, premature.initialize("-\n"));

    yaml_value *result = yaml_read_from_string(premature);
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_allocation_failure_sets_errno)
{
    ft_string simple;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, simple.initialize("root: value"));
    yaml_value *result;

    cma_set_alloc_limit(16);
    result = yaml_read_from_string(simple);
    cma_set_alloc_limit(0);
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_root_allocation_denied_before_scalar)
{
    ft_string content;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"));
    yaml_value *result;

    cma_set_alloc_limit(32);
    result = yaml_read_from_string(content);
    cma_set_alloc_limit(0);
    if (result != ft_nullptr)
    {
        yaml_free(result);
    }
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_list_inline_map_entries)
{
    ft_string content;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("- name: foo\n  value: 42\n- name: bar\n  value: 84\n"));
    yaml_value *root;
    root = yaml_read_from_string(content);
    FT_ASSERT(root == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_read_from_empty_file_returns_null)
{
    const char *file_path = "yaml_reader_forced_failure.yaml";
    int file_descriptor;
    yaml_value *result;

    file_descriptor = su_open(file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    FT_ASSERT(file_descriptor >= 0);
    FT_ASSERT_EQ(0, su_close(file_descriptor));
    result = yaml_read_from_file(file_path);
    std::remove(file_path);
    FT_ASSERT(result == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_preserves_nested_values_and_duplicate_key_order)
{
    ft_string content;
    ft_string root_key;
    ft_string name_key;
    ft_string final_key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize(
        "root :\r\n  - first\r\n  -\r\n    name : old\r\n    name: current\r\nfinal: a:b\r\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root_key.initialize("root"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_key.initialize("name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, final_key.initialize("final"));

    const std::unique_ptr<yaml_value> root(yaml_read_from_string(content));
    FT_ASSERT(root.get() != ft_nullptr);
    FT_ASSERT_EQ(YAML_MAP, root->get_type());
    FT_ASSERT_EQ(2U, root->get_map_keys().size());
    const yaml_value *list = root->get_map().at(root_key);
    FT_ASSERT(list != ft_nullptr);
    FT_ASSERT_EQ(YAML_LIST, list->get_type());
    FT_ASSERT_EQ(2U, list->get_list().size());
    FT_ASSERT_EQ(0, ft_strcmp(list->get_list()[0]->get_scalar().c_str(), "first"));

    const yaml_value *nested = list->get_list()[1];
    FT_ASSERT_EQ(YAML_MAP, nested->get_type());
    FT_ASSERT_EQ(1U, nested->get_map().size());
    FT_ASSERT_EQ(2U, nested->get_map_keys().size());
    FT_ASSERT_EQ(0, ft_strcmp(nested->get_map_keys()[0].c_str(), "name"));
    FT_ASSERT_EQ(0, ft_strcmp(nested->get_map_keys()[1].c_str(), "name"));
    FT_ASSERT_EQ(0, ft_strcmp(nested->get_map().at(name_key)->get_scalar().c_str(), "current"));
    FT_ASSERT_EQ(0, ft_strcmp(root->get_map().at(final_key)->get_scalar().c_str(), "a:b"));
    return (1);
}

FT_TEST(test_yaml_reader_reads_nonempty_file_across_chunks)
{
    constexpr ft_size_t PAYLOAD_SIZE = 9000;
    const char *file_path = "yaml_reader_chunked_test.yaml";
    const char prefix[] = "payload: ";
    const char boundary[] = {'\0', 'z'};
    ft_string content;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize(PAYLOAD_SIZE, 'x'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("payload"));
    const int32_t descriptor = su_open(file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    FT_ASSERT(descriptor >= 0);
    const int64_t prefix_written = su_write(descriptor, prefix, sizeof(prefix) - 1);
    const int64_t payload_written = su_write(descriptor, content.c_str(), content.size());
    const int64_t boundary_written = su_write(descriptor, boundary, sizeof(boundary));
    const int32_t close_status = su_close(descriptor);
    const std::unique_ptr<yaml_value> root(yaml_read_from_file(file_path));
    std::remove(file_path);
    FT_ASSERT_EQ(sizeof(prefix) - 1, static_cast<ft_size_t>(prefix_written));
    FT_ASSERT_EQ(PAYLOAD_SIZE, static_cast<ft_size_t>(payload_written));
    FT_ASSERT_EQ(sizeof(boundary), static_cast<ft_size_t>(boundary_written));
    FT_ASSERT_EQ(0, close_status);
    FT_ASSERT(root.get() != ft_nullptr);
    FT_ASSERT_EQ(YAML_MAP, root->get_type());
    const yaml_value *node = root->get_map().at(key);
    FT_ASSERT(node != ft_nullptr);
    const ft_string &payload = node->get_scalar();
    FT_ASSERT_EQ(PAYLOAD_SIZE + sizeof(boundary), payload.size());
    FT_ASSERT_EQ(0, ft_memcmp(payload.c_str(), content.c_str(), PAYLOAD_SIZE));
    FT_ASSERT_EQ(0, ft_memcmp(payload.c_str() + PAYLOAD_SIZE, boundary, sizeof(boundary)));
    return (1);
}

FT_TEST(test_yaml_map_add_rolls_back_order_when_map_growth_fails)
{
    yaml_value map;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, map.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("prefix_a"));
    ft_size_t index = 0;
    while (index < 16)
    {
        std::unique_ptr<yaml_value> child(new (std::nothrow) yaml_value());
        FT_ASSERT(child.get() != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, child->initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, map.try_add_map_item(key, child.get()));
        (void)child.release();
        FT_ASSERT_EQ(FT_ERR_SUCCESS, key.erase(7, 1));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, key.append(static_cast<char>('b' + index)));
        ++index;
    }
    std::unique_ptr<yaml_value> child(new (std::nothrow) yaml_value());
    FT_ASSERT(child.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, child->initialize());
    map._map_keys.reserve(32);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, map._map_keys.get_error());

    cma_set_alloc_limit(128);
    const int32_t status = map.try_add_map_item(key, child.get());
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(16U, map.get_map().size());
    FT_ASSERT_EQ(16U, map.get_map_keys().size());
    const auto &entries = map.get_map();
    FT_ASSERT(entries.find(key) == entries.end());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, map.try_add_map_item(key, child.get()));
    (void)child.release();
    FT_ASSERT_EQ(17U, map.get_map().size());
    FT_ASSERT_EQ(17U, map.get_map_keys().size());
    return (1);
}
