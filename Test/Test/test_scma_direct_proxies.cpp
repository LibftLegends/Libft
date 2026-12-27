#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "test_scma_shared.hpp"

// SCMA-ARG-01U
FT_TEST(test_scma_direct_proxy_u)
{
    scma_handle_accessor<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "scma_handle_accessor::is_initialised",
        "scma_handle_accessor::is_initialised", [&]() { (void)scma_handle_accessor_element_proxy<int32_t>(&owner, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SCMA-ARG-01D
FT_TEST(test_scma_direct_proxy_d)
{
    scma_handle_accessor<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "scma_handle_accessor::is_initialised",
        "scma_handle_accessor::is_initialised", [&]() { (void)scma_handle_accessor_element_proxy<int32_t>(&owner, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SCMA-ARG-02U
FT_TEST(test_scma_direct_const_proxy_u)
{
    scma_handle_accessor<int32_t> owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "scma_handle_accessor::is_initialised",
        "scma_handle_accessor::is_initialised", [&]() { (void)scma_handle_accessor_const_element_proxy<int32_t>(&owner, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// SCMA-ARG-02D
FT_TEST(test_scma_direct_const_proxy_d)
{
    scma_handle_accessor<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "scma_handle_accessor::is_initialised",
        "scma_handle_accessor::is_initialised", [&]() { (void)scma_handle_accessor_const_element_proxy<int32_t>(&owner, 0U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}
