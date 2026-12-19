#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "test_cma_failure_injection.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

#ifdef LIBFT_TEST_BUILD

static const char WRITER_INPUT[] = "<root>long enough text to grow this output string</root>";

FT_TEST(test_xml_writer_final_raw_allocation_denied)
{
    xml_document document;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string(WRITER_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, 2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    g_cma_malloc_failure_for_test = {};
    char *result = document.write_to_string();
    const int32_t error = document.get_error();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_bool missing = result == ft_nullptr;
    cma_free(result);
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_TRUE, missing);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
    FT_ASSERT_EQ(sizeof(WRITER_INPUT) + 1, failure.size);
    FT_ASSERT_EQ(2U, controller.allocation_attempts);
    FT_ASSERT_EQ(2U, controller.reallocation_attempts);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_xml_writer_output_growth_preserves_previous)
{
    xml_document document;
    test_cma_failure_controller controller;
    ft_string output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string(WRITER_INPUT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    // The staging string grows twice. The third growth belongs to the caller.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_REALLOCATE, 3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t initialized = output.initialize("old");
    const int32_t status = document.write_to_string(output);
    const int32_t diagnostic = document.get_error();
    const ft_bool retained = output.size() == 3 && std::strcmp(output.c_str(), "old") == 0;
    const int32_t destroyed = output.destroy();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialized);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destroyed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(status, diagnostic);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(3U, controller.reallocation_attempts);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_xml_node_repeated_prepare)
{
    xml_node node;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_prepare_thread_safety(&node));
    const pt_recursive_mutex *previous = node.mutex;
    FT_ASSERT(previous != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_prepare_thread_safety(&node));
    FT_ASSERT(node.mutex == previous);
    xml_node_teardown_thread_safety(&node);
    return (1);
}

FT_TEST(test_xml_node_repeated_teardown)
{
    xml_node node;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_prepare_thread_safety(&node));
    xml_node_teardown_thread_safety(&node);
    FT_ASSERT(node.mutex == ft_nullptr);
    xml_node_teardown_thread_safety(&node);
    FT_ASSERT(node.mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_xml_node_unlocked_without_mutex)
{
    xml_node node;
    ft_bool acquired = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_lock(&node, &acquired));
    xml_node_unlock(&node, acquired);
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT(node.mutex == ft_nullptr);
    return (1);
}
#endif
