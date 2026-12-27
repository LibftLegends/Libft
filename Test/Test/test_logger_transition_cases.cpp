#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Logger/logger_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cstring>

namespace
{
int32_t count_owner_message(const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}
}

// LOG-L01
FT_TEST(test_logger_transition_duplicate)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

// LOG-L02
FT_TEST(test_logger_transition_fresh_copy)
{
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// LOG-L03a
FT_TEST(test_logger_transition_fresh_rvalue)
{
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(static_cast<ft_logger &&>(source));
        return ;
    }));
    return (1);
}

// LOG-L03b
FT_TEST(test_logger_transition_fresh_move)
{
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

// LOG-L12
FT_TEST(test_logger_transition_fresh_error)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

// LOG-L13
FT_TEST(test_logger_transition_fresh_text)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

// LOG-L04
FT_TEST(test_logger_transition_self_copy)
{
    int32_t count = 0;
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_log_enable_async(FT_FALSE);
    owner.set_level(LOG_LEVEL_INFO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_sink(count_owner_message, &count));
    auto *mutex = owner._mutex;
    owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT(mutex && mutex == owner._mutex);
    FT_ASSERT(owner.is_thread_safe());
    owner.info("retained owner");
    owner.remove_sink(count_owner_message, &count);
    FT_ASSERT_EQ(1, count);
    return (1);
}

// LOG-L05
FT_TEST(test_logger_transition_self_move)
{
    int32_t count = 0;
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_log_enable_async(FT_FALSE);
    owner.set_level(LOG_LEVEL_INFO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_sink(count_owner_message, &count));
    auto *mutex = owner._mutex;
    owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT(mutex && mutex == owner._mutex);
    FT_ASSERT(owner.is_thread_safe());
    owner.info("retained owner");
    owner.remove_sink(count_owner_message, &count);
    FT_ASSERT_EQ(1, count);
    return (1);
}

// LOG-L08a
FT_TEST(test_logger_transition_fresh_destroy)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// LOG-L08b
FT_TEST(test_logger_transition_repeat_destroy)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// LOG-L10
FT_TEST(test_logger_transition_reinitialize)
{
    int32_t count = 0;
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_log_enable_async(FT_FALSE);
    owner.set_level(LOG_LEVEL_INFO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_sink(count_owner_message, &count));
    owner.info("retained owner");
    owner.remove_sink(count_owner_message, &count);
    FT_ASSERT_EQ(1, count);
    return (1);
}

// LOG-L14
FT_TEST(test_logger_transition_destroy_status)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// LOG-L15
FT_TEST(test_logger_transition_destroy_text)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str()));
    return (1);
}

// LOG-L18
FT_TEST(test_logger_transition_disable_absent)
{
    int32_t count = 0;
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner.is_thread_safe());
    ft_log_enable_async(FT_FALSE);
    owner.set_level(LOG_LEVEL_INFO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_sink(count_owner_message, &count));
    owner.info("retained owner");
    owner.remove_sink(count_owner_message, &count);
    FT_ASSERT_EQ(1, count);
    return (1);
}

// LOG-A01
FT_TEST(test_logger_transition_ft_logger_destroyed_copy)
{
    ft_logger source;
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !owner._mutex);
    return (1);
}

// LOG-L07
FT_TEST(test_logger_transition_ft_logger_destroyed_rvalue)
{
    ft_logger source;
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_logger &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !owner._mutex);
    return (1);
}

// LOG-A03
FT_TEST(test_logger_transition_ft_logger_destroyed_move)
{
    ft_logger source;
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && !owner._mutex);
    return (1);
}

// LOG-A05
FT_TEST(test_logger_transition_ft_log_context_guard_destroyed_copy)
{
    ft_log_context_guard source;
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._group && !owner._group);
    return (1);
}

// LOG-A06
FT_TEST(test_logger_transition_ft_log_context_guard_destroyed_rvalue)
{
    ft_log_context_guard source;
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<ft_log_context_guard &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._group && !owner._group);
    return (1);
}

// LOG-A07
FT_TEST(test_logger_transition_ft_log_context_guard_destroyed_move)
{
    ft_log_context_guard source;
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._group && !owner._group);
    return (1);
}

// LOG-A04
FT_TEST(test_logger_transition_transfer_mutex)
{
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *mutex = source._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(mutex && owner._mutex == mutex);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT(!source._mutex && !source._thread_safe_enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(source._mutex != mutex);
    return (1);
}

// LOG-A08
FT_TEST(test_logger_transition_replace_initialize)
{
    logger_context_clear();
    ft_log_context_guard owner;
    s_log_field field;
    field.key = "old_key";
    field.value = "retired";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&field, 1U));
    FT_ASSERT(owner.is_active());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    ft_log_context_guard source;
    field.key = "new_key";
    field.value = "retained";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&field, 1U));
    auto *group = source._group;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(group && group == owner._group);
    FT_ASSERT(source._group == group);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(!std::strstr(text.c_str(), "old_key"));
    FT_ASSERT(std::strstr(text.c_str(), "new_key"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(!std::strstr(text.c_str(), "new_key"));
    return (1);
}

// LOG-A09
FT_TEST(test_logger_transition_replace_move)
{
    logger_context_clear();
    ft_log_context_guard owner;
    s_log_field field;
    field.key = "old_key";
    field.value = "retired";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&field, 1U));
    FT_ASSERT(owner.is_active());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    ft_log_context_guard source;
    field.key = "new_key";
    field.value = "retained";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(&field, 1U));
    auto *group = source._group;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(group && group == owner._group);
    FT_ASSERT(!source._group);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(!std::strstr(text.c_str(), "old_key"));
    FT_ASSERT(std::strstr(text.c_str(), "new_key"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(!std::strstr(text.c_str(), "new_key"));
    return (1);
}

// LOG-A10
FT_TEST(test_logger_transition_empty_replacement)
{
    logger_context_clear();
    ft_log_context_guard owner;
    s_log_field field;
    field.key = "old_key";
    field.value = "retired";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(&field, 1U));
    FT_ASSERT(owner.is_active());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, 0U));
    FT_ASSERT(!owner.is_active());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(!std::strstr(text.c_str(), "old_key"));
    return (1);
}
