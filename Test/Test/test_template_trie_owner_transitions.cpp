#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/trie.hpp"

FT_TEST(test_template_trie_tri_l01_initialize_twice)
{
    ft_trie<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_trie_tri_l02_destroy_fresh_then_initialize)
{
    ft_trie<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_trie_tri_l10_uninitialised_source)
{
    ft_trie<int32_t> owner;
    ft_trie<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
