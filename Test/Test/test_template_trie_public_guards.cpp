#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/trie.hpp"

FT_TEST(test_template_trie_tri_g01u_insert_uninitialised)
{
    ft_trie<int32_t> owner;
    int32_t payload = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert("key", &payload);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g01d_insert_destroyed)
{
    ft_trie<int32_t> owner;
    int32_t payload = 7;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.insert("key", &payload);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g02u_search_uninitialised)
{
    ft_trie<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.search("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g02d_search_destroyed)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.search("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g03u_enable_thread_safety_uninitialised)
{
    ft_trie<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g03d_enable_thread_safety_destroyed)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g04u_is_thread_safe_uninitialised)
{
    ft_trie<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g04d_is_thread_safe_destroyed)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g05u_lock_uninitialised)
{
    ft_trie<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_g05d_lock_destroyed)
{
    ft_trie<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}
