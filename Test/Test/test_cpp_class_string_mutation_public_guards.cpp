#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"

FT_TEST(test_cpp_class_string_csg_01_append_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append('x');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_02_append_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_03_append_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append("x");
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_04_append_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(static_cast<const char *>(ft_nullptr));
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_05_append_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(static_cast<const char *>(ft_nullptr));
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_06_append_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_07_append_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_08_append_uninitialised)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_09_append_destroyed)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.append(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_10_append_uninitialised)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.append(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_11_append_destroyed)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.append(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_12_assign_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign(3, 'x');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_13_assign_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign(3, 'x');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_14_assign_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_15_assign_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign("x", 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_16_assign_uninitialised)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_17_assign_destroyed)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_18_assign_uninitialised)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.assign(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_19_assign_destroyed)
{
    ft_string owner;
    ft_string peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize("x"));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.assign(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_20_clear_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_21_clear_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_22_erase_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase(0, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_23_erase_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.erase(0, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_24_resize_length_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resize_length(2);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_25_resize_length_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.resize_length(2);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_26_push_back_uninitialised)
{
    ft_string owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back('x');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_string_csg_27_push_back_destroyed)
{
    ft_string owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_back('x');
        return ;
    }));
    return (1);
}
