#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/XML/xml_document.hpp"
#include "../../Modules/Parser/document_backend.hpp"

FT_TEST(test_xml_document_xmlg_001_load_from_string)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_string("<x/>");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_002_load_from_string)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_string("<x/>");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_003_load_from_file)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_file("build_logs/guard.xml");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_004_load_from_file)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_file("build_logs/guard.xml");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_005_load_from_backend)
{
    xml_document owner;
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<x/>", 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_backend(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_006_load_from_backend)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<x/>", 4);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.load_from_backend(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_007_write_to_string)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_008_write_to_string)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_009_write_to_string)
{
    xml_document owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string(output);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_010_write_to_string)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_string(output);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_011_write_to_file)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.xml");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_012_write_to_file)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_file("build_logs/guard.xml");
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_013_write_to_backend)
{
    xml_document owner;
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_to_backend(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_014_write_to_backend)
{
    xml_document owner;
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

FT_TEST(test_xml_document_xmlg_015_get_root)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_root();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_016_get_root)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_root();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_017_set_manual_error)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_manual_error(FT_ERR_INVALID_ARGUMENT);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_018_set_manual_error)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_manual_error(FT_ERR_INVALID_ARGUMENT);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_019_enable_thread_safety)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_020_enable_thread_safety)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_021_disable_thread_safety)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_022_disable_thread_safety)
{
    xml_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_023_get_error)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmlg_025_get_error_str)
{
    xml_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmll_03_duplicate_initialize)
{
    xml_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmll_14_copy_source)
{
    xml_document owner;
    xml_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_xml_document_xmll_27_move)
{
    xml_document owner;
    xml_document source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
