#include "test_geometry_primitive_fixture.hpp"
#include "test_cma_failure_injection.hpp"

template <typename Shape, typename Operation>
static int32_t check_self_operation(Operation operation, ft_bool destroyed)
{
    Shape shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    if (destroyed)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    const pt_recursive_mutex *original = shape._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operation(shape));
    if (destroyed)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, shape._initialised_state);
        FT_ASSERT(shape._mutex == ft_nullptr);
        return (1);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, shape._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, shape.is_thread_safe());
    FT_ASSERT(shape._mutex == original);
    return (check_sample(shape));
}

template <typename Shape>
static int32_t check_copy_lock_failure()
{
    Shape source;
    Shape destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const pt_recursive_mutex *original = source._mutex;
    const int32_t previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_INTERNAL);
    const int32_t status = destination.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == original);
    FT_ASSERT(check_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    return (check_sample(destination));
}

template <typename Shape>
static int32_t check_native_mutex_failure()
{
    Shape shape;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    const uint32_t status = shape.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = false;
    const ft_size_t remaining = controller.allocation_slots;
    const ft_bool disabled = shape._mutex == ft_nullptr;
    if (!disabled)
        (void)shape.disable_thread_safety();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_NO_MEMORY), status);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT(disabled);
    FT_ASSERT_EQ(FT_FALSE, shape.is_thread_safe());
    FT_ASSERT(check_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, shape.is_thread_safe());
    return (check_sample(shape));
}

FT_TEST(test_geometry_aabb_self_copy_live)
{
    return (check_self_operation<aabb>([](aabb &shape)
    {
        return (shape.initialize(shape));
    }, FT_FALSE));
}

FT_TEST(test_geometry_aabb_self_copy_destroyed)
{
    return (check_self_operation<aabb>([](aabb &shape)
    {
        return (shape.initialize(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_aabb_self_rvalue_live)
{
    return (check_self_operation<aabb>([](aabb &shape)
    {
        return (shape.initialize(static_cast<aabb &&>(shape)));
    }, FT_FALSE));
}

FT_TEST(test_geometry_aabb_self_rvalue_destroyed)
{
    return (check_self_operation<aabb>([](aabb &shape)
    {
        return (shape.initialize(static_cast<aabb &&>(shape)));
    }, FT_TRUE));
}

FT_TEST(test_geometry_aabb_self_move_destroyed)
{
    return (check_self_operation<aabb>([](aabb &shape)
    {
        return (shape.move(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_aabb_reset_after_synchronized_destroy)
{
    aabb shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, shape._initialised_state);
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, shape.is_thread_safe());
    FT_ASSERT(check_values(shape, 0, 0, 0, 0));
    return (1);
}

FT_TEST(test_geometry_aabb_copy_lock_failure)
{
    return (check_copy_lock_failure<aabb>());
}

FT_TEST(test_geometry_aabb_native_mutex_failure)
{
    return (check_native_mutex_failure<aabb>());
}

FT_TEST(test_geometry_aabb_copy_propagates_destroyed_state)
{
    aabb source;
    aabb destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_aabb_rvalue_propagates_destroyed_state)
{
    aabb source;
    aabb destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<aabb &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_circle_self_copy_live)
{
    return (check_self_operation<circle>([](circle &shape)
    {
        return (shape.initialize(shape));
    }, FT_FALSE));
}

FT_TEST(test_geometry_circle_self_copy_destroyed)
{
    return (check_self_operation<circle>([](circle &shape)
    {
        return (shape.initialize(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_circle_self_rvalue_live)
{
    return (check_self_operation<circle>([](circle &shape)
    {
        return (shape.initialize(static_cast<circle &&>(shape)));
    }, FT_FALSE));
}

FT_TEST(test_geometry_circle_self_rvalue_destroyed)
{
    return (check_self_operation<circle>([](circle &shape)
    {
        return (shape.initialize(static_cast<circle &&>(shape)));
    }, FT_TRUE));
}

FT_TEST(test_geometry_circle_self_move_destroyed)
{
    return (check_self_operation<circle>([](circle &shape)
    {
        return (shape.move(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_circle_reset_after_synchronized_destroy)
{
    circle shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, shape._initialised_state);
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, shape.is_thread_safe());
    FT_ASSERT(check_values(shape, 0, 0, 0));
    return (1);
}

FT_TEST(test_geometry_circle_copy_lock_failure)
{
    return (check_copy_lock_failure<circle>());
}

FT_TEST(test_geometry_circle_native_mutex_failure)
{
    return (check_native_mutex_failure<circle>());
}

FT_TEST(test_geometry_circle_copy_propagates_destroyed_state)
{
    circle source;
    circle destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_circle_rvalue_propagates_destroyed_state)
{
    circle source;
    circle destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<circle &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_sphere_self_copy_live)
{
    return (check_self_operation<sphere>([](sphere &shape)
    {
        return (shape.initialize(shape));
    }, FT_FALSE));
}

FT_TEST(test_geometry_sphere_self_copy_destroyed)
{
    return (check_self_operation<sphere>([](sphere &shape)
    {
        return (shape.initialize(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_sphere_self_rvalue_live)
{
    return (check_self_operation<sphere>([](sphere &shape)
    {
        return (shape.initialize(static_cast<sphere &&>(shape)));
    }, FT_FALSE));
}

FT_TEST(test_geometry_sphere_self_rvalue_destroyed)
{
    return (check_self_operation<sphere>([](sphere &shape)
    {
        return (shape.initialize(static_cast<sphere &&>(shape)));
    }, FT_TRUE));
}

FT_TEST(test_geometry_sphere_self_move_destroyed)
{
    return (check_self_operation<sphere>([](sphere &shape)
    {
        return (shape.move(shape));
    }, FT_TRUE));
}

FT_TEST(test_geometry_sphere_reset_after_synchronized_destroy)
{
    sphere shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, shape._initialised_state);
    FT_ASSERT(shape._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, shape.is_thread_safe());
    FT_ASSERT(check_values(shape, 0, 0, 0, 0));
    return (1);
}

FT_TEST(test_geometry_sphere_copy_lock_failure)
{
    return (check_copy_lock_failure<sphere>());
}

FT_TEST(test_geometry_sphere_native_mutex_failure)
{
    return (check_native_mutex_failure<sphere>());
}

FT_TEST(test_geometry_sphere_copy_propagates_destroyed_state)
{
    sphere source;
    sphere destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_sphere_rvalue_propagates_destroyed_state)
{
    sphere source;
    sphere destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<sphere &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(destination._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_geometry_aabb_destroyed_rejects_reversed_x)
{
    aabb shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shape.initialize(4, 1, 2, 3));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, shape._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT(check_sample(shape));
    return (1);
}

FT_TEST(test_geometry_aabb_destroyed_rejects_reversed_y)
{
    aabb shape;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, shape.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, shape.initialize(1, 4, 3, 2));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, shape._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_sample(shape));
    FT_ASSERT(check_sample(shape));
    return (1);
}
