#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Threading/concurrency.hpp"

FT_TEST(test_threading_once_on_l08_destroy_fresh)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(1, calls);
    return (1);
}

FT_TEST(test_threading_once_on_l09_destroy_twice)
{
    ft_once owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_threading_once_on_l11_reinitialize)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(2, calls);
    return (1);
}

FT_TEST(test_threading_once_on_o01_retry)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<int32_t()> failure([]() -> int32_t { return (FT_ERR_IO); });
    FT_ASSERT_EQ(FT_ERR_IO, owner.call(failure));
    FT_ASSERT_EQ(FT_FALSE, owner.has_run());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(1, calls);
    return (1);
}

FT_TEST(test_threading_once_on_o02_empty_callback)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<int32_t()> empty;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.call(empty));
    FT_ASSERT_EQ(FT_FALSE, owner.has_run());
    return (1);
}

FT_TEST(test_threading_once_on_o03_empty_callback)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<void()> empty;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.call_void(empty));
    FT_ASSERT_EQ(FT_FALSE, owner.has_run());
    return (1);
}

FT_TEST(test_threading_once_on_o04_empty_callback)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    ft_function<int32_t()> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call(empty));
    FT_ASSERT_EQ(FT_TRUE, owner.has_run());
    return (1);
}

FT_TEST(test_threading_once_on_o05_empty_callback)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    ft_function<void()> empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(empty));
    FT_ASSERT_EQ(FT_TRUE, owner.has_run());
    return (1);
}

FT_TEST(test_threading_once_on_o06_void_once)
{
    ft_once owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t calls = 0;
    ft_function<void()> callback([&calls]()
    {
        ++calls;
        return ;
    });
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.call_void(callback));
    FT_ASSERT_EQ(FT_TRUE, owner.has_run());
    FT_ASSERT_EQ(1, calls);
    return (1);
}
