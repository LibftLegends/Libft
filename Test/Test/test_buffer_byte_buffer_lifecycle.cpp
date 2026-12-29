#include "../test_internal.hpp"
#include "../../Modules/Buffer/byte_buffer.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

static ft_byte_buffer g_byte_buffer_lifecycle_uninitialised;
static ft_byte_buffer g_byte_buffer_lifecycle_destroyed;
static ft_byte_buffer *g_byte_buffer_lifecycle_target = ft_nullptr;

static void byte_buffer_append_uninitialised(void)
{
    (void)g_byte_buffer_lifecycle_target->append("x", 1U);
    return ;
}

static void byte_buffer_append_destroyed(void)
{
    (void)g_byte_buffer_lifecycle_target->append("x", 1U);
    return ;
}

static void byte_buffer_initialize_twice(void)
{
    (void)g_byte_buffer_lifecycle_target->initialize();
    return ;
}

FT_TEST(test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes)
{
    ft_byte_buffer buffer;

    FT_ASSERT_EQ(FT_FALSE, buffer.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_TRUE));
    FT_ASSERT_EQ(FT_TRUE, buffer.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, buffer.is_fixed_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("data", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_FALSE, buffer.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.get_error());
    FT_ASSERT(std::strcmp(buffer.get_error_str(), ft_strerror(FT_ERR_SUCCESS)) == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_TRUE, buffer.is_initialised());
    FT_ASSERT_EQ(0U, buffer.size());
    FT_ASSERT_EQ(0U, buffer.capacity());
    FT_ASSERT_EQ(0U, buffer.read_position());
    FT_ASSERT_EQ(FT_FALSE, buffer.is_fixed_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_copy_replaces_destination_and_preserves_source)
{
    ft_byte_buffer source;
    ft_byte_buffer destination;
    uint8_t value;

    value = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(12U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("source", 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.consume(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_TRUE, source.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, destination.is_initialised());
    FT_ASSERT_EQ(6U, source.size());
    FT_ASSERT_EQ(2U, source.read_position());
    FT_ASSERT_EQ(12U, destination.capacity());
    FT_ASSERT_EQ(FT_TRUE, destination.is_fixed_capacity());
    FT_ASSERT_EQ(6U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.read(&value, 1U));
    FT_ASSERT_EQ(static_cast<uint8_t>('u'), value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
    FT_ASSERT_EQ(FT_TRUE, source.is_initialised());
    FT_ASSERT_EQ(6U, source.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_copy_from_destroyed_source_destroys_destination)
{
    ft_byte_buffer source;
    ft_byte_buffer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("source", 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_TRUE, destination.is_initialised());
    FT_ASSERT_EQ(0U, destination.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_move_transfers_ownership_and_resets_source)
{
    ft_byte_buffer source;
    ft_byte_buffer destination;
    const uint8_t *source_storage;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(16U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("payload", 7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.consume(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    source_storage = source.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(FT_TRUE, destination.is_initialised());
    FT_ASSERT_EQ(source_storage, destination.data());
    FT_ASSERT_EQ(7U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(16U, destination.capacity());
    FT_ASSERT_EQ(FT_TRUE, destination.is_fixed_capacity());
    FT_ASSERT_EQ(FT_TRUE, destination.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_TRUE, source.is_initialised());
    FT_ASSERT_EQ(0U, source.size());
    FT_ASSERT_NE(ft_nullptr, destination._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(ft_nullptr, destination._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_move_from_destroyed_source_destroys_destination)
{
    ft_byte_buffer source;
    ft_byte_buffer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_TRUE, destination.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_move_initialization_overload_transfers_source)
{
    ft_byte_buffer source;
    ft_byte_buffer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("move", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(static_cast<ft_byte_buffer &&>(source)));
    FT_ASSERT_EQ(FT_FALSE, source.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, destination.is_initialised());
    FT_ASSERT_EQ(4U, destination.size());
    FT_ASSERT_EQ(0, std::memcmp(destination.data(), "move", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations)
{
    g_byte_buffer_lifecycle_target = &g_byte_buffer_lifecycle_uninitialised;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(byte_buffer_append_uninitialised));
    FT_ASSERT_EQ(FT_FALSE, g_byte_buffer_lifecycle_uninitialised.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_byte_buffer_lifecycle_destroyed.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_byte_buffer_lifecycle_destroyed.destroy());
    g_byte_buffer_lifecycle_target = &g_byte_buffer_lifecycle_destroyed;
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(byte_buffer_append_destroyed));
    g_byte_buffer_lifecycle_target = &g_byte_buffer_lifecycle_uninitialised;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_byte_buffer_lifecycle_uninitialised.initialize());
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal(byte_buffer_initialize_twice));
    FT_ASSERT_EQ(FT_TRUE, g_byte_buffer_lifecycle_uninitialised.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, g_byte_buffer_lifecycle_uninitialised.destroy());
    g_byte_buffer_lifecycle_target = ft_nullptr;
    FT_ASSERT_EQ(FT_FALSE, g_byte_buffer_lifecycle_uninitialised.is_initialised());
    FT_ASSERT_EQ(FT_FALSE, g_byte_buffer_lifecycle_destroyed.is_initialised());
    return (1);
}
