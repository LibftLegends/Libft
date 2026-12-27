#include "test_parser_dom_fixture.hpp"
#include "../test_internal.hpp"
#include "../../Modules/Template/vector.hpp"
#include "../../Modules/Template/map.hpp"
#include "../../Modules/Template/unordered_map.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/pair.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_ft_vector_push_back_allocation_failure_sets_errno)
{
    ft_vector<int> vector_instance;
    size_t fill_index;
    size_t inline_capacity_limit;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_instance.initialize());
    fill_index = 0;
    inline_capacity_limit = 8;
    while (fill_index < inline_capacity_limit)
    {
        vector_instance.push_back(static_cast<int>(fill_index));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, vector_instance.get_error());
        fill_index += 1;
    }

    cma_set_alloc_limit(1);
    vector_instance.push_back(42);
    int push_error_code;

    push_error_code = vector_instance.get_error();
    cma_set_alloc_limit(0);

    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, push_error_code);

    size_t vector_size_after_failure;

    vector_size_after_failure = vector_instance.size();
    FT_ASSERT_EQ(inline_capacity_limit, vector_size_after_failure);

    return (1);
}

FT_TEST(test_ft_vector_preserves_element_copy_errors_after_unlock)
{
    constexpr char LONG_TEXT[] = "The copied string needs more than sixteen bytes of storage.";
    ft_string text;
    ft_vector<ft_string> source;
    ft_vector<ft_string> copied;
    ft_vector<ft_string> moved;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize(LONG_TEXT));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(text));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(16U));
    const int32_t copy_error = copied.initialize(source);
    const int32_t copy_last_error = copied.get_error();
    const int32_t move_error = moved.move(source);
    const int32_t move_last_error = moved.get_error();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));

    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy_last_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, move_error);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, move_last_error);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copied.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.initialize());
    FT_ASSERT_EQ(1U, source.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copied.copy_from(source));
    FT_ASSERT_EQ(1U, copied.size());
    FT_ASSERT_EQ(FT_TRUE, copied[0] == LONG_TEXT);
    return (1);
}

FT_TEST(test_ft_map_resize_allocation_failure_sets_errno)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_map<int32_t, int32_t> owner(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.insert(1, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    int32_t value = 20;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    owner.insert(2, value);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    using entry = Pair<int32_t, int32_t>;
    FT_ASSERT_EQ(2U * sizeof(entry), heap.control.denied_size);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(10, owner.at(1));
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

FT_TEST(test_ft_unordered_map_initial_allocation_failure_sets_errno)
{
    ft_unordered_map<int, int> limited_map(32);
    int32_t initialize_error_code;

    cma_set_alloc_limit(1);
    initialize_error_code = limited_map.initialize();
    cma_set_alloc_limit(0);

    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, initialize_error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limited_map.initialize());
    limited_map.insert(1, 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limited_map.get_error());
    FT_ASSERT_EQ(static_cast<size_t>(1), limited_map.size());

    return (1);
}
