#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Advanced/advanced.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Template/vector.hpp"

// AC-04
FT_TEST(test_advanced_join_fresh_argument)
{
    ft_vector<ft_string> input;
    FT_ASSERT(test_guard_abort([&]()
    {
        (void)adv_strjoin_vector(input, ",");
    }));
    return (1);
}

// AC-14
FT_TEST(test_advanced_join_destroyed_argument)
{
    ft_vector<ft_string> input;
    FT_ASSERT(test_guard_destroy(input));
    FT_ASSERT(test_guard_abort([&]()
    {
        (void)adv_strjoin_vector(input, ",");
    }));
    return (1);
}

// ADV-AL-L01
FT_TEST(test_advanced_hash_fresh_argument)
{
    ft_string input;
    FT_ASSERT(test_guard_abort([&]()
    {
        (void)ft_hash_string31(input);
    }));
    return (1);
}

// ADV-AL-L02
FT_TEST(test_advanced_hash_destroyed_argument)
{
    ft_string input;
    FT_ASSERT(test_guard_destroy(input));
    FT_ASSERT(test_guard_abort([&]()
    {
        (void)ft_hash_string31(input);
    }));
    return (1);
}
