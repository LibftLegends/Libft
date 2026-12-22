#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/XML/xml_dom_bridge.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename Operation>
static int32_t check_xml_lock_failure(const pt_recursive_mutex *target,
    Operation operation, ft_bool allocates)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = target;
    const int32_t status = operation();
    pt_recursive_mutex_fail_lock_for_test = previous;
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    if (allocates)
        FT_ASSERT(attempts > 0);
    return (1);
}

FT_TEST(test_xml_node_lock_failure_and_retry)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    ft_bool acquired = FT_TRUE;
    FT_ASSERT_EQ(1, check_xml_lock_failure(root->mutex, [&]() -> int32_t
    {
        return (xml_node_lock(root, &acquired));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_lock(root, &acquired));
    xml_node_unlock(root, acquired);
    FT_ASSERT_EQ(FT_TRUE, acquired);
    return (1);
}

FT_TEST(test_xml_load_string_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.load_from_string("<new/>"));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<new/>"));
    FT_ASSERT_EQ(0, std::strcmp(document.get_root()->name, "new"));
    return (1);
}

FT_TEST(test_xml_load_file_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_lock_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "<new/>", 6));
    const int32_t checked = check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.load_from_file(path));
    }, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(1, checked);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    return (1);
}

FT_TEST(test_xml_load_backend_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    ft_memory_document_source source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("<new/>", 6);
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.load_from_backend(source));
    }, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_backend(source));
    return (1);
}

FT_TEST(test_xml_writer_raw_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    char *output = ft_nullptr;
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        output = document.write_to_string();
        return (document.get_error());
    }, FT_FALSE));
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    return (1);
}

FT_TEST(test_xml_writer_string_node_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(1, check_xml_lock_failure(root->mutex, [&]() -> int32_t
    {
        return (document.write_to_string(output));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    return (1);
}

FT_TEST(test_xml_writer_string_document_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.write_to_string(output));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.write_to_string(output));
    return (1);
}

FT_TEST(test_xml_writer_file_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    char path[512];
    const int32_t descriptor = test_create_temp_file_from_template(
        path, sizeof(path), "xml_lock_XXXXXX");
    FT_ASSERT(descriptor >= 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_close_descriptor(descriptor));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, "<new/>", 6));
    ft_string bytes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bytes.initialize());
    const int32_t checked = check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.write_to_file(path));
    }, FT_FALSE);
    const int32_t read_status = file_read_all(path, bytes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(1, checked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_status);
    FT_ASSERT_EQ(0, std::strcmp(bytes.c_str(), "<new/>"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    return (1);
}

FT_TEST(test_xml_writer_backend_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    ft_string output;
    ft_memory_document_sink sink;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
    sink.set_storage(&output);
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (document.write_to_backend(sink));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "previous"));
    return (1);
}

FT_TEST(test_xml_root_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_node *result = root;
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        result = document.get_root();
        return (document.get_error());
    }, FT_FALSE));
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    return (1);
}

FT_TEST(test_xml_copy_node_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    xml_document copy;

    FT_ASSERT_EQ(1, check_xml_lock_failure(root->mutex, [&]() -> int32_t
    {
        return (copy.initialize(document));
    }, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copy._initialised_state);
    FT_ASSERT(!copy._root && !copy._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(document));
    FT_ASSERT(copy.get_root() && copy.get_root() != root);
    return (1);
}

FT_TEST(test_xml_copy_document_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    xml_document copy;

    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        return (copy.initialize(document));
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copy._initialised_state);
    FT_ASSERT(!copy._root && !copy._mutex);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(document));
    FT_ASSERT(copy.get_root() && copy.get_root() != root);
    return (1);
}

FT_TEST(test_xml_import_dom_lock_failure)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<old/>"));
    xml_node *root = document.get_root();
    FT_ASSERT(root && root->mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    ft_dom_document dom;
    xml_document seed;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, dom.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.load_from_string("<replacement/>"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_document_to_dom(seed, dom));
    int32_t bridge_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(1, check_xml_lock_failure(document._mutex, [&]() -> int32_t
    {
        bridge_status = xml_document_from_dom(dom, document);
        return (document.get_error());
    }, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, bridge_status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, document.get_error());
    FT_ASSERT(document.get_root() == root);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_document_from_dom(dom, document));
    return (1);
}
#endif
