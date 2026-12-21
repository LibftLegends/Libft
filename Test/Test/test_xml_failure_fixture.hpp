#ifndef TEST_XML_FAILURE_FIXTURE_HPP
# define TEST_XML_FAILURE_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/XML/xml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/CMA/cma_internal.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

// Arm the native failure only after the selected outer mutex allocation.
// An earlier mutex belongs to the node's attribute map.
static thread_local cma_backend_allocate_function xml_original_allocate;
static thread_local ft_size_t xml_native_call;
static thread_local ft_bool xml_native_armed;

static void *xml_allocate_then_arm(ft_size_t size, void *data)
{
    void *result = xml_original_allocate(size, data);
    const auto *controller = static_cast<test_cma_failure_controller *>(data);

    if (result && size == sizeof(pt_recursive_mutex)
        && controller->allocation_attempts == xml_native_call)
    {
        xml_native_armed = FT_TRUE;
        pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    }
    return (result);
}

template <typename Operation>
static int32_t check_xml_allocation(ft_size_t call, ft_size_t size,
    Operation operation, ft_bool native = FT_FALSE)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
            controller, TEST_CMA_FAILURE_ALLOCATE, call));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const auto previous = pt_recursive_mutex_fail_native_allocation_for_test;
    int32_t installed = FT_ERR_SUCCESS;
    if (native)
    {
        cma_backend_hooks hooks = controller.hooks;

        xml_original_allocate = hooks.allocate;
        xml_native_call = call;
        xml_native_armed = FT_FALSE;
        hooks.allocate = xml_allocate_then_arm;
        installed = cma_set_backend(&hooks);
    }
    g_cma_malloc_failure_for_test = {};
    int32_t status = installed;
    if (installed == FT_ERR_SUCCESS)
        status = operation();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const ft_bool consumed = xml_native_armed
        && !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = previous;
    const ft_size_t live = controller.allocation_slots;
    const ft_size_t attempts = controller.allocation_attempts;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, installed);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(attempts >= call);
    if (native)
        FT_ASSERT_EQ(FT_TRUE, consumed);
    else
    {
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure.error);
        FT_ASSERT_EQ(size, failure.size);
    }
    return (1);
}

static int32_t check_xml_parse_allocation(const char *text, ft_size_t call,
    ft_size_t size, ft_bool native = FT_FALSE)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(1, check_xml_allocation(call, size, [&]()
    {
        return (document.load_from_string(text));
    }, native));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, document.get_error());
    FT_ASSERT(document.get_root() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string(text));
    FT_ASSERT(document.get_root() != ft_nullptr);
    return (1);
}
#endif
#endif
