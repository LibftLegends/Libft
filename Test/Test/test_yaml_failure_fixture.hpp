#ifndef TEST_YAML_FAILURE_FIXTURE_HPP
# define TEST_YAML_FAILURE_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "test_cma_failure_injection.hpp"

// Prepare caller-owned input before installing the backend. Destroy all
// objects allocated during the operation before returning from the lambda.
template <typename Operation>
static int32_t check_yaml_denial(ft_size_t call, ft_size_t request,
    Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        controller, TEST_CMA_FAILURE_ALLOCATE, call));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const ft_bool passed = operation();
    const ft_size_t denied = controller.denied_size;
    const ft_size_t attempts = controller.allocation_attempts;
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(request, denied);
    FT_ASSERT_EQ(call, attempts);
    FT_ASSERT_EQ(FT_TRUE, passed);
    return (1);
}
#endif
