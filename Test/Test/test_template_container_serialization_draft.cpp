#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Template/container_serialization.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_template_node_sample.hpp"

// CSZ-S01
FT_TEST(test_template_csz_s01)
{
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize("old"));
    const char *input = "new";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, default_string_serializer(input, out));
    FT_ASSERT_EQ(0, ft_strcmp("new", out.c_str()));
    return (1);
}

// CSZ-S02
FT_TEST(test_template_csz_s02)
{
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize("old"));
    const char *input = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_serializer(input, out));
    FT_ASSERT_EQ(0, ft_strcmp("old", out.c_str()));
    return (1);
}

// CSZ-S03
FT_TEST(test_template_csz_s03)
{
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, default_string_serializer(1.25, out));
    FT_ASSERT_EQ(0, ft_strcmp("1.25", out.c_str()));
    return (1);
}

// CSZ-S04
FT_TEST(test_template_csz_s04)
{
    ft_string out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_serializer(node_sample(4), out));
    FT_ASSERT_EQ(0, ft_strcmp("old", out.c_str()));
    return (1);
}

// CSZ-S05
FT_TEST(test_template_csz_s05)
{
    int32_t out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer(ft_nullptr, out));
    FT_ASSERT_EQ(4, out);
    return (1);
}

// CSZ-S06
FT_TEST(test_template_csz_s06)
{
    node_sample out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("2", out));
    FT_ASSERT_EQ(4, out.value);
    return (1);
}

// CSZ-S07
FT_TEST(test_template_csz_s07)
{
    int8_t out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("128", out));
    FT_ASSERT_EQ(4, out);
    return (1);
}

// CSZ-S08
FT_TEST(test_template_csz_s08)
{
    int8_t out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("-129", out));
    FT_ASSERT_EQ(4, out);
    return (1);
}

// CSZ-S09
FT_TEST(test_template_csz_s09)
{
    uint8_t out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("256", out));
    FT_ASSERT_EQ(4, out);
    return (1);
}

// CSZ-S10
FT_TEST(test_template_csz_s10)
{
    double out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("xx", out));
    FT_ASSERT(out >= 4.0 && out <= 4.0);
    return (1);
}

// CSZ-S11
FT_TEST(test_template_csz_s11)
{
    double out(4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, default_string_deserializer("1e9999", out));
    FT_ASSERT(out >= 4.0 && out <= 4.0);
    return (1);
}

// CSZ-S12
FT_TEST(test_template_csz_s12)
{
    double out(4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, default_string_deserializer("2.25", out));
    FT_ASSERT(out >= 2.25 && out <= 2.25);
    return (1);
}

// CSZ-J01
FT_TEST(test_template_csz_j01)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_json(values, "sample", group));
    FT_ASSERT(group && group->items && !group->items->next);
    FT_ASSERT_EQ(0, ft_strcmp("count", group->items->key));
    FT_ASSERT_EQ(0, ft_strcmp("0", group->items->value));
    json_free_groups(group);
    return (1);
}

// CSZ-J02
FT_TEST(test_template_csz_j02)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, ft_nullptr, group));
    FT_ASSERT(!group);
    return (1);
}

// CSZ-J03
FT_TEST(test_template_csz_j03)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", group, ft_nullptr));
    FT_ASSERT(!group);
    return (1);
}

// CSZ-J04
FT_TEST(test_template_csz_j04)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", group, "count", ft_nullptr));
    FT_ASSERT(!group);
    return (1);
}

// CSZ-Y01
FT_TEST(test_template_csz_y01)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree && tree->get_type() == YAML_LIST);
    FT_ASSERT(tree->get_list().empty());
    yaml_free(tree);
    return (1);
}

