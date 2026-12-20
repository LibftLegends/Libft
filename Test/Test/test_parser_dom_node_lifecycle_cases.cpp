#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Parser/dom.hpp"
#include "../../Modules/Template/unique_ptr.hpp"

FT_TEST(test_parser_dom_node_pdn_g01u_enable_thread_safety)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g01d_enable_thread_safety)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g02u_lock)
{
    ft_dom_node owner;
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&lock_acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g02d_lock)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&lock_acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g03u_unlock)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g03d_unlock)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g04u_set_type)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_type(FT_DOM_NODE_NULL);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g04d_set_type)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_type(FT_DOM_NODE_NULL);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g05u_set_name)
{
    ft_dom_node owner;
    ft_string name_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_string.initialize("name"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_name(name_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g05d_set_name)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string name_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_string.initialize("name"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_name(name_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g06u_set_name)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_name("node");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g06d_set_name)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_name("node");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g07u_get_name)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_name();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g07d_get_name)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_name();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g08u_set_value)
{
    ft_dom_node owner;
    ft_string value_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value_string.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value(value_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g08d_set_value)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string value_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value_string.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value(value_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g09u_set_value)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value("value");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g09d_set_value)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value("value");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g10u_get_value)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g10d_get_value)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g11u_add_child)
{
    ft_dom_node owner;
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_child(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g11d_add_child)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_child(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g12u_get_children)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_children();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g12d_get_children)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_children();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g13u_add_attribute)
{
    ft_dom_node owner;
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));
    ft_string value_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value_string.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_attribute(key_string, value_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g13d_add_attribute)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));
    ft_string value_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value_string.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_attribute(key_string, value_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g14u_add_attribute)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_attribute("name", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g14d_add_attribute)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_attribute("name", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g15u_has_attribute)
{
    ft_dom_node owner;
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_attribute(key_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g15d_has_attribute)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_attribute(key_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g16u_get_attribute)
{
    ft_dom_node owner;
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute(key_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g16d_get_attribute)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string key_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key_string.initialize("key"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute(key_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g17u_get_attribute_keys)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute_keys();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g17d_get_attribute_keys)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute_keys();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g18u_get_attribute_values)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute_values();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g18d_get_attribute_values)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_attribute_values();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g19u_find_child)
{
    ft_dom_node owner;
    ft_string name_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_string.initialize("name"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_child(name_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g19d_find_child)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string name_string;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name_string.initialize("name"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_child(name_string);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g20u_find_child)
{
    ft_dom_node owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_child("node", 4);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_g20d_find_child)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_child("node", 4);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l01i_duplicate_initialize)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l02u_destroy)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l02d_destroy)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l03u_disable)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l03d_disable)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l04u_query)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l04d_query)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l05i_enable_twice)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pt_recursive_mutex *original = owner._mutex;
    FT_ASSERT(original != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(original == owner._mutex);
    return (1);
}

FT_TEST(test_parser_dom_node_pdn_l06i_disable_twice)
{
    ft_dom_node owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}
