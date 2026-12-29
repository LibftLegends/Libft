#include "test_parser_backend_fixture.hpp"

#if NETWORKING_HAS_OPENSSL
using parser_fixture::request;

// PHG-01U
FT_TEST(test_parser_http_document_source_configure_fresh)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::configure", [&]()
    {
        owner.configure("example.test", "/probe", FT_TRUE, "443");
        return ;
    }));
}

// PHG-01D
FT_TEST(test_parser_http_document_source_configure_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::configure", [&]()
    {
        owner.configure("example.test", "/probe", FT_TRUE, "443");
        return ;
    }));
}

// PHG-02U
FT_TEST(test_parser_http_document_source_get_host_fresh)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::get_host", [&]()
    {
        (void)owner.get_host();
        return ;
    }));
}

// PHG-02D
FT_TEST(test_parser_http_document_source_get_host_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::get_host", [&]()
    {
        (void)owner.get_host();
        return ;
    }));
}

// PHG-03U
FT_TEST(test_parser_http_document_source_get_path_fresh)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PHG-03D
FT_TEST(test_parser_http_document_source_get_path_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PHG-04U
FT_TEST(test_parser_http_document_source_get_port_fresh)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::get_port", [&]()
    {
        (void)owner.get_port();
        return ;
    }));
}

// PHG-04D
FT_TEST(test_parser_http_document_source_get_port_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::get_port", [&]()
    {
        (void)owner.get_port();
        return ;
    }));
}

// PHG-05U
FT_TEST(test_parser_http_document_source_is_ssl_enabled_fresh)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::is_ssl_enabled", [&]()
    {
        (void)owner.is_ssl_enabled();
        return ;
    }));
}

// PHG-05D
FT_TEST(test_parser_http_document_source_is_ssl_enabled_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::is_ssl_enabled", [&]()
    {
        (void)owner.is_ssl_enabled();
        return ;
    }));
}

// PHG-06U
FT_TEST(test_parser_http_document_source_read_all_fresh)
{
    probe_ft_http_document_source owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PHG-06D
FT_TEST(test_parser_http_document_source_read_all_destroyed)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_source::read_all", [&]()
    {
        (void)owner.read_all(output);
        return ;
    }));
}

// PHG-07U
FT_TEST(test_parser_http_document_sink_configure_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::configure", [&]()
    {
        owner.configure("example.test", "/probe", FT_TRUE, "443");
        return ;
    }));
}

// PHG-07D
FT_TEST(test_parser_http_document_sink_configure_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::configure", [&]()
    {
        owner.configure("example.test", "/probe", FT_TRUE, "443");
        return ;
    }));
}

// PHG-08U
FT_TEST(test_parser_http_document_sink_get_host_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::get_host", [&]()
    {
        (void)owner.get_host();
        return ;
    }));
}

// PHG-08D
FT_TEST(test_parser_http_document_sink_get_host_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::get_host", [&]()
    {
        (void)owner.get_host();
        return ;
    }));
}

// PHG-09U
FT_TEST(test_parser_http_document_sink_get_path_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PHG-09D
FT_TEST(test_parser_http_document_sink_get_path_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::get_path", [&]()
    {
        (void)owner.get_path();
        return ;
    }));
}

// PHG-10U
FT_TEST(test_parser_http_document_sink_get_port_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::get_port", [&]()
    {
        (void)owner.get_port();
        return ;
    }));
}

// PHG-10D
FT_TEST(test_parser_http_document_sink_get_port_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::get_port", [&]()
    {
        (void)owner.get_port();
        return ;
    }));
}

// PHG-11U
FT_TEST(test_parser_http_document_sink_is_ssl_enabled_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::is_ssl_enabled", [&]()
    {
        (void)owner.is_ssl_enabled();
        return ;
    }));
}

// PHG-11D
FT_TEST(test_parser_http_document_sink_is_ssl_enabled_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::is_ssl_enabled", [&]()
    {
        (void)owner.is_ssl_enabled();
        return ;
    }));
}

// PHG-12U
FT_TEST(test_parser_http_document_sink_write_all_fresh)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_http_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PHG-12D
FT_TEST(test_parser_http_document_sink_write_all_destroyed)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_DESTROYED, "ft_http_document_sink::write_all", [&]()
    {
        (void)owner.write_all("ok", 2U);
        return ;
    }));
}

