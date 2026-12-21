#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/event_emitter.hpp"

FT_TEST(test_template_event_emitter_eme_g01u_enable_thread_safety)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g01d_enable_thread_safety)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g02u_is_thread_safe)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g02d_is_thread_safe)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g03u_lock)
{
    ft_event_emitter<int32_t, int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g03d_lock)
{
    ft_event_emitter<int32_t, int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g04u_unlock)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g04d_unlock)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g05u_on)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.on(1, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g05d_on)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.on(1, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g06u_emit)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.emit(1, 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g06d_emit)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.emit(1, 7);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g07u_remove_listener)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_listener(1, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g07d_remove_listener)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_listener(1, [](int32_t) { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g08u_size)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g08d_size)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g09u_empty)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g09d_empty)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g10u_clear)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g10d_clear)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g11u_get_error)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_g12u_get_error_str)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_l01_initialize_twice)
{
    ft_event_emitter<int32_t, int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_event_emitter_eme_l02_destroy_fresh_then_initialize)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_event_emitter_eme_l04_reinitialize_after_population)
{
    ft_event_emitter<int32_t, int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.on(1, [](int32_t) { return ; });
    FT_ASSERT_EQ(FT_FALSE, owner.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_TRUE, owner.empty());
    return (1);
}

FT_TEST(test_template_event_emitter_eme_l12_uninitialised_source)
{
    ft_event_emitter<int32_t, int32_t> owner;
    ft_event_emitter<int32_t, int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
