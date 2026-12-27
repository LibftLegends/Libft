#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Parser/document_backend.hpp"

// PLB-G01
FT_TEST(test_parser_file_document_source_initialize_live)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_file_document_source::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PLB-G02
FT_TEST(test_parser_file_document_source_set_path_fresh)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_source::set_path", [&]()
    {
        owner.set_path("probe.txt");
        return ;
    }));
}

// PLB-G03
FT_TEST(test_parser_file_document_source_set_path_destroyed)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_source::set_path", [&]()
    {
        owner.set_path("probe.txt");
        return ;
    }));
}

// PLB-G04
FT_TEST(test_parser_file_document_source_get_path_fresh)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_source::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PLB-G05
FT_TEST(test_parser_file_document_source_get_path_destroyed)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_source::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PLB-G06
FT_TEST(test_parser_file_document_source_read_all_fresh)
{
    ft_file_document_source owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PLB-G07
FT_TEST(test_parser_file_document_source_read_all_destroyed)
{
    ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PLB-G08
FT_TEST(test_parser_file_document_sink_initialize_live)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_file_document_sink::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PLB-G09
FT_TEST(test_parser_file_document_sink_set_path_fresh)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_sink::set_path", [&]()
    {
        owner.set_path("probe.txt");
        return ;
    }));
}

// PLB-G10
FT_TEST(test_parser_file_document_sink_set_path_destroyed)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_sink::set_path", [&]()
    {
        owner.set_path("probe.txt");
        return ;
    }));
}

// PLB-G11
FT_TEST(test_parser_file_document_sink_get_path_fresh)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_sink::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PLB-G12
FT_TEST(test_parser_file_document_sink_get_path_destroyed)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_sink::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PLB-G13
FT_TEST(test_parser_file_document_sink_write_all_fresh)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_file_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PLB-G14
FT_TEST(test_parser_file_document_sink_write_all_destroyed)
{
    ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_file_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PLB-G15
FT_TEST(test_parser_memory_document_source_set_data_fresh)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_source::set_data", [&]()
    {
        owner.set_data("ok", 2U);
        return ;
    }));
}

// PLB-G16
FT_TEST(test_parser_memory_document_source_set_data_destroyed)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_source::set_data", [&]()
    {
        owner.set_data("ok", 2U);
        return ;
    }));
}

// PLB-G17
FT_TEST(test_parser_memory_document_source_get_data_fresh)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_source::get_data", [&]()
    {
        (void)owner.get_data();
        return ;
    }));
}

// PLB-G18
FT_TEST(test_parser_memory_document_source_get_data_destroyed)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_source::get_data", [&]()
    {
        (void)owner.get_data();
        return ;
    }));
}

// PLB-G19
FT_TEST(test_parser_memory_document_source_get_length_fresh)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_source::get_length", [&]()
    {
        (void)owner.get_length();
        return ;
    }));
}

// PLB-G20
FT_TEST(test_parser_memory_document_source_get_length_destroyed)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_source::get_length", [&]()
    {
        (void)owner.get_length();
        return ;
    }));
}

// PLB-G21
FT_TEST(test_parser_memory_document_source_read_all_fresh)
{
    ft_memory_document_source owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PLB-G22
FT_TEST(test_parser_memory_document_source_read_all_destroyed)
{
    ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PLB-G24
FT_TEST(test_parser_memory_document_sink_set_storage_fresh)
{
    ft_memory_document_sink owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_sink::set_storage", [&]()
    {
        owner.set_storage(&output);
        return ;
    }));
}

// PLB-G25
FT_TEST(test_parser_memory_document_sink_set_storage_destroyed)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_sink::set_storage", [&]()
    {
        owner.set_storage(&output);
        return ;
    }));
}

// PLB-G26
FT_TEST(test_parser_memory_document_sink_get_storage_fresh)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_sink::get_storage", [&]()
    {
        (void)owner.get_storage();
        return ;
    }));
}

// PLB-G27
FT_TEST(test_parser_memory_document_sink_get_storage_destroyed)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_sink::get_storage", [&]()
    {
        (void)owner.get_storage();
        return ;
    }));
}

// PLB-G28
FT_TEST(test_parser_memory_document_sink_write_all_fresh)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_memory_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PLB-G29
FT_TEST(test_parser_memory_document_sink_write_all_destroyed)
{
    ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_memory_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PLB-BASE-01
FT_TEST(test_parser_document_source_initialize_live)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_document_source::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PLB-BASE-02
FT_TEST(test_parser_document_sink_initialize_live)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_document_sink::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PLB-BASE-03
FT_TEST(test_parser_document_source_enable_thread_safety_fresh)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_source::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PLB-BASE-04
FT_TEST(test_parser_document_source_enable_thread_safety_destroyed)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_source::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PLB-BASE-05
FT_TEST(test_parser_document_sink_enable_thread_safety_fresh)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_sink::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PLB-BASE-06
FT_TEST(test_parser_document_sink_enable_thread_safety_destroyed)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_sink::enable_thread_safety", [&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
}

// PLB-BASE-07
FT_TEST(test_parser_document_source_lock_fresh)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_source::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PLB-BASE-08
FT_TEST(test_parser_document_source_lock_destroyed)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_source::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PLB-BASE-09
FT_TEST(test_parser_document_sink_lock_fresh)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_sink::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PLB-BASE-10
FT_TEST(test_parser_document_sink_lock_destroyed)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_sink::lock", [&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
}

// PLB-BASE-11
FT_TEST(test_parser_document_source_unlock_fresh)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_source::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PLB-BASE-12
FT_TEST(test_parser_document_source_unlock_destroyed)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_source::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PLB-BASE-13
FT_TEST(test_parser_document_sink_unlock_fresh)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_document_sink::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PLB-BASE-14
FT_TEST(test_parser_document_sink_unlock_destroyed)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_document_sink::unlock", [&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
}

// PLB-BASE-15
FT_TEST(test_parser_document_source_destroy_fresh)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_source::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PLB-BASE-16
FT_TEST(test_parser_document_source_destroy_destroyed)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_source::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_source::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PLB-BASE-17
FT_TEST(test_parser_document_sink_destroy_fresh)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_sink::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PLB-BASE-18
FT_TEST(test_parser_document_sink_destroy_destroyed)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_sink::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_document_sink::destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PLB-BASE-19
FT_TEST(test_parser_document_source_disable_thread_safety_live)
{
    ft_memory_document_source concrete;
    ft_document_source &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}

// PLB-BASE-20
FT_TEST(test_parser_document_sink_disable_thread_safety_live)
{
    ft_memory_document_sink concrete;
    ft_document_sink &owner = concrete;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    return (1);
}
