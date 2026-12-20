#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Parser/dom.hpp"
#include "../../Modules/Template/unique_ptr.hpp"

FT_TEST(test_parser_dom_document_pdd_g01u_enable_thread_safety)
{
    ft_dom_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g01d_enable_thread_safety)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g02u_lock)
{
    ft_dom_document owner;
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&lock_acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g02d_lock)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool lock_acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&lock_acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g03u_unlock)
{
    ft_dom_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g03d_unlock)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g04u_replace_root)
{
    ft_dom_document owner;
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_root(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g04d_replace_root)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.replace_root(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g05u_set_root)
{
    ft_dom_document owner;
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_root(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g05d_set_root)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_uniqueptr<ft_dom_node> argument;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument.initialize(new ft_dom_node()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, argument->initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_root(argument.get());
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g06u_clear)
{
    ft_dom_document owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_g06d_clear)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l01i_duplicate_initialize)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l02u_destroy)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l02d_destroy)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l03u_disable)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l03d_disable)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l04u_query)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l04d_query)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l05i_enable_twice)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    pt_recursive_mutex *original = owner._mutex;
    FT_ASSERT(original != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(original == owner._mutex);
    return (1);
}

FT_TEST(test_parser_dom_document_pdd_l06i_disable_twice)
{
    ft_dom_document owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._mutex == ft_nullptr);
    return (1);
}
