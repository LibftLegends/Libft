#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/unordered_map.hpp"

FT_TEST(test_template_unordered_map_umap_lc_002_initialize_live)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_014_assignment_uninitialised)
{
    ft_unordered_map<int32_t, int32_t> owner;
    ft_unordered_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer = owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_020_assignment_uninitialised)
{
    ft_unordered_map<int32_t, int32_t> owner;
    ft_unordered_map<int32_t, int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer = ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_033_disable_thread_safety_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_036_is_thread_safe_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_040_lock_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_045_unlock_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_048_insert_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.insert(1, 2);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_find_056m_find_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.find(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_find_056c_find_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_unordered_map<int32_t, int32_t> &>(owner).find(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_060_erase_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.erase(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_064u_erase_and_copy_uninitialised)
{
    ft_unordered_map<int32_t, int32_t> owner;
    int32_t output = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_and_copy(1, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_064d_erase_and_copy_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    int32_t output = 0;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase_and_copy(1, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_069_empty_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_073_clear_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_077_size_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_081_bucket_count_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.bucket_count();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_088a_get_error_uninitialised)
{
    ft_unordered_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_090_get_error_str_uninitialised)
{
    ft_unordered_map<int32_t, int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_095_end_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.end();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_097_begin_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_unordered_map<int32_t, int32_t> &>(owner).begin();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_099_end_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_unordered_map<int32_t, int32_t> &>(owner).end();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_101_at_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.at(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_umap_lc_108_operator_destroyed)
{
    ft_unordered_map<int32_t, int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator[](1);
        return ;
    }));
    return (1);
}
