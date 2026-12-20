#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/HTML/html_document.hpp"

FT_TEST(test_html_document_hl_01_create_node)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_node("p", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_02_create_node)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_node("p", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_03_create_attr)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_04_create_attr)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_05_add_attr)
{
    html_document owner;
    html_node node = {};
    html_attr attribute = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_attr(&node, &attribute);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_06_add_attr)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    html_node node = {};
    html_attr attribute = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_attr(&node, &attribute);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_07_remove_attr)
{
    html_document owner;
    html_node node = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_attr(&node, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_08_remove_attr)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    html_node node = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_attr(&node, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_09_add_child)
{
    html_document owner;
    html_node node = {};
    html_node child = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_child(&node, &child);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_10_add_child)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    html_node node = {};
    html_node child = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_child(&node, &child);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_11_append_node)
{
    html_document owner;
    html_node node = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_node(&node);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_12_append_node)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    html_node node = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_node(&node);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_13_write_to_file)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.html");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_14_write_to_file)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.html");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_15_write_to_string)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_16_write_to_string)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_17_remove_nodes_by_tag)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_18_remove_nodes_by_tag)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_19_remove_nodes_by_attr)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_20_remove_nodes_by_attr)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_21_remove_nodes_by_text)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_text("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_22_remove_nodes_by_text)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_nodes_by_text("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_23_find_by_tag)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_24_find_by_tag)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_25_find_by_attr)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_26_find_by_attr)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_attr("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_27_find_by_text)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_text("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_28_find_by_text)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_text("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_29_find_by_selector)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_selector("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_30_find_by_selector)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_by_selector("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_31_count_nodes_by_tag)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.count_nodes_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_32_count_nodes_by_tag)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.count_nodes_by_tag("p");
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_33_clear)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_34_clear)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_html_02_get_error)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_html_03_get_error_str)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_36_duplicate_initialize)
{
    html_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_37_uninitialised_source)
{
    html_document owner;
    html_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_41_uninitialised_self)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_42_uninitialised_source)
{
    html_document owner;
    html_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_46_uninitialised_self)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_47_uninitialised_source)
{
    html_document owner;
    html_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_52_uninitialised_self)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_59_enable_thread_safety)
{
    html_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_67_safety_query)
{
    html_document owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_html_document_hl_60_enable_thread_safety)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_html_document_hl_68_safety_query)
{
    html_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}