// PHG-13
FT_TEST(test_parser_http_source_duplicate)
{
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_http_document_source::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PHG-14
FT_TEST(test_parser_http_sink_duplicate)
{
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (parser_guard(FT_CLASS_STATE_INITIALISED, "ft_http_document_sink::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "called while object is already initialised"));
}

// PHO-01
FT_TEST(test_parser_http_source_configure_host)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(heap.control,
        TEST_CMA_FAILURE_ALLOCATE, attempts + 1U));
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(25U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-02
FT_TEST(test_parser_http_source_configure_port)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(heap.control,
        TEST_CMA_FAILURE_ALLOCATE, attempts + 3U));
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_EQ(attempts + 3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(9U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-03
FT_TEST(test_parser_http_sink_configure_host)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(heap.control,
        TEST_CMA_FAILURE_ALLOCATE, attempts + 1U));
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(25U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-04
FT_TEST(test_parser_http_sink_configure_port)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(heap.control,
        TEST_CMA_FAILURE_ALLOCATE, attempts + 3U));
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_EQ(attempts + 3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(9U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-05
FT_TEST(test_parser_http_source_configure_lock)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.reallocation_attempts;
    const auto allocations = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.configure("updated.test", "/next", FT_FALSE, "8080");
    }
    FT_ASSERT_EQ(allocations, heap.control.allocation_attempts);
    FT_ASSERT_EQ(attempts, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-06
FT_TEST(test_parser_http_sink_configure_lock)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    const auto live = heap.control.allocation_slots;
    const auto attempts = heap.control.reallocation_attempts;
    const auto allocations = heap.control.allocation_attempts;
    {
        parser_lock_error fault;
        owner.configure("updated.test", "/next", FT_FALSE, "8080");
    }
    FT_ASSERT_EQ(allocations, heap.control.allocation_attempts);
    FT_ASSERT_EQ(attempts, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("example.test", owner.get_host());
    FT_ASSERT_STR_EQ("/probe", owner.get_path());
    FT_ASSERT_STR_EQ("443", owner.get_port());
    FT_ASSERT(owner.is_ssl_enabled());
    owner.configure("updated.test", "/next", FT_FALSE, "8080");
    FT_ASSERT_STR_EQ("updated.test", owner.get_host());
    FT_ASSERT_STR_EQ("/next", owner.get_path());
    FT_ASSERT_STR_EQ("8080", owner.get_port());
    FT_ASSERT(!owner.is_ssl_enabled());
    return (1);
}

// PHO-07
FT_TEST(test_parser_http_source_io_lock)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    int32_t status;
    {
        parser_lock_error fault;
        status = owner.read_all(output);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, request.calls);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PHO-08
FT_TEST(test_parser_http_sink_io_lock)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    int32_t status;
    {
        parser_lock_error fault;
        status = owner.write_all("abc", 3U);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, request.calls);
    return (1);
}

// PHO-13
FT_TEST(test_parser_http_source_empty_path)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "", FT_TRUE, "443");
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.read_all(output));
    FT_ASSERT_EQ(0, request.calls);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PHO-14
FT_TEST(test_parser_http_sink_empty_path)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "", FT_TRUE, "443");
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.write_all("abc", 3U));
    FT_ASSERT_EQ(0, request.calls);
    return (1);
}

// PHO-09
FT_TEST(test_parser_http_snapshot_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    std::string path(257U - sizeof("example.test") - sizeof("443") - 1U, 'x');
    path[0] = '/';
    owner.configure("example.test", path.c_str(), FT_TRUE, "443");
    request.path = path.c_str();
    request.control = &heap.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.read_all(output));
    FT_ASSERT_EQ(257U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, request.calls);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PHO-10
FT_TEST(test_parser_http_snapshot_256)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    std::string path(256U - sizeof("example.test") - sizeof("443") - 1U, 'x');
    path[0] = '/';
    owner.configure("example.test", path.c_str(), FT_TRUE, "443");
    request.path = path.c_str();
    request.control = &heap.control;
    ft_string ready;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ready.initialize("done"));
    request.prepared = &ready;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_EQ(1, request.calls);
    FT_ASSERT(request.matched);
    FT_ASSERT_EQ(attempts + 0U, request.attempts);
    FT_ASSERT_EQ(0U, request.storage);
    FT_ASSERT_STR_EQ("done", output.c_str());
    return (1);
}

// PHO-11
FT_TEST(test_parser_http_snapshot_257)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    std::string path(257U - sizeof("example.test") - sizeof("443") - 1U, 'x');
    path[0] = '/';
    owner.configure("example.test", path.c_str(), FT_TRUE, "443");
    request.path = path.c_str();
    request.control = &heap.control;
    ft_string ready;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ready.initialize("done"));
    request.prepared = &ready;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_EQ(1, request.calls);
    FT_ASSERT(request.matched);
    FT_ASSERT_EQ(attempts + 1U, request.attempts);
    FT_ASSERT_EQ(257U, request.storage);
    FT_ASSERT_STR_EQ("done", output.c_str());
    return (1);
}

// PHO-12
FT_TEST(test_parser_http_post_error)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    request.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.write_all("a\0b", 3U));
    FT_ASSERT_EQ(1, request.calls);
    FT_ASSERT(request.matched);
    return (1);
}

FT_TEST(test_parser_http_get_partial_failure_empty_retry)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    request.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT(output.empty());
    FT_ASSERT_EQ(1, request.calls);
    request.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_STR_EQ("done", output.c_str());
    FT_ASSERT_EQ(2, request.calls);
    return (1);
}

FT_TEST(test_parser_http_get_partial_failure_keeps_binary_output)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.assign("a\0b", 3U));
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    request.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), "a\0b", 3U));
    FT_ASSERT_EQ(1, request.calls);
    return (1);
}

FT_TEST(test_parser_http_get_retry_preserves_output_mutex)
{
    parser_fixture::scoped_request scope;
    probe_ft_http_document_source owner;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    owner.configure("example.test", "/probe", FT_TRUE, "443");
    request.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT(output.empty() && output.is_thread_safe());
    request.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_STR_EQ("done", output.c_str());
    FT_ASSERT(output.is_thread_safe());
    FT_ASSERT_EQ(2, request.calls);
    return (1);
}
#endif
