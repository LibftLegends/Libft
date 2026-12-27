#include "test_parser_backend_fixture.hpp"

using parser_fixture::io;
using parser_fixture::private_file;

// PIO-01
FT_TEST(test_parser_io_source_set_path_lock)
{
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_path("old");
    {
        parser_lock_error fault;
        owner.set_path("next");
    }
    FT_ASSERT_STR_EQ("old", owner.get_path());
    owner.set_path("next");
    FT_ASSERT_STR_EQ("next", owner.get_path());
    return (1);
}

// PIO-03
FT_TEST(test_parser_io_source_file_lock)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.read_all(output);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT_EQ(0, io.opens);
    FT_ASSERT(file.contents() == "abcdefg");
    return (1);
}

// PIO-09
FT_TEST(test_parser_io_source_base_lock)
{
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.lock(&acquired);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    owner.unlock(acquired);
    return (1);
}

// PIO-23
FT_TEST(test_parser_io_source_path_allocation)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path("a");
    const char path[] = "new_folder/valid_file.txt";
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    owner.set_path(path);
    FT_ASSERT_EQ(2U * (sizeof(path) - 1U) + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("a", owner.get_path());
    owner.set_path(path);
    FT_ASSERT_STR_EQ(path, owner.get_path());
    return (1);
}

// PIO-02
FT_TEST(test_parser_io_sink_set_path_lock)
{
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_path("old");
    {
        parser_lock_error fault;
        owner.set_path("next");
    }
    FT_ASSERT_STR_EQ("old", owner.get_path());
    owner.set_path("next");
    FT_ASSERT_STR_EQ("next", owner.get_path());
    return (1);
}

// PIO-04
FT_TEST(test_parser_io_sink_file_lock)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_path(file.path);
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.write_all("new", 3U);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, io.opens);
    FT_ASSERT(file.contents() == "abcdefg");
    return (1);
}

// PIO-10
FT_TEST(test_parser_io_sink_base_lock)
{
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_bool acquired = FT_TRUE;
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.lock(&acquired);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(!acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT(acquired);
    owner.unlock(acquired);
    return (1);
}

// PIO-24
FT_TEST(test_parser_io_sink_path_allocation)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path("a");
    const char path[] = "new_folder/valid_file.txt";
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    owner.set_path(path);
    FT_ASSERT_EQ(2U * (sizeof(path) - 1U) + 1U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_STR_EQ("a", owner.get_path());
    owner.set_path(path);
    FT_ASSERT_STR_EQ(path, owner.get_path());
    return (1);
}

// PIO-05
FT_TEST(test_parser_io_set_data_lock)
{
    probe_ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const char initial[] = "data";
    owner.set_data(initial, 4U);
    const char next[] = "new";
    {
        parser_lock_error fault;
        owner.set_data(next, 3U);
    }
    FT_ASSERT(owner.get_data() == initial);
    FT_ASSERT_EQ(4U, owner.get_length());
    return (1);
}

// PIO-06
FT_TEST(test_parser_io_memory_read_lock)
{
    probe_ft_memory_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const char initial[] = "data";
    owner.set_data(initial, 4U);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.read_all(output);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-07
FT_TEST(test_parser_io_set_storage_lock)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    probe_ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_storage(&output);
    ft_string other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize("second"));
    {
        parser_lock_error fault;
        owner.set_storage(&other);
    }
    FT_ASSERT(owner.get_storage() == &output);
    return (1);
}

// PIO-08
FT_TEST(test_parser_io_memory_write_lock)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    probe_ft_memory_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    owner.set_storage(&output);
    int32_t result;
    {
        parser_lock_error fault;
        result = owner.write_all("new", 3U);
    }
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    FT_ASSERT(owner.get_storage() == &output);
    return (1);
}

// PIO-11
FT_TEST(test_parser_io_read_size_fallback)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.bad_size = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(1, io.reads);
    FT_ASSERT_EQ(7U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, io.end_seeks);
    FT_ASSERT_EQ(1, io.rewinds);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_STR_EQ("abcdefg", output.c_str());
    FT_ASSERT(io.start == output.c_str());
    return (1);
}

