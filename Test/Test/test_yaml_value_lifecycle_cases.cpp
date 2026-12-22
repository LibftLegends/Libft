#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/YAML/yaml.hpp"

FT_TEST(test_yaml_value_yamlg_001_set_type)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_type(YAML_LIST);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_002_set_type)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_type(YAML_LIST);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_003_get_type)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_type();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_004_get_type)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_type();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_005_set_scalar)
{
    yaml_value owner;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_scalar(key);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_006_set_scalar)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_scalar(key);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_007_assign_scalar)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign_scalar("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_008_assign_scalar)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign_scalar("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_009_get_scalar)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scalar();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_010_get_scalar)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_scalar();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_011_add_list_item)
{
    yaml_value owner;
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_list_item(&item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_012_add_list_item)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_list_item(&item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_013_try_add_list_item)
{
    yaml_value owner;
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.try_add_list_item(&item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_014_try_add_list_item)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.try_add_list_item(&item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_015_get_list)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_list();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_016_get_list)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_list();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_017_add_map_item)
{
    yaml_value owner;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_map_item(key, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_018_add_map_item)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_map_item(key, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_019_try_add_map_item)
{
    yaml_value owner;
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.try_add_map_item(key, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_020_try_add_map_item)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    yaml_value item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.try_add_map_item(key, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_021_get_map)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_map();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_022_get_map)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_map();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_023_get_map_keys)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_map_keys();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_024_get_map_keys)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_map_keys();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_025_enable_thread_safety)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_026_enable_thread_safety)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_027_disable_thread_safety)
{
    yaml_value owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamlg_028_disable_thread_safety)
{
    yaml_value owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamll_03_duplicate_initialize)
{
    yaml_value owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamll_14_copy_source)
{
    yaml_value owner;
    yaml_value source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_yamll_21_rvalue_source)
{
    yaml_value owner;
    yaml_value source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}
