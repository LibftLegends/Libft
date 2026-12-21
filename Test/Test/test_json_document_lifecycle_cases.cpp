#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/JSon/document.hpp"
#include "../../Modules/JSon/json.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"
#include "../../Modules/Parser/document_backend.hpp"

FT_TEST(test_json_document_jdl_10_uninitialised_source)
{
    json_document owner;
    json_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_24_get_error)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_25_get_error_str)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_28_enable_thread_safety)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_29_disable_thread_safety)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_30_enable_thread_safety)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_31_disable_thread_safety)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_36_create_group)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_37_create_item)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", "text");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_38_create_item)
{
    json_document owner;
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("7");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", number);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_39_create_item)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_40_create_item)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", FT_TRUE);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_41_add_item)
{
    json_document owner;
    json_group group = {};
    json_item item = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_item(&group, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_42_append_group)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_group(&group);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_43_write_to_file)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_44_write_to_backend)
{
    json_document owner;
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_backend(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_45_write_to_string)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_46_read_from_file)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_47_read_from_file_streaming)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_file_streaming("build_logs/guard.json", 64);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_48_read_from_backend)
{
    json_document owner;
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("{}", 2);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_backend(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_49_read_from_string)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_string("{}");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_50_find_group)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_51_find_item)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_item(&group, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_52_find_item_by_pointer)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_item_by_pointer("/key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_53_get_value_by_pointer)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value_by_pointer("/key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_54_remove_group)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_55_remove_item)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item(&group, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_56a_update_item)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_56b_update_item)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_56c_update_item)
{
    json_document owner;
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", FT_TRUE);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_56d_update_item)
{
    json_document owner;
    json_group group = {};
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("7");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", number);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_57_clear)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_58_get_groups)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_groups();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_59_set_manual_error)
{
    json_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_manual_error(FT_ERR_INVALID_ARGUMENT);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_60_create_group)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_61_create_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", "text");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_62_create_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("7");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", number);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_63_create_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_64_create_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.create_item("key", FT_TRUE);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_65_add_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};
    json_item item = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_item(&group, &item);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_66_append_group)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_group(&group);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_67_write_to_file)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_68_write_to_backend)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_backend(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_69_write_to_string)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_70_read_from_file)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_71_read_from_file_streaming)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_file_streaming("build_logs/guard.json", 64);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_72_read_from_backend)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("{}", 2);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_backend(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_73_read_from_string)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_from_string("{}");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_74_find_group)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_75_find_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_item(&group, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_76_find_item_by_pointer)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_item_by_pointer("/key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_77_get_value_by_pointer)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value_by_pointer("/key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_78_remove_group)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_group("group");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_79_remove_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item(&group, "key");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_80a_update_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_80b_update_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_80c_update_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", FT_TRUE);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_80d_update_item)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    json_group group = {};
    ft_big_number number;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, number.initialize());
    number.assign("7");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.update_item(&group, "key", number);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_81_clear)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_82_get_groups)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_groups();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_83_set_manual_error)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_manual_error(FT_ERR_INVALID_ARGUMENT);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_84_duplicate_initialize)
{
    json_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_85_safety_query)
{
    json_document owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_json_document_jdl_86_safety_query)
{
    json_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_json_document_jdl_89_uninitialised_source)
{
    json_document owner;
    json_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_json_document_jdl_91_uninitialised_source)
{
    json_document owner;
    json_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}
