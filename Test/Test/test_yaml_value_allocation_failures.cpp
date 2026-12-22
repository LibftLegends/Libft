#include "test_yaml_failure_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t check_yaml_copy_denial(const char *text, ft_size_t call,
    ft_size_t size, yaml_type type)
{
    ft_string input;
    ft_string original;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(text));
    const std::unique_ptr<yaml_value> source(yaml_read_from_string(input));
    FT_ASSERT(source && source->get_type() == type);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(source.get(), original));
    FT_ASSERT_EQ(1, check_yaml_denial(call, size, [&]()
    {
        yaml_value target;
        const int32_t status = target.initialize(*source);

        return (status == FT_ERR_NO_MEMORY
            && target._initialised_state == FT_CLASS_STATE_DESTROYED);
    }));
    ft_string after;
    yaml_value retry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(source.get(), after));
    FT_ASSERT_EQ(0, std::strcmp(original.c_str(), after.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry.initialize(*source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, yaml_write_to_string(&retry, after));
    FT_ASSERT_EQ(0, std::strcmp(original.c_str(), after.c_str()));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_list_reserve)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("- a\n- b\n- c\n- d\n- e\n- f\n- g\n- h\n- i\n",
        1, 9 * sizeof(yaml_value *), YAML_LIST));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_later_child)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("- one\n- second\n",
        3, sizeof(yaml_value), YAML_LIST));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_later_scalar)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("- one\n- second\n",
        4, 13, YAML_LIST));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_ordered_key)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("name: Ada\n",
        1, 9, YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_entry_key)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("name: Ada\n",
        2, 9, YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_entry_child)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("name: Ada\n",
        3, sizeof(yaml_value), YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_entry_value)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("name: Ada\n",
        4, 7, YAML_MAP));
    return (1);
}

FT_TEST(test_yaml_value_copy_denial_entry_storage)
{
    FT_ASSERT_EQ(1, check_yaml_copy_denial("name: Ada\n",
        5, sizeof(Pair<ft_string, yaml_value *>), YAML_MAP));
    return (1);
}

static int32_t check_yaml_insertion_denial(ft_bool map, ft_size_t initial,
    ft_size_t call, ft_size_t size)
{
    yaml_value root;
    ft_string key;
    std::unique_ptr<yaml_value> detached(new (std::nothrow) yaml_value());

    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->assign_scalar("mine", 4));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("name"));
    ft_size_t index = 0;
    while (index < initial)
    {
        std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

        FT_ASSERT(item.get() != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
        if (map)
        {
            ft_string previous;
            const char name[] = {static_cast<char>('a' + index), '\0'};

            FT_ASSERT_EQ(FT_ERR_SUCCESS, previous.initialize(name));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_map_item(previous, item.get()));
        }
        else
            FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_list_item(item.get()));
        (void)item.release();
        ++index;
    }
    const yaml_type before = root.get_type();
    FT_ASSERT_EQ(1, check_yaml_denial(call, size, [&]()
    {
        int32_t status;

        if (map)
            status = root.try_add_map_item(key, detached.get());
        else
            status = root.try_add_list_item(detached.get());
        if (status == FT_ERR_SUCCESS)
            (void)detached.release();
        return (status == FT_ERR_NO_MEMORY);
    }));
    FT_ASSERT_EQ(before, root.get_type());
    FT_ASSERT_EQ(0, std::strcmp("mine", detached->get_scalar().c_str()));
    if (map)
    {
        FT_ASSERT_EQ(initial, root.get_map_keys().size());
        FT_ASSERT_EQ(initial, root.get_map().size());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_map_item(key, detached.get()));
        yaml_value *inserted = detached.release();
        FT_ASSERT(root.get_map().at(key) == inserted);
        FT_ASSERT_EQ(initial + 1, root.get_map_keys().size());
    }
    else
    {
        FT_ASSERT_EQ(initial, root.get_list().size());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, root.try_add_list_item(detached.get()));
        yaml_value *inserted = detached.release();
        FT_ASSERT(root.get_list()[initial] == inserted);
    }
    return (1);
}

FT_TEST(test_yaml_value_insertion_denial_list_growth)
{
    FT_ASSERT_EQ(1, check_yaml_insertion_denial(
        FT_FALSE, 8, 1, 16 * sizeof(yaml_value *)));
    return (1);
}

FT_TEST(test_yaml_value_insertion_denial_temporary_key)
{
    FT_ASSERT_EQ(1, check_yaml_insertion_denial(
        FT_TRUE, 0, 1, 9));
    return (1);
}

FT_TEST(test_yaml_value_insertion_denial_order_growth)
{
    FT_ASSERT_EQ(1, check_yaml_insertion_denial(
        FT_TRUE, 8, 2, 16 * sizeof(ft_string)));
    return (1);
}

FT_TEST(test_yaml_value_insertion_denial_ordered_key)
{
    FT_ASSERT_EQ(1, check_yaml_insertion_denial(
        FT_TRUE, 0, 2, 9));
    return (1);
}

FT_TEST(test_yaml_value_insertion_denial_map_storage)
{
    FT_ASSERT_EQ(1, check_yaml_insertion_denial(
        FT_TRUE, 0, 3, sizeof(Pair<ft_string, yaml_value *>)));
    return (1);
}

FT_TEST(test_yaml_value_assign_null_empty)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("old", 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar(ft_nullptr, 0));
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), ""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("new", 3));
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "new"));
    return (1);
}

FT_TEST(test_yaml_value_assign_null_positive)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("old", 3));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.assign_scalar(ft_nullptr, 2));
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("new", 3));
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "new"));
    return (1);
}
#endif