// PIO-12
FT_TEST(test_parser_io_read_end_seek)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.bad_size = FT_TRUE;
    io.bad_end = FT_TRUE;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(0, io.reads);
    FT_ASSERT_EQ(0U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, io.end_seeks);
    FT_ASSERT_EQ(0, io.rewinds);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-13
FT_TEST(test_parser_io_read_rewind)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.bad_size = FT_TRUE;
    io.bad_rewind = FT_TRUE;
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(0, io.reads);
    FT_ASSERT_EQ(0U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(1, io.end_seeks);
    FT_ASSERT_EQ(1, io.rewinds);
    FT_ASSERT_EQ(attempts, heap.control.allocation_attempts);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-14
FT_TEST(test_parser_io_read_short_chunks)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.chunk = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(3, io.reads);
    FT_ASSERT_EQ(7U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_EQ(4U, io.lengths[1]);
    FT_ASSERT_EQ(1U, io.lengths[2]);
    FT_ASSERT_STR_EQ("abcdefg", output.c_str());
    FT_ASSERT(io.start == output.c_str());
    return (1);
}

// PIO-15
FT_TEST(test_parser_io_read_zero)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.fail_read = 1;
    io.zero = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(1, io.reads);
    FT_ASSERT_EQ(0U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-16
FT_TEST(test_parser_io_read_error)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.fail_read = 1;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(1, io.reads);
    FT_ASSERT_EQ(0U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-17
FT_TEST(test_parser_io_read_partial_zero)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.chunk = 3U;
    io.fail_read = 2;
    io.zero = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(2, io.reads);
    FT_ASSERT_EQ(3U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_EQ(4U, io.lengths[1]);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-18
FT_TEST(test_parser_io_read_partial_error)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.chunk = 3U;
    io.fail_read = 2;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(2, io.reads);
    FT_ASSERT_EQ(3U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_EQ(4U, io.lengths[1]);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-19
FT_TEST(test_parser_io_read_close_error)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.bad_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(1, io.reads);
    FT_ASSERT_EQ(7U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(7U, io.lengths[0]);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-20
FT_TEST(test_parser_io_read_close_after_denial)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    probe_ft_file_document_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prior"));
    const auto live = heap.control.allocation_slots;
    io.bad_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.read_all(output));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.sizes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT_EQ(0, io.reads);
    FT_ASSERT_EQ(0U, io.progress);
    FT_ASSERT(io.offsets_ok);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(8U, heap.control.denied_size);
    FT_ASSERT_STR_EQ("prior", output.c_str());
    return (1);
}

// PIO-21
FT_TEST(test_parser_io_write_close)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    io.bad_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.write_all("new", 3U));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(1, io.writes);
    FT_ASSERT_EQ(1, io.closes);
    FT_ASSERT(file.contents() == "new");
    return (1);
}

// PIO-22
FT_TEST(test_parser_io_write_open)
{
    private_file file;
    FT_ASSERT_EQ(1, file.prepare());
    probe_ft_file_document_sink owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_path(file.path);
    io.bad_open = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.write_all("new", 3U));
    FT_ASSERT_EQ(1, io.opens);
    FT_ASSERT_EQ(0, io.writes);
    FT_ASSERT_EQ(0, io.closes);
    FT_ASSERT(file.contents() == "abcdefg");
    return (1);
}

// PIO-25
FT_TEST(test_parser_io_attribute_rollback)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    parser_tree f;
    FT_ASSERT_EQ(1, f.prepare());
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("replacement"));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.root->add_attribute(key, value));
    FT_ASSERT_EQ(23U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(f.original_pair());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.root->add_attribute(key, value));
    FT_ASSERT_EQ(1U, f.root->get_attribute_keys().size());
    FT_ASSERT_EQ(1U, f.root->get_attribute_values().size());
    FT_ASSERT_STR_EQ("replacement", f.root->get_attribute_values()[0].c_str());
    return (1);
}