// CSZ-J05
FT_TEST(test_template_csz_j05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    int32_t calls = 0;
    auto encode = [&](int32_t value, ft_string &text) {
        ++calls;
        if (calls == 2)
            return (int32_t{FT_ERR_INTERNAL});
        return (default_string_serializer(value, text));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", encode, group));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT(!group);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-J16
FT_TEST(test_template_csz_j16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<node_sample> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(node_sample(6)));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", group));
    FT_ASSERT(!group);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-J06
FT_TEST(test_template_csz_j06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", group));
    FT_ASSERT(!group);
    FT_ASSERT_EQ(7U, heap.control.denied_size);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-Y04
FT_TEST(test_template_csz_y04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    yaml_value *tree = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    int32_t calls = 0;
    auto encode = [&](int32_t value, ft_string &text) {
        ++calls;
        if (calls == 2)
            return (int32_t{FT_ERR_INTERNAL});
        return (default_string_serializer(value, text));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_yaml(values, encode, tree));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT(!tree);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-Y05
FT_TEST(test_template_csz_y05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<node_sample> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(node_sample(6)));
    yaml_value *tree = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(!tree);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-Y02
FT_TEST(test_template_csz_y02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    yaml_value *tree = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(!tree);
    FT_ASSERT_EQ(sizeof(yaml_value), heap.control.denied_size);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-J07
FT_TEST(test_template_csz_j07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    int32_t calls = 0;
    auto encode = [&](int32_t value, ft_string &text) {
        ++calls;
        const auto status = default_string_serializer(value, text);
        if (status == FT_ERR_SUCCESS && calls == 2)
            return (heap.deny());
        return (status);
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", encode, group));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT_EQ(3U, heap.control.denied_size);
    FT_ASSERT(!group);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-J08
FT_TEST(test_template_csz_j08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_json(values, "sample", group));
    json_free_groups(group);
    group = ft_nullptr;
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    ft_size_t ordinal = 0;
    ft_size_t index = attempts;
    FT_ASSERT(heap.control.allocation_attempts <= 32U);
    while (index < heap.control.allocation_attempts)
    {
        if (heap.control.request_bytes[index] == sizeof(json_item))
            ordinal = index + 1U - attempts;
        ++index;
    }
    FT_ASSERT(ordinal > 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(ordinal));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_json(values, "sample", group));
    FT_ASSERT_EQ(sizeof(json_item), heap.control.denied_size);
    FT_ASSERT(!group);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-Y03
FT_TEST(test_template_csz_y03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    yaml_value *tree = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    yaml_free(tree);
    tree = ft_nullptr;
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    ft_size_t ordinal = 0;
    ft_size_t index = attempts;
    FT_ASSERT(heap.control.allocation_attempts <= 32U);
    while (index < heap.control.allocation_attempts)
    {
        if (heap.control.request_bytes[index] == sizeof(yaml_value))
            ordinal = index + 1U - attempts;
        ++index;
    }
    FT_ASSERT(ordinal > 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(ordinal));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT_EQ(sizeof(yaml_value), heap.control.denied_size);
    FT_ASSERT(!tree);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    return (1);
}

// CSZ-J09
FT_TEST(test_template_csz_j09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    auto *group = json_create_json_group("sample");
    FT_ASSERT(group);
    auto *count = json_create_item("count", 0);
    FT_ASSERT(count);
    json_add_item_to_group(group, count);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_deserialize_json(group, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT(out.empty());
    json_free_groups(group);
    return (1);
}

// CSZ-J10
FT_TEST(test_template_csz_j10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    json_group *group = ft_nullptr;
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    return (1);
}

// CSZ-J11
FT_TEST(test_template_csz_j11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    auto *group = json_create_json_group("sample");
    FT_ASSERT(group);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    json_free_groups(group);
    return (1);
}

// CSZ-J12
FT_TEST(test_template_csz_j12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    auto *group = json_create_json_group("sample");
    FT_ASSERT(group);
    auto *count = json_create_item("count", -1);
    FT_ASSERT(count);
    json_add_item_to_group(group, count);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    json_free_groups(group);
    return (1);
}

// CSZ-J13
FT_TEST(test_template_csz_j13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    auto *group = json_create_json_group("sample");
    FT_ASSERT(group);
    auto *count = json_create_item("count", 2);
    FT_ASSERT(count);
    json_add_item_to_group(group, count);
    auto *first = json_create_item("item_0", 11);
    FT_ASSERT(first);
    json_add_item_to_group(group, first);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    json_free_groups(group);
    return (1);
}

// CSZ-J14
FT_TEST(test_template_csz_j14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_json(values, "sample", group));
    const auto baseline = heap.control.allocation_slots;
    int32_t calls = 0;
    auto decode = [&](const char *text, int32_t &value) {
        ++calls;
        if (calls == 2)
            return (int32_t{FT_ERR_INTERNAL});
        return (default_string_deserializer(text, value));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, "count", "item_", out, decode));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    json_free_groups(group);
    return (1);
}

// CSZ-J15
FT_TEST(test_template_csz_j15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(13));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(14));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(15));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(16));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(18));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(19));
    json_group *group = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_json(values, "sample", group));
    const auto baseline = heap.control.allocation_slots;
    int32_t calls = 0;
    auto decode = [&](const char *text, int32_t &value) {
        ++calls;
        if (calls == 9)
            {
            value = 19;
            return (heap.deny());
        }
        return (default_string_deserializer(text, value));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_json(group, "count", "item_", out, decode));
    FT_ASSERT_EQ(9, calls);
    FT_ASSERT(heap.control.denied_size >= 9U * sizeof(int32_t));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    json_free_groups(group);
    return (1);
}

