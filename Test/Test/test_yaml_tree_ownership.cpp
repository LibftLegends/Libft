#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "test_cma_failure_injection.hpp"
#include <new>

static ft_size_t count_yaml_children(const test_cma_failure_controller &controller)
{
    ft_size_t index = 0;
    ft_size_t count = 0;

    while (index < controller.allocation_slots)
    {
        if (controller.allocations[index].size == sizeof(yaml_value))
            ++count;
        ++index;
    }
    return (count);
}

static ft_bool insert_yaml_replacement(const test_cma_failure_controller &controller,
    const ft_string &key)
{
    yaml_value root;
    std::unique_ptr<yaml_value> first(new (std::nothrow) yaml_value());
    std::unique_ptr<yaml_value> second(new (std::nothrow) yaml_value());

    if (!first || !second || root.initialize() != FT_ERR_SUCCESS
        || first->initialize() != FT_ERR_SUCCESS || second->initialize() != FT_ERR_SUCCESS
        || root.try_add_map_item(key, first.get()) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    (void)first.release();
    if (count_yaml_children(controller) != 2
        || root.try_add_map_item(key, second.get()) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const yaml_value *inserted = second.release();
    const auto &order = root.get_map_keys();
    return (count_yaml_children(controller) == 1 && root.get_map().size() == 1
        && root.get_map().at(key) == inserted && order.size() == 2
        && order[0] == key && order[1] == key);
}

static int32_t yaml_partial_tree(yaml_value &root, void *data) noexcept
{
    std::unique_ptr<yaml_value> child(new (std::nothrow) yaml_value());

    if (!child || child->initialize() != FT_ERR_SUCCESS
        || child->assign_scalar("temporary", 9) != FT_ERR_SUCCESS
        || root.try_add_list_item(child.get()) != FT_ERR_SUCCESS)
        return (FT_ERR_NO_MEMORY);
    (void)child.release();
    *static_cast<ft_bool *>(data) = FT_TRUE;
    return (FT_ERR_NOT_FOUND);
}

FT_TEST(test_yaml_value_duplicate_releases_previous_child)
{
    ft_string key;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("name"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const ft_bool replaced = insert_yaml_replacement(controller, key);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_TRUE, replaced);
    return (1);
}

FT_TEST(test_yaml_serialize_partial_tree_backend)
{
    ft_string output;
    test_cma_failure_controller controller;
    ft_bool attached = FT_FALSE;
    ft_memory_document_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = yaml_serialize_to_backend(
        yaml_partial_tree, &attached, sink);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_TRUE, attached);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
    FT_ASSERT_EQ(0, std::strcmp("previous", output.c_str()));
    return (1);
}

FT_TEST(test_yaml_serialize_partial_tree_string)
{
    ft_string output;
    test_cma_failure_controller controller;
    ft_bool attached = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = yaml_serialize_to_string(
        yaml_partial_tree, &attached, output);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_TRUE, attached);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
    FT_ASSERT_EQ(0, std::strcmp("previous", output.c_str()));
    return (1);
}

static int32_t sweep_yaml_parser(const char *text, yaml_type expected)
{
    ft_string input;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    yaml_value *control = yaml_read_from_string(input);
    const ft_bool parsed = control && control->get_type() == expected;
    yaml_free(control);
    const ft_size_t count = controller.allocation_attempts;
    const ft_size_t baseline_live = controller.allocation_slots;
    const int32_t baseline_cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, baseline_cleanup);
    FT_ASSERT_EQ(FT_TRUE, parsed);
    FT_ASSERT_EQ(0U, baseline_live);
    FT_ASSERT(count > 0 && count < TEST_CMA_FAILURE_ALLOCATION_CAPACITY);
    ft_size_t call = 1;
    while (call <= count)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
            controller, TEST_CMA_FAILURE_ALLOCATE, call));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
        yaml_value *failed = yaml_read_from_string(input);
        const ft_bool missing = failed == ft_nullptr;
        yaml_free(failed);
        const ft_size_t live = controller.allocation_slots;
        const int32_t cleanup = test_cma_failure_controller_end(controller);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
        FT_ASSERT(controller.denied_size > 0);
        FT_ASSERT_EQ(FT_TRUE, missing);
        FT_ASSERT_EQ(0U, live);
        const std::unique_ptr<yaml_value> retry(yaml_read_from_string(input));
        FT_ASSERT(retry && retry->get_type() == expected);
        ++call;
    }
    return (1);
}

FT_TEST(test_yaml_parser_sweep_nested)
{
    FT_ASSERT_EQ(1, sweep_yaml_parser(
        "outer:\n  - first\n  -\n    a: one\n    b: two\nend: final\n", YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_parser_sweep_duplicates)
{
    FT_ASSERT_EQ(1, sweep_yaml_parser(
        "a: old\nb: other\na: replacement\n", YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_parser_sweep_list_growth)
{
    FT_ASSERT_EQ(1, sweep_yaml_parser(
        "- a\n- b\n- c\n- d\n- e\n- f\n- g\n- h\n- i\n", YAML_LIST));
    return (1);
}

FT_TEST(test_yaml_parser_sweep_map_growth)
{
    FT_ASSERT_EQ(1, sweep_yaml_parser(
        "a: b\nc: d\ne: f\ng: h\ni: j\nk: l\nm: n\no: p\nq: r\n", YAML_MAP));
    return (1);
}
