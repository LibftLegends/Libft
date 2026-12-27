#include "test_parser_dom_fixture.hpp"

// PDN-L07U
FT_TEST(test_parser_node_scope_fresh)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_node owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PDN-L07D
FT_TEST(test_parser_node_scope_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_node owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(parser_adopt(owner, "adopted"));
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PDN-L08I
FT_TEST(test_parser_node_scope_populated)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_node owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(parser_adopt(owner, "adopted"));
        FT_ASSERT(heap.control.allocation_slots > 0U);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PDD-L07D
FT_TEST(test_parser_document_scope_destroyed)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_document owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        auto root = parser_node("adopted");
        FT_ASSERT(root);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
        (void)root.release();
        FT_ASSERT(heap.control.allocation_slots > 0U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PDD-L08I
FT_TEST(test_parser_document_scope_populated)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    {
        ft_dom_document owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        auto root = parser_node("adopted");
        FT_ASSERT(root);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replace_root(root.get()));
        (void)root.release();
        FT_ASSERT(heap.control.allocation_slots > 0U);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
