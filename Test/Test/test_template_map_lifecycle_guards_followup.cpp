#include "../test_internal.hpp"
#include "../../Modules/Template/map.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static ft_map<int32_t, int32_t> *g_map_lifecycle_guard_target = ft_nullptr;

static void map_lifecycle_guard_initialize_twice(void)
{
    (void)g_map_lifecycle_guard_target->initialize();
    return ;
}

static void map_lifecycle_guard_insert_lvalue(void)
{
    const int32_t key = 1;
    const int32_t value = 2;

    g_map_lifecycle_guard_target->insert(key, value);
    return ;
}

static void map_lifecycle_guard_insert_rvalue(void)
{
    const int32_t key = 1;

    g_map_lifecycle_guard_target->insert(key, 2);
    return ;
}

static void map_lifecycle_guard_find_mutable(void)
{
    (void)g_map_lifecycle_guard_target->find(1);
    return ;
}

static void map_lifecycle_guard_find_const(void)
{
    const ft_map<int32_t, int32_t> *map_value = g_map_lifecycle_guard_target;

    (void)map_value->find(1);
    return ;
}

static void map_lifecycle_guard_empty(void)
{
    (void)g_map_lifecycle_guard_target->empty();
    return ;
}

static void map_lifecycle_guard_size(void)
{
    (void)g_map_lifecycle_guard_target->size();
    return ;
}

static void map_lifecycle_guard_capacity(void)
{
    (void)g_map_lifecycle_guard_target->capacity();
    return ;
}

static void map_lifecycle_guard_end_mutable(void)
{
    (void)g_map_lifecycle_guard_target->end();
    return ;
}

static void map_lifecycle_guard_end_const(void)
{
    const ft_map<int32_t, int32_t> *map_value = g_map_lifecycle_guard_target;

    (void)map_value->end();
    return ;
}

static void map_lifecycle_guard_at_mutable(void)
{
    (void)g_map_lifecycle_guard_target->at(1);
    return ;
}

static void map_lifecycle_guard_at_const(void)
{
    const ft_map<int32_t, int32_t> *map_value = g_map_lifecycle_guard_target;

    (void)map_value->at(1);
    return ;
}

static void map_lifecycle_guard_enable_thread_safety(void)
{
    (void)g_map_lifecycle_guard_target->enable_thread_safety();
    return ;
}

static int32_t map_lifecycle_expect_abort(ft_bool destroyed,
    void (*operation)(void))
{
    ft_map<int32_t, int32_t> map_value;
    int32_t abort_result;
    uint8_t expected_state;

    expected_state = FT_CLASS_STATE_UNINITIALISED;
    if (destroyed != FT_FALSE)
    {
        if (map_value.initialize() != FT_ERR_SUCCESS)
            return (0);
        if (map_value.destroy() != FT_ERR_SUCCESS)
            return (0);
        expected_state = FT_CLASS_STATE_DESTROYED;
    }
    g_map_lifecycle_guard_target = &map_value;
    abort_result = test_expect_sigabrt_signal(operation);
    g_map_lifecycle_guard_target = ft_nullptr;
    if (map_value.is_initialised() != expected_state)
        return (0);
    return (abort_result);
}

FT_TEST(test_ft_map_initialize_twice_aborts)
{
    ft_map<int32_t, int32_t> map_value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, map_value.initialize());
    g_map_lifecycle_guard_target = &map_value;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(map_lifecycle_guard_initialize_twice));
    g_map_lifecycle_guard_target = ft_nullptr;
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, map_value.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, map_value.destroy());
    return (1);
}

FT_TEST(test_ft_map_uninitialised_insert_lvalue_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_insert_lvalue));
    return (1);
}

FT_TEST(test_ft_map_destroyed_insert_lvalue_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_insert_lvalue));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_insert_rvalue_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_insert_rvalue));
    return (1);
}

FT_TEST(test_ft_map_destroyed_insert_rvalue_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_insert_rvalue));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_find_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_find_mutable));
    return (1);
}

FT_TEST(test_ft_map_destroyed_find_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_find_mutable));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_find_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_find_const));
    return (1);
}

FT_TEST(test_ft_map_destroyed_find_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_find_const));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_empty_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_empty));
    return (1);
}

FT_TEST(test_ft_map_destroyed_empty_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_empty));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_size_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_size));
    return (1);
}

FT_TEST(test_ft_map_destroyed_size_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_size));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_capacity_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_capacity));
    return (1);
}

FT_TEST(test_ft_map_destroyed_capacity_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_capacity));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_end_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_end_mutable));
    return (1);
}

FT_TEST(test_ft_map_destroyed_end_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_end_mutable));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_end_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_end_const));
    return (1);
}

FT_TEST(test_ft_map_destroyed_end_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_end_const));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_at_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_at_mutable));
    return (1);
}

FT_TEST(test_ft_map_destroyed_at_mutable_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_at_mutable));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_at_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE, map_lifecycle_guard_at_const));
    return (1);
}

FT_TEST(test_ft_map_destroyed_at_const_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE, map_lifecycle_guard_at_const));
    return (1);
}

FT_TEST(test_ft_map_uninitialised_enable_thread_safety_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_FALSE,
        map_lifecycle_guard_enable_thread_safety));
    return (1);
}

FT_TEST(test_ft_map_destroyed_enable_thread_safety_aborts)
{
    FT_ASSERT_EQ(1, map_lifecycle_expect_abort(FT_TRUE,
        map_lifecycle_guard_enable_thread_safety));
    return (1);
}
