#include "test_parser_argument_fixture.hpp"
#include "test_parser_backend_fixture.hpp"

// PAR-ARG-18U
FT_TEST(test_parser_argument_file_output_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_file_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    parser_fixture::private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    source.set_path(file.path);
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_file_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (parser_fixture::io.opens == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("abcdefg", good.c_str());
    return (1);
}

// PAR-ARG-18D
FT_TEST(test_parser_argument_file_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_file_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    parser_fixture::private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    source.set_path(file.path);
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_file_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (parser_fixture::io.opens == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("abcdefg", good.c_str());
    return (1);
}

// PAR-ARG-19U
FT_TEST(test_parser_argument_memory_output_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("abc", 3U);
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_memory_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (source.get_length() == 3U); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("abc", good.c_str());
    return (1);
}

// PAR-ARG-19D
FT_TEST(test_parser_argument_memory_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("abc", 3U);
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_memory_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (source.get_length() == 3U); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("abc", good.c_str());
    return (1);
}

#if NETWORKING_HAS_OPENSSL

// PAR-ARG-20U
FT_TEST(test_parser_argument_http_output_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_http_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    parser_fixture::scoped_request scope;
    source.configure("example.test", "/probe", FT_TRUE, "443");
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_http_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (parser_fixture::request.calls == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("done", good.c_str());
    return (1);
}

// PAR-ARG-20D
FT_TEST(test_parser_argument_http_output_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_http_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    parser_fixture::scoped_request scope;
    source.configure("example.test", "/probe", FT_TRUE, "443");
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_http_document_source::read_all", "ft_string::", [&]()
        {
            (void)source.read_all(invalid);
            return ;
        }, [&]() { return (parser_fixture::request.calls == 0); });
    FT_ASSERT_EQ(1, guarded);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read_all(good));
    FT_ASSERT_STR_EQ("done", good.c_str());
    return (1);
}
#endif

// PAR-ARG-21U
FT_TEST(test_parser_argument_storage_fresh)
{
    ft_string invalid;
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_memory_document_sink::set_storage", "ft_string::", [&]()
        {
            sink.set_storage(&invalid);
            return ;
        }, [&]() { return (sink._storage_pointer == ft_nullptr); });
    FT_ASSERT_EQ(1, guarded);
    sink.set_storage(&good);
    FT_ASSERT(sink.get_storage() == &good);
    return (1);
}

// PAR-ARG-21D
FT_TEST(test_parser_argument_storage_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(1, test_guard_destroy(invalid));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_memory_document_sink::set_storage", "ft_string::", [&]()
        {
            sink.set_storage(&invalid);
            return ;
        }, [&]() { return (sink._storage_pointer == ft_nullptr); });
    FT_ASSERT_EQ(1, guarded);
    sink.set_storage(&good);
    FT_ASSERT(sink.get_storage() == &good);
    return (1);
}

// PAR-ARG-22D
FT_TEST(test_parser_argument_expired_storage_destroyed)
{
    ft_string invalid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid.initialize("live"));
    ft_string good;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, good.initialize("child"));
    probe_ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&invalid);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "ft_memory_document_sink::write_all", "ft_string::assign", [&]()
        {
            (void)sink.write_all("new", 3U);
            return ;
        }, [&]() { return (sink._storage_pointer == &invalid); });
    FT_ASSERT_EQ(1, guarded);
    sink.set_storage(&good);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.write_all("new", 3U));
    FT_ASSERT_STR_EQ("new", good.c_str());
    return (1);
}
