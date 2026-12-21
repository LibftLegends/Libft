#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Logger/logger.hpp"
#include "../../Modules/Basic/basic.hpp"

FT_TEST(test_logger_context_guard_log_lt_10_initialize)
{
    ft_log_context_guard owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_11_initialize)
{
    ft_log_context_guard owner;
    ft_log_context_guard source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_12_initialize)
{
    ft_log_context_guard owner;
    ft_log_context_guard source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_13_move)
{
    ft_log_context_guard owner;
    ft_log_context_guard source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_14_get_error)
{
    ft_log_context_guard owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_15_get_error_str)
{
    ft_log_context_guard owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_16_destroyed_diagnostic)
{
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    owner.set_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_17_destroyed_diagnostic)
{
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    owner.set_error(FT_ERR_INVALID_ARGUMENT);
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_INVALID_ARGUMENT), owner.get_error_str()));
    return (1);
}

FT_TEST(test_logger_context_guard_log_lt_18_repeated_destroy)
{
    ft_log_context_guard owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
