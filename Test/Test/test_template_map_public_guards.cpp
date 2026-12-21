#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/map.hpp"

FT_TEST(test_template_map_map_g03_u_insert_unique_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    Pair<int32_t, int32_t> entry(1, 2);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_unique(entry, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g03_d_insert_unique_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    Pair<int32_t, int32_t> entry(1, 2);
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert_unique(entry, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g06_u_find_as_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_as(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g06_d_find_as_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find_as(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g07_u_find_as_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).find_as(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g07_d_find_as_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).find_as(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g08_u_visit_value_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.visit_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g08_d_visit_value_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.visit_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g09_u_visit_value_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g09_d_visit_value_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g10_u_visit_values_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_values([](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g10_d_visit_values_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_values([](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g11_u_visit_entries_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_entries([](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g11_d_visit_entries_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).visit_entries([](const auto &) noexcept { return (FT_ERR_SUCCESS); });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g12_u_remove_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g12_d_remove_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g13_u_erase_value_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); }, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g13_d_erase_value_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_value(1, [](const auto &) noexcept { return (FT_ERR_SUCCESS); }, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g14_u_erase_at_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_at(0, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g14_d_erase_at_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_at(0, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g15_u_remove_transactional_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_transactional(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g15_d_remove_transactional_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.remove_transactional(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g16_u_for_each_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.for_each([](const int32_t &, int32_t &) noexcept { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g16_d_for_each_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.for_each([](const int32_t &, int32_t &) noexcept { return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g17_u_erase_if_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_if([](const auto &, ft_size_t) noexcept { return (FT_FALSE); }, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g17_d_erase_if_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_if([](const auto &, ft_size_t) noexcept { return (FT_FALSE); }, [](auto &destination, auto &source) noexcept { destination = source; return ; });
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g26_u_disable_thread_safety_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g26_d_disable_thread_safety_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g27_u_is_thread_safe_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g27_d_is_thread_safe_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g28_u_lock_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g28_d_lock_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g29_u_unlock_uninitialised)
{
    ft_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g29_d_unlock_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_map<int32_t, int32_t> &>(owner).unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g30_u_compare_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.compare(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g30_d_compare_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.compare(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g31_u_copy_from_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.copy_from(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g32_u_move_from_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.move_from(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g33_u_move_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g34_u_operator_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer = owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g35_u_operator_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer = ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g36_u_compare_uninitialised)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.compare(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_map_map_g36_d_compare_destroyed)
{
    ft_map<int32_t, int32_t> owner;
    ft_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.compare(owner);
        return ;
    }));
    return (1);
}
