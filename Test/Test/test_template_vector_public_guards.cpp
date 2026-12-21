#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/vector.hpp"

FT_TEST(test_template_vector_vec_003_initialize_live)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_009_initialize_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.initialize(owner);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, peer.is_initialised());
    return (1);
}

FT_TEST(test_template_vector_vec_010_initialize_destroyed_source)
{
    ft_vector<int32_t> source;
    ft_vector<int32_t> destination;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_TRUE, destination.empty());
    return (1);
}

FT_TEST(test_template_vector_vec_015_move_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_027_replace_from_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_from(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_028_replace_from_destroyed)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_from(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_029_replace_from_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.replace_from(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_030_replace_from_destroyed)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.replace_from(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_033_replace_from_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_from(ft_move(peer), [](int32_t &destination, int32_t &source) noexcept
        {
            destination = source;
            return ;
        });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_034_replace_from_destroyed)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_from(ft_move(peer), [](int32_t &destination, int32_t &source) noexcept
        {
            destination = source;
            return ;
        });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_035_replace_from_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.replace_from(ft_move(owner), [](int32_t &destination, int32_t &source) noexcept
        {
            destination = source;
            return ;
        });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_036_replace_from_destroyed)
{
    ft_vector<int32_t> owner;
    ft_vector<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.replace_from(ft_move(owner), [](int32_t &destination, int32_t &source) noexcept
        {
            destination = source;
            return ;
        });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_041_enable_thread_safety_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_042_enable_thread_safety_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_053_lock_uninitialised)
{
    ft_vector<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_054_lock_destroyed)
{
    ft_vector<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_055_unlock_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_056_unlock_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_058_erase_at_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_at(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_059_erase_at_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_at(0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_060_push_back_uninitialised)
{
    ft_vector<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_061_push_back_destroyed)
{
    ft_vector<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_062_push_back_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_063_push_back_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back(5);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_064_append_uninitialised)
{
    ft_vector<int32_t> owner;
    const int32_t value = 5;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(&value, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_065_append_destroyed)
{
    ft_vector<int32_t> owner;
    const int32_t value = 5;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(&value, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_066_pop_back_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_067_pop_back_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.pop_back();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_091_size_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_092_size_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_093_capacity_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_094_capacity_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.capacity();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_095_empty_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_096_empty_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_097_is_thread_safe_uninitialised)
{
    ft_vector<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_vector_vec_098_is_thread_safe_destroyed)
{
    ft_vector<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}