// CSZ-Y06
FT_TEST(test_template_csz_y06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT(out.empty());
    yaml_free(tree);
    return (1);
}

// CSZ-Y07
FT_TEST(test_template_csz_y07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    tree->set_type(YAML_SCALAR);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y08
FT_TEST(test_template_csz_y08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    tree->set_type(YAML_MAP);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y09
FT_TEST(test_template_csz_y09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    auto &list = const_cast<ft_vector<yaml_value *> &>(tree->get_list());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, list.push_back(ft_nullptr));
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y10
FT_TEST(test_template_csz_y10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    tree->get_list()[1]->set_type(YAML_MAP);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y11
FT_TEST(test_template_csz_y11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    int32_t calls = 0;
    auto decode = [&](const char *text, int32_t &value) {
        ++calls;
        if (calls == 2)
            return (int32_t{FT_ERR_INTERNAL});
        return (default_string_deserializer(text, value));
    };
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out, decode));
    FT_ASSERT_EQ(2, calls);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y12
FT_TEST(test_template_csz_y12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(13));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(14));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(15));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(16));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(18));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(19));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT(heap.control.denied_size >= 9U * sizeof(int32_t));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y15
FT_TEST(test_template_csz_y15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(12));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    ft_string invalid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid.initialize("invalid"));
    tree->get_list()[1]->set_scalar(invalid);
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_vector_deserialize_yaml(*tree, out));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(92, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y16
FT_TEST(test_template_csz_y16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_vector<int32_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(92));
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT(tree);
    auto decode = [](const char *text, int32_t &value) {
        const auto status = default_string_deserializer(text, value);
        if (status == FT_ERR_SUCCESS)
            value += 5;
        return (status);
    };
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_deserialize_yaml(*tree, out, decode));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(16, out[0]);
    yaml_free(tree);
    return (1);
}

// CSZ-Y13
FT_TEST(test_template_csz_y13)
{
    ft_vector<int32_t> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(11));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    ft_vector<ft_string> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_deserialize_yaml(*tree, out));
    yaml_free(tree);
    FT_ASSERT_EQ(1U, out.size());
    FT_ASSERT_EQ(0, ft_strcmp("11", out[0].c_str()));
    return (1);
}

// CSZ-Y14
FT_TEST(test_template_csz_y14)
{
    ft_vector<ft_string> values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.initialize());
    ft_string item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.push_back(item));
    yaml_value *tree = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_vector_serialize_yaml(values, tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, values.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.destroy());
    FT_ASSERT(tree && tree->get_list().size() == 1U);
    auto *first = tree->get_list()[0];
    FT_ASSERT(first && first->get_type() == YAML_SCALAR);
    FT_ASSERT_EQ(0, ft_strcmp("original", first->get_scalar().c_str()));
    yaml_free(tree);
    return (1);
}
