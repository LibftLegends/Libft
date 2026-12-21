#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include <string>

static int32_t yaml_scalar_size(ft_size_t length)
{
    const std::string text(length, 'x');
    yaml_value value;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar(text.c_str(), length));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&value, output));
    const std::unique_ptr<yaml_value> result(yaml_read_from_string(output));
    FT_ASSERT(result && result->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(length, result->get_scalar().size());
    FT_ASSERT_EQ(0, std::memcmp(result->get_scalar().c_str(), text.c_str(), length + 1));
    return (1);
}

static int32_t yaml_collection_size(ft_size_t count, ft_bool map)
{
    std::string text;
    ft_size_t index = 0;

    while (index < count)
    {
        if (map)
            text += "key" + std::to_string(index) + ": ";
        else
            text += "- ";
        text += std::to_string(index) + "\n";
        ++index;
    }
    ft_string input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(text.c_str()));
    const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));
    FT_ASSERT(root.get() != ft_nullptr);
    if (map)
    {
        FT_ASSERT_EQ(YAML_MAP, root->get_type());
        FT_ASSERT_EQ(count, root->get_map_keys().size());
        FT_ASSERT_EQ(count, root->get_map().size());
    }
    else
    {
        FT_ASSERT_EQ(YAML_LIST, root->get_type());
        FT_ASSERT_EQ(count, root->get_list().size());
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(root.get(), output));
    FT_ASSERT_EQ(text.size(), output.size());
    FT_ASSERT_EQ(0, std::memcmp(text.c_str(), output.c_str(), text.size()));
    return (1);
}

FT_TEST(test_yaml_scalar_round_trip_0)
{
    FT_ASSERT_EQ(1, yaml_scalar_size(0));
    return (1);
}

FT_TEST(test_yaml_scalar_round_trip_1)
{
    FT_ASSERT_EQ(1, yaml_scalar_size(1));
    return (1);
}

FT_TEST(test_yaml_scalar_round_trip_4095)
{
    FT_ASSERT_EQ(1, yaml_scalar_size(4095));
    return (1);
}

FT_TEST(test_yaml_scalar_round_trip_4096)
{
    FT_ASSERT_EQ(1, yaml_scalar_size(4096));
    return (1);
}

FT_TEST(test_yaml_scalar_round_trip_4097)
{
    FT_ASSERT_EQ(1, yaml_scalar_size(4097));
    return (1);
}

FT_TEST(test_yaml_map_count_7)
{
    FT_ASSERT_EQ(1, yaml_collection_size(7, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_list_count_7)
{
    FT_ASSERT_EQ(1, yaml_collection_size(7, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_map_count_8)
{
    FT_ASSERT_EQ(1, yaml_collection_size(8, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_list_count_8)
{
    FT_ASSERT_EQ(1, yaml_collection_size(8, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_map_count_9)
{
    FT_ASSERT_EQ(1, yaml_collection_size(9, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_list_count_9)
{
    FT_ASSERT_EQ(1, yaml_collection_size(9, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_map_count_16)
{
    FT_ASSERT_EQ(1, yaml_collection_size(16, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_list_count_16)
{
    FT_ASSERT_EQ(1, yaml_collection_size(16, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_map_count_17)
{
    FT_ASSERT_EQ(1, yaml_collection_size(17, FT_TRUE));
    return (1);
}

FT_TEST(test_yaml_list_count_17)
{
    FT_ASSERT_EQ(1, yaml_collection_size(17, FT_FALSE));
    return (1);
}

FT_TEST(test_yaml_negative_list_item_followed_by_inline_map_rejected)
{
    ft_string content;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("- -13\n- name: Ada\n"));
    const std::unique_ptr<yaml_value> result(yaml_read_from_string(content));
    FT_ASSERT(result.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_colon_inside_scalar_before_map_delimiter_rejected)
{
    ft_string content;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, content.initialize("- one:two: three\n"));
    const std::unique_ptr<yaml_value> result(yaml_read_from_string(content));
    FT_ASSERT(result.get() == ft_nullptr);
    return (1);
}
